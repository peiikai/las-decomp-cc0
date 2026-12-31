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
struct IMPORT Vector3f { static char ConstantUnitX; };
}}

namespace per {
namespace at_621450 {
struct C_621450;
struct C_621450_1;
struct C_621450 {
    void sub_061f290(unsigned);
    void f_621450();
    char _0[0x12e0];
    C_621450_1* m12e0;
};
struct C_621450_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_621450::f_621450() {
    m12e0->m1c4 = 1;
    sub_061f290(0);
}
}

namespace at_621480 {
struct C_621480_0;
struct C_621480_1;
struct C_621480_0 {
    char _0[0x450];
    V4 m450;
};
struct C_621480_1 {
    char _0[0x15e0];
    unsigned char m15e0;
    char _15e1[0x27];
    C_621480_0* m1608;
    Owner* m1610;
};
void sub_061f290(void*, unsigned);
void sub_06213a0(void*) noexcept;
LOCAL void f_621480(C_621480_1* x0) {
    Owner* x0_1;
    Owner* x20_1;
    C_621480_0* x21_1;
    x0_1 = x0->m1610;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m1608;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        if (x0->m15e0 == 1) {
            x21_1->m450 = vNeg(*(V4*)&nn::util::Vector3f::ConstantUnitX);
        } else {
            put16(*(Wide*)&x21_1->m450, *(Wide*)&nn::util::Vector3f::ConstantUnitX);
        }
    }
    auto cw_ = [&]() INLINE {
        sub_06213a0(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_061f290(x0, 0);
    cw.on = false;
    sub_06213a0(x20_1);
}
}

namespace at_621660 {
struct C_621660_2;
struct C_621660;
struct C_621660_1;
struct C_621660_2 {
    void sub_07c4500(unsigned);
};
struct C_621660 {
    void f_621660(unsigned char p1);
    char _0[0x1384];
    unsigned m1384;
    float m1388;
    char _138c[0x24];
    C_621660_2 m13b0;
    char _13b1[0xc];
    unsigned char m13bd;
    char _13be[0x1c2];
    unsigned char m1580;
    char _1581[0xf];
    unsigned m1590;
    char _1594[0x20];
    unsigned char m15b4;
    char _15b5[0x3];
    unsigned m15b8;
    char _15bc[0x8];
    unsigned char m15c4;
    char _15c5[0x3];
    unsigned m15c8;
    char _15cc[0x10];
    unsigned char m15dc;
    char _15dd[0x4];
    unsigned char m15e1;
};
struct C_621660_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_621660_1 data_1c341f8;
void C_621660::f_621660(unsigned char p1) {
    m1384 = 167026496;
    m1388 = 0.5f;
    unsigned x8_2 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x12_1 = data_1c341f8.mc;
    unsigned x8_3 = x8_2 ^ x8_2 << 11;
    unsigned x8_5 = x8_3 ^ x8_3 >> 8 ^ x12_1;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x12_1;
    data_1c341f8.mc = x8_5 ^ x12_1 >> 19;
    m15e1 = (x8_5 ^ ~(x12_1 >> 19)) & 1;
    if (p1 == 7) {
        if (m15dc == 0 || m15b4 == 0) {
            return;
        }
        m1590 = 0;
        m15b8 = 0;
        if (m13bd == 2) {
            m13b0.sub_07c4500(3);
            return;
        }
        return;
    }
    *(unsigned short*)((char*)this + 5556) = 0;
    m15dc = 0;
    m15b8 = 0;
    m1580 = 5;
    m15c4 = 0;
    m15c8 = 0;
}
}

namespace at_621cd0 {
struct C_621cd0_1;
struct C_621cd0;
struct C_621cd0_1 {
    void sub_061f250(unsigned);
};
struct C_621cd0 {
    unsigned sub_062b7f0();
    void f_621cd0();
    char _0[0xff0];
    C_621cd0_1 mff0;
};
void C_621cd0::f_621cd0() {
    if (sub_062b7f0() >> 0 & 1) {
        return;
    }
    mff0.sub_061f250(4);
}
}

namespace at_624860 {
struct C_624860_0;
struct C_624860_1;
struct C_624860_2;
struct C_624860_3;
struct C_624860_4;
struct C_624860_0 {
    char _0[0x400];
    C_624860_3* m400;
    char _408[0xa8];
    unsigned char m4b0;
};
struct C_624860_1 {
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
struct C_624860_2 {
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
struct C_624860_3 {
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
struct C_624860_4 {
    char _0[0x12f0];
    C_624860_1* m12f0;
    char _12f8[0x8];
    C_624860_2* m1300;
    char _1308[0x300];
    C_624860_0* m1608;
    Owner* m1610;
    char _1618[0x48];
    unsigned char m1660;
};
void sub_06213a0(void*);
LOCAL void f_624860(C_624860_4* x0) {
    Owner* x19_1;
    C_624860_0* x20_2;
    x0->m1660 = 0;
    C_624860_1* x0_1 = x0->m12f0;
    x0_1->v21(0);
    C_624860_2* x0_2 = x0->m1300;
    x0_2->v21(0);
    Owner* x0_3 = x0->m1610;
    if (x0_3) {
        x19_1 = x0_3->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m1608;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        C_624860_3* x0_5 = x20_2->m400;
        x0_5->v21(0);
        x20_2->m4b0 = 1;
    }
    sub_06213a0(x19_1);
}
}

namespace at_629910 {
void sub_0620240();
void sub_06202e0();
unsigned f_629910(void* x0) {
    unsigned x0_1;
    sub_06202e0();
    if (x0) {
        sub_0620240();
        sub_06202e0();
        x0_1 = 1;
    } else {
        x0_1 = 0;
    }
    return x0_1;
}
}

namespace at_629950 {
struct C_629950;
struct C_629950_1;
struct C_629950 {
    void f_629950();
    C_629950_1* m0;
    void* m8;
};
struct C_629950_1 {
    char _0[0x3e3];
    unsigned char m3e3;
    char _3e4[0x14f];
    unsigned char m533;
    char _534[0x19f];
    unsigned char m6d3;
    char _6d4[0x14f];
    unsigned char m823;
    char _824[0x1af];
    unsigned char m9d3;
};
void C_629950::f_629950() {
    C_629950_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m0->m3e3 = 1;
        m0->m533 = 1;
        m0->m6d3 = 1;
        m0->m823 = 1;
        m0->m9d3 = 1;
    }
}
}

namespace at_629d60 {
struct C_629d60_0;
struct C_629d60_1;
struct C_629d60_0 {
    char _0[0x1608];
    void* m1608;
    Owner* m1610;
};
struct C_629d60_1 {
    C_629d60_0* m0;
    Owner* m8;
};
void sub_0617b40(void*) noexcept;
void sub_06213a0(void*) noexcept;
void sub_0c50890(void*);
LOCAL void f_629d60(C_629d60_1* x0) {
    Owner* x0_1;
    Owner* x0_3;
    Owner* x19_1;
    Owner* x20_3;
    C_629d60_0* x21_1;
    void* x21_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        x0_3 = x21_1->m1610;
        if (x0_3) {
            x20_3 = x0_3->lock();
        } else {
            x20_3 = nullptr;
        }
        if (!x20_3) {
            x21_2 = nullptr;
        } else {
            x21_2 = x21_1->m1608;
        }
        if (isAlive(Copy((const void*)x21_2, (Owner*)x20_3))) {
            auto cw_ = [&]() INLINE {
                sub_06213a0(x20_3);
                sub_0617b40(x19_1);
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            sub_0c50890(x21_2);
            cw.on = false;
        }
        sub_06213a0(x20_3);
    }
    sub_0617b40(x19_1);
}
}

namespace at_62b7f0 {
struct C_62b7f0_3;
struct C_62b7f0;
struct C_62b7f0_1;
struct C_62b7f0_2;
struct C_62b7f0_3 {
};
struct C_62b7f0 {
    unsigned f_62b7f0();
    char _0[0x12e0];
    C_62b7f0_2* m12e0;
    char _12e8[0xb8];
    C_62b7f0_3 m13a0;
    char _13a1[0x1c];
    unsigned char m13bd;
    char _13be[0x1f6];
    unsigned char m15b4;
    unsigned char m15b5;
    char _15b6[0x2];
    unsigned m15b8;
    char _15bc[0x8];
    unsigned char m15c4;
    char _15c5[0x3];
    unsigned m15c8;
};
struct C_62b7f0_1 {
    unsigned sub_07c4680();
};
struct C_62b7f0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
    char _1c5[0xc3];
    unsigned char m288;
};
unsigned C_62b7f0::f_62b7f0() {
    C_62b7f0_1* ad0 = (C_62b7f0_1*)&m13a0;
    if (m13bd == 3 && m15b4 != 0 && m12e0->m288 != 0) {
        m15b5 = 1;
        m15b8 = 0;
        m15c4 = 0;
        m15c8 = 0;
    }
    unsigned x0_3 = 1;
    if (!(ad0->sub_07c4680() >> 0 & 1)) {
        m12e0->m1c4 = x0_3;
        x0_3 = 0;
    }
    return x0_3;
}
}

namespace at_62b880 {
struct C_62b880;
struct C_62b880_1;
struct C_62b880_2;
struct C_62b880_3;
struct C_62b880_4;
struct C_62b880 {
    void f_62b880(C_62b880_4* x1) noexcept;
    char _0[0x80];
    C_62b880_3* m80;
    char _88[0x12f4];
    unsigned m137c;
    unsigned m1380;
};
struct C_62b880_1 {
    V4 m0;
};
struct C_62b880_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_62b880_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_62b880_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_62b880_4 {
    V4 m0;
};
extern C_62b880_1 data_1cc6e10;
void C_62b880::f_62b880(C_62b880_4* x1) noexcept {
    C_62b880_1* x8_2;
    unsigned x8_3;
    C_62b880_3* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_2 = &x21_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x1->m0, x8_2->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_62b880_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = frh.m0;
    } else {
        x8_3 = m137c;
    }
    m1380 = x8_3;
}
}

}
// family 0x0621450 _ZN3per9at_6214508C_6214508f_621450Ev
// family 0x0621480 _ZN3per9at_6214808f_621480EPNS0_10C_621480_1E
// family 0x0621660 _ZN3per9at_6216608C_6216608f_621660Eh
// family 0x0621cd0 _ZN3per9at_621cd08C_621cd08f_621cd0Ev
// family 0x0624860 _ZN3per9at_6248608f_624860EPNS0_10C_624860_4E
// family 0x0629910 _ZN3per9at_6299108f_629910EPv
// family 0x0629950 _ZN3per9at_6299508C_6299508f_629950Ev
// family 0x0629d60 _ZN3per9at_629d608f_629d60EPNS0_10C_629d60_1E
// family 0x062b7f0 _ZN3per9at_62b7f08C_62b7f08f_62b7f0Ev
// family 0x062b880 _ZN3per9at_62b8808C_62b8808f_62b880EPNS0_10C_62b880_4E
