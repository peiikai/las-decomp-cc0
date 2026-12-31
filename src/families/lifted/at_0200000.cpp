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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_200100 {
struct C_200100_4;
struct C_200100_3;
struct C_200100;
struct C_200100_1;
struct C_200100_5;
struct C_200100_2;
struct C_200100_4 {
    void sub_0207740(void*);
};
struct C_200100_3 {
    void sub_01fc0c0(unsigned);
};
struct C_200100 {
    void f_200100();
    char _0[0x80];
    C_200100_2* m80;
    char _88[0xf68];
    C_200100_3 mff0;
    char _ff1[0x69f];
    C_200100_1* m1690;
    char _1698[0x1a8];
    unsigned char m1840;
    char _1841[0x7];
    C_200100_4 m1848;
};
struct C_200100_1 {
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
    virtual void v24();
    virtual float v25();
};
struct C_200100_5 {
};
struct C_200100_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_200100_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_200100::f_200100() {
    void* x8_8;
    if (m1840 == 0) {
        C_200100_1* x0_4 = m1690;
        if (x0_4->v25() >= 29.0f) {
            C_200100_2* x20_1 = m80;
            if (x20_1) {
                if (x20_1->me0 != 0) {
                    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
                }
                x8_8 = &x20_1->mb0;
            } else {
                x8_8 = &data_1cc6e10;
            }
            m1848.sub_0207740(((char*)x8_8 + 16));
            m1840 = 1;
        }
    }
    C_200100_1* x0_1 = m1690;
    if (x0_1->v23(0) >> 0 & 1) {
        mff0.sub_01fc0c0(9);
        return;
    }
}
}

namespace at_2004c0 {
struct C_2004c0;
struct C_2004c0_1;
struct C_2004c0_2;
struct C_2004c0_3;
struct C_2004c0 {
    void f_2004c0();
    char _0[0x1650];
    float m1650;
    float m1654;
    char _1658[0x38];
    C_2004c0_1* m1690;
    char _1698[0x88];
    void* m1720;
    Owner* m1728;
    char _1730[0x100];
    Wide m1830;
};
struct C_2004c0_1 {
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
};
struct C_2004c0_2 {
    void* m0;
    Owner* m8;
};
struct C_2004c0_3 {
    float m0;
};
extern C_2004c0_3 data_1cc6e80;
void C_2004c0::f_2004c0() {
    float s0_3;
    C_2004c0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_2004c0_2 fr0;
    x0_1 = m1690;
    fr0.m0 = m1720;
    x8_2 = m1728;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    s0_3 = data_1cc6e80.m0 * 3.0f;
    m1650 = s0_3;
    m1654 = s0_3;
    put16(m1830, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_2005e0 {
struct C_2005e0_1;
struct C_2005e0;
struct C_2005e0_2;
struct C_2005e0_1 {
    void sub_01fc0c0(unsigned);
};
struct C_2005e0 {
    void f_2005e0();
    char _0[0xff0];
    C_2005e0_1 mff0;
    char _ff1[0x69f];
    C_2005e0_2* m1690;
    char _1698[0x2c7];
    unsigned char m195f;
};
struct C_2005e0_2 {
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
void C_2005e0::f_2005e0() {
    if (m1690->v23(0) >> 0 & 1) {
        if (m195f == 3) {
            mff0.sub_01fc0c0(1);
            return;
        }
        mff0.sub_01fc0c0(8);
        return;
    }
}
}

namespace at_200640 {
struct C_200640;
struct C_200640_1;
struct C_200640_2;
struct C_200640 {
    void f_200640(unsigned p1);
    char _0[0x1664];
    unsigned m1664;
    char _1668[0x28];
    C_200640_1* m1690;
    char _1698[0xf8];
    void* m1790;
    Owner* m1798;
    char _17a0[0x1be];
    unsigned char m195e;
};
struct C_200640_1 {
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
};
struct C_200640_2 {
    void* m0;
    Owner* m8;
};
void C_200640::f_200640(unsigned p1) {
    C_200640_1* x0_1;
    Owner* x20_1;
    Owner* x8_4;
    C_200640_2 fr0;
    m195e = ((p1 & 255) != 8 ? p1 : 1);
    x0_1 = m1690;
    fr0.m0 = m1790;
    x8_4 = m1798;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1664 = 357913920;
}
}

namespace at_200750 {
struct C_200750_1;
struct C_200750;
struct C_200750_2;
struct C_200750_1 {
    void sub_01fc0c0(unsigned);
};
struct C_200750 {
    void f_200750();
    char _0[0xff0];
    C_200750_1 mff0;
    char _ff1[0x69f];
    C_200750_2* m1690;
    char _1698[0x2c6];
    unsigned char m195e;
};
struct C_200750_2 {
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
void C_200750::f_200750() {
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_01fc0c0(m195e);
        return;
    }
}
}

namespace at_2007a0 {
struct C_2007a0 {
    void f_2007a0();
    char _0[0x1664];
    unsigned m1664;
};
void C_2007a0::f_2007a0() {
    m1664 = 238609280;
}
}

namespace at_2007b0 {
struct C_2007b0;
struct C_2007b0_1;
struct C_2007b0_2;
struct C_2007b0_3;
struct C_2007b0_4;
struct C_2007b0 {
    void f_2007b0();
    char _0[0x1960];
    C_2007b0_2* m1960;
};
struct C_2007b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2007b0_2 {
    void sub_01f6d30(void*, void*, unsigned);
};
struct C_2007b0_3 {
    void* m0;
    unsigned long m8;
};
struct C_2007b0_4 {
    void* m0;
    C_2007b0* m8;
    char _10[0x10];
    C_2007b0_1* m20;
    char _28[0x8];
};
extern char data_16b642a;
extern char data_1b6a008;
void C_2007b0::f_2007b0() {
    C_2007b0_1* x0_2p;
    C_2007b0_2* x8_1;
    C_2007b0_3 fr30;
    C_2007b0_4 fr0;
    x8_1 = m1960;
    fr30.m0 = &data_16b642a;
    fr30.m8 = 8;
    fr0.m0 = &data_1b6a008;
    fr0.m8 = this;
    fr0.m20 = (C_2007b0_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_2007b0_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x8_1->sub_01f6d30(&fr30, &fr0, 0);
    c4.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_2008c0 {
struct C_2008c0_0;
struct C_2008c0_1;
struct C_2008c0_2;
struct C_2008c0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_2008c0_1* m20;
    char _28[0x8];
};
struct C_2008c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2008c0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1b69fc0;
void f_2008c0(void* x0, C_2008c0_2* x1) {
    C_2008c0_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1b69fc0;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_2008c0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_2008c0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_200950 {
struct C_200950;
struct C_200950_1;
struct C_200950 {
    void f_200950(void* x1);
    void* m0;
    Owner* m8;
};
struct C_200950_1 {
    void sub_105c140(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
extern char data_16dac12;
void C_200950::f_200950(void* x1) {
    C_200950_1 fr0;
    fr0.sub_105c140(x1, &data_16dac12, &nn::util::Vector3f::ConstantZero, &nn::util::Quaternion::ConstantIdentity, &nn::util::Vector3f::ConstantOne);
    void* x8_1 = fr0.m0;
    Owner* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x19_1 = m8;
    m0 = x8_1;
    m8 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_201e70 {
struct C_201e70;
struct C_201e70_1;
struct C_201e70 {
    void f_201e70();
    char _0[0x8];
    C_201e70_1* m8;
};
struct C_201e70_1 {
    void sub_01f42d0();
};
LOCAL void C_201e70::f_201e70() {
    C_201e70_1* x0_1 = m8;
    if (x0_1) {
        x0_1 = (C_201e70_1*)((Owner*)x0_1)->lock();
    }
    x0_1->sub_01f42d0();
}
}

namespace at_201ff0 {
struct C_201ff0;
struct C_201ff0_1;
struct C_201ff0_2;
struct C_201ff0_3;
struct C_201ff0 {
    void f_201ff0(bool p1);
    C_201ff0_2* m0;
    Owner* m8;
};
struct C_201ff0_1 {
    void sub_01f42d0();
};
struct C_201ff0_2 {
    char _0[0x1680];
    C_201ff0_3* m1680;
};
struct C_201ff0_3 {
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
LOCAL void C_201ff0::f_201ff0(bool p1) {
    C_201ff0_1* x19_1;
    C_201ff0_2* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_201ff0_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        C_201ff0_3* x0_3 = x8_1->m1680;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (!p1 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    x19_1->sub_01f42d0();
}
}

namespace at_207490 {
struct C_207490;
struct C_207490_1;
struct C_207490 {
    unsigned f_207490();
    void* m0;
    C_207490_1* m8;
};
struct C_207490_1 {
    void sub_01f42d0();
};
unsigned C_207490::f_207490() {
    C_207490_1* x0_1;
    unsigned x19_2;
    x0_1 = m8;
    if (!x0_1) {
        goto L2074c0;
    }
n1:;
    x0_1 = (C_207490_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto L2074c0;
    }
n2:;
    x19_2 = (m0 == nullptr);
    goto L2074c4;
L2074c0:;
    x19_2 = 1;
L2074c4:;
    x0_1->sub_01f42d0();
    return x19_2;
}
}

namespace at_2075f0 {
struct C_2075f0;
struct C_2075f0_1;
struct C_2075f0_2;
struct C_2075f0 {
    void f_2075f0(unsigned p1, unsigned p2);
    C_2075f0_2* m0;
    Owner* m8;
};
struct C_2075f0_1 {
    void sub_01f42d0();
};
struct C_2075f0_2 {
    void sub_0207660(unsigned, unsigned);
};
LOCAL void C_2075f0::f_2075f0(unsigned p1, unsigned p2) {
    C_2075f0_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_2075f0_1* x0_2 = (C_2075f0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_2075f0_2* x0_3 = m0;
            if (x0_3) {
                x0_3->sub_0207660(p1, p2);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_01f42d0();
}
}

namespace at_207660 {
struct C_207660_2;
struct C_207660;
struct C_207660_1;
struct C_207660_2 {
};
struct C_207660 {
    void f_207660(unsigned p1, unsigned p2);
    char _0[0xff0];
    C_207660_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
struct C_207660_1 {
    void sub_01fc0c0(unsigned);
};
void C_207660::f_207660(unsigned p1, unsigned p2) {
    C_207660_1* ad0 = (C_207660_1*)&mff0;
    if ((p1 & 255) == 11) {
        if (mffd == 15) {
            return;
        }
        ad0->sub_01fc0c0(15);
        return;
    }
    ad0->sub_01fc0c0(p2);
}
}

namespace at_207730 {
struct C_207730;
struct C_207730_2;
struct C_207730_1;
struct C_207730 {
    void f_207730();
    char _0[0x8];
    C_207730_1* m8;
};
struct C_207730_2 {
    void sub_01fc0c0(unsigned);
};
struct C_207730_1 {
    char _0[0xff0];
    C_207730_2 mff0;
};
void C_207730::f_207730() {
    m8->mff0.sub_01fc0c0(1);
}
}

namespace at_208cd0 {
struct Own;
struct C_208cd0;
struct C_208cd0_1;
struct C_208cd0_2;
struct C_208cd0_3;
struct C_208cd0_4;
struct C_208cd0 {
    void f_208cd0();
    char _0[0x80];
    C_208cd0_4* m80;
    Owner* m88;
    char _90[0x15d0];
    unsigned m1660;
};
struct C_208cd0_1 {
    char _0[0x4b8];
    C_208cd0_2* m4b8;
    Owner* m4c0;
};
struct C_208cd0_2 {
    char _0[0x80];
    C_208cd0_3* m80;
    Owner* m88;
};
struct C_208cd0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    float mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_208cd0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    float mb0;
    char _b4[0x2c];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_208cd0::f_208cd0() {
    C_208cd0_1* x20_1 = (C_208cd0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_208cd0_2* x8_1 = x20_1->m4b8;
    Owner* x22_1 = x20_1->m4c0;
    if (x22_1) {
        x22_1->__add_shared();
    }
    C_208cd0_3* x21_2 = x8_1->m80;
    Owner* x20_2 = x8_1->m88;
    if (x20_2) {
        x20_2->__add_shared();
    }
    if (x22_1) {
        x22_1->__release_shared();
    }
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_2))) {
        if (x21_2->me0 != 0) {
            [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
        }
        C_208cd0_4* x22_3 = m80;
        Owner* x23_1 = m88;
        if (x23_1) {
            x23_1->__add_shared();
        }
        if (x22_3->me0 != 0) {
            [&]() INLINE noexcept { x22_3->sub_0fb63e0(); }();
        }
        if (x23_1) {
            x23_1->__release_shared();
        }
        m1660 = (x21_2->mb0 - x22_3->mb0 >= 0.0f ? 1073741824 : 0xc0000000);
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_209050 {
struct C_209050_0;
struct C_209050_1;
struct C_209050_2;
struct C_209050_3;
struct C_209050_0 {
    unsigned char m0;
    signed char m1;
};
struct C_209050_1 {
    unsigned char m0;
    signed char m1;
};
struct C_209050_2 {
    unsigned char m0;
    signed char m1;
};
struct C_209050_3 {
    unsigned char m0;
    signed char m1;
};
unsigned sub_0208f40(unsigned, void*, void*);
unsigned f_209050(C_209050_0* x0, C_209050_1* x1, C_209050_2* x2, C_209050_3* x3) {
    unsigned x0_1 = sub_0208f40((unsigned)(unsigned long)x0, x1, x2);
    if ((int)x3->m1 > (int)x2->m1) {
        unsigned x8_2 = x2->m0;
        x2->m0 = x3->m0;
        x3->m0 = x8_2;
        unsigned x8_3 = (unsigned char)x2->m1;
        x2->m1 = (unsigned char)x3->m1;
        x3->m1 = x8_3;
        if ((int)x2->m1 > (int)x1->m1) {
            unsigned x8_5 = x1->m0;
            x1->m0 = x2->m0;
            x2->m0 = x8_5;
            unsigned x8_6 = (unsigned char)x1->m1;
            x1->m1 = (unsigned char)x2->m1;
            x2->m1 = x8_6;
            if ((int)x1->m1 > (int)x0->m1) {
                unsigned x8_8 = x0->m0;
                x0->m0 = x1->m0;
                x1->m0 = x8_8;
                unsigned x8_9 = (unsigned char)x0->m1;
                x0_1 = x0_1 + 3;
                x0->m1 = (unsigned char)x1->m1;
                x1->m1 = x8_9;
            } else {
                x0_1 = x0_1 + 2;
            }
        } else {
            x0_1 = x0_1 + 1;
        }
    }
    return x0_1;
}
}

namespace at_209130 {
struct C_209130_0;
struct C_209130_1;
struct C_209130_2;
struct C_209130_3;
struct C_209130_4;
struct C_209130_0 {
    unsigned char m0;
    signed char m1;
};
struct C_209130_1 {
    unsigned char m0;
    signed char m1;
};
struct C_209130_2 {
    unsigned char m0;
    signed char m1;
};
struct C_209130_3 {
    unsigned char m0;
    signed char m1;
};
struct C_209130_4 {
    unsigned char m0;
    signed char m1;
};
unsigned sub_0209050(unsigned, void*, void*, void*);
unsigned f_209130(C_209130_0* x0, C_209130_1* x1, C_209130_2* x2, C_209130_3* x3, C_209130_4* x4) {
    unsigned x0_1 = sub_0209050((unsigned)(unsigned long)x0, x1, x2, x3);
    unsigned x8_1 = (unsigned)x4->m1;
    if ((int)x8_1 > (int)x3->m1) {
        unsigned x8_2 = x3->m0;
        unsigned x9_2 = x4->m0;
        x3->m0 = x9_2;
        x4->m0 = x8_2;
        unsigned x8_3 = (unsigned char)x3->m1;
        unsigned x9_3 = (unsigned char)x4->m1;
        x3->m1 = x9_3;
        x4->m1 = x8_3;
        unsigned x8_4 = (unsigned)x3->m1;
        if ((int)x8_4 > (int)x2->m1) {
            unsigned x8_5 = x2->m0;
            unsigned x9_5 = x3->m0;
            x2->m0 = x9_5;
            x3->m0 = x8_5;
            unsigned x8_6 = (unsigned char)x2->m1;
            unsigned x9_6 = (unsigned char)x3->m1;
            x2->m1 = x9_6;
            x3->m1 = x8_6;
            unsigned x8_7 = (unsigned)x2->m1;
            if ((int)x8_7 > (int)x1->m1) {
                unsigned x8_8 = x1->m0;
                unsigned x9_8 = x2->m0;
                x1->m0 = x9_8;
                x2->m0 = x8_8;
                unsigned x8_9 = (unsigned char)x1->m1;
                unsigned x9_9 = (unsigned char)x2->m1;
                x1->m1 = x9_9;
                x2->m1 = x8_9;
                unsigned x8_10 = (unsigned)x1->m1;
                if ((int)x8_10 > (int)x0->m1) {
                    unsigned x8_11 = x0->m0;
                    unsigned x9_11 = x1->m0;
                    x0->m0 = x9_11;
                    x1->m0 = x8_11;
                    unsigned x8_12 = (unsigned char)x0->m1;
                    x0_1 = x0_1 + 4;
                    x0->m1 = (unsigned char)x1->m1;
                    x1->m1 = x8_12;
                } else {
                    x0_1 = x0_1 + 3;
                }
            } else {
                x0_1 = x0_1 + 2;
            }
        } else {
            x0_1 = x0_1 + 1;
        }
    }
    return x0_1;
}
}

namespace at_209790 {
struct C_209790;
struct C_209790_1;
struct C_209790_2;
struct C_209790 {
    bool f_209790(void* x1);
    C_209790_1* m0;
    Owner* m8;
};
struct C_209790_1 {
    bool sub_01f55c0(void*);
};
struct C_209790_2 {
    void sub_01f42d0() noexcept;
};
bool C_209790::f_209790(void* x1) {
    Owner* x0_1;
    C_209790_1* x0_3;
    bool x0_4;
    C_209790_2* x19_1;
    bool x20_2;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_209790_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_01f42d0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->sub_01f55c0(x1);
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    x19_1->sub_01f42d0();
    return x20_2;
}
}

namespace at_2099e0 {
struct C_2099e0;
struct C_2099e0_1;
struct C_2099e0 {
    unsigned sub_01f5c90(unsigned, unsigned, unsigned);
    void f_2099e0(unsigned long x1, unsigned long x2);
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x712];
    C_2099e0_1* m1710;
};
struct C_2099e0_1 {
    void sub_00e84b0(unsigned, unsigned);
};
void C_2099e0::f_2099e0(unsigned long x1, unsigned long x2) {
    if (sub_01f5c90((unsigned)x1, (unsigned)x2, 0) >> 0 & 1 || mffd != 5) {
        return;
    }
    m1710->sub_00e84b0(0, 0);
}
}

namespace at_209c00 {
struct C_209c00_3;
struct C_209c00;
struct C_209c00_1;
struct C_209c00_2;
struct C_209c00_4;
struct C_209c00_5;
struct C_209c00_6;
struct C_209c00_3 {
    void sub_01fc0c0(unsigned);
};
struct C_209c00 {
    void sub_01f5ad0(void*, void*);
    void sub_0209d50(unsigned);
    void f_209c00(void* x1, C_209c00_6* x2);
    char _0[0x80];
    C_209c00_1* m80;
    char _88[0xf68];
    C_209c00_3 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x65e];
    unsigned m165c;
    unsigned m1660;
    char _1664[0x2c];
    C_209c00_2* m1690;
    char _1698[0xf8];
    void* m1790;
    Owner* m1798;
};
struct C_209c00_1 {
    void sub_0fb73c0(void*);
};
struct C_209c00_2 {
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
};
struct C_209c00_4 {
    V4 m0;
};
struct C_209c00_5 {
    void* m0;
    Owner* m8;
};
struct C_209c00_6 {
    char _0[0x80];
    unsigned m80;
};
V4 sub_07c58a0(unsigned);
void C_209c00::f_209c00(void* x1, C_209c00_6* x2) {
    unsigned x0_1;
    C_209c00_1* x0_2;
    C_209c00_2* x0_5;
    C_209c00_3* x21_1;
    Owner* x21_2;
    Owner* x8_3;
    C_209c00_4 fr10;
    C_209c00_5 fr0;
    sub_01f5ad0(x1, x2);
    switch (mffd) {
    case 8: case 9: goto n1;
    case 13: goto n3;
    default: goto L209c6c;
    }
n1:;
    x0_1 = m1660;
    x21_1 = &mff0;
    m165c = x0_1;
    fr10.m0 = sub_07c58a0(x0_1);
    x0_2 = m80;
    if (!x0_2) {
        goto L209c54;
    }
n2:;
    x0_2->sub_0fb73c0(&fr10);
L209c54:;
    x21_1->sub_01fc0c0(13);
L209c60:;
    sub_0209d50(x2->m80);
L209c6c:;
    return;
n3:;
    x0_5 = m1690;
    fr0.m0 = m1790;
    x8_3 = m1798;
    fr0.m8 = x8_3;
    if (!x8_3) {
        goto L209cb4;
    }
n4:;
    x8_3->__add_shared();
L209cb4:;
    {
    auto c6_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_5->v17(&fr0, 0.0f, 0.0f);
    c6.on = false;
    }
    x21_2 = fr0.m8;
    if (!x21_2) {
        goto L209c60;
    }
n6:;
    x21_2->__release_shared();
    goto L209c60;
}
}

namespace at_209d50 {
struct C_209d50;
struct C_209d50_1;
struct C_209d50_2;
struct C_209d50 {
    void f_209d50(unsigned p1) noexcept;
    char _0[0x80];
    C_209d50_2* m80;
    char _88[0x15d4];
    unsigned m165c;
    unsigned m1660;
};
struct C_209d50_1 {
    char _0[0x10];
    V4 m10;
};
struct C_209d50_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_209d50_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
float lib_atan2f(float, float) __asm__("atan2f");
extern C_209d50_1 data_1cc6e10;
void C_209d50::f_209d50(unsigned p1) noexcept {
    C_209d50_1* x8_2;
    C_209d50_2* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_2 = &x21_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    unsigned t1 = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    unsigned x8_15 = t1 - p1;
    if (((int)(t1 - p1) < 0 ? -x8_15 : x8_15) <= 1073741824) {
        unsigned x9_4 = m1660;
        unsigned x8_17 = m165c;
        unsigned x9_5 = x9_4 - x8_17;
        if (((int)(x9_4 - x8_17) < 0 ? -x9_5 : x9_5) == 0) {
            m1660 = x8_17 + 2147483647;
        }
    }
}
}

namespace at_20a040 {
struct C_20a040;
struct C_20a040_1;
struct C_20a040_2;
struct C_20a040_3;
struct C_20a040_4;
struct C_20a040_5;
struct C_20a040 {
    unsigned long f_20a040(void* x1, C_20a040_4* x2);
    C_20a040_3* m0;
    Owner* m8;
};
struct C_20a040_1 {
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
    virtual float v25();
};
struct C_20a040_2 {
    void sub_01f42d0() noexcept;
};
struct C_20a040_3 {
    unsigned long sub_01f5940(void*, void*);
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x692];
    C_20a040_1* m1690;
};
struct C_20a040_4 {
    char _0[0x20];
    C_20a040_5* m20;
};
struct C_20a040_5 {
    char _0[0xc];
    unsigned char mc;
};
unsigned long C_20a040::f_20a040(void* x1, C_20a040_4* x2) {
    float s0_1;
    Owner* x0_1;
    C_20a040_1* x0_3;
    unsigned long x0_7;
    C_20a040_2* x19_1;
    unsigned long x21_1;
    unsigned long x20_2;
    C_20a040_3* x22_2;
    unsigned x8_1;
    auto cw_ = [&]() INLINE {
        x19_1->sub_01f42d0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto lock2z;
    }
n1:;
    x19_1 = (C_20a040_2*)x0_1->lock();
    goto lock2y;
lock2z:;
    x19_1 = nullptr;
lock2y:;
    if (!x19_1) {
        goto lock2o;
    }
lock2g:;
    x22_2 = m0;
    goto n2;
lock2o:;
    x22_2 = nullptr;
n2:;
    if (!x22_2) {
        goto L20a0c8;
    }
n3:;
    x8_1 = x22_2->mffd;
    if (x8_1 == 6) {
        goto L20a0ec;
    }
n4:;
    if (x8_1 != 5) {
        goto L20a0a8;
    }
n5:;
    x0_3 = x22_2->m1690;
    cw.on = true;
    s0_1 = x0_3->v25();
    cw.on = false;
    if (s0_1 >= 10.0f) {
        goto L20a0ec;
    }
L20a0a8:;
    if (x2->m20->mc != 5) {
        goto L20a0c8;
    }
n7:;
    x20_2 = 0;
    x21_1 = 3;
    goto L20a0d0;
    x19_1 = nullptr;
L20a0c8:;
    x20_2 = 0;
    x21_1 = 1;
L20a0d0:;
    cw.on = true;
    x19_1->sub_01f42d0();
    cw.on = false;
    return x21_1 | x20_2;
L20a0ec:;
    cw.on = true;
    x0_7 = x22_2->sub_01f5940(x1, x2);
    cw.on = false;
    x20_2 = x0_7 & 65280;
    x21_1 = x0_7 & 255;
    goto L20a0d0;
}
}

namespace at_20a5a0 {
struct C_20a5a0;
struct C_20a5a0_1;
struct C_20a5a0_3;
struct C_20a5a0_2;
struct C_20a5a0 {
    void f_20a5a0(void* x1);
    C_20a5a0_2* m0;
    Owner* m8;
};
struct C_20a5a0_1 {
    void sub_01f42d0();
};
struct C_20a5a0_3 {
    void sub_0f9ec50(void*);
};
struct C_20a5a0_2 {
    char _0[0x1880];
    C_20a5a0_3 m1880;
};
LOCAL void C_20a5a0::f_20a5a0(void* x1) {
    C_20a5a0_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_20a5a0_1* x0_2 = (C_20a5a0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_20a5a0_2* x8_1 = m0;
            if (x8_1) {
                x8_1->m1880.sub_0f9ec50(x1);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_01f42d0();
}
}

namespace at_20acd0 {
struct C_20acd0;
struct C_20acd0_1;
struct C_20acd0_2;
struct C_20acd0_3;
struct C_20acd0 {
    void f_20acd0(C_20acd0_3* x1, bool p2);
    C_20acd0_1* m0;
    Owner* m8;
};
struct C_20acd0_1 {
    void sub_020ad40(bool, V4);
};
struct C_20acd0_2 {
    void sub_01f42d0();
};
struct C_20acd0_3 {
    char _0[0x20];
    V4 m20;
};
LOCAL void C_20acd0::f_20acd0(C_20acd0_3* x1, bool p2) {
    C_20acd0_1* x0_3;
    C_20acd0_2* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_20acd0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        x0_3->sub_020ad40(p2, x1->m20);
    }
    x19_1->sub_01f42d0();
}
}

namespace at_20df90 {
struct C_20df90;
struct C_20df90_2;
struct C_20df90_1;
struct C_20df90 {
    void f_20df90();
    C_20df90_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_20df90_2 {
};
struct C_20df90_1 {
    char _0[0x48];
    C_20df90_2 m48;
};
extern C_20df90_1 data_1b6a930;
void C_20df90::f_20df90() {
    m40 = nullptr;
    m0 = &data_1b6a930;
    m8 = &data_1b6a930.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

}
// family 0x0200100 _ZN3per9at_2001008C_2001008f_200100Ev
// family 0x02004c0 _ZN3per9at_2004c08C_2004c08f_2004c0Ev
// family 0x02005e0 _ZN3per9at_2005e08C_2005e08f_2005e0Ev
// family 0x0200640 _ZN3per9at_2006408C_2006408f_200640Ej
// family 0x0200750 _ZN3per9at_2007508C_2007508f_200750Ev
// family 0x02007a0 _ZN3per9at_2007a08C_2007a08f_2007a0Ev
// family 0x02007b0 _ZN3per9at_2007b08C_2007b08f_2007b0Ev
// family 0x02008c0 _ZN3per9at_2008c08f_2008c0EPvPNS0_10C_2008c0_2E
// family 0x0200950 _ZN3per9at_2009508C_2009508f_200950EPv
// family 0x0201e70 _ZN3per9at_201e708C_201e708f_201e70Ev
// family 0x0201ff0 _ZN3per9at_201ff08C_201ff08f_201ff0Eb
// family 0x0207490 _ZN3per9at_2074908C_2074908f_207490Ev
// family 0x02075f0 _ZN3per9at_2075f08C_2075f08f_2075f0Ejj
// family 0x0207660 _ZN3per9at_2076608C_2076608f_207660Ejj
// family 0x0207730 _ZN3per9at_2077308C_2077308f_207730Ev
// family 0x0208cd0 _ZN3per9at_208cd08C_208cd08f_208cd0Ev
// family 0x0209050 _ZN3per9at_2090508f_209050EPNS0_10C_209050_0EPNS0_10C_209050_1EPNS0_10C_209050_2EPNS0_10C_209050_3E
// family 0x0209130 _ZN3per9at_2091308f_209130EPNS0_10C_209130_0EPNS0_10C_209130_1EPNS0_10C_209130_2EPNS0_10C_209130_3EPNS0_10C_209130_4E
// family 0x0209790 _ZN3per9at_2097908C_2097908f_209790EPv
// family 0x02099e0 _ZN3per9at_2099e08C_2099e08f_2099e0Emm
// family 0x0209c00 _ZN3per9at_209c008C_209c008f_209c00EPvPNS0_10C_209c00_6E
// family 0x0209d50 _ZN3per9at_209d508C_209d508f_209d50Ej
// family 0x020a040 _ZN3per9at_20a0408C_20a0408f_20a040EPvPNS0_10C_20a040_4E
// family 0x020a5a0 _ZN3per9at_20a5a08C_20a5a08f_20a5a0EPv
// family 0x020acd0 _ZN3per9at_20acd08C_20acd08f_20acd0EPNS0_10C_20acd0_3Eb
// family 0x020df90 _ZN3per9at_20df908C_20df908f_20df90Ev
