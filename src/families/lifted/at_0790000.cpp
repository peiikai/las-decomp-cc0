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
#include "actor/random.h"

namespace per {
namespace at_790100 {
struct C_790100;
struct C_790100_1;
struct C_790100_2;
struct C_790100_3;
struct C_790100 {
    void sub_0793380(unsigned, float) noexcept;
    void f_790100() noexcept;
    char _0[0x1550];
    C_790100_1* m1550;
    char _1558[0x48];
    C_790100_2* m15a0;
    char _15a8[0x5c];
    unsigned m1604;
    float m1608;
    char _160c[0x54];
    C_790100_3* m1660;
    char _1668[0x1e8];
    unsigned char m1850;
    char _1851[0x33];
    unsigned short m1884;
    char _1886[0x2];
    unsigned m1888;
    char _188c[0x8];
    unsigned char m1894;
    char _1895[0x3];
    unsigned m1898;
    char _189c[0x10];
    unsigned char m18ac;
};
struct C_790100_1 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x180];
    unsigned char m1c4;
};
struct C_790100_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_790100_3 {
    char _0[0x20];
    float m20;
};
void C_790100::f_790100() noexcept {
    C_790100_1* x0_1 = m1550;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m1550->v21(1);
    m1550->m1c4 = 1;
    m15a0->m58 = 1;
    float s0_1 = m1660->m20;
    m1604 = 0;
    m1608 = 0.5f;
    sub_0793380(0, s0_1);
    m1884 = 0;
    m18ac = 0;
    m1888 = 0;
    m1850 = 5;
    m1894 = 0;
    m1898 = 0;
}
}

namespace at_790310 {
struct C_790310;
struct C_790310_1;
struct C_790310_2;
struct C_790310 {
    void sub_0793200(unsigned) noexcept;
    void f_790310() noexcept;
    char _0[0x80];
    C_790310_2* m80;
    char _88[0x157c];
    unsigned m1604;
    float m1608;
    char _160c[0x14];
    unsigned char m1620;
    char _1621[0x23f];
    unsigned m1860;
    char _1864[0x20];
    unsigned char m1884;
    char _1885[0x3];
    unsigned m1888;
    char _188c[0x20];
    unsigned char m18ac;
    char _18ad[0x3];
    float m18b0;
    char _18b4[0x1];
    unsigned char m18b5;
};
struct C_790310_1 {
    V4 m0;
};
struct C_790310_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_790310_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_790310_1 data_1cc6e10;
void C_790310::f_790310() noexcept {
    C_790310_1* x8_5;
    m1604 = 0;
    m1608 = 0.5f;
    if (m1884 != 0 && m18ac != 0) {
        m1860 = 0;
        m1888 = 0;
    }
    C_790310_2* x20_1 = m80;
    if (!x20_1) {
        x8_5 = &data_1cc6e10;
    } else {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_5 = &x20_1->mb0;
    }
    m18b0 = vGet(x8_5->m0, 1);
    sub_0793200(m18b5);
    m18b5 = 1;
    m1620 = 8;
}
}

namespace at_790580 {
struct C_790580_1;
struct C_790580;
struct C_790580_2;
struct C_790580_1 {
    void sub_078f580(unsigned);
};
struct C_790580 {
    void f_790580();
    char _0[0xff0];
    C_790580_1 mff0;
    char _ff1[0x54f];
    C_790580_2* m1540;
    char _1548[0xd8];
    unsigned char m1620;
};
struct C_790580_2 {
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
void C_790580::f_790580() {
    if (m1620 == 8 || m1540->v23(0) >> 0 & 1) {
        mff0.sub_078f580(0);
        return;
    }
}
}

namespace at_7905e0 {
struct C_7905e0;
struct C_7905e0_1;
struct C_7905e0_2;
struct C_7905e0_3;
struct C_7905e0 {
    void f_7905e0();
    char _0[0x1550];
    C_7905e0_2* m1550;
    char _1558[0x48];
    C_7905e0_3* m15a0;
    char _15a8[0x7a];
    unsigned char m1622;
    char _1623[0x1];
    unsigned m1624;
    unsigned char m1628;
    char _1629[0x3];
    unsigned m162c;
    unsigned char m1630;
    char _1631[0x3];
    unsigned m1634;
    unsigned char m1638;
    char _1639[0x27];
    C_7905e0_1* m1660;
    char _1668[0x24c];
    unsigned char m18b4;
};
struct C_7905e0_1 {
    char _0[0xf4];
    unsigned mf4;
    unsigned mf8;
    unsigned mfc;
};
struct C_7905e0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_7905e0_3 {
    char _0[0x58];
    unsigned char m58;
};
void C_7905e0::f_7905e0() {
    m18b4 = 0;
    C_7905e0_1* x8_2 = m1660;
    unsigned x9_1 = x8_2->mf4;
    unsigned x10_1 = x8_2->mf8;
    unsigned long x8_3 = x8_2->mfc;
    m1622 = 2;
    m1624 = x9_1;
    m1628 = 1;
    m162c = x10_1;
    m1630 = 1;
    m1634 = (unsigned)x8_3;
    m1638 = 1;
    m1550->m1c4 = 0;
    m15a0->m58 = 0;
}
}

namespace at_790950 {
struct C_790950_1;
struct C_790950;
struct C_790950_1 {
    void sub_07c4500(unsigned);
};
struct C_790950 {
    void f_790950();
    char _0[0x1604];
    unsigned m1604;
    float m1608;
    char _160c[0x74];
    C_790950_1 m1680;
    char _1681[0xc];
    unsigned char m168d;
    char _168e[0x1d2];
    unsigned m1860;
    char _1864[0x20];
    unsigned char m1884;
    char _1885[0x3];
    unsigned m1888;
    char _188c[0x20];
    unsigned char m18ac;
};
void C_790950::f_790950() {
    m1604 = 0;
    m1608 = 0.5f;
    if (m1884 == 0) {
        return;
    }
    if (m18ac != 0) {
        m1860 = 0;
        m1888 = 0;
    }
    if (m168d == 2) {
        m1680.sub_07c4500(3);
        return;
    }
}
}

namespace at_7909f0 {
struct C_7909f0;
struct C_7909f0_1;
struct C_7909f0_2;
struct C_7909f0 {
    void sub_0793380(unsigned, float) noexcept;
    void f_7909f0() noexcept;
    char _0[0x80];
    C_7909f0_1* m80;
    Owner* m88;
    char _90[0x1510];
    C_7909f0_2* m15a0;
    char _15a8[0x5c];
    unsigned m1604;
    float m1608;
};
struct C_7909f0_1 {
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
struct C_7909f0_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_7909f0::f_7909f0() noexcept {
    m15a0->m58 = 0;
    C_7909f0_1* x0_1 = m80;
    Owner* x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
        bool x8_4 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_4 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
        x20_1->__release_shared();
    } else {
        bool x8_10 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_10 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
    }
    m1604 = 0;
    m1608 = 0.5f;
    sub_0793380(2, 0.0f);
}
}

namespace at_790af0 {
struct C_790af0_4;
struct C_790af0;
struct C_790af0_1;
struct C_790af0_2;
struct C_790af0_5;
struct C_790af0_3;
struct C_790af0_4 {
    void sub_078f580(unsigned) noexcept;
};
struct C_790af0 {
    void f_790af0() noexcept;
    char _0[0x80];
    C_790af0_3* m80;
    char _88[0xf68];
    C_790af0_4 mff0;
    char _ff1[0x58f];
    C_790af0_2* m1580;
    char _1588[0x84];
    unsigned m160c;
    char _1610[0x50];
    C_790af0_1* m1660;
};
struct C_790af0_1 {
    char _0[0x4];
    float m4;
    float m8;
};
struct C_790af0_2 {
    unsigned sub_00ef8d0(void*, unsigned, unsigned long, V4) noexcept;
};
struct C_790af0_5 {
};
struct C_790af0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_790af0_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_790af0::f_790af0() noexcept {
    void* x1_1;
    C_790af0_1* x8_1 = m1660;
    float s8_1 = x8_1->m8;
    C_790af0_2* x20_1 = m1580;
    C_790af0_3* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
            x8_1 = m1660;
        }
        x1_1 = &x21_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    if ((x20_1->sub_00ef8d0(x1_1, m160c, (long)(s8_1 * 2147483648.0f / 180.0f) & 0xffffffff, vOne(x8_1->m4)) & 255) != 1) {
        return;
    }
    mff0.sub_078f580(2);
}
}

namespace at_790e90 {
struct C_790e90_2;
struct C_790e90;
struct C_790e90_1;
struct C_790e90_2 {
    void sub_078f580(unsigned);
};
struct C_790e90 {
    unsigned sub_0792f00(void*);
    void f_790e90();
    char _0[0xff0];
    C_790e90_2 mff0;
};
struct C_790e90_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16ccb9c;
void C_790e90::f_790e90() {
    C_790e90_1 fr0;
    fr0.m0 = &data_16ccb9c;
    fr0.m8 = 15;
    if (!(sub_0792f00(&fr0) >> 0 & 1)) {
        mff0.sub_078f580(0);
    }
}
}

namespace at_791090 {
struct C_791090_1;
struct C_791090;
struct C_791090_1 {
    void sub_078f580(unsigned);
};
struct C_791090 {
    void f_791090();
    char _0[0xff0];
    C_791090_1 mff0;
};
void C_791090::f_791090() {
    mff0.sub_078f580(8);
}
}

namespace at_791250 {
struct C_791250_2;
struct C_791250;
struct C_791250_1;
struct C_791250_3;
struct C_791250_2 {
    void sub_078f580(unsigned);
};
struct C_791250 {
    unsigned sub_0792f00(void*);
    void f_791250();
    char _0[0xff0];
    C_791250_2 mff0;
    char _ff1[0x55f];
    C_791250_3* m1550;
    char _1558[0x135];
    unsigned char m168d;
    char _168e[0x1f6];
    unsigned char m1884;
};
struct C_791250_1 {
    void* m0;
    void* m8;
};
struct C_791250_3 {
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
extern char data_1703a6c;
void C_791250::f_791250() {
    C_791250_1 fr0;
    if (m168d == 3 && m1884 != 0) {
        m1550->v21(1);
    }
    fr0.m0 = &data_1703a6c;
    fr0.m8 = nullptr;
    if (!(sub_0792f00(&fr0) >> 0 & 1)) {
        mff0.sub_078f580(0);
    }
}
}

namespace at_7912d0 {
struct C_7912d0;
struct C_7912d0_1;
struct C_7912d0 {
    void f_7912d0();
    char _0[0x1550];
    C_7912d0_1* m1550;
};
struct C_7912d0_1 {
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
void C_7912d0::f_7912d0() {
    m1550->v21(1);
}
}

namespace at_7919f0 {
struct Own;
struct C_7919f0;
struct C_7919f0_1;
struct C_7919f0 {
    void f_7919f0(void* x1, void* x2);
    void* m0;
};
struct C_7919f0_1 {
    char _0[0x1622];
    unsigned char m1622;
    char _1623[0x1];
    unsigned m1624;
    unsigned char m1628;
    char _1629[0x3];
    unsigned m162c;
    unsigned char m1630;
    char _1631[0x3];
    unsigned m1634;
    unsigned char m1638;
};
void sub_078a1a0(void*, void*, void*, unsigned);
void C_7919f0::f_7919f0(void* x1, void* x2) {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    C_7919f0_1* x22_2 = (C_7919f0_1*)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        x22_2->m1622 = 1;
        x22_2->m1624 = 0;
        x22_2->m1628 = 1;
        x22_2->m162c = 0;
        x22_2->m1630 = 1;
        x22_2->m1634 = 0;
        x22_2->m1638 = 1;
        sub_078a1a0(x22_2, x1, x2, 0);
    }
}
}

namespace at_793110 {
struct C_793110;
struct C_793110_1;
struct C_793110_2;
struct C_793110_3;
struct C_793110 {
    void f_793110(void* x1);
    char _0[0x1590];
    C_793110_2* m1590;
    void* m1598;
};
struct C_793110_1 {
    void* m0;
    unsigned long m8;
};
struct C_793110_2 {
    char _0[0x58];
    C_793110_3* m58;
};
struct C_793110_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_793110::f_793110(void* x1) {
    C_793110_1 fr0;
    C_793110_2* x8_1 = m1590;
    void* x21_1 = m1598;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        C_793110_2* x20_2 = m1590;
        C_793110_3* x0_1 = x20_2->m58;
        if (x0_1) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x1);
            C_793110_3* x0_2 = x20_2->m58;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_2->sub_10d4410(&fr0, x1);
        }
    }
}
}

namespace at_79ae00 {
struct C_79ae00;
struct C_79ae00_1;
struct C_79ae00_2;
struct C_79ae00_3;
struct C_79ae00 {
    void sub_001de40() noexcept;
    void f_79ae00() noexcept;
    char _0[0x1620];
    unsigned m1620;
};
struct C_79ae00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_79ae00_2 {
    char _0[0x4b8];
    C_79ae00_3* m4b8;
    Owner* m4c0;
};
struct C_79ae00_3 {
    char _0[0x1e38];
    C_79ae00_1* m1e38;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_79ae00::f_79ae00() noexcept {
    C_79ae00_1* x0_2;
    unsigned x1_1;
    C_79ae00_2* x20_1;
    Owner* x20_2;
    C_79ae00_3* x21_2;
    bool x22_1;
    if (m1620 != 0) {
        x20_1 = (C_79ae00_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x21_2 = x20_1->m4b8;
        x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__add_shared();
        }
        x22_1 = isAlive((const void*)x21_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x22_1) {
            x0_2 = x21_2->m1e38;
            x1_1 = m1620;
            auto cw_ = [&]() INLINE {
                if (x20_2) {
                    x20_2->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->v5(x1_1);
            cw.on = false;
        }
        m1620 = 0;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_001de40();
}
}

namespace at_79b380 {
struct C_79b380;
struct C_79b380_1;
struct C_79b380 {
    void sub_0fac040();
    void f_79b380();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x14de];
    C_79b380_1* m1580;
    void* m1588;
    char _1590[0x74];
    unsigned char m1604;
};
struct C_79b380_1 {
    void sub_0e3e5d0();
};
void C_79b380::f_79b380() {
    if (ma0 != 29 || m1604 == 0) {
        return;
    }
    C_79b380_1* x8_4 = m1580;
    void* x20_1 = m1588;
    if (isAlive(Copy((const void*)x8_4, (Owner*)x20_1))) {
        m1580->sub_0e3e5d0();
    }
    sub_0fac040();
}
}

namespace at_79b810 {
struct C_79b810_2;
struct C_79b810;
struct C_79b810_1;
struct C_79b810_2 {
    void sub_079c2d0(unsigned);
};
struct C_79b810 {
    void sub_0796400(unsigned, void*, void*);
    void f_79b810(C_79b810_1* x1, void* x2, void* x3);
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0xf4e];
    C_79b810_2 mff0;
};
struct C_79b810_1 {
    unsigned char m0;
};
void C_79b810::f_79b810(C_79b810_1* x1, void* x2, void* x3) {
    sub_0796400((unsigned)(unsigned long)x1, x2, x3);
    if (ma0 != 29 || x1->m0 != 2) {
        return;
    }
    mff0.sub_079c2d0(5);
}
}

namespace at_79d240 {
struct C_79d240;
struct C_79d240_1;
struct C_79d240_2;
struct C_79d240_3;
struct C_79d240_4;
struct C_79d240 {
    void sub_079fe80(unsigned, float);
    void f_79d240();
    char _0[0x1540];
    C_79d240_2* m1540;
    char _1548[0x8];
    C_79d240_3* m1550;
    char _1558[0x8];
    C_79d240_4* m1560;
    char _1568[0x6c];
    unsigned m15d4;
    float m15d8;
    char _15dc[0x20];
    float m15fc;
    unsigned char m1600;
    char _1601[0x3f];
    C_79d240_1* m1640;
    char _1648[0x1e8];
    unsigned char m1830;
    char _1831[0x33];
    unsigned short m1864;
    char _1866[0x2];
    unsigned m1868;
    char _186c[0x8];
    unsigned char m1874;
    char _1875[0x3];
    unsigned m1878;
    char _187c[0x10];
    unsigned char m188c;
};
struct C_79d240_1 {
    char _0[0x20];
    float m20;
    float m24;
};
struct C_79d240_2 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_79d240_3 {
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
struct C_79d240_4 {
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
void C_79d240::f_79d240() {
    m1540->v21(1);
    m1550->v21(1);
    m1560->v21(1);
    m1540->m1c4 = 1;
    float s0_1 = m1640->m20;
    m15d4 = 0;
    m15d8 = 0.5f;
    sub_079fe80(0, s0_1);
    m1864 = 0;
    m188c = 0;
    m1868 = 0;
    m1830 = 5;
    m1874 = 0;
    C_79d240_1* x8_13 = m1640;
    m1878 = 0;
    m15fc = x8_13->m24 * 0.01666666753590107f;
    m1600 = 1;
}
}

namespace at_79d310 {
struct C_79d310_4;
struct C_79d310;
struct C_79d310_1;
struct C_79d310_6;
struct C_79d310_2;
struct C_79d310_3;
struct C_79d310_5;
struct C_79d310_4 {
    void sub_079c2d0(unsigned) noexcept;
};
struct C_79d310 {
    void f_79d310() noexcept;
    char _0[0x80];
    C_79d310_2* m80;
    char _88[0xf68];
    C_79d310_4 mff0;
    char _ff1[0x57f];
    C_79d310_1* m1570;
    char _1578[0x64];
    unsigned m15dc;
    char _15e0[0x1c];
    float m15fc;
    char _1600[0x40];
    C_79d310_3* m1640;
};
struct C_79d310_1 {
    unsigned sub_00ef8d0(void*, unsigned, unsigned long, float) noexcept;
    char _0[0x160];
    C_79d310_5* m160;
    char _168[0x120];
    float m288;
    char _28c[0x4];
    float m290;
};
struct C_79d310_6 {
};
struct C_79d310_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_79d310_6 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_79d310_3 {
    char _0[0x4];
    float m4;
    float m8;
};
struct C_79d310_5 {
    char _0[0x4];
    float m4;
};
extern char data_1cc6e10;
void C_79d310::f_79d310() noexcept {
    float s0_6;
    float s0_7;
    float s8_1;
    void* x1_1;
    C_79d310_1* x20_1;
    C_79d310_2* x21_1;
    C_79d310_3* x8_1;
    C_79d310_1* x8_3;
    if (m15fc <= 0.0f) {
        x8_1 = m1640;
        s8_1 = x8_1->m8;
        x20_1 = m1570;
        x21_1 = m80;
        if (x21_1) {
            if (x21_1->me0 != 0) {
                x21_1->sub_0fb63e0();
                x8_1 = m1640;
            }
            x1_1 = &x21_1->mb0;
        } else {
            x1_1 = &data_1cc6e10;
        }
        if ((x20_1->sub_00ef8d0(x1_1, m15dc, (long)(s8_1 * 2147483648.0f / 180.0f) & 0xffffffff, x8_1->m4) & 255) != 1) {
            mff0.sub_079c2d0(3);
            return;
        }
        x8_3 = m1570;
        s0_6 = x8_3->m160->m4;
        auto v_30_ = x8_3->m290;
        s0_7 = s0_6 * s0_6;
        if (v_30_ <= s0_7 || !(x8_3->m288 > s0_7)) {
            if (randomNext() % 5 >= 2) {
                mff0.sub_079c2d0(1);
                return;
            }
            mff0.sub_079c2d0(2);
            return;
        }
        mff0.sub_079c2d0(3);
        return;
    }
}
}

namespace at_79d470 {
struct C_79d470;
struct C_79d470_1;
struct C_79d470_2;
struct C_79d470_3;
struct C_79d470 {
    unsigned sub_079fe80(unsigned, float);
    void f_79d470();
    char _0[0x1530];
    C_79d470_3* m1530;
    char _1538[0x9c];
    float m15d4;
    float m15d8;
    char _15dc[0x20];
    float m15fc;
    unsigned char m1600;
    char _1601[0x3f];
    C_79d470_1* m1640;
};
struct C_79d470_1 {
    char _0[0x28];
    float m28;
    float m2c;
};
struct C_79d470_2 {
    float m0;
};
struct C_79d470_3 {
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
    virtual float v26();
};
extern C_79d470_2 data_1cc6e7c;
void C_79d470::f_79d470() {
    float s0_3;
    C_79d470_1* x8_1 = m1640;
    float s0_1 = x8_1->m28;
    float s1_1 = x8_1->m2c;
    float s2_1 = data_1cc6e7c.m0;
    m15d8 = 0.5f;
    m15d4 = s1_1 / s2_1;
    if (sub_079fe80(1, s0_1) >> 0 & 1) {
        s0_3 = m1530->v26() * 0.01666666753590107f;
    } else {
        s0_3 = 0.0f;
    }
    m15fc = s0_3;
    m1600 = 1;
}
}

namespace at_79d4f0 {
struct C_79d4f0_1;
struct C_79d4f0;
struct C_79d4f0_1 {
    void sub_079c2d0(unsigned);
};
struct C_79d4f0 {
    void sub_079fcc0();
    void f_79d4f0();
    char _0[0xff0];
    C_79d4f0_1 mff0;
    char _ff1[0x60b];
    float m15fc;
};
void C_79d4f0::f_79d4f0() {
    if (!(m15fc <= 0.0f)) {
        sub_079fcc0();
        return;
    }
    mff0.sub_079c2d0(0);
}
}

namespace at_79d510 {
struct C_79d510;
struct C_79d510_1;
struct C_79d510_2;
struct C_79d510 {
    void sub_079fe00(unsigned) noexcept;
    void f_79d510() noexcept;
    char _0[0x80];
    C_79d510_2* m80;
    char _88[0x154c];
    unsigned m15d4;
    float m15d8;
    char _15dc[0x14];
    unsigned char m15f0;
    char _15f1[0x24f];
    unsigned m1840;
    char _1844[0x20];
    unsigned char m1864;
    char _1865[0x3];
    unsigned m1868;
    char _186c[0x20];
    unsigned char m188c;
    char _188d[0x3];
    float m1890;
};
struct C_79d510_1 {
    V4 m0;
};
struct C_79d510_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_79d510_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_79d510_1 data_1cc6e10;
void C_79d510::f_79d510() noexcept {
    C_79d510_1* x8_5;
    m15d4 = 0;
    m15d8 = 0.5f;
    if (m1864 != 0 && m188c != 0) {
        m1840 = 0;
        m1868 = 0;
    }
    C_79d510_2* x20_1 = m80;
    if (!x20_1) {
        x8_5 = &data_1cc6e10;
    } else {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_5 = &x20_1->mb0;
    }
    m1890 = vGet(x8_5->m0, 1);
    sub_079fe00(1);
    m15f0 = 7;
}
}

namespace at_79d680 {
struct C_79d680;
struct C_79d680_1;
struct C_79d680_2;
struct C_79d680_3;
struct C_79d680 {
    bool sub_079fe80(unsigned, float);
    void f_79d680();
    char _0[0x1530];
    C_79d680_2* m1530;
    char _1538[0x9c];
    float m15d4;
    float m15d8;
    char _15dc[0x4];
    unsigned m15e0;
    char _15e4[0x18];
    float m15fc;
    unsigned char m1600;
    char _1601[0x3f];
    C_79d680_1* m1640;
};
struct C_79d680_1 {
    char _0[0x28];
    float m28;
    float m2c;
};
struct C_79d680_2 {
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
    virtual float v26();
};
struct C_79d680_3 {
    float m0;
};
extern C_79d680_3 data_1cc6e7c;
void C_79d680::f_79d680() {
    float s0_6;
    m15e0 = (unsigned)(long)((float)(int)(randomNext() % 18) * 20.0f * 2147483648.0f / 180.0f);
    C_79d680_1* x8_6 = m1640;
    float s0_4 = x8_6->m28;
    float s1_4 = x8_6->m2c;
    float s2_1 = data_1cc6e7c.m0;
    m15d8 = 0.5f;
    m15d4 = s1_4 / s2_1;
    if (sub_079fe80(1, s0_4)) {
        C_79d680_2* x0_2 = m1530;
        s0_6 = x0_2->v26() * 0.01666666753590107f;
    } else {
        s0_6 = 0.0f;
    }
    m15fc = s0_6;
    m1600 = 1;
}
}

namespace at_79d770 {
struct C_79d770_1;
struct C_79d770;
struct C_79d770_1 {
    void sub_079c2d0(unsigned);
};
struct C_79d770 {
    void f_79d770();
    char _0[0xff0];
    C_79d770_1 mff0;
    char _ff1[0x60b];
    float m15fc;
};
void C_79d770::f_79d770() {
    if (!(m15fc <= 0.0f)) {
        return;
    }
    mff0.sub_079c2d0(0);
}
}

namespace at_79d790 {
struct C_79d790;
struct C_79d790_1;
struct C_79d790_2;
struct C_79d790_3;
struct C_79d790 {
    void sub_079fe00(unsigned) noexcept;
    void f_79d790() noexcept;
    char _0[0x80];
    C_79d790_3* m80;
    char _88[0x1568];
    unsigned char m15f0;
    char _15f1[0x3];
    unsigned m15f4;
    unsigned char m15f8;
    char _15f9[0x3];
    unsigned m15fc;
    unsigned char m1600;
    char _1601[0x3f];
    C_79d790_2* m1640;
    char _1648[0x248];
    float m1890;
};
struct C_79d790_1 {
    V4 m0;
};
struct C_79d790_2 {
    char _0[0x54];
    unsigned m54;
    unsigned m58;
};
struct C_79d790_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_79d790_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_79d790_1 data_1cc6e10;
void C_79d790::f_79d790() noexcept {
    C_79d790_1* x8_5;
    C_79d790_2* x8_1 = m1640;
    m15fc = x8_1->m54;
    m1600 = 1;
    m15f4 = x8_1->m58;
    m15f8 = 1;
    C_79d790_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_5 = &x20_1->mb0;
    } else {
        x8_5 = &data_1cc6e10;
    }
    m1890 = vGet(x8_5->m0, 1);
    sub_079fe00(1);
    m15f0 = 7;
}
}

namespace at_79de70 {
struct C_79de70_1;
struct C_79de70;
struct C_79de70_1 {
    void sub_079c2d0(unsigned);
};
struct C_79de70 {
    void f_79de70();
    char _0[0xff0];
    C_79de70_1 mff0;
    char _ff1[0x613];
    unsigned char m1604;
};
void C_79de70::f_79de70() {
    if (m1604 != 0) {
        return;
    }
    mff0.sub_079c2d0(6);
}
}

namespace at_79e1a0 {
struct C_79e1a0_5;
struct C_79e1a0_3;
struct C_79e1a0;
struct C_79e1a0_1;
struct C_79e1a0_2;
struct C_79e1a0_4;
struct C_79e1a0_5 {
};
struct C_79e1a0_3 {
};
struct C_79e1a0 {
    void f_79e1a0();
    char _0[0xff0];
    C_79e1a0_3 mff0;
    char _ff1[0x54f];
    C_79e1a0_4* m1540;
    char _1548[0x108];
    C_79e1a0_5 m1650;
    char _1651[0x1c];
    unsigned char m166d;
    char _166e[0x1f6];
    unsigned char m1864;
    unsigned char m1865;
    char _1866[0x2];
    unsigned m1868;
    char _186c[0x8];
    unsigned char m1874;
    char _1875[0x3];
    unsigned m1878;
};
struct C_79e1a0_1 {
    unsigned sub_07c4680();
};
struct C_79e1a0_2 {
    void sub_079c2d0(unsigned);
};
struct C_79e1a0_4 {
    char _0[0x288];
    unsigned char m288;
};
void C_79e1a0::f_79e1a0() {
    C_79e1a0_1* ad0 = (C_79e1a0_1*)&m1650;
    C_79e1a0_2* ad1 = (C_79e1a0_2*)&mff0;
    if (m166d == 3 && m1864 != 0 && m1540->m288 != 0) {
        m1865 = 1;
        m1868 = 0;
        m1874 = 0;
        m1878 = 0;
    }
    if (ad0->sub_07c4680() >> 0 & 1) {
        return;
    }
    ad1->sub_079c2d0(0);
}
}

namespace at_79e250 {
struct C_79e250_1;
struct C_79e250;
struct C_79e250_1 {
    void sub_07c4500(unsigned);
};
struct C_79e250 {
    void f_79e250();
    char _0[0x15d4];
    unsigned m15d4;
    float m15d8;
    char _15dc[0x84];
    C_79e250_1 m1660;
    char _1661[0xc];
    unsigned char m166d;
    char _166e[0x1d2];
    unsigned m1840;
    char _1844[0x20];
    unsigned char m1864;
    char _1865[0x3];
    unsigned m1868;
    char _186c[0x20];
    unsigned char m188c;
};
void C_79e250::f_79e250() {
    m15d4 = 0;
    m15d8 = 0.5f;
    if (m1864 == 0) {
        return;
    }
    if (m188c != 0) {
        m1840 = 0;
        m1868 = 0;
    }
    if (m166d == 2) {
        m1660.sub_07c4500(3);
        return;
    }
}
}

namespace at_79e530 {
struct C_79e530;
struct C_79e530_1;
struct C_79e530_2;
struct C_79e530 {
    void f_79e530(C_79e530_2* x1);
    C_79e530_1* m0;
    Owner* m8;
};
struct C_79e530_1 {
    char _0[0x1604];
    unsigned char m1604;
};
struct C_79e530_2 {
    C_79e530_1* m0;
};
void C_79e530::f_79e530(C_79e530_2* x1) {
    C_79e530_1* x8_1;
    Owner* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        Owner* x0_2 = x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            x8_1 = m0;
        } else {
            x8_1 = nullptr;
        }
    } else {
        x19_1 = nullptr;
        x8_1 = nullptr;
    }
    if (x1->m0 == x8_1) {
        x8_1->m1604 = 0;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_79ed10 {
struct Own;
struct C_79ed10;
struct C_79ed10_1;
struct C_79ed10 {
    Two f_79ed10(void* x1, void* x2);
    void* m0;
};
struct C_79ed10_1 {
    char _0[0x15d4];
    unsigned m15d4;
    float m15d8;
    char _15dc[0x264];
    unsigned m1840;
    char _1844[0x20];
    unsigned char m1864;
    char _1865[0x3];
    unsigned m1868;
    char _186c[0x20];
    unsigned char m188c;
};
Two sub_07965e0(void*, void*, void*);
Two C_79ed10::f_79ed10(void* x1, void* x2) {
    Two x20_2;
    C_79ed10_1* x22_2;
    {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x22_2 = (C_79ed10_1*)x22_2_s.get();
    if (!isAlive<Own, 0>(x22_2_s)) {
        new ((void*)&x20_2) Made(3, 0);
    } else {
        x22_2->m15d4 = 0;
        x22_2->m15d8 = 0.5f;
        if (x22_2->m1864 != 0 && x22_2->m188c != 0) {
            x22_2->m1840 = 0;
            x22_2->m1868 = 0;
        }
        new ((void*)&x20_2) Two(sub_07965e0(x22_2, x1, x2));
    }
    }
    return x20_2;
}
}

namespace at_79f270 {
struct Own;
struct C_79f270;
struct C_79f270_1;
struct C_79f270 {
    bool f_79f270(void* x1);
    void* m0;
};
struct C_79f270_1 {
    char _0[0x15d4];
    unsigned m15d4;
    float m15d8;
    char _15dc[0x264];
    unsigned m1840;
    char _1844[0x20];
    unsigned char m1864;
    char _1865[0x3];
    unsigned m1868;
    char _186c[0x20];
    unsigned char m188c;
};
bool sub_0796260(void*, void*);
bool C_79f270::f_79f270(void* x1) {
    bool x0_4;
    bool x20_2;
    C_79f270_1* x21_2;
    {
    std::shared_ptr<Item<Own, 0>> x21_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x21_2 = (C_79f270_1*)x21_2_s.get();
    if (isAlive<Own, 0>(x21_2_s) != 0) {
L79f2e0:;
        x21_2->m15d4 = 0;
        x21_2->m15d8 = 0.5f;
        if (x21_2->m1864 != 0 && x21_2->m188c != 0) {
            x21_2->m1840 = 0;
            x21_2->m1868 = 0;
        }
        x0_4 = sub_0796260(x21_2, x1);
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    }
    return x20_2;
}
}

namespace at_79fe00 {
struct C_79fe00_2;
struct C_79fe00;
struct C_79fe00_1;
struct C_79fe00_2 {
    void sub_07c4500(unsigned);
};
struct C_79fe00 {
    void f_79fe00(unsigned p1);
    char _0[0x1640];
    C_79fe00_1* m1640;
    char _1648[0x18];
    C_79fe00_2 m1660;
    char _1661[0x1cf];
    unsigned char m1830;
    char _1831[0xb];
    unsigned m183c;
    unsigned m1840;
    float m1844;
    unsigned m1848;
    char _184c[0x18];
    unsigned short m1864;
    char _1866[0x2];
    unsigned m1868;
    char _186c[0x8];
    unsigned char m1874;
    char _1875[0x3];
    unsigned m1878;
    char _187c[0x10];
    unsigned char m188c;
};
struct C_79fe00_1 {
    char _0[0x44];
    unsigned m44;
    unsigned m48;
    char _4c[0x4];
    unsigned m50;
};
void C_79fe00::f_79fe00(unsigned p1) {
    C_79fe00_1* x10_1 = m1640;
    void* x11_1 = *(void**)((char*)x10_1 + 60);
    unsigned x12_1 = x10_1->m44;
    unsigned x13_1 = x10_1->m48;
    unsigned long x10_2 = x10_1->m50;
    *(void**)((char*)this + 6196) = x11_1;
    m1848 = (unsigned)x10_2;
    m183c = x13_1;
    m1840 = x12_1;
    m1844 = 1.0f;
    m188c = 0;
    m1868 = 0;
    m1830 = 5;
    m1874 = 0;
    m1878 = 0;
    m1864 = 1;
    if ((unsigned long)p1 >> 0 & 1) {
        m1660.sub_07c4500(0);
        return;
    }
    m1660.sub_07c4500(1);
}
}

}
// family 0x0790100 _ZN3per9at_7901008C_7901008f_790100Ev
// family 0x0790310 _ZN3per9at_7903108C_7903108f_790310Ev
// family 0x0790580 _ZN3per9at_7905808C_7905808f_790580Ev
// family 0x07905e0 _ZN3per9at_7905e08C_7905e08f_7905e0Ev
// family 0x0790950 _ZN3per9at_7909508C_7909508f_790950Ev
// family 0x07909f0 _ZN3per9at_7909f08C_7909f08f_7909f0Ev
// family 0x0790af0 _ZN3per9at_790af08C_790af08f_790af0Ev
// family 0x0790e90 _ZN3per9at_790e908C_790e908f_790e90Ev
// family 0x0791090 _ZN3per9at_7910908C_7910908f_791090Ev
// family 0x0791250 _ZN3per9at_7912508C_7912508f_791250Ev
// family 0x07912d0 _ZN3per9at_7912d08C_7912d08f_7912d0Ev
// family 0x07919f0 _ZN3per9at_7919f08C_7919f08f_7919f0EPvS2_
// family 0x0793110 _ZN3per9at_7931108C_7931108f_793110EPv
// family 0x079ae00 _ZN3per9at_79ae008C_79ae008f_79ae00Ev
// family 0x079b380 _ZN3per9at_79b3808C_79b3808f_79b380Ev
// family 0x079b810 _ZN3per9at_79b8108C_79b8108f_79b810EPNS0_10C_79b810_1EPvS4_
// family 0x079d240 _ZN3per9at_79d2408C_79d2408f_79d240Ev
// family 0x079d310 _ZN3per9at_79d3108C_79d3108f_79d310Ev
// family 0x079d470 _ZN3per9at_79d4708C_79d4708f_79d470Ev
// family 0x079d4f0 _ZN3per9at_79d4f08C_79d4f08f_79d4f0Ev
// family 0x079d510 _ZN3per9at_79d5108C_79d5108f_79d510Ev
// family 0x079d680 _ZN3per9at_79d6808C_79d6808f_79d680Ev
// family 0x079d770 _ZN3per9at_79d7708C_79d7708f_79d770Ev
// family 0x079d790 _ZN3per9at_79d7908C_79d7908f_79d790Ev
// family 0x079de70 _ZN3per9at_79de708C_79de708f_79de70Ev
// family 0x079e1a0 _ZN3per9at_79e1a08C_79e1a08f_79e1a0Ev
// family 0x079e250 _ZN3per9at_79e2508C_79e2508f_79e250Ev
// family 0x079e530 _ZN3per9at_79e5308C_79e5308f_79e530EPNS0_10C_79e530_2E
// family 0x079ed10 _ZN3per9at_79ed108C_79ed108f_79ed10EPvS2_
// family 0x079f270 _ZN3per9at_79f2708C_79f2708f_79f270EPv
// family 0x079fe00 _ZN3per9at_79fe008C_79fe008f_79fe00Ej
