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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Free(void*) noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_140960 {
struct C_140960_1;
struct C_140960;
struct C_140960_1 {
    void sub_0140e30();
};
struct C_140960 {
    void sub_001de40();
    void f_140960();
    char _0[0x2a8];
    C_140960_1 m2a8;
    char _2a9[0x77];
    void* m320;
    Owner* m328;
    void* m330;
    Owner* m338;
    char _340[0x10];
    void* m350;
    Owner* m358;
    void* m360;
    Owner* m368;
    void* m370;
    Owner* m378;
};
void C_140960::f_140960() {
    Owner* x20_1 = m378;
    m370 = nullptr;
    m378 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m368;
    m360 = nullptr;
    m368 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m358;
    m350 = nullptr;
    m358 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m338;
    m330 = nullptr;
    m338 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m328;
    m320 = nullptr;
    m328 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    m2a8.sub_0140e30();
    sub_001de40();
}
}

namespace at_140e30 {
struct C_140e30 {
    void f_140e30();
    void* m0;
    Owner* m8;
    void* m10;
};
void C_140e30::f_140e30() {
    Owner* x20_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m10 = nullptr;
}
}

namespace at_140ff0 {
struct C_140ff0;
struct C_140ff0_1;
struct C_140ff0 {
    void sub_0fbbe50(void*, void*);
    void f_140ff0();
};
struct C_140ff0_1 {
    void* m0;
    unsigned long m8;
};
void sub_0fb9660();
extern char data_16eb6ca;
extern Single<1208>* data_1cc6db8;
void C_140ff0::f_140ff0() {
    C_140ff0_1 fr10;
    void* x1_1 = (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    fr10.m0 = &data_16eb6ca;
    fr10.m8 = 24;
    sub_0fbbe50(x1_1, &fr10);
}
}

namespace at_141070 {
struct C_141070;
struct C_141070_1;
struct C_141070_2;
struct C_141070 {
    void f_141070(C_141070_2* x1);
    char _0[0x20];
    C_141070_1* m20;
};
struct C_141070_1 {
    void* m0;
    void* m8;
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
    void* m60;
    void* m68;
};
struct C_141070_2 {
    void* m0;
    void* m8;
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
    void* m60;
};
extern char data_1b5fb20;
void C_141070::f_141070(C_141070_2* x1) {
    m20 = nullptr;
    C_141070_1* x0_2 = (C_141070_1*)::operator new(112);
    x0_2->m0 = &data_1b5fb20;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x0_2->m20 = x1->m18;
    x0_2->m28 = x1->m20;
    x1->m18 = nullptr;
    x1->m20 = nullptr;
    x0_2->m30 = x1->m28;
    x0_2->m38 = x1->m30;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x0_2->m40 = x1->m38;
    x0_2->m48 = x1->m40;
    x1->m38 = nullptr;
    x1->m40 = nullptr;
    x0_2->m50 = x1->m48;
    x0_2->m58 = x1->m50;
    x1->m48 = nullptr;
    x1->m50 = nullptr;
    x0_2->m60 = x1->m58;
    x0_2->m68 = x1->m60;
    x1->m58 = nullptr;
    x1->m60 = nullptr;
    m20 = x0_2;
}
}

namespace at_141130 {
struct C_141130_1;
struct C_141130;
struct C_141130_1 {
    void sub_0144720();
};
struct C_141130 {
    void f_141130();
    void* m0;
    C_141130_1 m8;
};
extern char data_1b5fb20;
void C_141130::f_141130() {
    m0 = &data_1b5fb20;
    m8.sub_0144720();
}
}

namespace at_141400 {
struct C_141400_4;
struct C_141400_5;
struct C_141400;
struct C_141400_1;
struct C_141400_7;
struct C_141400_2;
struct C_141400_3;
struct C_141400_6;
struct C_141400_4 {
};
struct C_141400_5 {
};
struct C_141400 {
    void f_141400();
    C_141400_2* m0;
    void* m8;
    Owner* m10;
    C_141400_4 m18;
    char _19[0x1f];
    C_141400_5 m38;
    char _39[0x1f];
    C_141400_6* m58;
};
struct C_141400_1 {
    void sub_0051f50() noexcept;
};
struct C_141400_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_141400_2 {
    void sub_01415f0();
    void sub_0141fd0();
    void sub_0142290();
    void sub_0142410();
    void sub_01424f0();
    char _0[0x2c0];
    C_141400_7 m2c0;
    char _2c8[0x98];
    void* m360;
    Owner* m368;
    void* m370;
    Owner* m378;
};
struct C_141400_3 {
    void sub_003d9f0(void*);
    void sub_0057d50(void*);
    void* m0;
    Owner* m8;
};
struct C_141400_6 {
    char _0[0x58];
    unsigned char m58;
};
void C_141400::f_141400() {
    Owner* x0_1;
    C_141400_1* x0_2;
    C_141400_1* x19_1;
    C_141400_2* x21_1;
    Owner* x22_1;
    Owner* x22_2;
    Owner* x22_3;
    Owner* x22_4;
    void* x8_2;
    void* x8_3;
    Owner* x9_1;
    Owner* x9_2;
    C_141400_3 fr0;
    x0_1 = m10;
    if (x0_1) {
        x21_1 = m0;
        x0_2 = (C_141400_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2 && m8) {
            {
            auto c01_ = [&]() INLINE {
                x19_1->sub_0051f50();
            };
            Guard<decltype(c01_)> c01{c01_, true};
            fr0.sub_0057d50(&m18);
            x8_2 = fr0.m0;
            x9_1 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            x22_1 = x21_1->m368;
            x21_1->m360 = x8_2;
            x21_1->m368 = x9_1;
            if (x22_1) {
                x22_1->__release_shared();
            }
            x22_2 = fr0.m8;
            if (x22_2) {
                x22_2->__release_shared();
            }
            {
            auto c17_ = [&]() INLINE {
            };
            Guard<decltype(c17_)> c17{c17_, true};
            fr0.sub_003d9f0(&m38);
            c17.on = false;
            }
            x8_3 = fr0.m0;
            x9_2 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            x22_3 = x21_1->m378;
            x21_1->m370 = x8_3;
            x21_1->m378 = x9_2;
            if (x22_3) {
                x22_3->__release_shared();
            }
            x22_4 = fr0.m8;
            if (x22_4) {
                x22_4->__release_shared();
            }
            {
            auto c18_ = [&]() INLINE {
            };
            Guard<decltype(c18_)> c18{c18_, true};
            x21_1->sub_01415f0();
            x21_1->sub_0141fd0();
            x21_1->sub_0142290();
            x21_1->sub_0142410();
            x21_1->sub_01424f0();
            m58->m58 = 1;
            itself(x21_1->m2c0).v6();
            c18.on = false;
            }
            c01.on = false;
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_0051f50();
}
}

namespace at_142290 {
struct C_142290;
struct C_142290_1;
struct C_142290_2;
struct C_142290_3;
struct C_142290 {
    void f_142290();
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x2b0];
    void* m340;
    Owner* m348;
};
struct C_142290_1 {
    void sub_0035e00(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_142290_2 {
    void* m0;
    unsigned long m8;
};
struct C_142290_3 {
    void* m0;
    Owner* m8;
};
extern char data_16c679d;
void C_142290::f_142290() {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x8_6;
    Owner* x9_3;
    C_142290_1 fr20;
    C_142290_2 fr10;
    C_142290_3 fr0;
    fr10.m0 = &data_16c679d;
    fr10.m8 = 6;
    x19_1 = m88;
    fr0.m0 = m80;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr20.sub_0035e00(this, &fr10, &fr0);
    c4.on = false;
    }
    x8_6 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x19_2 = m348;
    m340 = x8_6;
    m348 = x9_3;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr0.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_142410 {
struct C_142410;
struct C_142410_1;
struct C_142410_2;
struct C_142410 {
    void f_142410();
    char _0[0x350];
    void* m350;
    Owner* m358;
};
struct C_142410_1 {
    void sub_0060eb0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_142410_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16d6d9e;
extern char data_16e2c6c;
void C_142410::f_142410() {
    C_142410_1 fr10;
    C_142410_2 fr0;
    fr0.m0 = &data_16d6d9e;
    fr0.m8 = 14;
    fr10.sub_0060eb0(this, &fr0, &data_16e2c6c);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m358;
    m350 = x8_4;
    m358 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_1424f0 {
struct C_1424f0;
struct C_1424f0_1;
struct C_1424f0_2;
struct C_1424f0_3;
struct C_1424f0_4;
struct C_1424f0 {
    void f_1424f0();
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x2c];
    unsigned char mbc;
};
struct C_1424f0_1 {
    void sub_08ddeb0(unsigned);
    char _0[0x14d];
    unsigned char m14d;
    unsigned char m14e;
};
struct C_1424f0_2 {
    void sub_0087140(void*, void*, void*);
    C_1424f0_1* m0;
    Owner* m8;
};
struct C_1424f0_3 {
    void* m0;
    unsigned long m8;
};
struct C_1424f0_4 {
    void* m0;
    Owner* m8;
};
extern char data_16caf58;
void C_1424f0::f_1424f0() {
    C_1424f0_1* x0_2;
    Owner* x19_1;
    Owner* x19_2;
    unsigned x8_9;
    C_1424f0_2 fr20;
    C_1424f0_3 fr10;
    C_1424f0_4 fr0;
    if (mbc == 9) {
        fr10.m0 = &data_16caf58;
        fr10.m8 = 15;
        x19_1 = m88;
        fr0.m0 = m80;
        fr0.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
        }
        {
        auto c11_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        fr20.sub_0087140(this, &fr10, &fr0);
        c11.on = false;
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
        x0_2 = fr20.m0;
        if (x0_2->m14e != 0) {
            x8_9 = x0_2->m14d;
            x0_2->m14e = 0;
            if (x8_9 != 0) {
                {
                auto c12_ = [&]() INLINE {
                    Owner* x19_1e = fr20.m8;
                    if (x19_1e) {
                        x19_1e->__release_shared();
                    }
                };
                Guard<decltype(c12_)> c12{c12_, true};
                x0_2->sub_08ddeb0(0);
                c12.on = false;
                }
            }
        }
        x19_2 = fr20.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_1448a0 {
struct C_1448a0;
struct C_1448a0_1;
struct C_1448a0_4;
struct C_1448a0_5;
struct C_1448a0_2;
struct C_1448a0_3;
struct C_1448a0 {
    void f_1448a0(C_1448a0_3* x1, void* x2);
    char _0[0x108];
    void* m108;
};
struct C_1448a0_1 {
    void sub_0134670(void*, void*, void*);
    void* m0;
};
struct C_1448a0_4 {
};
struct C_1448a0_5 {
};
struct C_1448a0_2 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_1448a0_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_1448a0_5 m60;
    char _61[0x97];
};
struct C_1448a0_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_1448a0::f_1448a0(C_1448a0_3* x1, void* x2) {
    void* at1;
    C_1448a0_1 frh;
    C_1448a0_2 fr8;
    fr8.sub_0023f80(this, 260);
    frh.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    frh.sub_0134670(x1->m0, x1->m8, x2);
    c2.on = false;
    }
    m108 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_145180 {
struct C_145180_1;
struct C_145180;
struct C_145180_2;
struct C_145180_3;
struct C_145180_1 {
    void sub_01451f0(void*, void*);
};
struct C_145180 {
    void f_145180(C_145180_3* x1, void* x2);
    char _0[0x8];
    C_145180_1 m8;
};
struct C_145180_2 {
    void* m0;
    Owner* m8;
};
struct C_145180_3 {
    void* m0;
    Owner* m8;
};
void C_145180::f_145180(C_145180_3* x1, void* x2) {
    C_145180_1* x0_1;
    Owner* x19_1;
    C_145180_2 fr0;
    x19_1 = x1->m8;
    x0_1 = &m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    {
    auto c3_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_1->sub_01451f0(&fr0, x2);
    c3.on = false;
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_145810 {
struct C_145810;
struct C_145810_1;
struct C_145810_2;
struct C_145810 {
    void sub_01458b0(void*, void*);
    void f_145810(void* x1);
};
struct C_145810_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_145810_2 {
    void* m0;
    char _8[0x18];
    C_145810_1* m20;
    char _28[0x8];
};
extern char data_1b5fc20;
void C_145810::f_145810(void* x1) {
    C_145810_1* x0_1p;
    C_145810_2 fr0;
    fr0.m0 = &data_1b5fc20;
    fr0.m20 = (C_145810_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_145810_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_01458b0(x1, &fr0);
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

namespace at_145cb0 {
struct C_145cb0_2;
struct C_145cb0_0;
struct C_145cb0_3;
struct C_145cb0_1;
struct C_145cb0_2 {
    void sub_0145a80(void*);
};
struct C_145cb0_0 {
    void* m0;
    char _8[0x8];
    C_145cb0_2 m10;
};
struct C_145cb0_3 {
};
struct C_145cb0_1 {
    char _0[0x10];
    C_145cb0_3 m10;
};
extern char data_1b5fc68;
void* f_145cb0(C_145cb0_1* x0) {
    C_145cb0_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_145cb0_0*)::operator new(64);
    x0_2->m0 = &data_1b5fc68;
    cw.on = true;
    x0_2->m10.sub_0145a80(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_145d10 {
struct C_145d10_2;
struct C_145d10_0;
struct C_145d10_3;
struct C_145d10_1;
struct C_145d10_2 {
};
struct C_145d10_0 {
    char _0[0x10];
    C_145d10_2 m10;
};
struct C_145d10_3 {
    void sub_0145a80(void*);
};
struct C_145d10_1 {
    void* m0;
    char _8[0x8];
    C_145d10_3 m10;
};
extern char data_1b5fc68;
void f_145d10(C_145d10_0* x0, C_145d10_1* x1) {
    x1->m0 = &data_1b5fc68;
    x1->m10.sub_0145a80(&x0->m10);
}
}

namespace at_145dc0 {
struct C_145dc0;
struct C_145dc0_1;
struct C_145dc0_2;
struct C_145dc0 {
    bool f_145dc0(void* x1);
    char _0[0x20];
    C_145dc0_2* m20;
};
struct C_145dc0_1 {
    void sub_0145b50(void*);
    void* m0;
    Owner* m8;
};
struct C_145dc0_2 {
    bool sub_0145ea0(void*);
};
bool C_145dc0::f_145dc0(void* x1) {
    bool x0_3;
    bool x19_2;
    Owner* x20_1;
    C_145dc0_1 fr0;
    fr0.sub_0145b50(x1);
    if (fr0.m0) {
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3 = m20->sub_0145ea0(&fr0);
        c4.on = false;
        }
        x19_2 = x0_3;
    } else {
        x19_2 = 0;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return x19_2;
}
}

namespace at_146400 {
struct C_146400_0 {
    void sub_0146d70(void*);
    void* m0;
    Owner* m8;
};
bool f_146400(void* x0) {
    C_146400_0 fr0;
    fr0.sub_0146d70(x0);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x19_1 = isAlive((const void*)x8_1);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_1;
}
}

namespace at_147430 {
struct C_147430;
struct C_147430_1;
struct C_147430_2;
struct C_147430 {
    void sub_01474e0();
    void f_147430();
    char _0[0x320];
    C_147430_2* m320;
    Owner* m328;
};
struct C_147430_1 {
    unsigned long m0;
    void* m8;
};
struct C_147430_2 {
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
};
void C_147430::f_147430() {
    C_147430_1 fr0;
    C_147430_2* x0_1 = m320;
    Owner* x20_1 = m328;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x0_1) {
        fr0.m0 = 562055369;
        fr0.m8 = nullptr;
        x0_1->v18(&fr0);
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_01474e0();
}
}

namespace at_147fc0 {
struct C_147fc0;
struct C_147fc0_1;
struct C_147fc0 {
    void f_147fc0();
    C_147fc0_1* m0;
};
struct C_147fc0_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x8];
    Owner* m38;
};
void C_147fc0::f_147fc0() {
    C_147fc0_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m38;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m28;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x19_1->m18;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = x19_1->m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_148100 {
struct C_148100_0;
struct C_148100_1;
struct C_148100_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x8];
    Owner* m38;
};
struct C_148100_1 {
    C_148100_0* m0;
};
extern __attribute__((aligned(8))) C_148100_1 data_1cacf28;
void f_148100() {
    C_148100_0* x19_1 = data_1cacf28.m0;
    data_1cacf28.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m38;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m28;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x19_1->m18;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = x19_1->m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_148240 {
struct C_148240;
struct C_148240_1;
struct C_148240_2;
struct C_148240_3;
struct C_148240_4;
struct C_148240_5;
struct C_148240_6;
struct C_148240_7;
struct C_148240_8;
struct C_148240_9;
struct C_148240_10;
struct C_148240_11;
struct C_148240 {
    void f_148240(C_148240_5* x1, C_148240_6* x2, C_148240_7* x3, C_148240_8* x4);
    void* m0;
    C_148240_1* m8;
    void* m10;
    C_148240_2* m18;
    void* m20;
    C_148240_3* m28;
    void* m30;
    C_148240_4* m38;
};
struct C_148240_1 {
    C_148240_9* m0;
};
struct C_148240_2 {
    C_148240_10* m0;
};
struct C_148240_3 {
    C_148240_11* m0;
};
struct C_148240_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_148240_5 {
    void* m0;
    C_148240_1* m8;
};
struct C_148240_6 {
    void* m0;
    C_148240_2* m8;
};
struct C_148240_7 {
    void* m0;
    C_148240_3* m8;
};
struct C_148240_8 {
    void* m0;
    C_148240_4* m8;
};
struct C_148240_9 {
    char _0[0x10];
    void* m10;
};
struct C_148240_10 {
    char _0[0x10];
    void* m10;
};
struct C_148240_11 {
    char _0[0x10];
    void* m10;
};
void C_148240::f_148240(C_148240_5* x1, C_148240_6* x2, C_148240_7* x3, C_148240_8* x4) {
    void* x9_3;
    void* x9_5;
    void* x9_7;
    void* x9_1 = x1->m0;
    C_148240_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_148240_1* x23_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x23_1 && !__atomic_fetch_sub((unsigned long*)((char*)x23_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_10 = x23_1->m0->m10;
        ((void (*)(unsigned long))x8_10)((unsigned long)x23_1);
        ((Owner*)x23_1)->__release_weak();
        x9_3 = x2->m0;
    } else {
        x9_3 = x2->m0;
    }
    C_148240_2* x8_3 = x2->m8;
    if (x8_3) {
        ((Owner*)x8_3)->__add_shared();
    }
    C_148240_2* x22_2 = m18;
    m10 = x9_3;
    m18 = x8_3;
    if (x22_2 && !__atomic_fetch_sub((unsigned long*)((char*)x22_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_12 = x22_2->m0->m10;
        ((void (*)(unsigned long))x8_12)((unsigned long)x22_2);
        ((Owner*)x22_2)->__release_weak();
        x9_5 = x3->m0;
    } else {
        x9_5 = x3->m0;
    }
    C_148240_3* x8_5 = x3->m8;
    if (x8_5) {
        ((Owner*)x8_5)->__add_shared();
    }
    C_148240_3* x21_2 = m28;
    m20 = x9_5;
    m28 = x8_5;
    if (x21_2 && !__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_14 = x21_2->m0->m10;
        ((void (*)(unsigned long))x8_14)((unsigned long)x21_2);
        ((Owner*)x21_2)->__release_weak();
        x9_7 = x4->m0;
    } else {
        x9_7 = x4->m0;
    }
    C_148240_4* x8_7 = x4->m8;
    if (x8_7) {
        ((Owner*)x8_7)->__add_shared();
    }
    C_148240_4* x20_2 = m38;
    m30 = x9_7;
    m38 = x8_7;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_1484c0 {
struct C_1484c0;
struct C_1484c0_1;
struct C_1484c0_2;
struct C_1484c0_3;
struct C_1484c0 {
    void f_1484c0(C_1484c0_2* x1, C_1484c0_3* x2);
    void* m0;
    void* m8;
    void* m10;
};
struct C_1484c0_1 {
    void sub_0148520(void*, void*);
    void* m0;
    void* m8;
    void* m10;
};
struct C_1484c0_2 {
    char _0[0x10];
    void* m10;
};
struct C_1484c0_3 {
    char _0[0x8];
    void* m8;
};
void C_1484c0::f_1484c0(C_1484c0_2* x1, C_1484c0_3* x2) {
    C_1484c0_1 fr8;
    if (x2->m8) {
        fr8.sub_0148520(x1->m10, x2);
        void* x8_2 = fr8.m0;
        void* x9_1 = fr8.m8;
        fr8.m0 = nullptr;
        fr8.m8 = nullptr;
        m0 = x8_2;
        m8 = x9_1;
        m10 = fr8.m10;
    } else {
        m8 = nullptr;
        m10 = nullptr;
        m0 = nullptr;
    }
}
}

namespace at_148520 {
struct C_148520;
struct C_148520_1;
struct C_148520_2;
struct C_148520 {
    void f_148520(C_148520_2* x1, void* x2);
    void* m0;
    C_148520_1* m8;
    void* m10;
};
struct C_148520_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_148520_2 {
    void* sub_0fa6440(void*, unsigned);
    char _0[0x60];
    void* m60;
    C_148520_1* m68;
};
void C_148520::f_148520(C_148520_2* x1, void* x2) {
    void* x0_2 = x1->sub_0fa6440(x2, 48);
    if (x0_2) {
        void* x9_1 = x1->m60;
        C_148520_1* x20_2 = x1->m68;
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

namespace at_1491e0 {
struct C_1491e0;
struct C_1491e0_1;
struct C_1491e0_2;
struct C_1491e0 {
    void f_1491e0(void* x1, void* x2, void* x3, unsigned p4);
    C_1491e0_1* m0;
    Owner* m8;
};
struct C_1491e0_1 {
    void sub_01493c0(void*, void*, void*, unsigned);
};
struct C_1491e0_2 {
    void sub_01492a0();
    C_1491e0_1* m0;
    Owner* m8;
};
void C_1491e0::f_1491e0(void* x1, void* x2, void* x3, unsigned p4) {
    C_1491e0_1* x20_1;
    Owner* x8_1;
    C_1491e0_2 fr0;
    fr0.sub_01492a0();
    x20_1 = fr0.m0;
    {
    auto c2_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x20_1->sub_01493c0(x1, x2, x3, p4);
    c2.on = false;
    }
    x8_1 = fr0.m8;
    m0 = x20_1;
    m8 = x8_1;
}
}

namespace at_1492a0 {
struct C_1492a0;
struct C_1492a0_2;
struct C_1492a0_1;
struct C_1492a0 {
    void f_1492a0();
    void* m0;
    C_1492a0_1* m8;
};
struct C_1492a0_2 {
    void sub_014ab50();
};
struct TC_1492a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1492a0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_1492a0_2 m18;
    char _19[0x7];
    void* m20;
    C_1492a0_1* m28;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_operator_delete(void*) __asm__("operator delete");
C_1492a0_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1b5ffb0;
void C_1492a0::f_1492a0() {
    C_1492a0_1* x0_2;
    C_1492a0_1* x0_4;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_1492a0_1*)::operator new(152);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1b5ffb0;
    cw.on = true;
    x0_2->m18.sub_014ab50();
    cw.on = false;
    x0_4 = x0_2->m28;
    m0 = &x0_2->m18;
    m8 = x0_2;
    if (!x0_4) {
        goto L149330;
    }
n1:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto L149368;
    }
n2:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto L149354;
L149330:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
L149354:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L14937c;
    }
L149368:;
    return;
L14937c:;
    ((TC_1492a0_1*)x0_2)->v2();
    ((Owner*)x0_2)->__release_weak();
}
}

namespace at_1499e0 {
struct C_1499e0;
struct C_1499e0_1;
struct C_1499e0_2;
struct C_1499e0 {
    void f_1499e0(C_1499e0_2* x1);
    void* m0;
    Owner* m8;
};
struct C_1499e0_1 {
    void* m0;
};
struct C_1499e0_2 {
    void* m0;
    Owner* m8;
};
C_1499e0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt3__112bad_weak_ptrD1Ev __asm__("_ZNSt3__112bad_weak_ptrD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVNSt3__112bad_weak_ptrE __asm__("_ZTVNSt3__112bad_weak_ptrE");
extern char data_1b51340;
void C_1499e0::f_1499e0(C_1499e0_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_1499e0_1* x0_4;
    m0 = x1->m0;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto L149a18;
    }
n1:;
    x0_2 = x0_1->lock();
    m8 = x0_2;
    if (!x0_2) {
        goto L149a1c;
    }
n2:;
    return;
L149a18:;
    m8 = nullptr;
L149a1c:;
    x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = ((char*)&lib__ZTVNSt3__112bad_weak_ptrE + 16);
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b51340, &lib__ZNSt3__112bad_weak_ptrD1Ev);
}
}

namespace at_149a50 {
struct C_149a50;
struct C_149a50_1;
struct C_149a50_2;
struct C_149a50_3;
struct C_149a50_4;
struct C_149a50_5;
struct C_149a50 {
    void sub_014a580(void*);
    void f_149a50(unsigned char p1);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_149a50_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_149a50_2 {
    void* m0;
    unsigned m8;
};
struct C_149a50_3 {
    void sub_0148410(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    C_149a50_2* m10;
};
struct C_149a50_4 {
    void* m0;
    unsigned long m8;
};
struct C_149a50_5 {
    C_149a50_1* m0;
};
extern C_149a50_5 data_1cacf28;
void C_149a50::f_149a50(unsigned char p1) {
    C_149a50_1* x0_1;
    Owner* x19_2;
    C_149a50_2* x8_1;
    unsigned long x8_2;
    void* x9_1;
    C_149a50_3 fr18;
    C_149a50_4 fr8;
    x0_1 = data_1cacf28.m0;
    if (!x0_1) {
        x0_1 = (C_149a50_1*)::operator new(64);
        x0_1->m0 = nullptr;
        x0_1->m38 = nullptr;
        data_1cacf28.m0 = x0_1;
        x0_1->m8 = nullptr;
        x0_1->m10 = nullptr;
        x0_1->m18 = nullptr;
        x0_1->m20 = nullptr;
        x0_1->m28 = nullptr;
        x0_1->m30 = nullptr;
    }
    fr18.sub_0148410(x0_1->m0, p1);
    x8_1 = fr18.m10;
    if (x8_1) {
        x9_1 = x8_1->m0;
        x8_2 = x8_1->m8;
        fr8.m0 = x9_1;
        if (!x9_1) {
            x8_2 = 0;
        }
        fr8.m8 = x8_2;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr18.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_014a580(&fr8);
        c4.on = false;
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
        m10 = nullptr;
        m18 = nullptr;
    }
    x19_2 = fr18.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_149b80 {
struct C_149b80_3;
struct C_149b80;
struct C_149b80_1;
struct C_149b80_2;
struct C_149b80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_149b80 {
    void f_149b80(C_149b80_2* x1);
    char _0[0x18];
    C_149b80_1* m18;
    Owner* m20;
    C_149b80_3 m28;
};
struct C_149b80_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_149b80_2 {
    C_149b80_1* m0;
    Owner* m8;
};
void C_149b80::f_149b80(C_149b80_2* x1) {
    C_149b80_1* x0_1 = x1->m0;
    if (x0_1) {
        bool x8_1 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_1 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
        C_149b80_1* x9_4 = x1->m0;
        Owner* x8_3 = x1->m8;
        if (x8_3) {
            x8_3->__add_shared();
        }
        Owner* x20_2 = m20;
        m18 = x9_4;
        m20 = x8_3;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    itself(m28).v6();
}
}

namespace at_149c50 {
struct C_149c50;
struct C_149c50_1;
struct C_149c50_2;
struct C_149c50 {
    void f_149c50(C_149c50_2* x1);
    char _0[0x20];
    C_149c50_1* m20;
};
struct C_149c50_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    Owner* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    unsigned char m68;
};
struct C_149c50_2 {
    void* m0;
    void* m8;
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    Owner* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned char m60;
};
extern char data_1b5ff68;
void C_149c50::f_149c50(C_149c50_2* x1) {
    m20 = nullptr;
    C_149c50_1* x0_2 = (C_149c50_1*)::operator new(112);
    x0_2->m0 = &data_1b5ff68;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    Owner* x8_6 = x1->m18;
    x0_2->m20 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x0_2->m38 = x1->m30;
    Owner* x8_11 = x1->m38;
    x0_2->m40 = x8_11;
    if (x8_11) {
        x8_11->__add_shared();
    }
    x0_2->m48 = x1->m40;
    x0_2->m50 = x1->m48;
    x1->m40 = nullptr;
    x1->m48 = nullptr;
    x0_2->m58 = x1->m50;
    x0_2->m60 = x1->m58;
    x1->m50 = nullptr;
    x1->m58 = nullptr;
    x0_2->m68 = x1->m60;
    m20 = x0_2;
}
}

namespace at_149d30 {
struct C_149d30_1;
struct C_149d30;
struct C_149d30_1 {
    void sub_014a410();
};
struct C_149d30 {
    void f_149d30();
    void* m0;
    C_149d30_1 m8;
};
extern char data_1b5ff68;
void C_149d30::f_149d30() {
    m0 = &data_1b5ff68;
    m8.sub_014a410();
}
}

namespace at_14ab50 {
struct C_14ab50_2;
struct C_14ab50;
struct C_14ab50_1;
struct C_14ab50_2 {
};
struct C_14ab50 {
    void f_14ab50();
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    C_14ab50_1* m48;
    void* m50;
    unsigned long m58;
    C_14ab50_2 m60;
};
struct C_14ab50_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1b60008;
void C_14ab50::f_14ab50() {
    m8 = nullptr;
    m10 = nullptr;
    m20 = nullptr;
    m0 = &data_1b60008;
    m18 = nullptr;
    m28 = &data_1b59608;
    m30 = &data_1b59698;
    m38 = &m28;
    m48 = nullptr;
    m50 = nullptr;
    m40 = &m48;
    m58 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m48->sub_00b0b60();
        m28 = &data_1b59650;
        m30 = &data_1b59698;
        m38 = nullptr;
        Owner* x21_3e = m20;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
        Owner* x0_6e = m10;
        if (x0_6e) {
            x0_6e->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m60);
    cw.on = false;
    m28 = &data_1b596b0;
}
}

namespace at_14ac90 {
struct C_14ac90 {
    unsigned long f_14ac90();
    char _0[0x58];
    unsigned m58;
};
unsigned long C_14ac90::f_14ac90() {
    return (unsigned long)(__atomic_load_n(&m58, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_14acb0 {
struct C_14acb0;
struct C_14acb0_1;
struct C_14acb0 {
    C_14acb0_1 f_14acb0();
    char _0[0x18];
    void* m18;
    Owner* m20;
};
struct C_14acb0_1 {
    C_14acb0_1() {}
    C_14acb0_1(const C_14acb0_1&);
    void* m0;
    Owner* m8;
};
C_14acb0_1 C_14acb0::f_14acb0() {
    C_14acb0_1 result;
    result.m0 = m18;
    Owner* x9_2 = m20;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_14ace0 {
struct C_14ace0;
struct C_14ace0_1;
struct C_14ace0 {
    void f_14ace0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_14ace0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_14ace0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b60008;
void C_14ace0::f_14ace0() {
    m0 = &data_1b60008;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_14b640 {
struct C_14b640_0;
struct C_14b640_1;
struct C_14b640_2;
struct C_14b640_3;
struct C_14b640_4;
struct C_14b640_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_14b640_1 {
    void sub_0148410(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    void* m10;
};
struct C_14b640_2 {
    void* m0;
    unsigned long m8;
};
struct C_14b640_3 {
    void sub_014b750(void*, void*);
};
struct C_14b640_4 {
    C_14b640_0* m0;
};
extern char data_16bf224;
extern C_14b640_4 data_1cacf28;
void f_14b640(unsigned char p0, C_14b640_3* x1) {
    C_14b640_0* x0_1;
    Owner* x19_2;
    void* x2_2;
    C_14b640_1 fr18;
    C_14b640_2 fr8;
    x0_1 = data_1cacf28.m0;
    if (!x0_1) {
        x0_1 = (C_14b640_0*)::operator new(64);
        x0_1->m0 = nullptr;
        x0_1->m38 = nullptr;
        data_1cacf28.m0 = x0_1;
        x0_1->m8 = nullptr;
        x0_1->m10 = nullptr;
        x0_1->m18 = nullptr;
        x0_1->m20 = nullptr;
        x0_1->m28 = nullptr;
        x0_1->m30 = nullptr;
    }
    fr18.sub_0148410(x0_1->m0, p0);
    x2_2 = fr18.m10;
    fr8.m0 = &data_16bf224;
    fr8.m8 = 9;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr18.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x1->sub_014b750(&fr8, x2_2);
    c4.on = false;
    }
    x19_2 = fr18.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_14bbb0 {
struct C_14bbb0;
struct C_14bbb0_1;
struct C_14bbb0 {
    void f_14bbb0();
    C_14bbb0_1* m0;
};
struct C_14bbb0_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
void C_14bbb0::f_14bbb0() {
    C_14bbb0_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_14bc70 {
struct C_14bc70_0;
struct C_14bc70_1;
struct C_14bc70_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_14bc70_1 {
    C_14bc70_0* m0;
};
extern C_14bc70_1 data_1cacfe0;
void f_14bc70() {
    C_14bc70_0* x19_1 = data_1cacfe0.m0;
    data_1cacfe0.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_14bd30 {
struct C_14bd30;
struct C_14bd30_1;
struct C_14bd30_2;
struct C_14bd30_3;
struct C_14bd30_4;
struct C_14bd30_5;
struct C_14bd30 {
    void f_14bd30(C_14bd30_3* x1, C_14bd30_4* x2);
    void* m0;
    C_14bd30_1* m8;
    void* m10;
    C_14bd30_2* m18;
};
struct C_14bd30_1 {
    C_14bd30_5* m0;
};
struct C_14bd30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_14bd30_3 {
    void* m0;
    C_14bd30_1* m8;
};
struct C_14bd30_4 {
    void* m0;
    C_14bd30_2* m8;
};
struct C_14bd30_5 {
    char _0[0x10];
    void* m10;
};
void C_14bd30::f_14bd30(C_14bd30_3* x1, C_14bd30_4* x2) {
    void* x9_3;
    void* x9_1 = x1->m0;
    C_14bd30_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_14bd30_1* x21_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_6 = x21_1->m0->m10;
        ((void (*)(unsigned long))x8_6)((unsigned long)x21_1);
        ((Owner*)x21_1)->__release_weak();
        x9_3 = x2->m0;
    } else {
        x9_3 = x2->m0;
    }
    C_14bd30_2* x8_3 = x2->m8;
    if (x8_3) {
        ((Owner*)x8_3)->__add_shared();
    }
    C_14bd30_2* x20_2 = m18;
    m10 = x9_3;
    m18 = x8_3;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_14be20 {
struct C_14be20;
struct C_14be20_2;
struct C_14be20_1;
struct C_14be20 {
    void f_14be20();
    C_14be20_1* m0;
};
struct C_14be20_2 {
    void sub_014bea0();
};
struct C_14be20_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x2408];
    C_14be20_2 m2418;
};
void C_14be20::f_14be20() {
    C_14be20_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->m2418.sub_014bea0();
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_14bee0 {
struct C_14bee0_0 {
    C_14bee0_0* m0;
    char _8[0x10];
    Owner* m18;
};
void f_14bee0(C_14bee0_0* x0) {
    if (x0) {
        C_14bee0_0* x19_1 = x0;
        do {
            C_14bee0_0* x20_1 = x19_1;
            x19_1 = x19_1->m0;
            Owner* x21_1 = x20_1->m18;
            if (x21_1) {
                x21_1->__release_shared();
            }
            ::operator delete(x20_1);
        } while (x19_1);
    }
}
}

namespace at_14d1c0 {
struct C_14d1c0;
struct C_14d1c0_1;
struct C_14d1c0 {
    void f_14d1c0();
    C_14d1c0_1* m0;
};
struct C_14d1c0_1 {
    char _0[0x8];
    Owner* m8;
};
void C_14d1c0::f_14d1c0() {
    C_14d1c0_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_14d230 {
struct C_14d230_0;
struct C_14d230_1;
struct C_14d230_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_14d230_1 {
    C_14d230_0* m0;
};
extern C_14d230_1 data_1cad0a0;
void f_14d230() {
    C_14d230_0* x19_1 = data_1cad0a0.m0;
    data_1cad0a0.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_14d330 {
struct C_14d330;
struct C_14d330_1;
struct C_14d330 {
    void f_14d330();
    C_14d330_1* m0;
};
struct C_14d330_1 {
    void sub_014d370();
};
extern nn::mem::StandardAllocator data_1ccf668;
LOCAL void C_14d330::f_14d330() {
    C_14d330_1* x19_1 = m0;
    m0 = nullptr;
    if (x19_1) {
        x19_1->sub_014d370();
        data_1ccf668.Free(x19_1);
    }
}
}

namespace at_14d370 {
struct C_14d370;
struct C_14d370_1;
struct C_14d370_2;
struct C_14d370 {
    void f_14d370();
    char _0[0x58];
    C_14d370_1* m58;
    C_14d370_1* m60;
};
struct C_14d370_1 {
    C_14d370_2* m0;
};
struct C_14d370_2 {
    virtual void v0();
    virtual void v1();
};
void C_14d370::f_14d370() {
    C_14d370_1* x20_1 = m58;
    C_14d370_1* x21_1 = m60;
    if (x20_1 != x21_1) {
        do {
            C_14d370_2* x0_1 = x20_1->m0;
            if (x0_1) {
                x0_1->v1();
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
        x20_1 = m58;
    }
    m60 = x20_1;
    if (x20_1) {
        m60 = x20_1;
        ::operator delete(x20_1);
        return;
    }
}
}

namespace at_14d460 {
struct C_14d460;
struct C_14d460_1;
struct C_14d460 {
    void f_14d460();
    char _0[0x8];
    C_14d460_1* m8;
};
struct C_14d460_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void sub_107f450();
void C_14d460::f_14d460() {
    sub_107f450();
    C_14d460_1* x19_2 = m8;
    if (!x19_2 || __atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
}
}

namespace at_14d520 {
struct C_14d520_0;
struct C_14d520_1;
struct C_14d520_0 {
    void* m0;
};
struct C_14d520_1 {
    void* m0;
};
extern C_14d520_0 data_1cad220;
extern C_14d520_1 data_1cad228;
void f_14d520() noexcept {
    void* x0_1 = data_1cad220.m0;
    data_1cad220.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cad228.m0)((unsigned long)x0_1);
    }
}
}

namespace at_14ea40 {
struct C_14ea40;
struct C_14ea40_1;
struct C_14ea40_2;
struct C_14ea40_3;
struct C_14ea40 {
    void f_14ea40(V4 q0);
    char _0[0x10];
    C_14ea40_3* m10;
    char _18[0x8];
    unsigned m20;
};
struct C_14ea40_1 {
    V4 m0;
};
struct C_14ea40_2 {
    double m0;
    float m8;
};
struct C_14ea40_3 {
    void sub_014ea90(void*, unsigned, V4);
    char _0[0x1d0];
    unsigned long m1d0;
};
void C_14ea40::f_14ea40(V4 q0) {
    C_14ea40_1 fr0;
    m10->sub_014ea90(&fr0, m20, q0);
    V4 q0_1 = fr0.m0;
    C_14ea40_2* x8_3 = (C_14ea40_2*)((char*)m10->m1d0 + ((long)(int)m20 << 4));
    x8_3->m0 = vGetD(q0_1);
    x8_3->m8 = vGet(q0_1, 2);
}
}

namespace at_14ed00 {
struct C_14ed00;
struct C_14ed00_1;
struct C_14ed00_2;
struct C_14ed00 {
    void f_14ed00(C_14ed00_2* x1);
    void* m0;
    Owner* m8;
};
struct C_14ed00_1 {
    void sub_014edf0();
    void* m0;
    Owner* m8;
};
struct C_14ed00_2 {
    void* m0;
    Owner* m8;
};
void C_14ed00::f_14ed00(C_14ed00_2* x1) {
    C_14ed00_1 fr0;
    fr0.sub_014edf0();
    void* x8_1 = fr0.m0;
    Owner* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x21_1 = x1->m8;
    x1->m0 = x8_1;
    x1->m8 = x9_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr0.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m0 = x1->m0;
    Owner* x8_3 = x1->m8;
    m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
}
}

namespace at_14fce0 {
struct C_14fce0;
struct C_14fce0_1;
struct C_14fce0 {
    void f_14fce0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_14fce0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_14fce0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1b60170;
void C_14fce0::f_14fce0() {
    m0 = &data_1b60170;
    m18 = &data_1b5b5d0;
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

}
// family 0x0140960 _ZN3per9at_1409608C_1409608f_140960Ev
// family 0x0140e30 _ZN3per9at_140e308C_140e308f_140e30Ev
// family 0x0140ff0 _ZN3per9at_140ff08C_140ff08f_140ff0Ev
// family 0x0141070 _ZN3per9at_1410708C_1410708f_141070EPNS0_10C_141070_2E
// family 0x0141130 _ZN3per9at_1411308C_1411308f_141130Ev
// family 0x0141400 _ZN3per9at_1414008C_1414008f_141400Ev
// family 0x0142290 _ZN3per9at_1422908C_1422908f_142290Ev
// family 0x0142410 _ZN3per9at_1424108C_1424108f_142410Ev
// family 0x01424f0 _ZN3per9at_1424f08C_1424f08f_1424f0Ev
// family 0x01448a0 _ZN3per9at_1448a08C_1448a08f_1448a0EPNS0_10C_1448a0_3EPv
// family 0x0145180 _ZN3per9at_1451808C_1451808f_145180EPNS0_10C_145180_3EPv
// family 0x0145810 _ZN3per9at_1458108C_1458108f_145810EPv
// family 0x0145cb0 _ZN3per9at_145cb08f_145cb0EPNS0_10C_145cb0_1E
// family 0x0145d10 _ZN3per9at_145d108f_145d10EPNS0_10C_145d10_0EPNS0_10C_145d10_1E
// family 0x0145dc0 _ZN3per9at_145dc08C_145dc08f_145dc0EPv
// family 0x0146400 _ZN3per9at_1464008f_146400EPv
// family 0x0147430 _ZN3per9at_1474308C_1474308f_147430Ev
// family 0x0147fc0 _ZN3per9at_147fc08C_147fc08f_147fc0Ev
// family 0x0148100 _ZN3per9at_1481008f_148100Ev
// family 0x0148240 _ZN3per9at_1482408C_1482408f_148240EPNS0_10C_148240_5EPNS0_10C_148240_6EPNS0_10C_148240_7EPNS0_10C_148240_8E
// family 0x01484c0 _ZN3per9at_1484c08C_1484c08f_1484c0EPNS0_10C_1484c0_2EPNS0_10C_1484c0_3E
// family 0x0148520 _ZN3per9at_1485208C_1485208f_148520EPNS0_10C_148520_2EPv
// family 0x01491e0 _ZN3per9at_1491e08C_1491e08f_1491e0EPvS2_S2_j
// family 0x01492a0 _ZN3per9at_1492a08C_1492a08f_1492a0Ev
// family 0x01499e0 _ZN3per9at_1499e08C_1499e08f_1499e0EPNS0_10C_1499e0_2E
// family 0x0149a50 _ZN3per9at_149a508C_149a508f_149a50Eh
// family 0x0149b80 _ZN3per9at_149b808C_149b808f_149b80EPNS0_10C_149b80_2E
// family 0x0149c50 _ZN3per9at_149c508C_149c508f_149c50EPNS0_10C_149c50_2E
// family 0x0149d30 _ZN3per9at_149d308C_149d308f_149d30Ev
// family 0x014ab50 _ZN3per9at_14ab508C_14ab508f_14ab50Ev
// family 0x014ac90 _ZN3per9at_14ac908C_14ac908f_14ac90Ev
// family 0x014acb0 _ZN3per9at_14acb08C_14acb08f_14acb0Ev
// family 0x014ace0 _ZN3per9at_14ace08C_14ace08f_14ace0Ev
// family 0x014b640 _ZN3per9at_14b6408f_14b640EhPNS0_10C_14b640_3E
// family 0x014bbb0 _ZN3per9at_14bbb08C_14bbb08f_14bbb0Ev
// family 0x014bc70 _ZN3per9at_14bc708f_14bc70Ev
// family 0x014bd30 _ZN3per9at_14bd308C_14bd308f_14bd30EPNS0_10C_14bd30_3EPNS0_10C_14bd30_4E
// family 0x014be20 _ZN3per9at_14be208C_14be208f_14be20Ev
// family 0x014bee0 _ZN3per9at_14bee08f_14bee0EPNS0_10C_14bee0_0E
// family 0x014d1c0 _ZN3per9at_14d1c08C_14d1c08f_14d1c0Ev
// family 0x014d230 _ZN3per9at_14d2308f_14d230Ev
// family 0x014d330 _ZN3per9at_14d3308C_14d3308f_14d330Ev
// family 0x014d370 _ZN3per9at_14d3708C_14d3708f_14d370Ev
// family 0x014d460 _ZN3per9at_14d4608C_14d4608f_14d460Ev
// family 0x014d520 _ZN3per9at_14d5208f_14d520Ev
// family 0x014ea40 _ZN3per9at_14ea408C_14ea408f_14ea40EDv4_f
// family 0x014ed00 _ZN3per9at_14ed008C_14ed008f_14ed00EPNS0_10C_14ed00_2E
// family 0x014fce0 _ZN3per9at_14fce08C_14fce08f_14fce0Ev
