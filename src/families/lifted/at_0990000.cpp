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
#include "actor/copies.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_9902b0 {
struct C_9902b0;
struct C_9902b0_1;
struct C_9902b0 {
    void f_9902b0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_9902b0_1* m20;
};
struct C_9902b0_1 {
    void sub_0990250();
};
extern char data_1be0b68;
void C_9902b0::f_9902b0() {
    m0 = &data_1be0b68;
    m20->sub_0990250();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_990300 {
struct C_990300;
struct C_990300_1;
struct C_990300 {
    void f_990300();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_990300_1* m20;
};
struct C_990300_1 {
    void sub_0990250();
};
extern char data_1be0b68;
void C_990300::f_990300() {
    m0 = &data_1be0b68;
    m20->sub_0990250();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_9903c0 {
struct C_9903c0_0;
struct C_9903c0_5;
struct C_9903c0_1;
struct C_9903c0_2;
struct C_9903c0_3;
struct C_9903c0_4;
struct C_9903c0_0 {
    void sub_0990250();
};
struct C_9903c0_5 {
    void sub_0f7b130(unsigned);
};
struct C_9903c0_1 {
    char _0[0x680];
    C_9903c0_5 m680;
};
struct C_9903c0_2 {
    void sub_098ff90(unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_9903c0_1* m18;
    C_9903c0_0* m20;
};
struct C_9903c0_3 {
    void sub_0ecc6e0();
};
struct C_9903c0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern char data_1be0b68;
extern C_9903c0_3 data_1c971c0;
extern C_9903c0_4 data_1cab1d8;
void f_9903c0() {
    C_9903c0_0* x19_1;
    C_9903c0_1* x8_4;
    C_9903c0_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1c971c0.sub_0ecc6e0();
        c5.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_098ff90(24);
    x8_4 = fr8.m18;
    x19_1 = fr8.m20;
    if (x8_4) {
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        x8_4->m680.sub_0f7b130(3);
        x19_1->sub_0990250();
    }
    fr8.m0 = &data_1be0b68;
    x19_1->sub_0990250();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_9906b0 {
struct C_9906b0;
struct C_9906b0_1;
struct C_9906b0_2;
struct C_9906b0_3;
struct C_9906b0 {
    void f_9906b0();
    char _0[0x2f0];
    C_9906b0_1* m2f0;
    char _2f8[0x8];
    void* m300;
    Owner* m308;
};
struct C_9906b0_1 {
    C_9906b0_3* m0;
};
struct C_9906b0_2 {
    void* m0;
    Owner* m8;
};
struct C_9906b0_3 {
    char _0[0x88];
    void* m88;
};
void C_9906b0::f_9906b0() {
    C_9906b0_1* x0_1;
    Owner* x19_1;
    Owner* x8_2;
    void* x8_5;
    void* x9_1;
    C_9906b0_2 fr0;
    x0_1 = m2f0;
    x9_1 = m300;
    x8_2 = m308;
    fr0.m0 = x9_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    x8_5 = x0_1->m0->m88;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    ((void (*)(unsigned long, unsigned long, float, float))x8_5)((unsigned long)x0_1, (unsigned long)&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_990910 {
struct C_990910;
struct C_990910_1;
struct C_990910_2;
struct C_990910_3;
struct C_990910_4;
struct C_990910 {
    void f_990910(C_990910_3* x1);
    C_990910_4* m0;
};
struct C_990910_1 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_990910_2 {
    void* m0;
    unsigned long m8;
};
struct C_990910_3 {
    void* m0;
};
struct C_990910_4 {
    void sub_0990970(unsigned);
};
extern char data_16dad2d;
void C_990910::f_990910(C_990910_3* x1) {
    unsigned x0_2;
    C_990910_1 frh;
    C_990910_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16dad2d;
    fr0.m8 = 7;
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    m0->sub_0990970(x0_2 & 1);
}
}

namespace at_990db0 {
struct C_990db0_0;
struct C_990db0_1;
struct C_990db0_2;
struct C_990db0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
};
struct C_990db0_1 {
    void* m0;
};
struct C_990db0_2 {
    void sub_0990e10();
    char _0[0x40];
    unsigned m40;
    char _44[0x194];
    C_990db0_0* m1d8;
};
void f_990db0(C_990db0_1* __restrict x0, C_990db0_2* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        C_990db0_0* x0_1 = x1->m1d8;
        if (x0_1 && x0_1->v3() >> 0 & 1) {
            x1->sub_0990e10();
        }
    }
    x0->m0 = nullptr;
}
}

namespace at_990e10 {
struct C_990e10;
struct C_990e10_1;
struct C_990e10_2;
struct C_990e10 {
    void f_990e10();
    char _0[0x2f0];
    C_990e10_1* m2f0;
    char _2f8[0x8];
    void* m300;
    char _308[0x8];
    void* m310;
    Owner* m318;
};
struct C_990e10_1 {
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
    virtual void v17(void*, float, float);
    virtual void v18();
    virtual unsigned v19(void*);
    virtual void v20();
    virtual void v21(unsigned);
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_990e10_2 {
    void* m0;
    Owner* m8;
};
void C_990e10::f_990e10() {
    C_990e10_1* x0_1;
    C_990e10_1* x0_3;
    C_990e10_1* x0_5;
    C_990e10_1* x0_6;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_6;
    C_990e10_2 fr0;
    x0_1 = m2f0;
    x1_1 = m300;
    if (x0_1->v19(x1_1) >> 0 & 1) {
        x0_3 = m2f0;
        if (x0_3->v23(0) >> 0 & 1) {
            x0_5 = m2f0;
            fr0.m0 = m310;
            x8_6 = m318;
            fr0.m8 = x8_6;
            if (x8_6) {
                x8_6->__add_shared();
            }
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_2e = fr0.m8;
                if (x20_2e) {
                    x20_2e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
            c4.on = false;
            }
            x20_1 = fr0.m8;
            if (x20_1) {
                x20_1->__release_shared();
            }
            x0_6 = m2f0;
            x0_6->v21(1);
        }
    }
}
}

namespace at_992810 {
struct Own;
struct C_992810;
struct C_992810_1;
struct C_992810 {
    void f_992810();
    C_992810_1* m0;
    char _8[0x8];
    void* m10;
};
struct C_992810_1 {
    char _0[0x58];
    unsigned char m58;
};
void sub_0992940(unsigned long);
void C_992810::f_992810() {
    m0->m58 = 1;
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m10)->lock();
    unsigned long x20_2 = (unsigned long)x20_2_s.get();
    if (isAlive<Own, 0>(x20_2_s)) {
        sub_0992940(x20_2);
    }
}
}

namespace at_992940 {
struct C_992940;
struct C_992940_1;
struct C_992940_2;
struct C_992940_3;
struct C_992940_4;
struct C_992940_5;
struct C_992940_6;
struct C_992940_7;
struct C_992940 {
    void f_992940();
    char _0[0x2a8];
    C_992940_3* m2a8;
};
struct C_992940_1 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
struct C_992940_2 {
    char _0[0x58];
    C_992940_1* m58;
};
struct C_992940_3 {
    char _0[0x158];
    C_992940_2* m158;
    Owner* m160;
};
struct C_992940_4 {
    void* m0;
    unsigned long m8;
};
struct C_992940_5 {
    void* m0;
    unsigned long m8;
};
struct C_992940_6 {
    C_992940_7* m0;
};
struct C_992940_7 {
    char _0[0x122];
    unsigned char m122;
};
unsigned sub_0e1eec0();
extern char data_16c0c39;
extern char data_16dc7b9;
extern C_992940_6 data_1cc1368;
void C_992940::f_992940() {
    unsigned x0_1;
    C_992940_1* x0_2;
    C_992940_1* x0_4;
    C_992940_1* x0_5;
    Owner* x19_2;
    C_992940_2* x22_1;
    C_992940_3* x8_1;
    unsigned x8_8;
    C_992940_4 fr10;
    C_992940_5 fr0;
    x0_1 = sub_0e1eec0();
    if (!(x0_1 >> 31 & 1)) {
        x8_1 = m2a8;
        x22_1 = x8_1->m158;
        x19_2 = x8_1->m160;
        if (x19_2) {
            x19_2->__add_shared();
        }
        if (x22_1) {
            fr0.m0 = &data_16c0c39;
            fr0.m8 = 13;
            x0_2 = x22_1->m58;
            if (x0_2 && !(x0_2->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
                x0_4 = x22_1->m58;
                if (x0_4) {
                    fr10.m0 = &data_16dc7b9;
                    fr10.m8 = 5;
                    {
                    auto c30_ = [&]() INLINE {
                        if (x19_2) {
                            x19_2->__release_shared();
                        }
                    };
                    Guard<decltype(c30_)> c30{c30_, true};
                    x0_4->sub_10d4ee0(&fr10, &fr0);
                    x0_5 = x22_1->m58;
                    fr10.m0 = &data_16dc7b9;
                    fr10.m8 = 5;
                    x0_5->sub_10d4410(&fr10, &fr0);
                    c30.on = false;
                    }
                }
            }
            x8_8 = x0_1 + 1;
        } else {
            x8_8 = 0;
        }
        data_1cc1368.m0->m122 = x8_8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        data_1cc1368.m0->m122 = 0;
    }
}
}

namespace at_992ea0 {
struct C_992ea0;
struct C_992ea0_1;
struct C_992ea0_2;
struct C_992ea0 {
    void sub_0943e90(void*, void*, void*);
    void f_992ea0(void* x1);
    void* m0;
};
struct C_992ea0_1 {
    void* m0;
    unsigned long m8;
};
struct C_992ea0_2 {
    void* m0;
    void* m8;
};
extern char data_16ebde7;
extern char data_1be0e50;
void C_992ea0::f_992ea0(void* x1) {
    C_992ea0_1 fr10;
    C_992ea0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ebde7;
    fr10.m8 = 12;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be0e50;
}
}

namespace at_9933a0 {
struct Own;
struct C_9933a0_0;
struct C_9933a0_1;
struct C_9933a0_2;
struct C_9933a0_3;
struct C_9933a0_4;
struct C_9933a0_5;
struct C_9933a0_0 {
    C_9933a0_0() {}
    C_9933a0_0(const C_9933a0_0&);
    void* m0;
    Owner* m8;
};
struct C_9933a0_1 {
    void sub_016bc80(void*);
    void* m0;
    char _8[0x18];
    C_9933a0_5* m20;
    char _28[0x8];
};
struct C_9933a0_2 {
    void* m0;
    Owner* m8;
};
struct C_9933a0_3 {
    void* m0;
    char _8[0x18];
    C_9933a0_4* m20;
    char _28[0x8];
};
struct C_9933a0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9933a0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void sub_094f220();
void lib_placed_sub_094f220(void*, void*, void*) __asm__("placed:sub_094f220");
extern char data_1be11f0;
C_9933a0_0 f_9933a0(void* x0, void* x1) {
    C_9933a0_0 result;
    C_9933a0_1 fr40;
    C_9933a0_2 fr30;
    C_9933a0_3 fr0;
    new (&fr30) Ret(((Ret (*)(unsigned long, unsigned long))sub_094f220)((unsigned long)x0, (unsigned long)x1));
    void* x8_2 = fr30.m0;
    Owner* x20_1 = fr30.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x20_1))) {
        void* x20_2 = fr30.m0;
        fr0.m0 = &data_1be11f0;
        fr0.m20 = (C_9933a0_4*)&fr0;
        fr40.m20 = (C_9933a0_5*)&fr40;
        fr40.m0 = &data_1be11f0;
        fr40.sub_016bc80(((char*)x20_2 + 1024));
        C_9933a0_5* x0_2p = fr40.m20;
        if ((void*)&fr40 != (void*)x0_2p) {
            if (x0_2p) {
                x0_2p->v5();
            }
        } else {
            x0_2p->v4();
        }
        C_9933a0_4* x0_3p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_3p) {
            if (x0_3p) {
                x0_3p->v5();
            }
        } else {
            x0_3p->v4();
        }
        Owner* x8_8 = fr30.m8;
        fr30.m0 = nullptr;
        fr30.m8 = nullptr;
        result.m0 = x20_2;
        result.m8 = x8_8;
    } else {
        Owner* x20_3 = fr30.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    return result;
}
}

namespace at_9935a0 {
struct C_9935a0_0;
struct C_9935a0_1;
struct C_9935a0_2;
struct C_9935a0_0 {
    unsigned char m0;
};
struct C_9935a0_1 {
    unsigned char m0;
};
struct C_9935a0_2 {
    C_9935a0_0* m0;
    void* m8;
};
void sub_0993610(unsigned);
extern C_9935a0_1 data_16b6b98;
extern char data_16b6ba3;
unsigned f_9935a0(unsigned long x0, C_9935a0_2* x1) {
    C_9935a0_0* x8_1 = x1->m0;
    if (!x8_1) {
        return 0;
    }
    if ((unsigned long)x1->m8 != 11) {
        return 0;
    }
    C_9935a0_1* x9_3 = &data_16b6b98;
    do {
        if (x9_3 < (__typeof__(x9_3))&data_16b6ba3) {
            unsigned x11_1 = x8_1->m0;
            x8_1 = x8_1 + 1;
            unsigned x12_1 = x9_3->m0;
            x9_3 = x9_3 + 1;
            if (x11_1 != x12_1) {
                break;
            }
            continue;
        }
        sub_0993610((unsigned)x0);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_993610 {
struct C_993610_0;
struct C_993610_1;
struct C_993610_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_993610_1* m20;
    char _28[0x8];
};
struct C_993610_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1be1238;
void* f_993610(void* x0) {
    C_993610_0 fr0;
    fr0.m0 = &data_1be1238;
    fr0.m20 = (C_993610_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_993610_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    return x0;
}
}

namespace at_9936f0 {
struct C_9936f0_0;
struct C_9936f0_1;
struct C_9936f0_0 {
    C_9936f0_0() {}
    C_9936f0_0(const C_9936f0_0&);
    void* m0;
    void* m8;
};
struct C_9936f0_1 {
    void sub_0993720();
};
C_9936f0_0 f_9936f0(void* x0, C_9936f0_1* x1) {
    C_9936f0_0 result;
    x1->sub_0993720();
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_993720 {
struct C_993720;
struct C_993720_1;
struct C_993720_2;
struct C_993720_3;
struct C_993720_4;
struct C_993720 {
    void f_993720();
    void* m0;
};
struct C_993720_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_993720_2 {
    void* m0;
    unsigned long m8;
};
struct C_993720_3 {
    C_993720_4* m0;
};
struct C_993720_4 {
    char _0[0xc1];
    unsigned char mc1;
};
extern char data_16e701a;
extern C_993720_3 data_1cc1368;
void C_993720::f_993720() {
    unsigned x0_2;
    C_993720_1 fr18;
    C_993720_2 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = m0;
    fr8.m0 = &data_16e701a;
    fr8.m8 = 4;
    cw.on = true;
    x0_2 = fr18.sub_109f860(&fr8);
    cw.on = false;
    data_1cc1368.m0->mc1 = x0_2 - 1;
}
}

namespace at_994f20 {
struct C_994f20;
struct C_994f20_1;
struct C_994f20 {
    void sub_001de40();
    void f_994f20();
    char _0[0x2b0];
    void* m2b0;
    C_994f20_1* m2b8;
    void* m2c0;
    Owner* m2c8;
    void* m2d0;
    Owner* m2d8;
};
struct C_994f20_1 {
    void sub_0996d00();
};
void sub_0996d00(void*);
LOCAL void C_994f20::f_994f20() {
    Owner* x20_1 = m2d8;
    m2d0 = nullptr;
    m2d8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c8;
    m2c0 = nullptr;
    m2c8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_994f20_1* x0_1 = m2b8;
    m2b0 = nullptr;
    m2b8 = nullptr;
    x0_1->sub_0996d00();
    sub_0996d00(nullptr);
    sub_001de40();
}
}

namespace at_9956d0 {
struct C_9956d0 {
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void sub_0996630(unsigned);
    void sub_0fac040();
    void f_9956d0();
};
void C_9956d0::f_9956d0() {
    if (v44() >> 0 & 1) {
        sub_0996630(1);
        return;
    }
    sub_0fac040();
}
}

namespace at_9962c0 {
struct C_9962c0 {
    unsigned long f_9962c0();
    char _0[0x5ed];
    unsigned char m5ed;
    unsigned char m5ee;
};
unsigned long C_9962c0::f_9962c0() {
    if (m5ed != 0) {
        return 1;
    }
    return (unsigned long)(m5ee != 0);
}
}

namespace at_996610 {
struct C_996610 {
    unsigned long f_996610();
    char _0[0x345];
    unsigned char m345;
    unsigned char m346;
};
unsigned long C_996610::f_996610() {
    if (m345 != 0) {
        return 1;
    }
    return (unsigned long)(m346 != 0);
}
}

namespace at_999650 {
struct C_999650;
struct C_999650_1;
struct C_999650_2;
struct C_999650_3;
struct C_999650_4;
struct C_999650 {
    void f_999650();
    char _0[0x2b0];
    C_999650_3* m2b0;
    char _2b8[0x328];
    unsigned m5e0;
    char _5e4[0x4];
    unsigned m5e8;
};
struct C_999650_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_999650_2 {
    void* m0;
    unsigned long m8;
};
struct C_999650_3 {
    char _0[0x2e0];
    C_999650_4* m2e0;
    Owner* m2e8;
};
struct C_999650_4 {
    char _0[0x1b0];
    V4 m1b0;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16d28f6;
void C_999650::f_999650() {
    C_999650_1 fr10;
    C_999650_2 fr0;
    C_999650_3* x9_1 = m2b0;
    m5e8 = 0;
    m5e0 = 0;
    C_999650_4* x8_1 = x9_1->m2e0;
    Owner* x20_1 = x9_1->m2e8;
    if (x20_1) {
        x20_1->__add_shared();
        x8_1->m1b0 = vMake(0.0f, 2.700000047683716f, 0.0f, 0.0f);
        x20_1->__release_shared();
    } else {
        x8_1->m1b0 = vMake(0.0f, 2.700000047683716f, 0.0f, 0.0f);
    }
    C_999650_3* x0_1 = m2b0;
    fr0.m0 = &data_16d28f6;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_999760 {
struct C_999760_3;
struct C_999760;
struct C_999760_1;
struct C_999760_2;
struct C_999760_3 {
    void sub_0996b40(unsigned);
};
struct C_999760 {
    void f_999760();
    char _0[0x2b0];
    C_999760_2* m2b0;
    char _2b8[0x28];
    C_999760_3 m2e0;
};
struct C_999760_1 {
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
    virtual bool v23(unsigned);
};
struct C_999760_2 {
    char _0[0xe8];
    C_999760_1* me8;
    Owner* mf0;
};
void C_999760::f_999760() {
    C_999760_1* x0_1;
    bool x0_2;
    Owner* x19_1;
    C_999760_2* x8_1;
    x8_1 = m2b0;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (x19_1) {
        x19_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x0_2) {
        m2e0.sub_0996b40(2);
        return;
    }
}
}

namespace at_999860 {
struct C_999860;
struct C_999860_1;
struct C_999860_2;
struct C_999860_3;
struct C_999860_4;
struct C_999860 {
    void f_999860();
    char _0[0x2b0];
    C_999860_3* m2b0;
};
struct C_999860_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_999860_2 {
    void* m0;
    unsigned long m8;
};
struct C_999860_3 {
    char _0[0x2e0];
    C_999860_4* m2e0;
    Owner* m2e8;
};
struct C_999860_4 {
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e4f86;
void C_999860::f_999860() {
    C_999860_1 fr10;
    C_999860_2 fr0;
    C_999860_3* x9_1 = m2b0;
    C_999860_4* x8_1 = x9_1->m2e0;
    Owner* x20_1 = x9_1->m2e8;
    if (x20_1) {
        x20_1->__add_shared();
        x8_1->m1c4 = 0;
        x20_1->__release_shared();
    } else {
        x8_1->m1c4 = 0;
    }
    C_999860_3* x9_3 = m2b0;
    C_999860_4* x8_3 = x9_3->m2e0;
    Owner* x20_2 = x9_3->m2e8;
    if (x20_2) {
        x20_2->__add_shared();
        put16(x8_3->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        x20_2->__release_shared();
    } else {
        put16(x8_3->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    C_999860_3* x0_1 = m2b0;
    fr0.m0 = &data_16e4f86;
    fr0.m8 = 6;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_999d20 {
struct C_999d20;
struct C_999d20_1;
struct C_999d20_2;
struct C_999d20 {
    void f_999d20(unsigned char p1);
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x330];
    unsigned m5e8;
};
struct C_999d20_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_999d20_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float, float) __asm__("placedv:25");
extern char data_16e36dd;
void C_999d20::f_999d20(unsigned char p1) {
    C_999d20_1 fr10;
    C_999d20_2 fr0;
    m5e8 = 0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16e36dd;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float, float>(&fr10, x0_1, (unsigned long)&fr0, 1, (p1 == 1 ? 0.0f : -1.0f), 0.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_999f70 {
struct C_999f70;
struct C_999f70_1;
struct C_999f70_2;
struct C_999f70_3;
struct C_999f70_4;
struct C_999f70 {
    void f_999f70();
    char _0[0x2b0];
    C_999f70_3* m2b0;
    char _2b8[0x328];
    unsigned m5e0;
    char _5e4[0x4];
    unsigned m5e8;
};
struct C_999f70_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_999f70_2 {
    void* m0;
    unsigned long m8;
};
struct C_999f70_3 {
    char _0[0x2e0];
    C_999f70_4* m2e0;
    Owner* m2e8;
};
struct C_999f70_4 {
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c4a28;
void C_999f70::f_999f70() {
    C_999f70_1 fr10;
    C_999f70_2 fr0;
    C_999f70_3* x9_1 = m2b0;
    m5e8 = 0;
    m5e0 = 0;
    C_999f70_4* x8_1 = x9_1->m2e0;
    Owner* x20_1 = x9_1->m2e8;
    if (x20_1) {
        x20_1->__add_shared();
        x8_1->m1c4 = 1;
        x20_1->__release_shared();
    } else {
        x8_1->m1c4 = 1;
    }
    C_999f70_3* x9_3 = m2b0;
    C_999f70_4* x8_3 = x9_3->m2e0;
    Owner* x20_2 = x9_3->m2e8;
    if (x20_2) {
        x20_2->__add_shared();
        put16(x8_3->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        x20_2->__release_shared();
    } else {
        put16(x8_3->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    C_999f70_3* x0_1 = m2b0;
    fr0.m0 = &data_16c4a28;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_99a0f0 {
struct C_99a0f0_7;
struct C_99a0f0;
struct C_99a0f0_1;
struct C_99a0f0_2;
struct C_99a0f0_3;
struct C_99a0f0_4;
struct C_99a0f0_5;
struct C_99a0f0_6;
struct C_99a0f0_7 {
    void sub_0996b40(unsigned);
};
struct C_99a0f0 {
    unsigned sub_099d810(void*);
    void f_99a0f0();
    char _0[0x2b0];
    C_99a0f0_5* m2b0;
    char _2b8[0x28];
    C_99a0f0_7 m2e0;
    char _2e1[0x307];
    unsigned m5e8;
};
struct C_99a0f0_1 {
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
    virtual unsigned v23(unsigned);
};
struct C_99a0f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_99a0f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_99a0f0_4 {
    char _0[0x288];
    unsigned char m288;
};
struct C_99a0f0_5 {
    char _0[0xe8];
    C_99a0f0_1* me8;
    C_99a0f0_3* mf0;
    char _f8[0x1e8];
    C_99a0f0_4* m2e0;
    C_99a0f0_2* m2e8;
};
struct C_99a0f0_6 {
    float m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern C_99a0f0_6 data_1cc6e88;
void C_99a0f0::f_99a0f0() {
    float s0_1;
    float s0_2;
    float s1_1;
    C_99a0f0_1* x0_3;
    unsigned x0_4;
    C_99a0f0_2* x20_1;
    C_99a0f0_3* x20_2;
    unsigned x21_1;
    C_99a0f0_4* x8_1;
    C_99a0f0_5* x8_3;
    C_99a0f0_5* x9_1;
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!(sub_099d810(nullptr) >> 0 & 1)) {
        goto L99a128;
    }
L99a110:;
    m2e0.sub_0996b40(1);
    return;
L99a128:;
    x9_1 = m2b0;
    x8_1 = x9_1->m2e0;
    x20_1 = x9_1->m2e8;
    if (!x20_1) {
        goto L99a1f8;
    }
n2:;
    ((Owner*)x20_1)->__add_shared();
    x21_1 = x8_1->m288;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L99a228;
    }
n3:;
    if (x21_1 == 0) {
        goto L99a200;
    }
L99a168:;
    m5e8 = 0;
L99a16c:;
    x8_3 = m2b0;
    x0_3 = x8_3->me8;
    x20_2 = x8_3->mf0;
    if (!x20_2) {
        goto L99a18c;
    }
n5:;
    ((Owner*)x20_2)->__add_shared();
L99a18c:;
    cw.on = true;
    x0_4 = x0_3->v23(0);
    cw.on = false;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n8;
    }
L99a1a4:;
    if (!(x0_4 >> 0 & 1)) {
        goto L99a1e8;
    }
L99a1a8:;
    m2e0.sub_0996b40(0);
    return;
n8:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x0_4 >> 0 & 1) {
        goto L99a1a8;
    }
L99a1e8:;
    return;
L99a1f8:;
    if (x8_1->m288 != 0) {
        goto L99a168;
    }
L99a200:;
    s0_1 = data_1cc6e88.m0;
    s1_1 = *(float*)&m5e8;
    s0_2 = s0_1 + s1_1;
    *(float*)&m5e8 = s0_2;
    if (s0_2 >= 0.30000001192092896f) {
        goto L99a110;
    }
    goto L99a16c;
L99a228:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1 != 0) {
        goto L99a168;
    }
    goto L99a200;
}
}

namespace at_99a2a0 {
struct C_99a2a0;
struct C_99a2a0_1;
struct C_99a2a0_2;
struct C_99a2a0_3;
struct C_99a2a0 {
    void f_99a2a0();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x18];
    C_99a2a0_3* m2d0;
};
struct C_99a2a0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_99a2a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_99a2a0_3 {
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
    virtual float v10();
    char _8[0x38];
    unsigned m40;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16bf513;
void C_99a2a0::f_99a2a0() {
    C_99a2a0_1 fr10;
    C_99a2a0_2 fr0;
    C_99a2a0_3* x0_1 = m2d0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    void* x0_2 = m2b0;
    fr0.m0 = &data_16bf513;
    fr0.m8 = 11;
    put<25, unsigned long, unsigned, float>(&fr10, x0_2, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_99a380 {
struct C_99a380;
struct C_99a380_1;
struct C_99a380_2;
struct C_99a380 {
    void f_99a380(unsigned p1) noexcept;
    char _0[0x2d0];
    C_99a380_1* m2d0;
};
struct C_99a380_1 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x1c];
    C_99a380_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99a380_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_99a380::f_99a380(unsigned p1) noexcept {
    unsigned x8_1 = p1 & 255;
    if (x8_1 != 6 && x8_1 != 10) {
        C_99a380_1* x0_1 = m2d0;
        bool x8_2 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_2 != isActive((const void*)x0_1)) {
            x0_1->v10(p1);
        }
        C_99a380_1* x19_2 = m2d0;
        C_99a380_2* x8_6 = x19_2->m60;
        if (x8_6 && __atomic_load_n(&x8_6->m38, __ATOMIC_ACQUIRE) != 0) {
            C_99a380_2* x0_2 = x19_2->m60;
            if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
                x0_2->sub_0915ed0(2);
            }
        }
        x19_2->m170 = x19_2->m168;
        unsigned x8_8 = x19_2->m160;
        x19_2->m80 = 0;
        x19_2->m180 = 0;
        x19_2->m188 = nullptr;
        if (x8_8 != 0) {
            x19_2->m160 = 0;
        }
    }
}
}

namespace at_99a460 {
struct C_99a460;
struct C_99a460_1;
struct C_99a460_2;
struct C_99a460_3;
struct C_99a460_4;
struct C_99a460 {
    void f_99a460();
    char _0[0x2b0];
    C_99a460_3* m2b0;
    char _2b8[0x328];
    float m5e0;
    char _5e4[0x4];
    unsigned m5e8;
};
struct C_99a460_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_99a460_2 {
    void* m0;
    unsigned long m8;
};
struct C_99a460_3 {
    char _0[0x2e0];
    C_99a460_4* m2e0;
    Owner* m2e8;
};
struct C_99a460_4 {
    char _0[0x1b0];
    void* m1b0;
    void* m1b8;
    char _1c0[0x4];
    unsigned char m1c4;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c664e;
void C_99a460::f_99a460() {
    C_99a460_1 fr10;
    C_99a460_2 fr0;
    C_99a460_3* x9_1 = m2b0;
    m5e8 = 0;
    m5e0 = 25.0f;
    C_99a460_4* x8_2 = x9_1->m2e0;
    Owner* x20_1 = x9_1->m2e8;
    if (x20_1) {
        x20_1->__add_shared();
        x8_2->m1c4 = 1;
        x20_1->__release_shared();
    } else {
        x8_2->m1c4 = 1;
    }
    C_99a460_3* x9_3 = m2b0;
    C_99a460_4* x8_4 = x9_3->m2e0;
    Owner* x20_2 = x9_3->m2e8;
    if (x20_2) {
        x20_2->__add_shared();
        x8_4->m1b0 = nullptr;
        x8_4->m1b8 = nullptr;
        x20_2->__release_shared();
    } else {
        x8_4->m1b0 = nullptr;
        x8_4->m1b8 = nullptr;
    }
    C_99a460_3* x0_1 = m2b0;
    fr0.m0 = &data_16c664e;
    fr0.m8 = 7;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_99a920 {
struct C_99a920;
struct C_99a920_1;
struct C_99a920_2;
struct C_99a920 {
    void f_99a920(unsigned p1) noexcept;
    char _0[0x2d0];
    C_99a920_1* m2d0;
};
struct C_99a920_1 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x1c];
    C_99a920_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99a920_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_99a920::f_99a920(unsigned p1) noexcept {
    if ((p1 & 255) != 7) {
        C_99a920_1* x0_1 = m2d0;
        bool x8_2 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_2 != isActive((const void*)x0_1)) {
            x0_1->v10(p1);
        }
        C_99a920_1* x19_2 = m2d0;
        C_99a920_2* x8_6 = x19_2->m60;
        if (x8_6 && __atomic_load_n(&x8_6->m38, __ATOMIC_ACQUIRE) != 0) {
            C_99a920_2* x0_2 = x19_2->m60;
            if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
                x0_2->sub_0915ed0(2);
            }
        }
        x19_2->m170 = x19_2->m168;
        unsigned x8_8 = x19_2->m160;
        x19_2->m80 = 0;
        x19_2->m180 = 0;
        x19_2->m188 = nullptr;
        if (x8_8 != 0) {
            x19_2->m160 = 0;
        }
    }
}
}

namespace at_99a9f0 {
struct C_99a9f0;
struct C_99a9f0_1;
struct C_99a9f0_2;
struct C_99a9f0 {
    void f_99a9f0();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x32c];
    float m5e4;
};
struct C_99a9f0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_99a9f0_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e36dd;
void C_99a9f0::f_99a9f0() {
    C_99a9f0_1 fr10;
    C_99a9f0_2 fr0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16e36dd;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m5e4 = 1.0f;
}
}

namespace at_99ad50 {
struct C_99ad50;
struct C_99ad50_1;
struct C_99ad50_2;
struct C_99ad50 {
    void f_99ad50(unsigned p1) noexcept;
    char _0[0x2d0];
    C_99ad50_1* m2d0;
};
struct C_99ad50_1 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x1c];
    C_99ad50_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99ad50_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_99ad50::f_99ad50(unsigned p1) noexcept {
    if ((p1 & 255) != 8) {
        C_99ad50_1* x0_1 = m2d0;
        bool x8_2 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_2 != isActive((const void*)x0_1)) {
            x0_1->v10(p1);
        }
        C_99ad50_1* x19_2 = m2d0;
        C_99ad50_2* x8_6 = x19_2->m60;
        if (x8_6 && __atomic_load_n(&x8_6->m38, __ATOMIC_ACQUIRE) != 0) {
            C_99ad50_2* x0_2 = x19_2->m60;
            if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
                x0_2->sub_0915ed0(2);
            }
        }
        x19_2->m170 = x19_2->m168;
        unsigned x8_8 = x19_2->m160;
        x19_2->m80 = 0;
        x19_2->m180 = 0;
        x19_2->m188 = nullptr;
        if (x8_8 != 0) {
            x19_2->m160 = 0;
        }
    }
}
}

namespace at_99ae20 {
struct C_99ae20;
struct C_99ae20_1;
struct C_99ae20_2;
struct C_99ae20_3;
struct C_99ae20_4;
struct C_99ae20_5;
struct C_99ae20 {
    void f_99ae20();
    char _0[0x2b0];
    C_99ae20_4* m2b0;
    char _2b8[0x18];
    C_99ae20_3* m2d0;
};
struct C_99ae20_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_99ae20_2 {
    void* m0;
    unsigned long m8;
};
struct C_99ae20_3 {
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
    virtual float v10();
    char _8[0x38];
    unsigned m40;
};
struct C_99ae20_4 {
    char _0[0x2e0];
    C_99ae20_5* m2e0;
    Owner* m2e8;
};
struct C_99ae20_5 {
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e4f86;
void C_99ae20::f_99ae20() {
    C_99ae20_1 fr10;
    C_99ae20_2 fr0;
    C_99ae20_3* x0_1 = m2d0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_99ae20_4* x9_4 = m2b0;
    C_99ae20_5* x8_3 = x9_4->m2e0;
    Owner* x20_1 = x9_4->m2e8;
    if (x20_1) {
        x20_1->__add_shared();
        x8_3->m1c4 = 0;
        x20_1->__release_shared();
    } else {
        x8_3->m1c4 = 0;
    }
    C_99ae20_4* x9_6 = m2b0;
    C_99ae20_5* x8_5 = x9_6->m2e0;
    Owner* x20_2 = x9_6->m2e8;
    if (x20_2) {
        x20_2->__add_shared();
        put16(x8_5->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        x20_2->__release_shared();
    } else {
        put16(x8_5->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    C_99ae20_4* x0_2 = m2b0;
    fr0.m0 = &data_16e4f86;
    fr0.m8 = 6;
    put<25, unsigned long, unsigned, float>(&fr10, x0_2, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_99c050 {
struct C_99c050;
struct C_99c050_1;
struct C_99c050_2;
struct C_99c050 {
    void f_99c050(unsigned p1) noexcept;
    char _0[0x2d0];
    C_99c050_1* m2d0;
};
struct C_99c050_1 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x1c];
    C_99c050_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99c050_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_99c050::f_99c050(unsigned p1) noexcept {
    if ((p1 & 255) != 9) {
        C_99c050_1* x0_1 = m2d0;
        bool x8_2 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_2 != isActive((const void*)x0_1)) {
            x0_1->v10(p1);
        }
        C_99c050_1* x19_2 = m2d0;
        C_99c050_2* x8_6 = x19_2->m60;
        if (x8_6 && __atomic_load_n(&x8_6->m38, __ATOMIC_ACQUIRE) != 0) {
            C_99c050_2* x0_2 = x19_2->m60;
            if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
                x0_2->sub_0915ed0(2);
            }
        }
        x19_2->m170 = x19_2->m168;
        unsigned x8_8 = x19_2->m160;
        x19_2->m80 = 0;
        x19_2->m180 = 0;
        x19_2->m188 = nullptr;
        if (x8_8 != 0) {
            x19_2->m160 = 0;
        }
    }
}
}

namespace at_99c690 {
struct C_99c690;
struct C_99c690_1;
struct C_99c690_2;
struct C_99c690 {
    void f_99c690() noexcept;
    char _0[0x2d0];
    C_99c690_1* m2d0;
};
struct C_99c690_1 {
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
    char _44[0x1c];
    C_99c690_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99c690_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_99c690::f_99c690() noexcept {
    C_99c690_1* x0_1 = m2d0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_99c690_1* x19_2 = m2d0;
    C_99c690_2* x8_5 = x19_2->m60;
    if (x8_5 && __atomic_load_n(&x8_5->m38, __ATOMIC_ACQUIRE) != 0) {
        C_99c690_2* x0_2 = x19_2->m60;
        if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_2->sub_0915ed0(2);
        }
    }
    x19_2->m170 = x19_2->m168;
    unsigned x8_7 = x19_2->m160;
    x19_2->m80 = 0;
    x19_2->m180 = 0;
    x19_2->m188 = nullptr;
    if (x8_7 != 0) {
        x19_2->m160 = 0;
    }
}
}

namespace at_99c750 {
struct C_99c750;
struct C_99c750_1;
struct C_99c750_2;
struct C_99c750 {
    void f_99c750() noexcept;
    char _0[0x2d0];
    C_99c750_1* m2d0;
};
struct C_99c750_1 {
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
    char _44[0x1c];
    C_99c750_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99c750_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_99c750::f_99c750() noexcept {
    C_99c750_1* x0_1 = m2d0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_99c750_1* x19_2 = m2d0;
    C_99c750_2* x8_3 = x19_2->m60;
    if (x8_3 && __atomic_load_n(&x8_3->m38, __ATOMIC_ACQUIRE) != 0) {
        C_99c750_2* x0_2 = x19_2->m60;
        if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_2->sub_0915ed0(2);
        }
    }
    x19_2->m170 = x19_2->m168;
    unsigned x8_5 = x19_2->m160;
    x19_2->m80 = 0;
    x19_2->m180 = 0;
    x19_2->m188 = nullptr;
    if (x8_5 != 0) {
        x19_2->m160 = 0;
    }
}
}

namespace at_99c8c0 {
struct C_99c8c0;
struct C_99c8c0_1;
struct C_99c8c0_2;
struct C_99c8c0_3;
struct C_99c8c0_4;
struct C_99c8c0 {
    void f_99c8c0() noexcept;
    char _0[0x2b0];
    C_99c8c0_3* m2b0;
    char _2b8[0x18];
    C_99c8c0_1* m2d0;
    char _2d8[0x308];
    unsigned m5e0;
};
struct C_99c8c0_1 {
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
    char _44[0x1c];
    C_99c8c0_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_99c8c0_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
struct C_99c8c0_3 {
    char _0[0x2e0];
    C_99c8c0_4* m2e0;
    Owner* m2e8;
};
struct C_99c8c0_4 {
    char _0[0x180];
    Wide m180;
};
void C_99c8c0::f_99c8c0() noexcept {
    C_99c8c0_1* x0_1 = m2d0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_99c8c0_1* x20_1 = m2d0;
    C_99c8c0_2* x8_5 = x20_1->m60;
    if (x8_5 && __atomic_load_n(&x8_5->m38, __ATOMIC_ACQUIRE) != 0) {
        C_99c8c0_2* x0_2 = x20_1->m60;
        if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_2->sub_0915ed0(2);
        }
    }
    x20_1->m170 = x20_1->m168;
    unsigned x8_7 = x20_1->m160;
    x20_1->m80 = 0;
    x20_1->m180 = 0;
    x20_1->m188 = nullptr;
    if (x8_7 != 0) {
        x20_1->m160 = 0;
    }
    C_99c8c0_3* x9_3 = m2b0;
    C_99c8c0_4* x8_8 = x9_3->m2e0;
    Owner* x20_2 = x9_3->m2e8;
    if (x20_2) {
        x20_2->__add_shared();
        put16(x8_8->m180, *(Wide*)&nn::util::Vector3f::ConstantZero);
        x20_2->__release_shared();
    } else {
        put16(x8_8->m180, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    m5e0 = 0;
}
}

namespace at_99d330 {
struct C_99d330_0;
struct C_99d330_1;
struct C_99d330_2;
struct C_99d330_3;
struct C_99d330_4;
struct C_99d330_5;
struct C_99d330_6;
struct C_99d330_0 {
    unsigned sub_08e9780(void*);
    float sub_08e9880(void*);
};
struct C_99d330_1 {
    unsigned m0;
};
struct C_99d330_2 {
    char _0[0x208];
    C_99d330_3* m208;
};
struct C_99d330_3 {
    char _0[0x228];
    C_99d330_0* m228;
};
struct C_99d330_4 {
    char _0[0x8];
};
struct C_99d330_5 {
    void sub_001b730(void*);
    C_99d330_2* m0;
    Owner* m8;
};
struct C_99d330_6 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_99d330(void* x0, void* x1) {
    unsigned x0_4;
    unsigned x19_2;
    C_99d330_0* x20_2;
    Owner* x20_3;
    C_99d330_1* x21_1;
    C_99d330_2* x8_3;
    C_99d330_3* x8_4;
    C_99d330_4 frh;
    C_99d330_5 fr10;
    x21_1 = (C_99d330_1*)(!x1 ? (char*)((char*)&frh + 4) : (char*)x1);
    x21_1->m0 = 0;
    fr10.sub_001b730(((C_99d330_6*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_3 = fr10.m0;
    if (!x8_3) {
        goto L99d3b4;
    }
n2:;
    x8_4 = x8_3->m208;
    if (!x8_4) {
        goto L99d3b4;
    }
n3:;
    x20_2 = x8_4->m228;
    if (!x20_2) {
        goto L99d3b4;
    }
n4:;
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    *(float*)&x21_1->m0 = x20_2->sub_08e9880(x0);
    x0_4 = x20_2->sub_08e9780(x0);
    c11.on = false;
    }
    x19_2 = x0_4;
    goto tail1;
L99d3b4:;
    x19_2 = 2;
tail1:;
    x20_3 = fr10.m8;
    if (x20_3) {
        goto L99d3f0;
    }
L99d3d8:;
    return x19_2;
L99d3f0:;
    x20_3->__release_shared();
    goto L99d3d8;
}
}

namespace at_99d770 {
struct C_99d770;
struct C_99d770_1;
struct C_99d770_2;
struct C_99d770_3;
struct C_99d770 {
    void f_99d770(C_99d770_2* x1);
    char _0[0x2e0];
    C_99d770_1* m2e0;
    Owner* m2e8;
};
struct C_99d770_1 {
    char _0[0x180];
    V4 m180;
};
struct C_99d770_2 {
    V4 m0;
};
struct C_99d770_3 {
    float m0;
};
extern C_99d770_3 data_1cc6e88;
void C_99d770::f_99d770(C_99d770_2* x1) {
    bool x9_2;
    C_99d770_1* x8_1 = m2e0;
    Owner* x19_1 = m2e8;
    if (x19_1) {
        x19_1->__add_shared();
        x9_2 = 0;
    } else {
        x9_2 = 1;
    }
    V4 q0_1 = vOne(data_1cc6e88.m0);
    V4 q0_2 = vMul(x1->m0, vDup(q0_1, 0));
    x8_1->m180 = vAdd(x8_1->m180, q0_2);
    if (!(x9_2 >> 0 & 1)) {
        x19_1->__release_shared();
    }
}
}

namespace at_99e1d0 {
struct C_99e1d0;
struct C_99e1d0_1;
struct C_99e1d0_2;
struct C_99e1d0_3;
struct C_99e1d0 {
    V4 f_99e1d0();
    char _0[0x2e0];
    C_99e1d0_2* m2e0;
    C_99e1d0_1* m2e8;
};
struct C_99e1d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_99e1d0_2 {
    char _0[0x190];
    V4 m190;
};
struct C_99e1d0_3 {
    float m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern C_99e1d0_3 data_1cc6e80;
V4 C_99e1d0::f_99e1d0() {
    V4 q0_4;
    float s0_1;
    C_99e1d0_1* x19_1;
    C_99e1d0_2* x20_1;
    bool x21_1;
    x20_1 = m2e0;
    x19_1 = m2e8;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        ((Owner*)x19_1)->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
    }
    if (!x21_1) {
        q0_4 = *(V4*)&nn::util::Vector3f::ConstantZero;
        if (x19_1) {
L99e2a8:;
            if (!__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                x19_1->v2();
                ((Owner*)x19_1)->__release_weak();
                q0_4 = q0_4;
            }
        }
    } else {
        s0_1 = data_1cc6e80.m0;
        q0_4 = vAnd(vMul(x20_1->m190, vDup(vOne(1.0f / s0_1), 0)), vMakeU(0xffffffff, 0xffffffff, 0xffffffff, 0));
        if (x19_1) {
            goto L99e2a8;
        }
    }
    return q0_4;
}
}

namespace at_99e400 {
struct C_99e400;
struct C_99e400_1;
struct C_99e400_2;
struct C_99e400 {
    void f_99e400(C_99e400_1* x1);
    char _0[0x8];
    C_99e400_2* m8;
};
struct C_99e400_1 {
    unsigned char m0;
};
struct C_99e400_2 {
    void sub_099e410(unsigned);
};
void C_99e400::f_99e400(C_99e400_1* x1) {
    m8->sub_099e410(x1->m0);
}
}

namespace at_99e410 {
struct C_99e410_4;
struct C_99e410;
struct C_99e410_1;
struct C_99e410_2;
struct C_99e410_3;
struct C_99e410_4 {
    void sub_0996b40(unsigned);
};
struct C_99e410 {
    V4 f_99e410(unsigned char p1);
    char _0[0x80];
    C_99e410_3* m80;
    char _88[0x248];
    C_99e410_2* m2d0;
    char _2d8[0x8];
    C_99e410_4 m2e0;
};
struct C_99e410_1 {
    V4 m0;
};
struct C_99e410_2 {
    char _0[0x70];
    V4 m70;
    char _80[0xe1];
    unsigned char m161;
    char _162[0x1e];
    float m180;
};
struct C_99e410_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_99e410_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0996b40();
extern C_99e410_1 data_1cc6e10;
V4 C_99e410::f_99e410(unsigned char p1) {
    V4 q0;
    C_99e410_1* x9_3;
    C_99e410_2* x8_1 = m2d0;
    if (x8_1->m161 != 0) {
        return q0;
    }
    if (p1 != 0) {
        m2e0.sub_0996b40(8);
        x8_1 = m2d0;
    }
    float s8_1 = x8_1->m180;
    C_99e410_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            x8_1 = m2d0;
        }
        x9_3 = &x20_1->mb0;
    } else {
        x9_3 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x9_3->m0, x8_1->m70);
    q0 = vOne(3.0f * vGet(vSqrt(vDots(q0_2, q0_2)), 0));
    if (s8_1 >= vGet(q0, 0)) {
        return ((V4 (*)(unsigned long, unsigned))sub_0996b40)((unsigned long)&m2e0, 8);
    }
    return q0;
}
}

namespace at_99e7f0 {
struct C_99e7f0;
struct C_99e7f0_1;
struct C_99e7f0_2;
struct C_99e7f0_3;
struct C_99e7f0_4;
struct C_99e7f0_5;
struct C_99e7f0 {
    void f_99e7f0(void* x1, void* x2);
    char _0[0x8];
    C_99e7f0_3* m8;
};
struct C_99e7f0_1 {
    V4 m0;
};
struct C_99e7f0_2 {
    V4 m0;
};
struct C_99e7f0_3 {
    void sub_099e950(void*, void*);
    char _0[0x80];
    C_99e7f0_5* m80;
    char _88[0x248];
    C_99e7f0_4* m2d0;
};
struct C_99e7f0_4 {
    V4 sub_091c050();
    char _0[0x98];
    float m98;
    char _9c[0xc4];
    unsigned char m160;
};
struct C_99e7f0_5 {
    V4 sub_099e880(void*, float);
};
void C_99e7f0::f_99e7f0(void* x1, void* x2) {
    C_99e7f0_3* x19_1 = m8;
    C_99e7f0_4* x0_1 = x19_1->m2d0;
    if (x0_1->m160 != 2) {
        x19_1->sub_099e950(x1, x2);
        return;
    }
    float q8_1 = x0_1->m98;
    C_99e7f0_1 fr10;
    C_99e7f0_2 fr0;
    fr10.m0 = x0_1->sub_091c050();
    fr0.m0 = x19_1->m80->sub_099e880(&fr10, q8_1);
    x19_1->sub_099e950(&fr0, &fr10);
}
}

namespace at_99ed60 {
struct C_99ed60;
struct C_99ed60_1;
struct C_99ed60_2;
struct C_99ed60 {
    void f_99ed60();
    char _0[0x8];
    C_99ed60_1* m8;
};
struct C_99ed60_1 {
    char _0[0x2b0];
    C_99ed60_2* m2b0;
};
struct C_99ed60_2 {
    void sub_099e1d0();
};
void C_99ed60::f_99ed60() {
    m8->m2b0->sub_099e1d0();
}
}

namespace at_99f1c0 {
struct C_99f1c0;
struct C_99f1c0_1;
struct C_99f1c0_2;
struct C_99f1c0 {
    void sub_0943e90(void*, void*, void*);
    void f_99f1c0(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
};
struct C_99f1c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_99f1c0_2 {
    void* m0;
    void* m8;
};
extern char data_16c0c47;
extern char data_1be18c0;
void C_99f1c0::f_99f1c0(void* x1) {
    C_99f1c0_1 fr10;
    C_99f1c0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c0c47;
    fr10.m8 = 14;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be18c0;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
}
}

namespace at_99f520 {
struct C_99f520 {
    void sub_0946ae0();
    void f_99f520();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
};
void C_99f520::f_99f520() {
    Owner* x20_1 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_99fae0 {
struct C_99fae0;
struct C_99fae0_1;
struct C_99fae0 {
    unsigned f_99fae0();
    char _0[0x88];
    C_99fae0_1* m88;
};
struct C_99fae0_1 {
    char _0[0x1c0];
    unsigned m1c0;
};
extern char data_1702080;
unsigned C_99fae0::f_99fae0() {
    unsigned x8_3 = m88->m1c0 - 1;
    if (x8_3 <= 6) {
        return *(unsigned*)((char*)&data_1702080 + ((long)(int)x8_3 << 2)) & 0xfffeffff;
    }
    return 0xd726ffe0;
}
}

}
// family 0x09902b0 _ZN3per9at_9902b08C_9902b08f_9902b0Ev
// family 0x0990300 _ZN3per9at_9903008C_9903008f_990300Ev
// family 0x09903c0 _ZN3per9at_9903c08f_9903c0Ev
// family 0x09906b0 _ZN3per9at_9906b08C_9906b08f_9906b0Ev
// family 0x0990910 _ZN3per9at_9909108C_9909108f_990910EPNS0_10C_990910_3E
// family 0x0990db0 _ZN3per9at_990db08f_990db0EPNS0_10C_990db0_1EPNS0_10C_990db0_2E
// family 0x0990e10 _ZN3per9at_990e108C_990e108f_990e10Ev
// family 0x0992810 _ZN3per9at_9928108C_9928108f_992810Ev
// family 0x0992940 _ZN3per9at_9929408C_9929408f_992940Ev
// family 0x0992ea0 _ZN3per9at_992ea08C_992ea08f_992ea0EPv
// family 0x09933a0 _ZN3per9at_9933a08f_9933a0EPvS1_
// family 0x09935a0 _ZN3per9at_9935a08f_9935a0EmPNS0_10C_9935a0_2E
// family 0x0993610 _ZN3per9at_9936108f_993610EPv
// family 0x09936f0 _ZN3per9at_9936f08f_9936f0EPvPNS0_10C_9936f0_1E
// family 0x0993720 _ZN3per9at_9937208C_9937208f_993720Ev
// family 0x0994f20 _ZN3per9at_994f208C_994f208f_994f20Ev
// family 0x09956d0 _ZN3per9at_9956d08C_9956d08f_9956d0Ev
// family 0x09962c0 _ZN3per9at_9962c08C_9962c08f_9962c0Ev
// family 0x0996610 _ZN3per9at_9966108C_9966108f_996610Ev
// family 0x0999650 _ZN3per9at_9996508C_9996508f_999650Ev
// family 0x0999760 _ZN3per9at_9997608C_9997608f_999760Ev
// family 0x0999860 _ZN3per9at_9998608C_9998608f_999860Ev
// family 0x0999d20 _ZN3per9at_999d208C_999d208f_999d20Eh
// family 0x0999f70 _ZN3per9at_999f708C_999f708f_999f70Ev
// family 0x099a0f0 _ZN3per9at_99a0f08C_99a0f08f_99a0f0Ev
// family 0x099a2a0 _ZN3per9at_99a2a08C_99a2a08f_99a2a0Ev
// family 0x099a380 _ZN3per9at_99a3808C_99a3808f_99a380Ej
// family 0x099a460 _ZN3per9at_99a4608C_99a4608f_99a460Ev
// family 0x099a920 _ZN3per9at_99a9208C_99a9208f_99a920Ej
// family 0x099a9f0 _ZN3per9at_99a9f08C_99a9f08f_99a9f0Ev
// family 0x099ad50 _ZN3per9at_99ad508C_99ad508f_99ad50Ej
// family 0x099ae20 _ZN3per9at_99ae208C_99ae208f_99ae20Ev
// family 0x099c050 _ZN3per9at_99c0508C_99c0508f_99c050Ej
// family 0x099c690 _ZN3per9at_99c6908C_99c6908f_99c690Ev
// family 0x099c750 _ZN3per9at_99c7508C_99c7508f_99c750Ev
// family 0x099c8c0 _ZN3per9at_99c8c08C_99c8c08f_99c8c0Ev
// family 0x099d330 _ZN3per9at_99d3308f_99d330EPvS1_
// family 0x099d770 _ZN3per9at_99d7708C_99d7708f_99d770EPNS0_10C_99d770_2E
// family 0x099e1d0 _ZN3per9at_99e1d08C_99e1d08f_99e1d0Ev
// family 0x099e400 _ZN3per9at_99e4008C_99e4008f_99e400EPNS0_10C_99e400_1E
// family 0x099e410 _ZN3per9at_99e4108C_99e4108f_99e410Eh
// family 0x099e7f0 _ZN3per9at_99e7f08C_99e7f08f_99e7f0EPvS2_
// family 0x099ed60 _ZN3per9at_99ed608C_99ed608f_99ed60Ev
// family 0x099f1c0 _ZN3per9at_99f1c08C_99f1c08f_99f1c0EPv
// family 0x099f520 _ZN3per9at_99f5208C_99f5208f_99f520Ev
// family 0x099fae0 _ZN3per9at_99fae08C_99fae08f_99fae0Ev
