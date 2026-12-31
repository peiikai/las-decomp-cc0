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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_e51740 {
struct C_e51740_0;
struct C_e51740_1;
struct C_e51740_0 {
    void sub_0e457c0(void*);
    C_e51740_1* m0;
    Owner* m8;
};
struct C_e51740_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
unsigned f_e51740(void* x0) {
    C_e51740_0 fr0;
    fr0.sub_0e457c0(x0);
    C_e51740_1* x19_1 = fr0.m0;
    if (x19_1) {
        if ((x19_1->v6() & 65535) == 21) {
            x19_1 = (C_e51740_1*)1;
        } else {
            if ((x19_1->v6() & 65535) == 14 || (x19_1->v6() & 65535) == 18 || (x19_1->v6() & 65535) == 22 || (x19_1->v6() & 65535) == 23 || (x19_1->v6() & 65535) == 24) {
                x19_1 = (C_e51740_1*)1;
            } else {
                x19_1 = (C_e51740_1*)((x19_1->v6() & 65535) == 29);
            }
        }
    }
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return (unsigned)(unsigned long)x19_1;
}
}

namespace at_e51f10 {
struct C_e51f10;
struct C_e51f10_1;
struct C_e51f10_2;
struct C_e51f10_3;
struct C_e51f10_4;
struct C_e51f10 {
    void f_e51f10(C_e51f10_4* x1) noexcept;
    char _0[0x10];
    C_e51f10_1* m10;
    Owner* m18;
};
struct C_e51f10_1 {
    char _0[0x80];
    C_e51f10_3* m80;
};
struct C_e51f10_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_e51f10_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e51f10_2 mb0;
    unsigned char me0;
};
struct C_e51f10_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
extern C_e51f10_2 data_1cc6e10;
void C_e51f10::f_e51f10(C_e51f10_4* x1) noexcept {
    Owner* x0_2;
    C_e51f10_1* x8_1;
    C_e51f10_2* x8_3;
    Owner* x0_1 = m18;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_1 = nullptr;
    } else {
        x8_1 = m10;
    }
    if (x8_1) {
        C_e51f10_3* x21_2 = x8_1->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                x21_2->sub_0fb63e0();
            }
            x8_3 = &x21_2->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        x1->m8 = x8_3->m8;
        void* x9_2 = x8_3->m18;
        x1->m28 = x8_3->m28;
        x1->m18 = x9_2;
        x1->m0 = x8_3->m0;
        void* x9_4 = x8_3->m10;
        x1->m20 = x8_3->m20;
        x1->m10 = x9_4;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_e52140 {
struct C_e52140;
struct C_e52140_1;
struct C_e52140 {
    void f_e52140(C_e52140_1* x1);
    char _0[0x30];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_e52140_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void C_e52140::f_e52140(C_e52140_1* x1) {
    x1->m8 = m38;
    void* x8_2 = m48;
    x1->m28 = m58;
    x1->m18 = x8_2;
    x1->m0 = m30;
    void* x8_4 = m40;
    x1->m20 = m50;
    x1->m10 = x8_4;
}
}

namespace at_e52180 {
unsigned f_e52180(unsigned long x0, unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 <= 4) {
        return *(unsigned*)((char*)(x0 + ((unsigned long)(unsigned)x1 << 2)) + 116);
    }
    return 0;
}
}

namespace at_e521b0 {
struct C_e521b0_0;
struct C_e521b0_1;
struct C_e521b0_0 {
    void sub_0e52630(void*);
    C_e521b0_1* m0;
    Owner* m8;
};
struct C_e521b0_1 {
    char _0[0xb0];
    unsigned mb0;
};
unsigned f_e521b0(void* x0) {
    unsigned x19_1;
    C_e521b0_0 fr0;
    fr0.sub_0e52630(x0);
    C_e521b0_1* x8_1 = fr0.m0;
    if (x8_1) {
        x19_1 = x8_1->mb0;
    } else {
        x19_1 = 0xffffffff;
    }
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return x19_1;
}
}

namespace at_e52240 {
struct C_e52240_0;
struct C_e52240_1;
struct C_e52240_0 {
    void sub_0e52630(void*);
    C_e52240_1* m0;
    Owner* m8;
};
struct C_e52240_1 {
    char _0[0xa8];
    unsigned ma8;
};
unsigned f_e52240(void* x0) {
    unsigned x19_1;
    C_e52240_0 fr0;
    fr0.sub_0e52630(x0);
    C_e52240_1* x8_1 = fr0.m0;
    if (x8_1) {
        x19_1 = x8_1->ma8;
    } else {
        x19_1 = 0;
    }
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return x19_1;
}
}

namespace at_e522d0 {
struct C_e522d0;
struct C_e522d0_1;
struct C_e522d0 {
    void f_e522d0(C_e522d0_1* x1);
    char _0[0x60];
    void* m60;
    void* m68;
};
struct C_e522d0_1 {
    void* m0;
    void* m8;
};
void C_e522d0::f_e522d0(C_e522d0_1* x1) {
    x1->m8 = m68;
    x1->m0 = m60;
}
}

namespace at_e522f0 {
struct C_e522f0;
struct C_e522f0_1;
struct C_e522f0 {
    void f_e522f0(C_e522f0_1* x1);
    char _0[0x90];
    void* m90;
    void* m98;
};
struct C_e522f0_1 {
    void* m0;
    void* m8;
};
void C_e522f0::f_e522f0(C_e522f0_1* x1) {
    x1->m8 = m98;
    x1->m0 = m90;
}
}

namespace at_e52320 {
struct Own;
struct C_e52320_0;
struct C_e52320_2;
struct C_e52320_1;
struct C_e52320_3;
struct C_e52320_4;
struct C_e52320_5;
struct C_e52320_0 {
    C_e52320_3* m0;
    Owner* m8;
};
struct C_e52320_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_e52320_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e52320_2 mb0;
    unsigned char me0;
};
struct C_e52320_3 {
    char _0[0x510];
    C_e52320_1* m510;
    Owner* m518;
    char _520[0x10];
    C_e52320_2 m530;
};
struct C_e52320_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_e52320_5 {
    C_e52320_0* m0;
};
void sub_00bd430(void*) noexcept;
void sub_00bdaa0(unsigned);
extern __attribute__((aligned(8))) C_e52320_5 data_1cacb30;
void f_e52320(void* x0, C_e52320_4* x1) noexcept {
    C_e52320_0* x0_9;
    C_e52320_0* x20_1;
    Owner* x20_2;
    C_e52320_0* x20_3;
    Owner* x21_1;
    Owner* x21_2;
    C_e52320_0* x21_3;
    C_e52320_1* x22_3;
    C_e52320_2* x22_4;
    C_e52320_3* x23_1;
    void* x8_11;
    C_e52320_1* x8_2;
    void* x8_9;
    auto cw_ = [&]() INLINE {
        ::operator delete(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x20_1 = data_1cacb30.m0;
    if (x20_1) {
Le52344:;
        x23_1 = x20_1->m0;
        x20_2 = x20_1->m8;
    } else {
        x0_9 = (C_e52320_0*)::operator new(168);
        x20_1 = x0_9;
        cw.on = true;
        sub_00bdaa0((unsigned)(unsigned long)x0_9);
        cw.on = false;
        x21_3 = data_1cacb30.m0;
        data_1cacb30.m0 = x20_1;
        if (x21_3) {
            sub_00bd430(x21_3);
            ::operator delete(x21_3);
            x20_3 = data_1cacb30.m0;
            x23_1 = x20_3->m0;
            x20_2 = x20_3->m8;
        } else {
            goto Le52344;
        }
    }
    if (x20_2) {
        x20_2->__add_shared();
    }
    if (x23_1) {
        x8_2 = x23_1->m510;
        x21_1 = x23_1->m518;
        if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x21_1))) {
            auto v_48_ = x23_1->m510;
            x22_3 = v_48_;
            x21_2 = x23_1->m518;
            if (x21_2) {
                x21_2->__add_shared();
            }
            if (x22_3->me0 != 0) {
                x22_3->sub_0fb63e0();
            }
            x22_4 = &x22_3->mb0;
            if (x21_2) {
                x21_2->__release_shared();
            }
        } else {
            x22_4 = &x23_1->m530;
        }
        x1->m8 = x22_4->m8;
        x8_9 = x22_4->m18;
        x1->m28 = x22_4->m28;
        x1->m18 = x8_9;
        x1->m0 = x22_4->m0;
        x8_11 = x22_4->m10;
        x1->m20 = x22_4->m20;
        x1->m10 = x8_11;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_e52550 {
struct C_e52550 {
    void f_e52550();
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
};
extern char data_1c26a48;
void C_e52550::f_e52550() {
    m0 = &data_1c26a48;
    m20 = nullptr;
    Owner* x0_1 = m28;
    m28 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m28;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m18;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_e525c0 {
struct C_e525c0 {
    void f_e525c0();
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
};
extern char data_1c26a48;
void C_e525c0::f_e525c0() {
    m0 = &data_1c26a48;
    m20 = nullptr;
    Owner* x0_1 = m28;
    m28 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m28;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m18;
    if (x0_4) {
        x0_4->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_e52a70 {
struct C_e52a70_0 {
    void sub_0e52c40();
    char _0[0x10];
    Wide m10;
};
void f_e52a70(void* x0, C_e52a70_0* x1) {
    x1->sub_0e52c40();
    put16(x1->m10, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
}
}

namespace at_e52ba0 {
struct C_e52ba0_0;
struct C_e52ba0_1;
struct C_e52ba0_0 {
    void sub_0e52c40();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_e52ba0_1 {
    void* m0;
    void* m8;
};
void f_e52ba0(void* x0, C_e52ba0_1* x1) {
    C_e52ba0_0 fr0;
    void* x10_1 = *(void**)&nn::util::Vector3f::ConstantZero;
    fr0.m8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    fr0.m0 = x10_1;
    void* x9_3 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    fr0.m10 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    fr0.m18 = x9_3;
    void* x8_6 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m20 = *(void**)&nn::util::Vector3f::ConstantOne;
    fr0.m28 = x8_6;
    fr0.sub_0e52c40();
    x1->m8 = fr0.m18;
    x1->m0 = fr0.m10;
}
}

namespace at_e52c40 {
struct Own;
struct C_e52c40;
struct C_e52c40_1;
struct C_e52c40_3;
struct C_e52c40_2;
struct C_e52c40_4;
struct C_e52c40_5;
struct C_e52c40 {
    void f_e52c40() noexcept;
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_e52c40_1 {
    C_e52c40_4* m0;
    Owner* m8;
};
struct C_e52c40_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_e52c40_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e52c40_3 mb0;
    unsigned char me0;
};
struct C_e52c40_4 {
    char _0[0x510];
    C_e52c40_2* m510;
    Owner* m518;
    char _520[0x10];
    C_e52c40_3 m530;
};
struct C_e52c40_5 {
    C_e52c40_1* m0;
};
void sub_00bd430(void*) noexcept;
void sub_00bdaa0(unsigned);
extern __attribute__((aligned(8))) C_e52c40_5 data_1cacb30;
void C_e52c40::f_e52c40() noexcept {
    C_e52c40_1* x0_9;
    C_e52c40_1* x20_1;
    Owner* x20_2;
    C_e52c40_1* x20_3;
    Owner* x21_1;
    Owner* x21_2;
    C_e52c40_1* x21_3;
    C_e52c40_2* x22_3;
    C_e52c40_3* x22_4;
    C_e52c40_4* x23_1;
    void* x8_11;
    C_e52c40_2* x8_2;
    void* x8_9;
    auto cw_ = [&]() INLINE {
        ::operator delete(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x20_1 = data_1cacb30.m0;
    if (x20_1) {
Le52c64:;
        x23_1 = x20_1->m0;
        x20_2 = x20_1->m8;
    } else {
        x0_9 = (C_e52c40_1*)::operator new(168);
        x20_1 = x0_9;
        cw.on = true;
        sub_00bdaa0((unsigned)(unsigned long)x0_9);
        cw.on = false;
        x21_3 = data_1cacb30.m0;
        data_1cacb30.m0 = x20_1;
        if (x21_3) {
            sub_00bd430(x21_3);
            ::operator delete(x21_3);
            x20_3 = data_1cacb30.m0;
            x23_1 = x20_3->m0;
            x20_2 = x20_3->m8;
        } else {
            goto Le52c64;
        }
    }
    if (x20_2) {
        x20_2->__add_shared();
    }
    if (x23_1) {
        x8_2 = x23_1->m510;
        x21_1 = x23_1->m518;
        if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x21_1))) {
            auto v_48_ = x23_1->m510;
            x22_3 = v_48_;
            x21_2 = x23_1->m518;
            if (x21_2) {
                x21_2->__add_shared();
            }
            if (x22_3->me0 != 0) {
                x22_3->sub_0fb63e0();
            }
            x22_4 = &x22_3->mb0;
            if (x21_2) {
                x21_2->__release_shared();
            }
        } else {
            x22_4 = &x23_1->m530;
        }
        m8 = x22_4->m8;
        x8_9 = x22_4->m18;
        m28 = x22_4->m28;
        m18 = x8_9;
        m0 = x22_4->m0;
        x8_11 = x22_4->m10;
        m20 = x22_4->m20;
        m10 = x8_11;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_e531b0 {
struct C_e531b0_0;
struct C_e531b0_1;
struct C_e531b0_0 {
    void sub_0e535a0(void*);
    C_e531b0_1* m0;
    Owner* m8;
};
struct C_e531b0_1 {
    char _0[0xb0];
    unsigned mb0;
};
unsigned f_e531b0(void* x0) {
    unsigned x19_1;
    C_e531b0_0 fr0;
    fr0.sub_0e535a0(x0);
    C_e531b0_1* x8_1 = fr0.m0;
    if (x8_1) {
        x19_1 = x8_1->mb0;
    } else {
        x19_1 = 0xffffffff;
    }
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return x19_1;
}
}

namespace at_e534c0 {
struct C_e534c0 {
    void f_e534c0();
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
};
extern char data_1c26b68;
void C_e534c0::f_e534c0() {
    m0 = &data_1c26b68;
    m20 = nullptr;
    Owner* x0_1 = m28;
    m28 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m28;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m18;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_e53530 {
struct C_e53530 {
    void f_e53530();
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
};
extern char data_1c26b68;
void C_e53530::f_e53530() {
    m0 = &data_1c26b68;
    m20 = nullptr;
    Owner* x0_1 = m28;
    m28 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m28;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m18;
    if (x0_4) {
        x0_4->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_e53870 {
struct C_e53870;
struct C_e53870_1;
struct C_e53870 {
    void f_e53870(C_e53870_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_e53870_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void C_e53870::f_e53870(C_e53870_1* x1) {
    x1->m8 = m18;
    void* x8_2 = m28;
    x1->m28 = m38;
    x1->m18 = x8_2;
    x1->m0 = m10;
    void* x8_4 = m20;
    x1->m20 = m30;
    x1->m10 = x8_4;
}
}

namespace at_e53db0 {
struct C_e53db0;
struct C_e53db0_1;
struct C_e53db0_2;
struct C_e53db0_3;
struct C_e53db0 {
    void f_e53db0() noexcept;
    char _0[0x148];
    void* m148;
    Owner* m150;
    C_e53db0_3* m158;
    Owner* m160;
    unsigned m168;
    unsigned m16c;
};
struct C_e53db0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_e53db0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_e53db0_3 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x24];
    C_e53db0_1* m68;
    char _70[0x50];
    C_e53db0_2* mc0;
};
void C_e53db0::f_e53db0() noexcept {
    C_e53db0_1* x0_3;
    C_e53db0_2* x0_4;
    unsigned x1_1;
    unsigned x1_2;
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    bool x21_1;
    C_e53db0_3* x8_1;
    x8_1 = m158;
    x20_1 = m160;
    if (x20_1) {
        x20_1->__add_shared();
    }
    x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        x1_1 = m168;
        if (x1_1 != 0) {
            x0_3 = m158->m68;
            x0_3->v5(x1_1);
            m168 = 0;
        }
        x1_2 = m16c;
        if (x1_2 != 0) {
            x0_4 = m158->mc0;
            x0_4->v5(x1_2);
            m16c = 0;
        }
    }
    m158 = nullptr;
    x20_2 = m160;
    m160 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m148 = nullptr;
    x20_3 = m150;
    m150 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
}
}

namespace at_e53f20 {
struct C_e53f20;
struct C_e53f20_1;
struct C_e53f20_3;
struct C_e53f20_2;
struct C_e53f20 {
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
    virtual void v17(void*);
    void sub_0e55360();
    void f_e53f20();
    char _8[0x150];
    C_e53f20_2* m158;
    C_e53f20_1* m160;
};
struct C_e53f20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e53f20_3 {
};
struct C_e53f20_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x10d];
    unsigned char m151;
    char _152[0x6];
    C_e53f20_3 m158;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_e53f20::f_e53f20() {
    C_e53f20_1* x20_1;
    unsigned x21_1;
    C_e53f20_2* x8_1;
    x8_1 = m158;
    x20_1 = m160;
    if (!x20_1) {
        goto Le53f50;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
Le53f50:;
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        goto Le53f98;
    }
n3:;
    x21_1 = m158->m151;
    if (x20_1 && !__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le53fd0;
    }
Le53f80:;
    if (x21_1 != 0) {
        goto Le53fec;
    }
Le53f84:;
    sub_0e55360();
    return;
Le53f98:;
    if (!x20_1) {
        goto Le53f84;
    }
n8:;
    ((Owner*)x20_1)->__release_shared();
    goto Le53f84;
Le53fd0:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1 == 0) {
        goto Le53f84;
    }
Le53fec:;
    v17(&m158->m158);
    goto Le53f84;
}
}

namespace at_e54010 {
struct C_e54010 {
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
    void f_e54010();
    char _8[0x17a];
    unsigned char m182;
    char _183[0x1];
    unsigned char m184;
};
void C_e54010::f_e54010() {
    if (m182 != 0 || m184 != 0) {
        v18();
        return;
    }
}
}

namespace at_e54b10 {
struct C_e54b10;
struct C_e54b10_1;
struct C_e54b10_2;
struct C_e54b10_3;
struct C_e54b10_4;
struct C_e54b10_5;
struct C_e54b10 {
    void f_e54b10();
    char _0[0x148];
    C_e54b10_3* m148;
    void* m150;
    char _158[0x29];
    unsigned char m181;
    unsigned short m182;
    unsigned char m184;
};
struct C_e54b10_1 {
    void* m0;
    unsigned long m8;
};
struct C_e54b10_2 {
    void* m0;
    unsigned long m8;
};
struct C_e54b10_3 {
    char _0[0x58];
    C_e54b10_4* m58;
    char _60[0x8];
    C_e54b10_5* m68;
};
struct C_e54b10_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_e54b10_5 {
    char _0[0xa4];
    unsigned char ma4;
};
extern char data_16dc7b9;
extern char data_16e703e;
void C_e54b10::f_e54b10() {
    C_e54b10_1 fr10;
    C_e54b10_2 fr0;
    C_e54b10_3* x8_1 = m148;
    void* x20_1 = m150;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        if (m181 != 0 && *(unsigned char*)((char*)this + 387) == 0) {
            C_e54b10_3* x8_6 = m148;
            fr0.m0 = &data_16e703e;
            fr0.m8 = 15;
            C_e54b10_4* x0_1 = x8_6->m58;
            if (x0_1) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_1->sub_10d4ee0(&fr10, &fr0);
            }
        }
        C_e54b10_3* x8_10 = m148;
        if (x8_10->m58) {
            x8_10->m68->ma4 = 0;
        }
    }
    m182 = 0;
    m184 = 0;
}
}

namespace at_e54c20 {
struct C_e54c20;
struct C_e54c20_1;
struct C_e54c20_2;
struct C_e54c20_3;
struct C_e54c20 {
    void sub_0fb63e0();
    void f_e54c20() noexcept;
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
    char _e1[0x67];
    C_e54c20_1* m148;
    Owner* m150;
    C_e54c20_2* m158;
};
struct C_e54c20_1 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x14];
    void* m58;
    char _60[0x8];
    C_e54c20_3* m68;
};
struct C_e54c20_2 {
    char _0[0x151];
    unsigned char m151;
    char _152[0x2];
    float m154;
};
struct C_e54c20_3 {
    char _0[0x90];
    V4 m90;
};
void C_e54c20::f_e54c20() noexcept {
    Owner* x20_1;
    unsigned x21_1;
    C_e54c20_1* x8_1;
    C_e54c20_1* x8_11;
    x8_1 = m148;
    x20_1 = m150;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        if (x20_1) {
            x20_1->__release_shared();
        }
    } else {
        x21_1 = m158->m151;
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (x21_1 != 0) {
            if (me0 != 0) {
                sub_0fb63e0();
            }
            x8_11 = m148;
            if (x8_11->m58) {
                x8_11->m68->m90 = vSet(mb0, 1, m158->m154);
            }
        }
    }
}
}

namespace at_e54d30 {
struct C_e54d30;
struct C_e54d30_1;
struct C_e54d30_2;
struct C_e54d30 {
    unsigned f_e54d30();
    char _0[0x158];
    C_e54d30_2* m158;
    C_e54d30_1* m160;
    char _168[0x8];
    float m170;
};
struct C_e54d30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e54d30_2 {
    V4 sub_013c730();
    char _0[0x43];
    unsigned char m43;
    char _44[0x10d];
    unsigned char m151;
    char _152[0x2];
    float m154;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_e54d30::f_e54d30() {
    float s0_2;
    unsigned x0_2;
    C_e54d30_1* x19_1;
    unsigned x21_1;
    C_e54d30_2* x8_1;
    x8_1 = m158;
    x19_1 = m160;
    if (!x19_1) {
        goto Le54d60;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
Le54d60:;
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        goto Le54dc8;
    }
n3:;
    x21_1 = m158->m151;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le54dec;
    }
Le54d90:;
    if (x21_1 == 0) {
        goto Le54de4;
    }
Le54d94:;
    s0_2 = vGet(m158->sub_013c730(), 1);
    x0_2 = m170 + s0_2 < m158->m154;
Le54db8:;
    return x0_2;
Le54dc8:;
    if (x19_1) {
        goto Le54e0c;
    }
Le54de4:;
    x0_2 = 0;
    goto Le54db8;
Le54dec:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (x21_1 != 0) {
        goto Le54d94;
    }
    goto Le54de4;
Le54e0c:;
    ((Owner*)x19_1)->__release_shared();
    goto Le54de4;
}
}

namespace at_e55360 {
struct C_e55360;
struct C_e55360_1;
struct C_e55360_2;
struct C_e55360_3;
struct C_e55360 {
    void f_e55360() noexcept;
    char _0[0x48];
    C_e55360_1* m48;
    Owner* m50;
    char _58[0x120];
    float m178;
    float m17c;
};
struct C_e55360_1 {
    char _0[0x80];
    C_e55360_3* m80;
};
struct C_e55360_2 {
    V4 m0;
};
struct C_e55360_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e55360_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_e55360_2 data_1cc6e10;
void C_e55360::f_e55360() noexcept {
    Owner* x0_2;
    C_e55360_1* x23_1;
    C_e55360_2* x8_6;
    C_e55360_2* x8_8;
    Owner* x0_1 = m50;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x23_1 = nullptr;
    } else {
        x23_1 = m48;
    }
    if (isAlive(Copy((const void*)x23_1, (Owner*)x0_2))) {
        C_e55360_3* x21_2 = x23_1->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                x21_2->sub_0fb63e0();
            }
            x8_6 = &x21_2->mb0;
        } else {
            x8_6 = &data_1cc6e10;
        }
        m178 = vGet(x8_6->m0, 1);
        C_e55360_3* x21_3 = x23_1->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                x21_3->sub_0fb63e0();
            }
            x8_8 = &x21_3->mb0;
        } else {
            x8_8 = &data_1cc6e10;
        }
        m17c = vGet(x8_8->m0, 1);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_e55700 {
struct C_e55700;
struct C_e55700_1;
struct C_e55700 {
    void f_e55700();
    char _0[0x8];
    C_e55700_1* m8;
};
struct C_e55700_1 {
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
    char _8[0x38];
    unsigned m40;
};
void C_e55700::f_e55700() {
    C_e55700_1* x0_1 = m8;
    if ((x0_1->m40 & 1073741847) != 23) {
        return;
    }
    x0_1->v18();
}
}

namespace at_e55970 {
struct C_e55970;
struct C_e55970_1;
struct C_e55970 {
    void f_e55970(void* x1, void* x2);
    char _0[0x8];
    C_e55970_1* m8;
};
struct C_e55970_1 {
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
    virtual void v17(void*, void*);
    char _8[0x38];
    unsigned m40;
};
void C_e55970::f_e55970(void* x1, void* x2) {
    C_e55970_1* x0_1 = m8;
    if ((x0_1->m40 & 1073741847) == 23) {
        x0_1->v17(x2, x2);
        return;
    }
}
}

namespace at_e55af0 {
void sub_0e40a00();
void sub_0e55f60();
extern char data_1cc1b10;
extern char data_1cc2b90;
unsigned long f_e55af0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0e55f60();
    if ((void*)x1 != (void*)&data_1cc2b90) {
        sub_0e40a00();
        x0_1 = (void*)x1 == (void*)&data_1cc1b10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_e55b60 {
struct C_e55b60;
struct C_e55b60_1;
struct C_e55b60_2;
struct C_e55b60 {
    void sub_10ce540() noexcept;
    void f_e55b60();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x18];
    Owner* m30;
    char _38[0xc];
    unsigned m44;
};
struct C_e55b60_1 {
    void sub_0882780();
};
struct C_e55b60_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void sub_0884390(unsigned);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1c26e08;
extern char data_1c513a8;
extern C_e55b60_1 data_1cb1a60;
extern C_e55b60_2 data_1cb2410;
void C_e55b60::f_e55b60() {
    Owner* x0_2;
    Owner* x0_3;
    m0 = &data_1c26e08;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cb2410);
        sub_10ce540();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        cw.on = true;
        data_1cb1a60.sub_0882780();
        cw.on = false;
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    sub_0884390(m44);
    x0_2 = m30;
    m0 = &data_1c513a8;
    if (x0_2) {
        x0_2->__release_weak();
    }
    x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
        return;
    }
}
}

namespace at_e55e00 {
struct C_e55e00 {
    unsigned f_e55e00();
    char _0[0x20];
    unsigned char m20;
    char _21[0x27];
    unsigned char m48;
};
unsigned C_e55e00::f_e55e00() {
    if (m48 != 0 && m20 >> 1 & 1) {
        return 1;
    }
    return 0;
}
}

namespace at_e55e20 {
struct C_e55e20_0 {
    unsigned long m0;
    unsigned char m8;
    char _9[0x37];
    unsigned long m40;
};
void f_e55e20(void* x0, C_e55e20_0* x1) {
    x1->m40 = 8;
    x1->m0 = 0x6573614270696c43ul;
    x1->m8 = 0;
}
}

namespace at_e55ff0 {
struct C_e55ff0 {
    void f_e55ff0();
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
void C_e55ff0::f_e55ff0() {
    Owner* x20_1 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m28;
    m20 = nullptr;
    m28 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m48;
    m40 = nullptr;
    m48 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m48;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m38;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m28;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m18;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x19_2 = m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e562b0 {
struct C_e562b0;
struct C_e562b0_1;
struct C_e562b0 {
    void f_e562b0();
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
struct C_e562b0_1 {
    void sub_0fd4a40();
    void* m0;
    Owner* m8;
};
void C_e562b0::f_e562b0() {
    C_e562b0_1 fr0;
    fr0.sub_0fd4a40();
    void* x8_1 = fr0.m0;
    Owner* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_1 = m8;
    m0 = x8_1;
    m8 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr0.sub_0fd4a40();
    void* x8_4 = fr0.m0;
    Owner* x9_4 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_3 = m18;
    m10 = x8_4;
    m18 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = fr0.m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr0.sub_0fd4a40();
    void* x8_7 = fr0.m0;
    Owner* x9_7 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_5 = m28;
    m20 = x8_7;
    m28 = x9_7;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = fr0.m8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr0.sub_0fd4a40();
    void* x8_10 = fr0.m0;
    Owner* x9_10 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_7 = m38;
    m30 = x8_10;
    m38 = x9_10;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = fr0.m8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr0.sub_0fd4a40();
    void* x8_13 = fr0.m0;
    Owner* x9_13 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_9 = m48;
    m40 = x8_13;
    m48 = x9_13;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e565c0 {
struct C_e565c0_0;
struct C_e565c0_1;
struct C_e565c0_0 {
    void sub_0e55ff0();
};
struct C_e565c0_1 {
    C_e565c0_0* m0;
};
extern C_e565c0_1 data_1cc2c48;
void f_e565c0() {
    C_e565c0_0* x19_1 = data_1cc2c48.m0;
    data_1cc2c48.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_0e55ff0();
    ::operator delete(x19_1);
}
}

namespace at_e56e10 {
struct C_e56e10_4;
struct C_e56e10;
struct C_e56e10_1;
struct C_e56e10_2;
struct C_e56e10_3;
struct C_e56e10_4 {
    void sub_0862e50(void*);
};
struct C_e56e10 {
    void sub_0e56ee0(void*, void*, void*);
    void f_e56e10(void* x1, C_e56e10_3* x2, void* x3, void* x4);
    char _0[0x18];
    C_e56e10_4 m18;
};
struct C_e56e10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e56e10_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_e56e10_1* m20;
    char _28[0x8];
};
struct C_e56e10_3 {
    void* m0;
};
extern char data_1c26ed0;
void C_e56e10::f_e56e10(void* x1, C_e56e10_3* x2, void* x3, void* x4) {
    C_e56e10_1* x0_3p;
    void* x8_1;
    C_e56e10_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1c26ed0;
    fr0.m20 = (C_e56e10_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_e56e10_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e56ee0(&fr0, x3, x4);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_e56ee0 {
struct C_e56ee0_4;
struct C_e56ee0;
struct C_e56ee0_1;
struct C_e56ee0_2;
struct C_e56ee0_3;
struct C_e56ee0_4 {
    void sub_0862e50(void*);
};
struct C_e56ee0 {
    void sub_0e56fa0(void*, void*);
    void f_e56ee0(void* x1, C_e56ee0_3* x2, void* x3);
    char _0[0x18];
    C_e56ee0_4 m18;
};
struct C_e56ee0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e56ee0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_e56ee0_1* m20;
    char _28[0x8];
};
struct C_e56ee0_3 {
    void* m0;
};
extern char data_1c26f18;
void C_e56ee0::f_e56ee0(void* x1, C_e56ee0_3* x2, void* x3) {
    C_e56ee0_1* x0_3p;
    void* x8_1;
    C_e56ee0_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1c26f18;
    fr0.m20 = (C_e56ee0_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_e56ee0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e56fa0(&fr0, x3);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_e56fa0 {
struct C_e56fa0_4;
struct C_e56fa0;
struct C_e56fa0_1;
struct C_e56fa0_2;
struct C_e56fa0_3;
struct C_e56fa0_4 {
    void sub_0862e50(void*);
};
struct C_e56fa0 {
    void f_e56fa0(void* x1, C_e56fa0_3* x2);
    char _0[0x18];
    C_e56fa0_4 m18;
};
struct C_e56fa0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e56fa0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_e56fa0_1* m20;
    char _28[0x8];
};
struct C_e56fa0_3 {
    void* m0;
};
extern char data_1c26f60;
void C_e56fa0::f_e56fa0(void* x1, C_e56fa0_3* x2) {
    C_e56fa0_1* x0_3p;
    void* x8_1;
    C_e56fa0_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1c26f60;
    fr0.m20 = (C_e56fa0_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_e56fa0_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    m18.sub_0862e50(&fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_e570f0 {
struct C_e570f0_0 {
    void sub_0e57100(unsigned);
    C_e570f0_0() {}
    C_e570f0_0(const C_e570f0_0&);
};
C_e570f0_0 f_e570f0() {
    C_e570f0_0 result;
    result.sub_0e57100(3);
    return result;
}
}

namespace at_e57b90 {
struct C_e57b90;
struct C_e57b90_1;
struct C_e57b90_2;
struct C_e57b90 {
    void f_e57b90(C_e57b90_2* x1);
    char _0[0x8];
    C_e57b90_1* m8;
    unsigned m10;
};
struct C_e57b90_1 {
    char _0[0x50];
    unsigned char m50;
    char _51[0x1];
    unsigned char m52;
};
struct C_e57b90_2 {
    void* m0;
    Owner* m8;
};
void C_e57b90::f_e57b90(C_e57b90_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_e57b90_1* x8_1 = m8;
    x8_1->m52 = 0;
    x8_1->m50 = 1 << m10 | x8_1->m50;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_e57c10 {
struct C_e57c10;
struct C_e57c10_1;
struct C_e57c10 {
    void f_e57c10();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_e57c10_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_e57c10_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c27000;
void C_e57c10::f_e57c10() {
    m0 = &data_1c27000;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_e57c70 {
struct C_e57c70;
struct C_e57c70_1;
struct C_e57c70 {
    void f_e57c70();
    void* m0;
    void* m8;
    char _10[0x18];
    C_e57c70_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_e57c70_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1c27000;
void C_e57c70::f_e57c70() {
    m0 = &data_1c27000;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_e57cd0 {
struct C_e57cd0_2;
struct C_e57cd0;
struct C_e57cd0_1;
struct C_e57cd0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_e57cd0 {
    void f_e57cd0();
    char _0[0x8];
    C_e57cd0_2 m8;
    char _10[0x50];
    unsigned char m60;
    unsigned char m61;
    char _62[0x2];
    unsigned m64;
};
struct C_e57cd0_1 {
    char _0[0x52];
    unsigned char m52;
};
unsigned sub_0e573b0(unsigned, unsigned);
extern Single<88>* data_1cc2c48;
void C_e57cd0::f_e57cd0() {
    unsigned x20_1 = m61;
    C_e57cd0_1* x0_1 = (C_e57cd0_1*)fresh<88,83>(data_1cc2c48);
    if (x20_1 != 0) {
        if (x0_1->m52 != 0) {
            return;
        }
        m60 = 1;
        itself(m8).v6();
        return;
    }
    m61 = sub_0e573b0((unsigned)(unsigned long)x0_1, m64) & 1;
}
}

namespace at_e57df0 {
struct C_e57df0;
struct C_e57df0_1;
struct C_e57df0 {
    void f_e57df0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_e57df0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_e57df0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c26fa8;
extern char data_1c27000;
void C_e57df0::f_e57df0() {
    m0 = &data_1c26fa8;
    m18 = &data_1c27000;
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

namespace at_e57f10 {
struct C_e57f10_0 {
    void sub_0e57100(unsigned);
    C_e57f10_0() {}
    C_e57f10_0(const C_e57f10_0&);
};
C_e57f10_0 f_e57f10() {
    C_e57f10_0 result;
    result.sub_0e57100(2);
    return result;
}
}

namespace at_e57fb0 {
struct C_e57fb0_0 {
    void sub_0e57100(unsigned);
    C_e57fb0_0() {}
    C_e57fb0_0(const C_e57fb0_0&);
};
C_e57fb0_0 f_e57fb0() {
    C_e57fb0_0 result;
    result.sub_0e57100(1);
    return result;
}
}

namespace at_e58050 {
struct C_e58050_0 {
    void sub_0e57100(unsigned);
    C_e58050_0() {}
    C_e58050_0(const C_e58050_0&);
};
C_e58050_0 f_e58050() {
    C_e58050_0 result;
    result.sub_0e57100(0);
    return result;
}
}

namespace at_e58570 {
struct C_e58570;
struct C_e58570_1;
struct C_e58570_2;
struct C_e58570_3;
struct C_e58570 {
    void f_e58570(C_e58570_2* x1);
    C_e58570_3* m0;
};
struct C_e58570_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_e58570_2 {
    void* m0;
    C_e58570_1* m8;
};
struct C_e58570_3 {
    char _0[0x51];
    unsigned char m51;
};
void C_e58570::f_e58570(C_e58570_2* x1) {
    C_e58570_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    m0->m51 = 0;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_e585e0 {
struct C_e585e0;
struct C_e585e0_1;
struct C_e585e0 {
    void f_e585e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_e585e0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_e585e0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c270d8;
void C_e585e0::f_e585e0() {
    m0 = &data_1c270d8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_e58640 {
struct C_e58640;
struct C_e58640_1;
struct C_e58640 {
    void f_e58640();
    void* m0;
    void* m8;
    char _10[0x18];
    C_e58640_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_e58640_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1c270d8;
void C_e58640::f_e58640() {
    m0 = &data_1c270d8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_e586a0 {
struct C_e586a0_2;
struct C_e586a0;
struct C_e586a0_1;
struct C_e586a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_e586a0 {
    void f_e586a0();
    char _0[0x8];
    C_e586a0_2 m8;
    char _10[0x50];
    unsigned char m60;
    unsigned char m61;
};
struct C_e586a0_1 {
    char _0[0x51];
    unsigned char m51;
};
unsigned sub_0e581f0(unsigned);
extern Single<88>* data_1cc2c48;
void C_e586a0::f_e586a0() {
    unsigned x20_1 = m61;
    C_e586a0_1* x0_1 = (C_e586a0_1*)fresh<88,83>(data_1cc2c48);
    if (x20_1 != 0) {
        if (x0_1->m51 != 0) {
            return;
        }
        m60 = 1;
        itself(m8).v6();
        return;
    }
    m61 = sub_0e581f0((unsigned)(unsigned long)x0_1) & 1;
}
}

namespace at_e587b0 {
struct C_e587b0;
struct C_e587b0_1;
struct C_e587b0 {
    void f_e587b0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_e587b0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_e587b0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c27080;
extern char data_1c270d8;
void C_e587b0::f_e587b0() {
    m0 = &data_1c27080;
    m18 = &data_1c270d8;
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

namespace at_e589c0 {
struct C_e589c0_0;
struct C_e589c0_1;
struct C_e589c0_2;
struct C_e589c0_0 {
    void sub_0861da0(void*);
};
struct C_e589c0_1 {
    void sub_0e58a60(void*, void*, void*);
    C_e589c0_0* m0;
    Owner* m8;
};
struct C_e589c0_2 {
    C_e589c0_0* m0;
    Owner* m8;
};
void f_e589c0(C_e589c0_2* __restrict x0, void* x1, void* x2, void* x3, void* x4) {
    C_e589c0_0* x20_1;
    Owner* x8_1;
    C_e589c0_1 fr0;
    fr0.sub_0e58a60(x2, x3, x4);
    x20_1 = fr0.m0;
    {
    auto c2_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x20_1->sub_0861da0(x1);
    c2.on = false;
    }
    x8_1 = fr0.m8;
    x0->m0 = x20_1;
    x0->m8 = x8_1;
}
}

namespace at_e58e70 {
struct C_e58e70_4;
struct C_e58e70;
struct C_e58e70_1;
struct C_e58e70_2;
struct C_e58e70_3;
struct C_e58e70_4 {
    void sub_0862e50(void*);
};
struct C_e58e70 {
    void sub_0e58f30(void*, void*);
    void f_e58e70(void* x1, C_e58e70_3* x2, void* x3);
    char _0[0x18];
    C_e58e70_4 m18;
};
struct C_e58e70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e58e70_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_e58e70_1* m20;
    char _28[0x8];
};
struct C_e58e70_3 {
    void* m0;
};
extern char data_1c271a0;
void C_e58e70::f_e58e70(void* x1, C_e58e70_3* x2, void* x3) {
    C_e58e70_1* x0_3p;
    void* x8_1;
    C_e58e70_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1c271a0;
    fr0.m20 = (C_e58e70_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_e58e70_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e58f30(&fr0, x3);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_e58f30 {
struct C_e58f30_4;
struct C_e58f30;
struct C_e58f30_1;
struct C_e58f30_2;
struct C_e58f30_3;
struct C_e58f30_4 {
    void sub_0862e50(void*);
};
struct C_e58f30 {
    void f_e58f30(void* x1, C_e58f30_3* x2);
    char _0[0x18];
    C_e58f30_4 m18;
};
struct C_e58f30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e58f30_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_e58f30_1* m20;
    char _28[0x8];
};
struct C_e58f30_3 {
    void* m0;
};
extern char data_1c271e8;
void C_e58f30::f_e58f30(void* x1, C_e58f30_3* x2) {
    C_e58f30_1* x0_3p;
    void* x8_1;
    C_e58f30_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1c271e8;
    fr0.m20 = (C_e58f30_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_e58f30_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    m18.sub_0862e50(&fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_e598a0 {
struct C_e598a0;
struct C_e598a0_1;
struct C_e598a0 {
    C_e598a0_1 f_e598a0();
    char _0[0x18];
    void* m18;
    Owner* m20;
};
struct C_e598a0_1 {
    C_e598a0_1() {}
    C_e598a0_1(const C_e598a0_1&);
    void* m0;
    Owner* m8;
};
C_e598a0_1 C_e598a0::f_e598a0() {
    C_e598a0_1 result;
    result.m0 = m18;
    Owner* x9_2 = m20;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_e598e0 {
struct C_e598e0;
struct C_e598e0_1;
struct C_e598e0 {
    void* f_e598e0();
    char _0[0x18];
    C_e598e0_1* m18;
};
struct C_e598e0_1 {
    char _0[0x18];
    void* m18;
};
void* C_e598e0::f_e598e0() {
    C_e598e0_1* x8_1 = m18;
    if (x8_1) {
        return x8_1->m18;
    }
    return nullptr;
}
}

namespace at_e5a490 {
struct C_e5a490;
struct C_e5a490_1;
struct C_e5a490_2;
struct C_e5a490_3;
struct C_e5a490_4;
struct C_e5a490_5;
struct C_e5a490 {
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
    virtual C_e5a490_3* v10(void*);
    void f_e5a490(C_e5a490_5* x1);
};
struct C_e5a490_1 {
    virtual void v0();
    virtual void v1();
    virtual C_e5a490_2* v2();
    virtual void v3(void*);
};
struct C_e5a490_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e5a490_3 {
    void sub_0e5a580(void*);
};
struct C_e5a490_4 {
    char _0[0x20];
    C_e5a490_2* m20;
    char _28[0x8];
};
struct C_e5a490_5 {
    char _0[0x20];
    C_e5a490_1* m20;
};
void C_e5a490::f_e5a490(C_e5a490_5* x1) {
    C_e5a490_1* x0_2;
    C_e5a490_2* x0_4p;
    C_e5a490_3* x19_1;
    C_e5a490_4 fr0;
    x19_1 = v10(x1);
    x0_2 = x1->m20;
    if (x0_2) {
        if ((void*)x1 == (void*)x0_2) {
            fr0.m20 = (C_e5a490_2*)&fr0;
            x0_2->v3(&fr0);
        } else {
            fr0.m20 = x0_2->v2();
        }
    } else {
        fr0.m20 = nullptr;
    }
    auto cw_ = [&]() INLINE {
        C_e5a490_2* x0_7e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_7e) {
            x0_7e->v4();
        } else {
            if (x0_7e) {
                x0_7e->v5();
            }
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x19_1->sub_0e5a580(&fr0);
    cw.on = false;
    x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
}
}

namespace at_e5a8c0 {
struct C_e5a8c0;
struct C_e5a8c0_1;
struct C_e5a8c0_2;
struct C_e5a8c0_4;
struct C_e5a8c0_3;
struct C_e5a8c0 {
    void f_e5a8c0(C_e5a8c0_3* x1);
    char _0[0x8];
    void* m8;
    Owner* m10;
    unsigned m18;
};
struct TC_e5a8c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e5a8c0_1 {
    void* m0;
    C_e5a8c0_3* m8;
    void* m10;
    Owner* m18;
    unsigned m20;
};
struct C_e5a8c0_2 {
    void sub_00999c0(void*);
    char _0[0x20];
    C_e5a8c0_1* m20;
    char _28[0x8];
};
struct C_e5a8c0_4 {
};
struct C_e5a8c0_3 {
    char _0[0x160];
    C_e5a8c0_4 m160;
};
extern char data_1c272f0;
void C_e5a8c0::f_e5a8c0(C_e5a8c0_3* x1) {
    C_e5a8c0_1* x0_2;
    C_e5a8c0_1* x0_4p;
    Owner* x19_1;
    void* x1_1;
    void* x21_1;
    unsigned x22_1;
    C_e5a8c0_2 fr0;
    x21_1 = m8;
    x19_1 = m10;
    if (x19_1) {
        x19_1->__add_weak();
    }
    x22_1 = m18;
    fr0.m20 = nullptr;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2 = (C_e5a8c0_1*)::operator new(40);
    c4.on = false;
    }
    x1_1 = &x1->m160;
    x0_2->m0 = &data_1c272f0;
    x0_2->m8 = x1;
    x0_2->m10 = x21_1;
    x0_2->m18 = x19_1;
    x0_2->m20 = x22_1;
    fr0.m20 = x0_2;
    fr0.sub_00999c0(x1_1);
    x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        ((TC_e5a8c0_1*)x0_4p)->v4();
    } else {
        if (x0_4p) {
            ((TC_e5a8c0_1*)x0_4p)->v5();
        }
    }
}
}

namespace at_e5ada0 {
struct C_e5ada0_0;
struct C_e5ada0_1;
struct C_e5ada0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e5ada0_1 {
    void* m0;
    char _8[0x10];
    void* m18;
    C_e5ada0_0* m20;
    char _28[0x50];
    void* m78;
    Owner* m80;
    void* m88;
};
void sub_0e59540(void*) noexcept;
void sub_0e59b90(void*);
void sub_0e5ad10(void*) noexcept;
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1c27338;
float f_e5ada0(C_e5ada0_1* x0) {
    C_e5ada0_0* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    void* x21_1;
    auto cw_ = [&]() INLINE {
        sub_0e5ad10(x0->m80);
        sub_0e59540(x0);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x21_1 = x0->m18;
    x20_1 = x0->m20;
    x0->m0 = &data_1c27338;
    if (x20_1) {
        goto Le5ae30;
    }
Le5adc8:;
    if (x21_1) {
        goto Le5add4;
    }
Le5adcc:;
    cw.on = true;
    sub_0e59b90(x0);
    cw.on = false;
Le5add4:;
    x20_2 = x0->m80;
    x0->m78 = nullptr;
    x0->m80 = nullptr;
    if (!x20_2) {
        goto Le5ae78;
    }
n3:;
    x20_2->__release_shared();
    x20_3 = x0->m80;
    x0->m88 = nullptr;
    if (x20_3) {
        goto Le5ae9c;
    }
Le5ae1c:;
    return ((float (*)(unsigned long))sub_0e59540)((unsigned long)x0);
Le5ae30:;
    ((Owner*)x20_1)->__add_shared();
    if (__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le5adc8;
    }
n7:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (!x21_1) {
        goto Le5adcc;
    }
    goto Le5add4;
Le5ae78:;
    x0->m88 = nullptr;
    goto Le5ae1c;
Le5ae9c:;
    x20_3->__release_shared();
    goto Le5ae1c;
}
}

namespace at_e5b050 {
struct C_e5b050_3;
struct C_e5b050;
struct C_e5b050_1;
struct C_e5b050_2;
struct C_e5b050_3 {
    void* m0;
};
struct C_e5b050 {
    void* f_e5b050();
    char _0[0x18];
    C_e5b050_2* m18;
    C_e5b050_1* m20;
    char _28[0x60];
    C_e5b050_3 m88;
};
struct C_e5b050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e5b050_2 {
    char _0[0x18];
    C_e5b050_3 m18;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void* C_e5b050::f_e5b050() {
    void* x0_1;
    C_e5b050_1* x20_1;
    C_e5b050_2* x21_1;
    C_e5b050_2* x8_1;
    C_e5b050_3* x8_2;
    x21_1 = m18;
    x20_1 = m20;
    if (x20_1) {
        goto Le5b090;
    }
n1:;
    if (!x21_1) {
        goto Le5b0bc;
    }
Le5b070:;
    x8_1 = m18;
    if (!x8_1) {
        goto Le5b0c4;
    }
n3:;
    x8_2 = &x8_1->m18;
Le5b07c:;
    x0_1 = x8_2->m0;
Le5b080:;
    return x0_1;
Le5b090:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le5b0cc;
    }
n4:;
    if (x21_1) {
        goto Le5b070;
    }
Le5b0bc:;
    x8_2 = &m88;
    goto Le5b07c;
Le5b0c4:;
    x0_1 = nullptr;
    goto Le5b080;
Le5b0cc:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto Le5b070;
    }
    goto Le5b0bc;
}
}

namespace at_e5bf70 {
struct C_e5bf70_0;
struct C_e5bf70_1;
struct C_e5bf70_3;
struct C_e5bf70_4;
struct C_e5bf70_5;
struct C_e5bf70_2;
struct C_e5bf70_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual unsigned v6();
    virtual unsigned v7();
    virtual unsigned v8();
};
struct C_e5bf70_1 {
    char _0[0x6a0];
    C_e5bf70_0* m6a0;
};
struct C_e5bf70_3 {
};
struct C_e5bf70_4 {
};
struct C_e5bf70_5 {
};
struct C_e5bf70_2 {
    char _0[0x80];
    C_e5bf70_3 m80;
    char _81[0x16f];
    C_e5bf70_4 m1f0;
    char _1f1[0xef];
    C_e5bf70_5 m2e0;
    char _2e1[0xef];
    C_e5bf70_1* m3d0;
    Owner* m3d8;
    unsigned char m3e0;
    unsigned char m3e1;
};
void sub_00546c0(void*) noexcept;
void sub_0e5c180(void*);
void sub_0f360f0(void*);
void sub_0f36210(void*);
LOCAL void f_e5bf70(C_e5bf70_2* x0) {
    C_e5bf70_0* x0_10;
    C_e5bf70_0* x0_12;
    C_e5bf70_0* x0_15;
    C_e5bf70_0* x0_17;
    Owner* x0_2;
    C_e5bf70_0* x0_20;
    C_e5bf70_0* x0_22;
    C_e5bf70_0* x0_4;
    C_e5bf70_0* x0_6;
    Owner* x19_1;
    C_e5bf70_1* x21_1;
    unsigned x8_13;
    unsigned x8_2;
    auto cw_ = [&]() INLINE {
        sub_00546c0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    sub_0e5c180(&x0->m80);
    x0_2 = x0->m3d8;
    if (!x0_2) {
        goto lock1z;
    }
n1:;
    x19_1 = x0_2->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x21_1 = x0->m3d0;
    goto n2;
lock1o:;
    x21_1 = nullptr;
n2:;
    if (!isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        goto Le5c03c;
    }
Le5bfe0:;
    x8_2 = x0->m3e0;
    if (x8_2 == 2) {
        goto Le5c054;
    }
n5:;
    if (x8_2 != 1) {
        goto Le5c094;
    }
n6:;
    x0_4 = x21_1->m6a0;
    if (!x0_4 || !(x0_4->v6() >> 0 & 1)) {
        goto Le5c094;
    }
n8:;
    x0_6 = x21_1->m6a0;
    if (!x0_6 || !(x0_6->v8() >> 0 & 1)) {
        goto Le5c094;
    }
n10:;
    x0->m3e0 = 2;
    cw.on = true;
    sub_0f360f0(&x0->m1f0);
    cw.on = false;
    goto Le5c094;
    x19_1 = nullptr;
Le5c03c:;
    sub_00546c0(x19_1);
    return;
Le5c054:;
    x0_10 = x21_1->m6a0;
    if (!x0_10) {
        goto Le5c084;
    }
n11:;
    if (x0_10->v6() >> 0 & 1) {
        goto Le5c094;
    }
n12:;
    x0_12 = x21_1->m6a0;
    if (x0_12 && x0_12->v8() >> 0 & 1) {
        goto Le5c094;
    }
Le5c084:;
    x0->m3e0 = 3;
    cw.on = true;
    sub_0f36210(&x0->m1f0);
    cw.on = false;
Le5c094:;
    x8_13 = x0->m3e1;
    if (x8_13 == 2) {
        goto Le5c0ec;
    }
n15:;
    if (x8_13 != 1) {
        goto Le5c03c;
    }
n16:;
    x0_15 = x21_1->m6a0;
    if (!x0_15 || !(x0_15->v5() >> 0 & 1)) {
        goto Le5c03c;
    }
n18:;
    x0_17 = x21_1->m6a0;
    if (!x0_17 || !(x0_17->v7() >> 0 & 1)) {
        goto Le5c03c;
    }
n20:;
    x0->m3e1 = 2;
    cw.on = true;
    sub_0f360f0(&x0->m2e0);
    cw.on = false;
    goto Le5c03c;
Le5c0ec:;
    x0_20 = x21_1->m6a0;
    if (!x0_20) {
        goto Le5c11c;
    }
n21:;
    if (x0_20->v5() >> 0 & 1) {
        goto Le5c03c;
    }
n22:;
    x0_22 = x21_1->m6a0;
    if (x0_22 && x0_22->v7() >> 0 & 1) {
        goto Le5c03c;
    }
Le5c11c:;
    x0->m3e1 = 3;
    cw.on = true;
    sub_0f36210(&x0->m2e0);
    cw.on = false;
    goto Le5c03c;
}
}

namespace at_e5c410 {
struct C_e5c410;
struct C_e5c410_1;
struct C_e5c410_2;
struct C_e5c410 {
    void f_e5c410();
    char _0[0x1d0];
    C_e5c410_1* m1d0;
    char _1d8[0x10];
    C_e5c410_2* m1e8;
};
struct C_e5c410_1 {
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
    virtual void v24(float);
};
struct C_e5c410_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_e5c410::f_e5c410() {
    m1d0->v4(1);
    m1e8->v4(0);
    m1d0->v24(1.0f);
}
}

namespace at_e5c470 {
struct C_e5c470_2;
struct C_e5c470;
struct C_e5c470_1;
struct C_e5c470_2 {
    void sub_0e5c1d0(unsigned);
};
struct C_e5c470 {
    void sub_0e5c7a0();
    void f_e5c470();
    char _0[0x80];
    C_e5c470_2 m80;
    char _81[0x14f];
    C_e5c470_1* m1d0;
};
struct C_e5c470_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e5c470::f_e5c470() {
    C_e5c470_1* x0_1 = m1d0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0e5c7a0();
        m80.sub_0e5c1d0(1);
        return;
    }
}
}

namespace at_e5c4e0 {
struct C_e5c4e0;
struct C_e5c4e0_1;
struct C_e5c4e0_2;
struct C_e5c4e0 {
    void f_e5c4e0();
    char _0[0x1d0];
    C_e5c4e0_1* m1d0;
    char _1d8[0x10];
    C_e5c4e0_2* m1e8;
};
struct C_e5c4e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e5c4e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_e5c4e0::f_e5c4e0() {
    m1d0->v4(0);
    m1e8->v4(1);
    m1e8->v24(1.0f);
}
}

namespace at_e5c540 {
struct C_e5c540;
struct C_e5c540_1;
struct C_e5c540_2;
struct C_e5c540_3;
struct C_e5c540 {
    void f_e5c540();
    char _0[0x1e8];
    C_e5c540_1* m1e8;
};
struct C_e5c540_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    char _24[0x20];
    unsigned char m44;
};
struct C_e5c540_2 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_e5c540_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_e5c540_2 data_1c971c0;
extern C_e5c540_3 data_1cab1d8;
void C_e5c540::f_e5c540() {
    C_e5c540_1* x0_1;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m1e8;
    if (!(x0_1->m44 >> 0 & 1) || x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(20);
}
}

namespace at_e5c610 {
struct C_e5c610_1;
struct C_e5c610;
struct C_e5c610_1 {
    void sub_0e5c1d0(unsigned);
};
struct C_e5c610 {
    void f_e5c610();
    char _0[0x80];
    C_e5c610_1 m80;
};
void C_e5c610::f_e5c610() {
    m80.sub_0e5c1d0(2);
}
}

namespace at_e5c7a0 {
struct C_e5c7a0_1;
struct C_e5c7a0_2;
struct C_e5c7a0;
struct C_e5c7a0_1 {
    void sub_0f36190();
};
struct C_e5c7a0_2 {
    void sub_0f36190();
};
struct C_e5c7a0 {
    void f_e5c7a0();
    char _0[0x1f0];
    C_e5c7a0_1 m1f0;
    char _1f1[0xef];
    C_e5c7a0_2 m2e0;
    char _2e1[0xff];
    unsigned short m3e0;
};
void C_e5c7a0::f_e5c7a0() {
    m1f0.sub_0f36190();
    m2e0.sub_0f36190();
    m3e0 = 257;
}
}

namespace at_e5e260 {
struct C_e5e260_7;
struct C_e5e260_5;
struct C_e5e260_8;
struct C_e5e260_6;
struct C_e5e260_4;
struct C_e5e260;
struct C_e5e260_1;
struct C_e5e260_2;
struct C_e5e260_3;
struct C_e5e260_7 {
    void sub_0e5ada0();
    void* m0;
};
struct C_e5e260_5 {
    void sub_0e5ada0();
    void* m0;
};
struct C_e5e260_8 {
};
struct C_e5e260_6 {
};
struct C_e5e260_4 {
};
struct C_e5e260 {
    void sub_0e5ada0();
    void f_e5e260();
    void* m0;
    char _8[0x88];
    void* m90;
    char _98[0x8];
    C_e5e260_4 ma0;
    char _a1[0x1f];
    C_e5e260_3* mc0;
    char _c8[0xd0];
    Owner* m198;
    char _1a0[0x10];
    Owner* m1b0;
    char _1b8[0x18];
    C_e5e260_5 m1d0;
    char _1d8[0x88];
    void* m260;
    char _268[0x8];
    C_e5e260_6 m270;
    char _271[0x1f];
    C_e5e260_2* m290;
    char _298[0xd0];
    Owner* m368;
    char _370[0x10];
    Owner* m380;
    char _388[0x18];
    C_e5e260_7 m3a0;
    char _3a8[0x88];
    void* m430;
    char _438[0x8];
    C_e5e260_8 m440;
    char _441[0x1f];
    C_e5e260_1* m460;
    char _468[0xd0];
    Owner* m538;
    char _540[0x10];
    Owner* m550;
};
struct C_e5e260_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e5e260_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e5e260_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c2e490;
void C_e5e260::f_e5e260() {
    Owner* x20_1 = m550;
    m3a0.m0 = &data_1c2e490;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x21_1 = m538;
    if (x21_1) {
        x21_1->__release_shared();
    }
    C_e5e260_1* x0_1p = m460;
    m430 = &data_1b52ef0;
    if ((void*)&m440 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m3a0.sub_0e5ada0();
    Owner* x20_3 = m380;
    m1d0.m0 = &data_1c2e490;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x21_2 = m368;
    if (x21_2) {
        x21_2->__release_shared();
    }
    C_e5e260_2* x0_3p = m290;
    m260 = &data_1b52ef0;
    if ((void*)&m270 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    m1d0.sub_0e5ada0();
    Owner* x20_5 = m1b0;
    m0 = &data_1c2e490;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m198;
    if (x20_6) {
        x20_6->__release_shared();
    }
    C_e5e260_3* x0_5p = mc0;
    m90 = &data_1b52ef0;
    if ((void*)&ma0 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_0e5ada0();
}
}

namespace at_e5e770 {
struct C_e5e770_15;
struct C_e5e770_14;
struct C_e5e770_13;
struct C_e5e770_12;
struct C_e5e770_1;
struct C_e5e770_11;
struct C_e5e770_2;
struct C_e5e770_10;
struct C_e5e770_9;
struct C_e5e770_3;
struct C_e5e770_8;
struct C_e5e770_7;
struct C_e5e770_6;
struct C_e5e770_5;
struct C_e5e770;
struct C_e5e770_4;
struct C_e5e770_15 {
    void sub_111f2b0();
    void* m0;
};
struct C_e5e770_14 {
    void sub_0e5e140();
};
struct C_e5e770_13 {
    void sub_0e5e260();
};
struct C_e5e770_12 {
    void sub_0f3c770();
};
struct C_e5e770_1 {
    void sub_0e5deb0();
};
struct C_e5e770_11 {
    void sub_0e5deb0();
};
struct C_e5e770_2 {
    void sub_0e5deb0();
};
struct C_e5e770_10 {
    void sub_0e5deb0();
};
struct C_e5e770_9 {
    void sub_0e5deb0();
};
struct C_e5e770_3 {
    void sub_0f3c770();
};
struct C_e5e770_8 {
    void sub_0f3c770();
};
struct C_e5e770_7 {
    void sub_0f3c770();
};
struct C_e5e770_6 {
    void sub_0f3c770();
};
struct C_e5e770_5 {
};
struct C_e5e770 {
    void sub_0e59540();
    void f_e5e770();
    void* m0;
    char _8[0x78];
    void* m80;
    char _88[0x8];
    C_e5e770_5 m90;
    char _91[0x1f];
    C_e5e770_4* mb0;
    char _b8[0x8b0];
    Owner* m968;
    char _970[0x10];
    Owner* m980;
    char _988[0x10];
    Owner* m998;
    char _9a0[0x10];
    Owner* m9b0;
    char _9b8[0x10];
    Owner* m9c8;
    char _9d0[0x10];
    Owner* m9e0;
    char _9e8[0x10];
    Owner* m9f8;
    char _a00[0x10];
    Owner* ma10;
    char _a18[0x10];
    Owner* ma28;
    char _a30[0x10];
    Owner* ma40;
    char _a48[0x10];
    Owner* ma58;
    char _a60[0x10];
    Owner* ma70;
    char _a78[0x10];
    Owner* ma88;
    char _a90[0x10];
    Owner* maa0;
    char _aa8[0x8];
    C_e5e770_3 mab0;
    char _ab1[0x407f];
    C_e5e770_6 m4b30;
    char _4b31[0x407f];
    C_e5e770_7 m8bb0;
    char _8bb1[0x407f];
    C_e5e770_8 mcc30;
    char _cc31[0x407f];
    C_e5e770_2 m10cb0;
    char _10cb1[0x167];
    C_e5e770_9 m10e18;
    char _10e19[0x167];
    C_e5e770_10 m10f80;
    char _10f81[0x167];
    C_e5e770_1 m110e8;
    char _110e9[0x167];
    C_e5e770_11 m11250;
    char _11251[0x16f];
    C_e5e770_12 m113c0;
    char _113c1[0x407f];
    C_e5e770_13 m15440;
    char _15441[0x58f];
    C_e5e770_14 m159d0;
    char _159d1[0xf17];
    C_e5e770_15 m168e8;
    char _168f0[0x10];
    Owner* m16900;
    char _16908[0x10];
    Owner* m16918;
};
struct C_e5e770_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1bda908;
extern char data_1c274a0;
void C_e5e770::f_e5e770() {
    m0 = &data_1c274a0;
    m168e8.m0 = &data_1bda908;
    Owner* x21_1 = m16918;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = m16900;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m168e8.sub_111f2b0();
    m159d0.sub_0e5e140();
    m15440.sub_0e5e260();
    m113c0.sub_0f3c770();
    C_e5e770_1* x20_2 = &m110e8;
    m11250.sub_0e5deb0();
    x20_2->sub_0e5deb0();
    C_e5e770_2* x20_3 = &m10cb0;
    m10f80.sub_0e5deb0();
    m10e18.sub_0e5deb0();
    x20_3->sub_0e5deb0();
    C_e5e770_3* x20_4 = &mab0;
    mcc30.sub_0f3c770();
    m8bb0.sub_0f3c770();
    m4b30.sub_0f3c770();
    x20_4->sub_0f3c770();
    Owner* x20_5 = maa0;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = ma88;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = ma70;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = ma58;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = ma40;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = ma28;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = ma10;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m9f8;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m9e0;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m9c8;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m9b0;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m998;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m980;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m968;
    if (x20_18) {
        x20_18->__release_shared();
    }
    C_e5e770_4* x0_14p = mb0;
    m80 = &data_1b52ef0;
    if ((void*)&m90 != (void*)x0_14p) {
        if (x0_14p) {
            x0_14p->v5();
        }
    } else {
        x0_14p->v4();
    }
    sub_0e59540();
}
}

}
// family 0x0e51740 _ZN3per9at_e517408f_e51740EPv
// family 0x0e51f10 _ZN3per9at_e51f108C_e51f108f_e51f10EPNS0_10C_e51f10_4E
// family 0x0e52140 _ZN3per9at_e521408C_e521408f_e52140EPNS0_10C_e52140_1E
// family 0x0e52180 _ZN3per9at_e521808f_e52180Emj
// family 0x0e521b0 _ZN3per9at_e521b08f_e521b0EPv
// family 0x0e52240 _ZN3per9at_e522408f_e52240EPv
// family 0x0e522d0 _ZN3per9at_e522d08C_e522d08f_e522d0EPNS0_10C_e522d0_1E
// family 0x0e522f0 _ZN3per9at_e522f08C_e522f08f_e522f0EPNS0_10C_e522f0_1E
// family 0x0e52320 _ZN3per9at_e523208f_e52320EPvPNS0_10C_e52320_4E
// family 0x0e52550 _ZN3per9at_e525508C_e525508f_e52550Ev
// family 0x0e525c0 _ZN3per9at_e525c08C_e525c08f_e525c0Ev
// family 0x0e52a70 _ZN3per9at_e52a708f_e52a70EPvPNS0_10C_e52a70_0E
// family 0x0e52ba0 _ZN3per9at_e52ba08f_e52ba0EPvPNS0_10C_e52ba0_1E
// family 0x0e52c40 _ZN3per9at_e52c408C_e52c408f_e52c40Ev
// family 0x0e531b0 _ZN3per9at_e531b08f_e531b0EPv
// family 0x0e534c0 _ZN3per9at_e534c08C_e534c08f_e534c0Ev
// family 0x0e53530 _ZN3per9at_e535308C_e535308f_e53530Ev
// family 0x0e53870 _ZN3per9at_e538708C_e538708f_e53870EPNS0_10C_e53870_1E
// family 0x0e53db0 _ZN3per9at_e53db08C_e53db08f_e53db0Ev
// family 0x0e53f20 _ZN3per9at_e53f208C_e53f208f_e53f20Ev
// family 0x0e54010 _ZN3per9at_e540108C_e540108f_e54010Ev
// family 0x0e54b10 _ZN3per9at_e54b108C_e54b108f_e54b10Ev
// family 0x0e54c20 _ZN3per9at_e54c208C_e54c208f_e54c20Ev
// family 0x0e54d30 _ZN3per9at_e54d308C_e54d308f_e54d30Ev
// family 0x0e55360 _ZN3per9at_e553608C_e553608f_e55360Ev
// family 0x0e55700 _ZN3per9at_e557008C_e557008f_e55700Ev
// family 0x0e55970 _ZN3per9at_e559708C_e559708f_e55970EPvS2_
// family 0x0e55af0 _ZN3per9at_e55af08f_e55af0EPvS1_
// family 0x0e55b60 _ZN3per9at_e55b608C_e55b608f_e55b60Ev
// family 0x0e55e00 _ZN3per9at_e55e008C_e55e008f_e55e00Ev
// family 0x0e55e20 _ZN3per9at_e55e208f_e55e20EPvPNS0_10C_e55e20_0E
// family 0x0e55ff0 _ZN3per9at_e55ff08C_e55ff08f_e55ff0Ev
// family 0x0e562b0 _ZN3per9at_e562b08C_e562b08f_e562b0Ev
// family 0x0e565c0 _ZN3per9at_e565c08f_e565c0Ev
// family 0x0e56e10 _ZN3per9at_e56e108C_e56e108f_e56e10EPvPNS0_10C_e56e10_3ES2_S2_
// family 0x0e56ee0 _ZN3per9at_e56ee08C_e56ee08f_e56ee0EPvPNS0_10C_e56ee0_3ES2_
// family 0x0e56fa0 _ZN3per9at_e56fa08C_e56fa08f_e56fa0EPvPNS0_10C_e56fa0_3E
// family 0x0e570f0 _ZN3per9at_e570f08f_e570f0Ev
// family 0x0e57b90 _ZN3per9at_e57b908C_e57b908f_e57b90EPNS0_10C_e57b90_2E
// family 0x0e57c10 _ZN3per9at_e57c108C_e57c108f_e57c10Ev
// family 0x0e57c70 _ZN3per9at_e57c708C_e57c708f_e57c70Ev
// family 0x0e57cd0 _ZN3per9at_e57cd08C_e57cd08f_e57cd0Ev
// family 0x0e57df0 _ZN3per9at_e57df08C_e57df08f_e57df0Ev
// family 0x0e57f10 _ZN3per9at_e57f108f_e57f10Ev
// family 0x0e57fb0 _ZN3per9at_e57fb08f_e57fb0Ev
// family 0x0e58050 _ZN3per9at_e580508f_e58050Ev
// family 0x0e58570 _ZN3per9at_e585708C_e585708f_e58570EPNS0_10C_e58570_2E
// family 0x0e585e0 _ZN3per9at_e585e08C_e585e08f_e585e0Ev
// family 0x0e58640 _ZN3per9at_e586408C_e586408f_e58640Ev
// family 0x0e586a0 _ZN3per9at_e586a08C_e586a08f_e586a0Ev
// family 0x0e587b0 _ZN3per9at_e587b08C_e587b08f_e587b0Ev
// family 0x0e589c0 _ZN3per9at_e589c08f_e589c0EPNS0_10C_e589c0_2EPvS3_S3_S3_
// family 0x0e58e70 _ZN3per9at_e58e708C_e58e708f_e58e70EPvPNS0_10C_e58e70_3ES2_
// family 0x0e58f30 _ZN3per9at_e58f308C_e58f308f_e58f30EPvPNS0_10C_e58f30_3E
// family 0x0e598a0 _ZN3per9at_e598a08C_e598a08f_e598a0Ev
// family 0x0e598e0 _ZN3per9at_e598e08C_e598e08f_e598e0Ev
// family 0x0e5a490 _ZN3per9at_e5a4908C_e5a4908f_e5a490EPNS0_10C_e5a490_5E
// family 0x0e5a8c0 _ZN3per9at_e5a8c08C_e5a8c08f_e5a8c0EPNS0_10C_e5a8c0_3E
// family 0x0e5ada0 _ZN3per9at_e5ada08f_e5ada0EPNS0_10C_e5ada0_1E
// family 0x0e5b050 _ZN3per9at_e5b0508C_e5b0508f_e5b050Ev
// family 0x0e5bf70 _ZN3per9at_e5bf708f_e5bf70EPNS0_10C_e5bf70_2E
// family 0x0e5c410 _ZN3per9at_e5c4108C_e5c4108f_e5c410Ev
// family 0x0e5c470 _ZN3per9at_e5c4708C_e5c4708f_e5c470Ev
// family 0x0e5c4e0 _ZN3per9at_e5c4e08C_e5c4e08f_e5c4e0Ev
// family 0x0e5c540 _ZN3per9at_e5c5408C_e5c5408f_e5c540Ev
// family 0x0e5c610 _ZN3per9at_e5c6108C_e5c6108f_e5c610Ev
// family 0x0e5c7a0 _ZN3per9at_e5c7a08C_e5c7a08f_e5c7a0Ev
// family 0x0e5e260 _ZN3per9at_e5e2608C_e5e2608f_e5e260Ev
// family 0x0e5e770 _ZN3per9at_e5e7708C_e5e7708f_e5e770Ev
