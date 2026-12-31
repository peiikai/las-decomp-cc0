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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_b00280 {
struct C_b00280_1;
struct C_b00280;
struct C_b00280_1 {
    void sub_002c060(unsigned);
};
struct C_b00280 {
    void sub_001de40() noexcept;
    void f_b00280() noexcept;
    char _0[0x260];
    C_b00280_1 m260;
    char _261[0x23f];
    unsigned char m4a0;
};
void C_b00280::f_b00280() noexcept {
    m260.sub_002c060(m4a0);
    sub_001de40();
}
}

namespace at_b004d0 {
struct C_b004d0_5;
struct C_b004d0_6;
struct C_b004d0;
struct C_b004d0_1;
struct C_b004d0_2;
struct C_b004d0_3;
struct C_b004d0_4;
struct C_b004d0_5 {
    void sub_002c060(unsigned);
};
struct C_b004d0_6 {
    void sub_0b005b0(unsigned);
};
struct C_b004d0 {
    void f_b004d0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x1be];
    C_b004d0_5 m260;
    char _261[0x47];
    C_b004d0_2* m2a8;
    char _2b0[0x8];
    C_b004d0_1* m2b8;
    char _2c0[0x18];
    C_b004d0_4* m2d8;
    char _2e0[0x8];
    C_b004d0_3* m2e8;
    char _2f0[0x8];
    unsigned char m2f8;
    char _2f9[0x3];
    float m2fc;
    unsigned m300;
    char _304[0x2c];
    C_b004d0_6 m330;
};
struct C_b004d0_1 {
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
struct C_b004d0_2 {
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
struct C_b004d0_3 {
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
struct C_b004d0_4 {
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
void C_b004d0::f_b004d0() {
    m2f8 = 0;
    m2fc = -1.0f;
    m300 = 0xffff0000;
    C_b004d0_1* x0_1 = m2b8;
    bool x8_2 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_2 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_b004d0_2* x0_2 = m2a8;
    x0_2->v21(1);
    C_b004d0_3* x0_3 = m2e8;
    x0_3->v21(1);
    if (ma0 != 322) {
        C_b004d0_4* x0_4 = m2d8;
        x0_4->v21(0);
    }
    m260.sub_002c060(0);
    m330.sub_0b005b0(0);
}
}

namespace at_b00b20 {
struct C_b00b20;
struct C_b00b20_1;
struct C_b00b20_3;
struct C_b00b20_2;
struct C_b00b20 {
    C_b00b20_1 f_b00b20();
    char _0[0x8];
    C_b00b20_2* m8;
};
struct C_b00b20_1 {
    C_b00b20_1() {}
    C_b00b20_1(const C_b00b20_1&);
    void* m0;
};
struct C_b00b20_3 {
    void sub_0b00b70();
};
struct C_b00b20_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x2ec];
    C_b00b20_3 m330;
};
C_b00b20_1 C_b00b20::f_b00b20() {
    C_b00b20_1 result;
    C_b00b20_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m330.sub_0b00b70();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_b00cf0 {
struct C_b00cf0 {
    void f_b00cf0();
    char _0[0x2f8];
    unsigned char m2f8;
    char _2f9[0x3];
    float m2fc;
    unsigned m300;
};
void C_b00cf0::f_b00cf0() {
    m2fc = 0.2f;
    m300 = 327680;
    m2f8 = 1;
}
}

namespace at_b00d10 {
struct C_b00d10_1;
struct C_b00d10;
struct C_b00d10_1 {
    void sub_0b005b0(unsigned);
};
struct C_b00d10 {
    void f_b00d10();
    char _0[0x2f8];
    unsigned char m2f8;
    char _2f9[0x7];
    short m300;
    short m302;
    char _304[0x2c];
    C_b00d10_1 m330;
};
void C_b00d10::f_b00d10() {
    if (m2f8 != 0) {
        unsigned x8_2 = (unsigned)m300;
        if ((int)x8_2 >= (int)m302) {
            m330.sub_0b005b0(2);
        } else {
            m300 = x8_2 + 1;
        }
    } else {
        m330.sub_0b005b0(0);
    }
    m2f8 = 0;
}
}

namespace at_b00d70 {
struct C_b00d70 {
    void f_b00d70();
    char _0[0x2f8];
    unsigned char m2f8;
    char _2f9[0x3];
    float m2fc;
    unsigned m300;
};
void C_b00d70::f_b00d70() {
    m2fc = 0.028571429f;
    m300 = 2293760;
    m2f8 = 1;
}
}

namespace at_b00d90 {
struct C_b00d90_1;
struct C_b00d90;
struct C_b00d90_1 {
    void sub_0b005b0(unsigned);
};
struct C_b00d90 {
    void f_b00d90();
    char _0[0x2f8];
    unsigned char m2f8;
    char _2f9[0x7];
    short m300;
    short m302;
    char _304[0x2c];
    C_b00d90_1 m330;
};
void C_b00d90::f_b00d90() {
    if (m2f8 != 0) {
        unsigned x8_2 = (unsigned)m300;
        if ((int)x8_2 >= (int)m302) {
            m330.sub_0b005b0(3);
        } else {
            m300 = x8_2 + 1;
        }
    } else {
        m330.sub_0b005b0(0);
    }
    m2f8 = 0;
}
}

namespace at_b00df0 {
struct C_b00df0_5;
struct C_b00df0;
struct C_b00df0_1;
struct C_b00df0_2;
struct C_b00df0_3;
struct C_b00df0_4;
struct C_b00df0_5 {
    void sub_002c060(unsigned);
};
struct C_b00df0 {
    void f_b00df0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x1be];
    C_b00df0_5 m260;
    char _261[0x47];
    C_b00df0_2* m2a8;
    char _2b0[0x8];
    C_b00df0_1* m2b8;
    char _2c0[0x18];
    C_b00df0_4* m2d8;
    char _2e0[0x8];
    C_b00df0_3* m2e8;
    char _2f0[0x1b0];
    unsigned char m4a0;
};
struct C_b00df0_1 {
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
struct C_b00df0_2 {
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
struct C_b00df0_3 {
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
struct C_b00df0_4 {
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
void C_b00df0::f_b00df0() {
    C_b00df0_1* x0_1 = m2b8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_b00df0_2* x0_2 = m2a8;
    x0_2->v21(0);
    C_b00df0_3* x0_3 = m2e8;
    x0_3->v21(0);
    if (ma0 != 322) {
        C_b00df0_4* x0_4 = m2d8;
        x0_4->v21(1);
    }
    m260.sub_002c060(m4a0);
}
}

namespace at_b00ea0 {
struct C_b00ea0_4;
struct C_b00ea0;
struct C_b00ea0_1;
struct C_b00ea0_2;
struct C_b00ea0_3;
struct C_b00ea0_4 {
    void sub_0b005b0(unsigned);
};
struct C_b00ea0 {
    void sub_0fac040();
    void f_b00ea0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x226];
    C_b00ea0_2* m2c8;
    char _2d0[0x60];
    C_b00ea0_4 m330;
};
struct C_b00ea0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b00ea0_2 {
    char _0[0x58];
    C_b00ea0_3* m58;
};
struct C_b00ea0_3 {
    unsigned sub_10d5400(void*, void*);
};
extern char data_16bf606;
extern char data_16ea8b1;
void C_b00ea0::f_b00ea0() {
    C_b00ea0_1 fr0;
    C_b00ea0_2* x8_1 = m2c8;
    fr0.m0 = &data_16bf606;
    fr0.m8 = 8;
    C_b00ea0_3* x0_1 = x8_1->m58;
    if (!x0_1 || !(x0_1->sub_10d5400(&data_16ea8b1, &fr0) >> 0 & 1)) {
        if (ma0 == 322) {
            sub_0fac040();
        } else {
            m330.sub_0b005b0(4);
        }
    }
}
}

namespace at_b01030 {
struct C_b01030_1;
struct C_b01030;
struct C_b01030_1 {
    void sub_0b01050(void*);
};
struct C_b01030 {
    unsigned long f_b01030(void* x1, void* x2);
    char _0[0x8];
    C_b01030_1 m8;
};
unsigned long C_b01030::f_b01030(void* x1, void* x2) {
    m8.sub_0b01050(x2);
    return 3;
}
}

namespace at_b01050 {
struct C_b01050_3;
struct C_b01050_0;
struct C_b01050_1;
struct C_b01050_2;
struct C_b01050_4;
struct C_b01050_3 {
};
struct C_b01050_0 {
    char _0[0x330];
    C_b01050_3 m330;
    char _331[0xc];
    unsigned char m33d;
};
struct C_b01050_1 {
    C_b01050_0* m0;
    Owner* m8;
};
struct C_b01050_2 {
    char _0[0x20];
    C_b01050_4* m20;
};
struct C_b01050_4 {
    char _0[0xd];
    unsigned char md;
};
void sub_0afe840(void*) noexcept;
void sub_0b005b0(void*, unsigned);
bool sub_0b01150(void*);
LOCAL void f_b01050(C_b01050_1* x0, C_b01050_2* x1) {
    Owner* x0_1;
    bool x0_4;
    Owner* x19_1;
    C_b01050_0* x21_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0afe840(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        x0_4 = sub_0b01150(x21_2);
        cw.on = false;
        if (!x0_4 && x21_2->m33d != 3 && (x1->m20->md | 2) == 22) {
            sub_0b005b0(&x21_2->m330, 3);
        }
    }
    sub_0afe840(x19_1);
}
}

namespace at_b01960 {
struct C_b01960_0;
struct C_b01960_1;
struct C_b01960_2;
struct C_b01960_3;
struct C_b01960_0 {
    void* m0;
    Owner* m8;
};
struct C_b01960_1 {
    C_b01960_2* m0;
};
struct C_b01960_2 {
    char _0[0x158];
    C_b01960_3* m158;
};
struct C_b01960_3 {
    char _0[0x38];
    void* m38;
};
void sub_0afe840(void*) noexcept;
void sub_0b01a40(void*, void*);
LOCAL void f_b01960(C_b01960_0* x0, C_b01960_1* x1) {
    Owner* x0_1;
    Owner* x19_1;
    void* x21_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0afe840(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0b01a40(x21_2, x1->m0->m158->m38);
        cw.on = false;
    }
    sub_0afe840(x19_1);
}
}

namespace at_b04ab0 {
struct C_b04ab0;
struct C_b04ab0_1;
struct C_b04ab0 {
    void sub_0fac040();
    void f_b04ab0();
    char _0[0x250];
    C_b04ab0_1* m250;
};
struct C_b04ab0_1 {
    unsigned sub_0023490(void*);
};
void C_b04ab0::f_b04ab0() {
    if (!(m250->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    sub_0fac040();
}
}

namespace at_b04af0 {
struct C_b04af0_1;
struct C_b04af0;
struct C_b04af0_1 {
    void sub_002c060(unsigned);
};
struct C_b04af0 {
    void sub_001de40() noexcept;
    void f_b04af0() noexcept;
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x1be];
    C_b04af0_1 m260;
    char _261[0x16b];
    unsigned char m3cc;
};
void C_b04af0::f_b04af0() noexcept {
    if (ma0 != 208) {
        m260.sub_002c060(m3cc);
    }
    sub_001de40();
}
}

namespace at_b055a0 {
struct C_b055a0;
struct C_b055a0_4;
struct C_b055a0_5;
struct C_b055a0_1;
struct C_b055a0_2;
struct C_b055a0_3;
struct C_b055a0 {
    void f_b055a0(C_b055a0_3* x1, void* x2, void* x3);
    char _0[0x108];
    void* m108;
};
struct C_b055a0_4 {
};
struct C_b055a0_5 {
};
struct C_b055a0_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_b055a0_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_b055a0_5 m60;
    char _61[0x97];
};
struct C_b055a0_2 {
    void sub_0b05a30(void*, void*, void*, void*);
    void* m0;
};
struct C_b055a0_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_b055a0::f_b055a0(C_b055a0_3* x1, void* x2, void* x3) {
    void* at1;
    C_b055a0_1 fr8;
    C_b055a0_2 fr0;
    fr8.sub_0023f80(this, 260);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_0b05a30(x1->m0, x1->m8, x2, x3);
    c2.on = false;
    }
    m108 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_b05690 {
struct C_b05690;
struct C_b05690_1;
struct C_b05690_2;
struct C_b05690_3;
struct C_b05690_4;
struct C_b05690_5;
struct C_b05690_6;
struct C_b05690_7;
struct C_b05690_8;
struct C_b05690 {
    void f_b05690() noexcept;
    char _0[0x250];
    C_b05690_8* m250;
    char _258[0x50];
    C_b05690_6* m2a8;
    char _2b0[0x8];
    C_b05690_5* m2b8;
    char _2c0[0x8];
    C_b05690_7* m2c8;
    char _2d0[0x8];
    C_b05690_3* m2d8;
    char _2e0[0xe0];
    unsigned long m3c0;
};
struct C_b05690_1 {
    void* m0;
    unsigned long m8;
};
struct C_b05690_2 {
    void* m0;
    unsigned long m8;
};
struct C_b05690_3 {
    char _0[0x58];
    C_b05690_4* m58;
};
struct C_b05690_4 {
    void sub_10d4410(void*, void*) noexcept;
    void sub_10d4ee0(void*, void*) noexcept;
};
struct C_b05690_5 {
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
struct C_b05690_6 {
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
struct C_b05690_7 {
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
struct C_b05690_8 {
    void sub_0022df0(void*) noexcept;
};
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_b05690::f_b05690() noexcept {
    C_b05690_1 fr10;
    C_b05690_2 fr0;
    C_b05690_3* x20_1 = m2d8;
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    C_b05690_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b05690_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m250->sub_0022df0(nullptr);
    C_b05690_5* x0_4 = m2b8;
    bool x8_4 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_4 != isActive((const void*)x0_4)) {
        x0_4->v10();
    }
    C_b05690_6* x0_5 = m2a8;
    bool x8_6 = isActive((const void*)x0_5);
    x0_5->m40 = x0_5->m40 & 0xfffffffe;
    if (x8_6 != isActive((const void*)x0_5)) {
        x0_5->v10();
    }
    C_b05690_7* x0_6 = m2c8;
    bool x8_8 = isActive((const void*)x0_6);
    x0_6->m40 = x0_6->m40 & 0xfffffffe;
    if (x8_8 != isActive((const void*)x0_6)) {
        x0_6->v10();
    }
    m3c0 = 0x7800003c088889ul;
}
}

namespace at_b057c0 {
struct C_b057c0;
struct C_b057c0_1;
struct C_b057c0_2;
struct C_b057c0_3;
struct C_b057c0_4;
struct C_b057c0_5;
struct C_b057c0 {
    void sub_0fac040();
    void f_b057c0();
    char _0[0x3c4];
    short m3c4;
    short m3c6;
};
struct C_b057c0_1 {
    void* m0;
    void* m8;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned long m20;
};
struct C_b057c0_2 {
    void* m0;
    void* m8;
};
struct C_b057c0_3 {
    void* m0;
    void* m8;
};
struct C_b057c0_4 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_b057c0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_b057c0_3 data_16c4ac9;
extern char data_1b50000;
extern C_b057c0_4 data_1ca1d70;
extern C_b057c0_5 data_1cab240;
void C_b057c0::f_b057c0() {
    unsigned x8_1;
    void* x8_8;
    unsigned x9_1;
    void* x9_2;
    C_b057c0_1 fr18;
    C_b057c0_2 fr8;
    x8_1 = (unsigned)m3c4;
    x9_1 = (unsigned)m3c6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m3c4 = x8_1;
    }
    if ((int)(short)x8_1 >= (int)x9_1) {
        fr18.m20 = 19;
        fr18.m10 = 4800843;
        x9_2 = data_16c4ac9.m0;
        x8_8 = data_16c4ac9.m8;
        fr18.m1c = 0;
        fr18.m14 = 0;
        fr18.m18 = 0;
        fr18.m0 = x9_2;
        fr18.m8 = x8_8;
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c4_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c4_)> c4{c4_, true};
            data_1ca1d70.sub_009d3b0();
            c4.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr8.m0 = &fr18;
        fr8.m8 = (void*)(__builtin_strlen((char*)&fr18));
        data_1ca1d70.sub_009fd60(&fr8, 1, 0, 0, 1.0f);
        sub_0fac040();
    }
}
}

namespace at_b05980 {
struct C_b05980;
struct C_b05980_2;
struct C_b05980_1;
struct C_b05980 {
    void f_b05980();
    char _0[0x8];
    C_b05980_1* m8;
};
struct C_b05980_2 {
    void sub_0b05420(unsigned);
};
struct C_b05980_1 {
    char _0[0x2f0];
    C_b05980_2 m2f0;
    char _2f1[0xc];
    unsigned char m2fd;
};
void C_b05980::f_b05980() {
    C_b05980_1* x8_1 = m8;
    if (x8_1->m2fd != 0) {
        return;
    }
    x8_1->m2f0.sub_0b05420(1);
}
}

namespace at_b05a10 {
struct C_b05a10_0;
struct C_b05a10_1;
struct C_b05a10_0 {
    char _0[0x40];
    C_b05a10_1* m40;
    void* m48;
};
struct C_b05a10_1 {
    char _0[0xd];
    unsigned char md;
};
unsigned long sub_00b3d40(unsigned, void*);
unsigned long f_b05a10(void* x0, C_b05a10_0* x1) {
    return sub_00b3d40(x1->m40->md, x1->m48) & 65535;
}
}

namespace at_b08910 {
struct C_b08910_1;
struct C_b08910;
struct C_b08910_1 {
    void sub_0fd4470();
};
struct C_b08910 {
    void sub_001de40() noexcept;
    void f_b08910() noexcept;
    char _0[0x3e0];
    void* m3e0;
    Owner* m3e8;
    void* m3f0;
    Owner* m3f8;
    void* m400;
    Owner* m408;
    void* m410;
    Owner* m418;
    char _420[0x10];
    C_b08910_1 m430;
};
void C_b08910::f_b08910() noexcept {
    m430.sub_0fd4470();
    Owner* x20_1 = m418;
    m410 = nullptr;
    m418 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m408;
    m400 = nullptr;
    m408 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m3f8;
    m3f0 = nullptr;
    m3f8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m3e8;
    m3e0 = nullptr;
    m3e8 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_001de40();
}
}

namespace at_b09450 {
struct C_b09450;
struct C_b09450_1;
struct C_b09450_5;
struct C_b09450_2;
struct C_b09450_3;
struct C_b09450_4;
struct C_b09450 {
    C_b09450_1 f_b09450();
    char _0[0x8];
    C_b09450_2* m8;
};
struct C_b09450_1 {
    C_b09450_1() {}
    C_b09450_1(const C_b09450_1&);
    void* m0;
};
struct C_b09450_5 {
    C_b09450_3* sub_0fd3c10();
};
struct C_b09450_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x220];
    float m264;
    char _268[0x198];
    C_b09450_4* m400;
    char _408[0x28];
    C_b09450_5 m430;
};
struct C_b09450_3 {
    char _0[0x4];
    float m4;
    char _8[0x8];
    V4 m10;
};
struct C_b09450_4 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
    V4 m90;
};
C_b09450_1 C_b09450::f_b09450() {
    C_b09450_1 result;
    C_b09450_2* x20_1 = m8;
    if ((x20_1->m40 & 1073742359) == 535 && x20_1->m400) {
        C_b09450_3* x0_2 = x20_1->m430.sub_0fd3c10();
        V4 sp0q = x0_2->m10;
        auto v_7_ = x0_2->m4;
        C_b09450_4* x0_3 = x20_1->m400;
        x0_3->m80 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(v_7_ - x20_1->m264), 0, 4, 2, 3);
        x0_3->sub_0fb6b70();
        C_b09450_4* x0_4 = x20_1->m400;
        x0_4->m90 = sp0q;
        x0_4->sub_0fb6b70();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_b09990 {
struct C_b09990;
struct C_b09990_1;
struct C_b09990 {
    void sub_0b0c2f0();
    void f_b09990();
    char _0[0x3f0];
    C_b09990_1* m3f0;
    char _3f8[0x28];
    unsigned char m420;
};
struct C_b09990_1 {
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
void C_b09990::f_b09990() {
    if (m420 == 3 || m3f0->v23(0) >> 0 & 1) {
        sub_0b0c2f0();
        return;
    }
}
}

namespace at_b0ab10 {
struct C_b0ab10;
struct C_b0ab10_2;
struct C_b0ab10_1;
struct C_b0ab10 {
    void sub_0946ae0() noexcept;
    void f_b0ab10() noexcept;
    char _0[0x2e0];
    C_b0ab10_1* m2e0;
    Owner* m2e8;
};
struct C_b0ab10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b0ab10_1 {
    char _0[0x8];
    C_b0ab10_2 m8;
};
void C_b0ab10::f_b0ab10() noexcept {
    C_b0ab10_1* x0_1 = m2e0;
    if (x0_1) {
        itself(x0_1->m8).v6();
    }
    m2e0 = nullptr;
    Owner* x20_1 = m2e8;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_b0c2f0 {
struct C_b0c2f0_4;
struct C_b0c2f0;
struct C_b0c2f0_1;
struct C_b0c2f0_2;
struct C_b0c2f0_5;
struct C_b0c2f0_3;
struct C_b0c2f0_4 {
    void sub_0b09800(unsigned);
};
struct C_b0c2f0 {
    void sub_0b0c3a0(unsigned);
    void f_b0c2f0();
    char _0[0x250];
    C_b0c2f0_1* m250;
    char _258[0x58];
    C_b0c2f0_4 m2b0;
    char _2b1[0x12f];
    C_b0c2f0_2* m3e0;
};
struct C_b0c2f0_1 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
struct C_b0c2f0_2 {
    char _0[0x2e0];
    C_b0c2f0_3* m2e0;
    Owner* m2e8;
};
struct C_b0c2f0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b0c2f0_3 {
    char _0[0x8];
    C_b0c2f0_5 m8;
};
void C_b0c2f0::f_b0c2f0() {
    sub_0b0c3a0(2);
    C_b0c2f0_1* x0_1 = m250;
    if (x0_1 && x0_1->m78 != 4) {
        x0_1->sub_0022df0(nullptr);
    }
    m2b0.sub_0b09800(2);
    C_b0c2f0_2* x20_1 = m3e0;
    C_b0c2f0_3* x0_3 = x20_1->m2e0;
    if (x0_3) {
        itself(x0_3->m8).v6();
    }
    x20_1->m2e0 = nullptr;
    Owner* x19_2 = x20_1->m2e8;
    x20_1->m2e8 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b0cef0 {
struct C_b0cef0_1;
struct C_b0cef0;
struct C_b0cef0_1 {
    void sub_0b09800(unsigned);
};
struct C_b0cef0 {
    void sub_0b0c3a0(unsigned);
    void f_b0cef0();
    char _0[0x2b0];
    C_b0cef0_1 m2b0;
};
void C_b0cef0::f_b0cef0() {
    sub_0b0c3a0(1);
    m2b0.sub_0b09800(1);
}
}

namespace at_b0cf90 {
struct C_b0cf90_2;
struct C_b0cf90;
struct C_b0cf90_1;
struct C_b0cf90_2 {
};
struct C_b0cf90 {
    void f_b0cf90();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_b0cf90_1* m28;
    void* m30;
    unsigned long m38;
    C_b0cf90_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_b0cf90_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bfb398;
void C_b0cf90::f_b0cf90() {
    m0 = &data_1bfb398;
    m10 = &data_1b59698;
    m68 = ((char*)&data_1bfb398 + 88);
    m8 = &data_1b59608;
    m18 = &m8;
    m28 = nullptr;
    m30 = nullptr;
    m20 = &m28;
    m38 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m28->sub_00b0b60();
        m8 = &data_1b59650;
        m10 = &data_1b59698;
        m18 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m40);
    cw.on = false;
    m8 = &data_1b596b0;
    m60 = 0;
}
}

namespace at_b0d190 {
struct C_b0d190;
struct C_b0d190_3;
struct C_b0d190_1;
struct C_b0d190_2;
struct C_b0d190 {
    void f_b0d190();
    C_b0d190_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_b0d190_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_b0d190_3 {
};
struct C_b0d190_1 {
    char _0[0x58];
    C_b0d190_3 m58;
};
struct C_b0d190_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_b0d190_1 data_1bfb398;
void C_b0d190::f_b0d190() {
    m68 = &data_1bfb398.m58;
    m0 = &data_1bfb398;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

}
// family 0x0b00280 _ZN3per9at_b002808C_b002808f_b00280Ev
// family 0x0b004d0 _ZN3per9at_b004d08C_b004d08f_b004d0Ev
// family 0x0b00b20 _ZN3per9at_b00b208C_b00b208f_b00b20Ev
// family 0x0b00cf0 _ZN3per9at_b00cf08C_b00cf08f_b00cf0Ev
// family 0x0b00d10 _ZN3per9at_b00d108C_b00d108f_b00d10Ev
// family 0x0b00d70 _ZN3per9at_b00d708C_b00d708f_b00d70Ev
// family 0x0b00d90 _ZN3per9at_b00d908C_b00d908f_b00d90Ev
// family 0x0b00df0 _ZN3per9at_b00df08C_b00df08f_b00df0Ev
// family 0x0b00ea0 _ZN3per9at_b00ea08C_b00ea08f_b00ea0Ev
// family 0x0b01030 _ZN3per9at_b010308C_b010308f_b01030EPvS2_
// family 0x0b01050 _ZN3per9at_b010508f_b01050EPNS0_10C_b01050_1EPNS0_10C_b01050_2E
// family 0x0b01960 _ZN3per9at_b019608f_b01960EPNS0_10C_b01960_0EPNS0_10C_b01960_1E
// family 0x0b04ab0 _ZN3per9at_b04ab08C_b04ab08f_b04ab0Ev
// family 0x0b04af0 _ZN3per9at_b04af08C_b04af08f_b04af0Ev
// family 0x0b055a0 _ZN3per9at_b055a08C_b055a08f_b055a0EPNS0_10C_b055a0_3EPvS4_
// family 0x0b05690 _ZN3per9at_b056908C_b056908f_b05690Ev
// family 0x0b057c0 _ZN3per9at_b057c08C_b057c08f_b057c0Ev
// family 0x0b05980 _ZN3per9at_b059808C_b059808f_b05980Ev
// family 0x0b05a10 _ZN3per9at_b05a108f_b05a10EPvPNS0_10C_b05a10_0E
// family 0x0b08910 _ZN3per9at_b089108C_b089108f_b08910Ev
// family 0x0b09450 _ZN3per9at_b094508C_b094508f_b09450Ev
// family 0x0b09990 _ZN3per9at_b099908C_b099908f_b09990Ev
// family 0x0b0ab10 _ZN3per9at_b0ab108C_b0ab108f_b0ab10Ev
// family 0x0b0c2f0 _ZN3per9at_b0c2f08C_b0c2f08f_b0c2f0Ev
// family 0x0b0cef0 _ZN3per9at_b0cef08C_b0cef08f_b0cef0Ev
// family 0x0b0cf90 _ZN3per9at_b0cf908C_b0cf908f_b0cf90Ev
// family 0x0b0d190 _ZN3per9at_b0d1908C_b0d1908f_b0d190Ev
