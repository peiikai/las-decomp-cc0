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
#include "actor/holds.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitY; };
}}

namespace per {
namespace at_af0700 {
struct C_af0700;
struct C_af0700_1;
struct C_af0700_2;
struct C_af0700 {
    void sub_0943e90(void*, void*, void*);
    void f_af0700(void* x1);
    void* m0;
};
struct C_af0700_1 {
    void* m0;
    unsigned long m8;
};
struct C_af0700_2 {
    void* m0;
    void* m8;
};
extern char data_16b6c43;
extern char data_1bf9a98;
void C_af0700::f_af0700(void* x1) {
    C_af0700_1 fr10;
    C_af0700_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16b6c43;
    fr10.m8 = 18;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bf9a98;
}
}

namespace at_af2240 {
struct C_af2240;
struct C_af2240_1;
struct C_af2240_2;
struct C_af2240_3;
struct C_af2240_4;
struct C_af2240_5;
struct C_af2240_6;
struct C_af2240 {
    void sub_0af1040(void*, void*, unsigned);
    void f_af2240(C_af2240_5* x1, C_af2240_6* x2);
    void* m0;
    void* m8;
};
struct C_af2240_1 {
    C_af2240_4* m0;
};
struct C_af2240_2 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_af2240_3 {
    void* m0;
    unsigned long m8;
};
struct C_af2240_4 {
    char _0[0x44];
    unsigned char m44;
};
struct C_af2240_5 {
    void sub_0af22e0(void*);
};
struct C_af2240_6 {
    C_af2240_4* m0;
};
extern char data_16c9e6f;
void C_af2240::f_af2240(C_af2240_5* x1, C_af2240_6* x2) {
    C_af2240_1 frh;
    C_af2240_2 fr10;
    C_af2240_3 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x2->m0;
    fr0.m0 = &data_16c9e6f;
    fr0.m8 = 4;
    cw.on = true;
    fr10.sub_109fc50(&frh, &fr0);
    cw.on = false;
    if (x2->m0->m44 != 0) {
        x1->sub_0af22e0(x2);
        m0 = nullptr;
        m8 = nullptr;
    } else {
        sub_0af1040(x1, &fr10, 0);
    }
}
}

namespace at_af29d0 {
struct C_af29d0;
struct C_af29d0_1;
struct C_af29d0_2;
struct C_af29d0 {
    void f_af29d0();
    C_af29d0_1* m0;
    void* m8;
    int m10;
};
struct C_af29d0_1 {
    char _0[0xa0];
    unsigned long ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_af29d0_2 {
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
    virtual void v12(float);
};
void C_af29d0::f_af29d0() {
    C_af29d0_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    unsigned long x8_4 = (long)m10;
    if (!(x8_4 >> 31 & 1)) {
        C_af29d0_1* x9_3 = m0;
        if ((int)x9_3->mb8 > (int)x8_4) {
            C_af29d0_2* x0_1 = *(C_af29d0_2**)((char*)x9_3->ma0 + (x8_4 << 3));
            if (x0_1) {
                x0_1->v12(1.0f);
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_af5440 {
struct C_af5440;
struct C_af5440_1;
struct C_af5440_2;
struct C_af5440_3;
struct C_af5440 {
    void sub_001de40() noexcept;
    void f_af5440() noexcept;
    char _0[0x4e0];
    unsigned m4e0;
};
struct C_af5440_1 {
    char _0[0x4b8];
    C_af5440_2* m4b8;
    Owner* m4c0;
};
struct C_af5440_2 {
    char _0[0x1d30];
    C_af5440_3* m1d30;
};
struct C_af5440_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_af5440::f_af5440() noexcept {
    if (m4e0 != 0) {
        C_af5440_1* x20_1 = (C_af5440_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_af5440_2* x8_3 = x20_1->m4b8;
        Owner* x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
        }
        HOLDS((unsigned long)x20_2);
        if (x8_3) {
            C_af5440_3* x0_1 = x8_3->m1d30;
            unsigned x1_1 = m4e0;
            x0_1->v5(x1_1);
        }
    }
    sub_001de40();
}
}

namespace at_af5690 {
struct C_af5690_3;
struct C_af5690_2;
struct C_af5690;
struct C_af5690_1;
struct C_af5690_3 {
    void sub_0af56d0(unsigned);
};
struct C_af5690_2 {
};
struct C_af5690 {
    void f_af5690();
    char _0[0x80];
    C_af5690_1* m80;
    char _88[0x1d8];
    C_af5690_2 m260;
    char _261[0x6f];
    C_af5690_3 m2d0;
};
struct C_af5690_1 {
    void sub_0fb68e0(void*);
};
void C_af5690::f_af5690() {
    C_af5690_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m2d0.sub_0af56d0(0);
}
}

namespace at_af5c80 {
struct C_af5c80_2;
struct C_af5c80;
struct C_af5c80_1;
struct C_af5c80_2 {
    void sub_0af5cd0();
};
struct C_af5c80 {
    void f_af5c80();
    char _0[0x2d0];
    C_af5c80_2 m2d0;
    char _2d1[0x1df];
    float m4b0;
    unsigned char m4b4;
};
struct C_af5c80_1 {
    float m0;
};
extern C_af5c80_1 data_1cc6e88;
void C_af5c80::f_af5c80() {
    m2d0.sub_0af5cd0();
    if (m4b4 != 0) {
        float s0_2 = m4b0 - data_1cc6e88.m0;
        m4b0 = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
}
}

namespace at_af5fd0 {
struct C_af5fd0;
struct C_af5fd0_1;
struct C_af5fd0_2;
struct C_af5fd0 {
    void sub_0af63f0(unsigned);
    void f_af5fd0();
    char _0[0x430];
    C_af5fd0_1* m430;
    char _438[0x38];
    void* m470;
    Owner* m478;
};
struct C_af5fd0_1 {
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
struct C_af5fd0_2 {
    void* m0;
    Owner* m8;
};
void C_af5fd0::f_af5fd0() {
    C_af5fd0_1* x0_1;
    Owner* x19_2;
    Owner* x8_2;
    C_af5fd0_2 fr0;
    sub_0af63f0(1);
    x0_1 = m430;
    fr0.m0 = m470;
    x8_2 = m478;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_af60d0 {
struct C_af60d0;
struct C_af60d0_1;
struct C_af60d0_2;
struct C_af60d0 {
    void sub_0af63f0(unsigned);
    void f_af60d0();
    char _0[0x430];
    C_af60d0_1* m430;
    char _438[0x28];
    void* m460;
    Owner* m468;
    char _470[0x40];
    float m4b0;
    unsigned char m4b4;
};
struct C_af60d0_1 {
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
struct C_af60d0_2 {
    void* m0;
    Owner* m8;
};
void C_af60d0::f_af60d0() {
    C_af60d0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_af60d0_2 fr0;
    sub_0af63f0(0);
    x0_1 = m430;
    fr0.m0 = m460;
    x8_2 = m468;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m4b0 = 1.0f;
    m4b4 = 1;
}
}

namespace at_af61d0 {
struct C_af61d0_1;
struct C_af61d0;
struct C_af61d0_1 {
    void sub_0af56d0(unsigned);
};
struct C_af61d0 {
    void f_af61d0();
    char _0[0x2d0];
    C_af61d0_1 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x1d2];
    float m4b0;
};
void C_af61d0::f_af61d0() {
    if (!(m4b0 <= 0.0f) || m2dd == 2) {
        return;
    }
    m2d0.sub_0af56d0(2);
}
}

namespace at_af6200 {
struct C_af6200;
struct C_af6200_1;
struct C_af6200_2;
struct C_af6200_3;
struct C_af6200_4;
struct C_af6200_5;
struct C_af6200_6;
struct C_af6200 {
    void f_af6200();
    char _0[0x430];
    C_af6200_1* m430;
    char _438[0x8];
    void* m440;
    Owner* m448;
    char _450[0x50];
    C_af6200_3* m4a0;
};
struct C_af6200_1 {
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
struct C_af6200_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_af6200_3 {
    char _0[0x58];
    C_af6200_2* m58;
};
struct C_af6200_4 {
    void* m0;
    unsigned long m8;
};
struct C_af6200_5 {
    void* m0;
    Owner* m8;
};
struct C_af6200_6 {
    void* m0;
    unsigned long m8;
};
extern char data_16b6f3c;
extern char data_16dc7b9;
void C_af6200::f_af6200() {
    C_af6200_1* x0_1;
    C_af6200_2* x0_2;
    C_af6200_2* x0_3;
    C_af6200_3* x19_2;
    Owner* x20_1;
    Owner* x8_2;
    C_af6200_4 fr20;
    C_af6200_5 fr10;
    C_af6200_6 fr0;
    x0_1 = m430;
    fr10.m0 = m440;
    x8_2 = m448;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_2 = m4a0;
    fr0.m0 = &data_16b6f3c;
    fr0.m8 = 4;
    x0_2 = x19_2->m58;
    if (x0_2) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_2->sub_10d4ee0(&fr20, &fr0);
        x0_3 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4410(&fr20, &fr0);
    }
}
}

namespace at_af6340 {
struct C_af6340_5;
struct C_af6340;
struct C_af6340_1;
struct C_af6340_2;
struct C_af6340_3;
struct C_af6340_4;
struct C_af6340_5 {
    void sub_0af56d0(unsigned);
};
struct C_af6340 {
    unsigned sub_0cc71d0();
    void f_af6340();
    char _0[0x2d0];
    C_af6340_5 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x1c2];
    C_af6340_3* m4a0;
};
struct C_af6340_1 {
    void* m0;
    unsigned long m8;
};
struct C_af6340_2 {
    void* m0;
    unsigned long m8;
};
struct C_af6340_3 {
    char _0[0x58];
    C_af6340_4* m58;
};
struct C_af6340_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
void sub_0cc7730();
extern char data_16ca020;
extern char data_16dc7b9;
void C_af6340::f_af6340() {
    C_af6340_1 fr10;
    C_af6340_2 fr0;
    if (sub_0cc71d0() >> 0 & 1) {
        sub_0cc7730();
        C_af6340_3* x20_1 = m4a0;
        fr0.m0 = &data_16ca020;
        fr0.m8 = 4;
        C_af6340_4* x0_2 = x20_1->m58;
        if (x0_2) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4ee0(&fr10, &fr0);
            C_af6340_4* x0_3 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4410(&fr10, &fr0);
        }
        if (m2dd != 3) {
            m2d0.sub_0af56d0(3);
        }
    }
}
}

namespace at_af6710 {
struct C_af6710_3;
struct C_af6710;
struct C_af6710_1;
struct C_af6710_2;
struct C_af6710_3 {
    void sub_0af6780(void*);
};
struct C_af6710 {
    void f_af6710(void* x1, C_af6710_2* x2);
    char _0[0x8];
    C_af6710_3 m8;
};
struct C_af6710_1 {
    void* m0;
    Owner* m8;
};
struct C_af6710_2 {
    void* m0;
    Owner* m8;
};
void C_af6710::f_af6710(void* x1, C_af6710_2* x2) {
    C_af6710_1 fr0;
    Owner* x19_1 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_1;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    m8.sub_0af6780(&fr0);
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_af6780 {
struct C_af6780_4;
struct C_af6780_0;
struct C_af6780_1;
struct C_af6780_2;
struct C_af6780_3;
struct C_af6780_4 {
};
struct C_af6780_0 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x224];
    C_af6780_4 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
};
struct C_af6780_1 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_af6780_2 {
    C_af6780_0* m0;
    Owner* m8;
};
struct C_af6780_3 {
    C_af6780_1* m0;
};
void sub_0af3940(void*);
void sub_0af56d0(void*, unsigned);
LOCAL void f_af6780(C_af6780_2* x0, C_af6780_3* x1) {
    Owner* x19_1;
    C_af6780_0* x21_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        C_af6780_1* x8_2 = x1->m0;
        if (x8_2 && x21_2->ma8 == x8_2->ma8 && x21_2->m2dd == 0) {
            sub_0af56d0(&x21_2->m2d0, 1);
        }
    }
    sub_0af3940(x19_1);
}
}

namespace at_af72c0 {
struct C_af72c0_2;
struct C_af72c0;
struct C_af72c0_1;
struct C_af72c0_3;
struct C_af72c0_4;
struct C_af72c0_5;
struct C_af72c0_6;
struct C_af72c0_2 {
};
struct C_af72c0 {
    void sub_001da50();
    void f_af72c0();
    void* m0;
    char _8[0x2c8];
    void* m2d0;
    char _2d8[0x8];
    C_af72c0_2 m2e0;
    char _2e1[0x1f];
    C_af72c0_1* m300;
    char _308[0x140];
    C_af72c0_3* m448;
    char _450[0x8];
    C_af72c0_4* m458;
    char _460[0x8];
    C_af72c0_5* m468;
    char _470[0x8];
    C_af72c0_6* m478;
    char _480[0x10];
    Owner* m490;
    char _498[0x8];
    Owner* m4a0;
    char _4a8[0x8];
    Owner* m4b0;
    char _4b8[0x8];
    Owner* m4c0;
    char _4c8[0x8];
    Owner* m4d0;
    char _4d8[0x8];
    Owner* m4e0;
    char _4e8[0x8];
    Owner* m4f0;
    char _4f8[0x8];
    Owner* m500;
};
struct C_af72c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_af72c0_3 {
    void sub_0022240();
};
struct C_af72c0_4 {
    void sub_0022240();
};
struct C_af72c0_5 {
    void sub_0022240();
};
struct C_af72c0_6 {
    void sub_0022240();
};
extern char data_1b52ef0;
extern char data_1bfa2f8;
void C_af72c0::f_af72c0() {
    Owner* x20_1 = m500;
    m0 = &data_1bfa2f8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m4f0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m4e0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m4d0;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m4c0;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m4b0;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m4a0;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m490;
    if (x20_8) {
        x20_8->__release_shared();
    }
    m478->sub_0022240();
    m468->sub_0022240();
    m458->sub_0022240();
    m448->sub_0022240();
    C_af72c0_1* x0_5p = m300;
    m2d0 = &data_1b52ef0;
    if ((void*)&m2e0 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_001da50();
}
}

namespace at_af8e10 {
struct C_af8e10_6;
struct C_af8e10_5;
struct C_af8e10;
struct C_af8e10_1;
struct C_af8e10_2;
struct C_af8e10_3;
struct C_af8e10_4;
struct C_af8e10_6 {
    void sub_0af8eb0(unsigned);
};
struct C_af8e10_5 {
};
struct C_af8e10 {
    void f_af8e10();
    char _0[0x80];
    C_af8e10_1* m80;
    char _88[0x1d8];
    C_af8e10_5 m260;
    char _261[0x6f];
    C_af8e10_6 m2d0;
    char _2d1[0x17f];
    void* m450;
    C_af8e10_3* m458;
    char _460[0x98];
    C_af8e10_2* m4f8;
};
struct C_af8e10_1 {
    void sub_0fb68e0(void*);
};
struct C_af8e10_2 {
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
struct C_af8e10_3 {
    void sub_0022240() noexcept;
};
struct C_af8e10_4 {
    void* m0;
    C_af8e10_3* m8;
};
void C_af8e10::f_af8e10() {
    C_af8e10_1* x0_1;
    C_af8e10_2* x0_2;
    C_af8e10_3* x8_2;
    C_af8e10_4 fr0;
    x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    x0_2 = m4f8;
    fr0.m0 = m450;
    x8_2 = m458;
    fr0.m8 = x8_2;
    if (x8_2) {
        ((Owner*)x8_2)->__add_shared();
    }
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_0022240();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_2->v17(&fr0, 0.0f, 0.0f);
    c3.on = false;
    }
    fr0.m8->sub_0022240();
    m2d0.sub_0af8eb0(0);
}
}

namespace at_af9460 {
struct C_af9460_2;
struct C_af9460;
struct C_af9460_1;
struct C_af9460_2 {
    void sub_0af95b0();
};
struct C_af9460 {
    void sub_0af9600();
    void f_af9460();
    char _0[0x80];
    C_af9460_1* m80;
    Owner* m88;
    char _90[0x240];
    C_af9460_2 m2d0;
    char _2d1[0x23f];
    unsigned char m510;
};
struct C_af9460_1 {
    void sub_0fb6b70();
};
void C_af9460::f_af9460() {
    Owner* x19_2;
    C_af9460_1* x20_1;
    bool x21_1;
    m2d0.sub_0af95b0();
    m510 = 0;
    sub_0af9600();
    x20_1 = m80;
    x19_2 = m88;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_1);
    if (x19_2) {
        x19_2->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        cw.on = true;
        x20_1->sub_0fb6b70();
        cw.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_afa220 {
struct C_afa220_0;
struct C_afa220_1;
struct C_afa220_2;
struct C_afa220_3;
struct C_afa220_4;
struct C_afa220_5;
struct C_afa220_0 {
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
    virtual unsigned v18(void*);
};
struct C_afa220_1 {
    char _0[0x58];
    void* m58;
};
struct C_afa220_2 {
    void* m0;
    unsigned long m8;
};
struct C_afa220_3 {
    void* m0;
    unsigned long m8;
};
struct C_afa220_4 {
    void* m0;
    Owner* m8;
};
struct C_afa220_5 {
    char _0[0x460];
    void* m460;
    Owner* m468;
    char _470[0x68];
    C_afa220_1* m4d8;
    char _4e0[0x18];
    C_afa220_0* m4f8;
    char _500[0x8];
    float m508;
    unsigned char m50c;
};
void sub_0022240(void*) noexcept;
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
extern char data_16dc7b9;
extern char data_16e6e49;
void f_afa220(C_afa220_5* x0) {
    void* x0_1;
    void* x0_2;
    C_afa220_0* x0_3;
    C_afa220_0* x0_5;
    void* x1_3;
    C_afa220_1* x20_1;
    Owner* x8_10;
    C_afa220_2 fr20;
    C_afa220_3 fr10;
    C_afa220_4 fr0;
    x0->m508 = 0.2f;
    x0->m50c = 1;
    x20_1 = x0->m4d8;
    fr10.m0 = &data_16e6e49;
    fr10.m8 = 4;
    x0_1 = x20_1->m58;
    if (x0_1) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        sub_10d4ee0(x0_1, &fr20, &fr10);
        x0_2 = x20_1->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        sub_10d4410(x0_2, &fr20, &fr10);
    }
    x0_3 = x0->m4f8;
    x1_3 = x0->m460;
    if (!(x0_3->v18(x1_3) >> 0 & 1)) {
        x0_5 = x0->m4f8;
        fr0.m0 = x0->m460;
        x8_10 = x0->m468;
        fr0.m8 = x8_10;
        if (x8_10) {
            x8_10->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            sub_0022240(fr0.m8);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_5->v17(&fr0, 0.0f, 0.0f);
        c3.on = false;
        }
        sub_0022240(fr0.m8);
    }
}
}

namespace at_afa3e0 {
struct C_afa3e0;
struct C_afa3e0_1;
struct C_afa3e0_2;
struct C_afa3e0_3;
struct C_afa3e0_4;
struct C_afa3e0_5;
struct C_afa3e0 {
    void f_afa3e0();
    char _0[0x2ac];
    unsigned m2ac;
    char _2b0[0x1f8];
    C_afa3e0_3* m4a8;
    char _4b0[0x28];
    C_afa3e0_4* m4d8;
};
struct C_afa3e0_1 {
    void* m0;
    unsigned long m8;
};
struct C_afa3e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_afa3e0_3 {
    char _0[0x2b8];
    void* m2b8;
};
struct C_afa3e0_4 {
    char _0[0x58];
    C_afa3e0_5* m58;
};
struct C_afa3e0_5 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16b6f3c;
extern char data_16dc7b9;
extern char data_16fe2a0;
void C_afa3e0::f_afa3e0() {
    C_afa3e0_1 fr10;
    C_afa3e0_2 fr0;
    m2ac = 0;
    m4a8->m2b8 = &data_16fe2a0;
    C_afa3e0_4* x19_1 = m4d8;
    fr0.m0 = &data_16b6f3c;
    fr0.m8 = 4;
    C_afa3e0_5* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_afa3e0_5* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_afa470 {
struct C_afa470_5;
struct C_afa470;
struct C_afa470_1;
struct C_afa470_2;
struct C_afa470_3;
struct C_afa470_4;
struct C_afa470_5 {
    void sub_0af8eb0(unsigned);
};
struct C_afa470 {
    void sub_0afa710(void*, unsigned);
    unsigned sub_0cc71d0();
    void f_afa470();
    char _0[0x2d0];
    C_afa470_5 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x1fa];
    C_afa470_3* m4d8;
};
struct C_afa470_1 {
    V4 m0;
};
struct C_afa470_2 {
    void* m0;
    unsigned long m8;
};
struct C_afa470_3 {
    char _0[0x58];
    C_afa470_4* m58;
};
struct C_afa470_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16ca020;
extern char data_16dc7b9;
void C_afa470::f_afa470() {
    C_afa470_1 fr10;
    C_afa470_2 fr0;
    fr10.m0 = vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), *(V4*)&nn::util::Vector3f::ConstantUnitY);
    sub_0afa710(&fr10, 2147483647);
    if (sub_0cc71d0() >> 0 & 1) {
        C_afa470_3* x20_1 = m4d8;
        fr0.m0 = &data_16ca020;
        fr0.m8 = 4;
        C_afa470_4* x0_3 = x20_1->m58;
        if (x0_3) {
            *(void**)&fr10 = &data_16dc7b9;
            *(unsigned long*)((char*)&fr10 + 8) = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_afa470_4* x0_4 = x20_1->m58;
            *(void**)&fr10 = &data_16dc7b9;
            *(unsigned long*)((char*)&fr10 + 8) = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
        if (m2dd != 3) {
            m2d0.sub_0af8eb0(3);
        }
    }
}
}

namespace at_afa540 {
struct C_afa540 {
    void f_afa540();
    char _0[0x508];
    float m508;
    unsigned char m50c;
};
void sub_0cc7730();
void C_afa540::f_afa540() {
    m508 = 1.0f;
    m50c = 1;
    sub_0cc7730();
}
}

namespace at_afa560 {
struct C_afa560_2;
struct C_afa560;
struct C_afa560_1;
struct C_afa560_2 {
    void sub_0af8eb0(unsigned);
};
struct C_afa560 {
    void sub_0afa8b0();
    void f_afa560();
    char _0[0x2d0];
    C_afa560_2 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x22a];
    float m508;
    unsigned char m50c;
};
struct C_afa560_1 {
    float m0;
};
extern C_afa560_1 data_1cc6e88;
void C_afa560::f_afa560() {
    float s0_1;
    float s0_2;
    float s0_3;
    sub_0afa8b0();
    s0_1 = m508;
    if (m50c != 0) {
        goto Lafa5a0;
    }
n1:;
    if (!(s0_1 <= 0.0f)) {
        goto Lafa594;
    }
Lafa588:;
    if (m2dd != 4) {
        goto Lafa5c4;
    }
Lafa594:;
    return;
Lafa5a0:;
    s0_2 = s0_1 - data_1cc6e88.m0;
    s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m508 = s0_3;
    if (s0_3 <= 0.0f) {
        goto Lafa588;
    }
    goto Lafa594;
Lafa5c4:;
    m2d0.sub_0af8eb0(4);
}
}

namespace at_afa5e0 {
struct C_afa5e0;
struct C_afa5e0_1;
struct C_afa5e0_2;
struct C_afa5e0_3;
struct C_afa5e0_4;
struct C_afa5e0_5;
struct C_afa5e0 {
    void f_afa5e0();
    char _0[0x2b8];
    unsigned m2b8;
    char _2bc[0x4];
    unsigned m2c0;
    char _2c4[0x1e4];
    C_afa5e0_5* m4a8;
    char _4b0[0x28];
    C_afa5e0_3* m4d8;
};
struct C_afa5e0_1 {
    void* m0;
    unsigned long m8;
};
struct C_afa5e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_afa5e0_3 {
    char _0[0x58];
    C_afa5e0_4* m58;
};
struct C_afa5e0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_afa5e0_5 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16dc7b9;
extern char data_16de788;
extern char data_16fe288;
void C_afa5e0::f_afa5e0() {
    C_afa5e0_1 fr10;
    C_afa5e0_2 fr0;
    m4a8->m2b8 = &data_16fe288;
    C_afa5e0_3* x20_1 = m4d8;
    fr0.m0 = &data_16de788;
    fr0.m8 = 2;
    C_afa5e0_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_afa5e0_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m2c0 = m2b8;
}
}

namespace at_afc2b0 {
struct C_afc2b0 {
    void sub_001bdb0(void*);
    void f_afc2b0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    char _2c8[0x8];
    void* m2d0;
    unsigned m2d8;
    unsigned char m2dc;
    char _2dd[0x23];
    void* m300;
    char _308[0x8];
    void* m310;
    char _318[0x90];
    void* m3a8;
    unsigned char m3b0;
    char _3b1[0x7];
    void* m3b8;
    void* m3c0;
    void* m3c8;
    char _3d0[0x8];
    unsigned m3d8;
    unsigned short m3dc;
    char _3de[0x2];
    unsigned m3e0;
    char _3e4[0x4];
    void* m3e8;
    void* m3f0;
    void* m3f8;
    unsigned m400;
};
extern char data_1b537d0;
extern char data_1bfa570;
extern char data_1bfa6a8;
void C_afc2b0::f_afc2b0(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bfa570;
    m2d8 = 0;
    m2dc = 0;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    *(unsigned short*)((char*)this + 733) = 65535;
    m2d0 = &data_1bfa6a8;
    m3a8 = &data_1b537d0;
    m300 = nullptr;
    m310 = nullptr;
    m3b0 = 0;
    m3d8 = 0;
    m3dc = 0;
    m3e0 = 0;
    *(void**)((char*)this + 974) = nullptr;
    m400 = 0xffffffff;
    unsigned x8_11 = ma4 | 4097;
    m3c8 = nullptr;
    m3c0 = nullptr;
    m3b8 = nullptr;
    m3f8 = nullptr;
    m3f0 = nullptr;
    m3e8 = nullptr;
    ma4 = x8_11;
}
}

namespace at_afd180 {
struct C_afd180_6;
struct C_afd180_5;
struct C_afd180;
struct C_afd180_3;
struct C_afd180_1;
struct C_afd180_2;
struct C_afd180_4;
struct C_afd180_6 {
    void sub_0afd220(unsigned) noexcept;
};
struct C_afd180_5 {
};
struct C_afd180 {
    void f_afd180() noexcept;
    char _0[0x80];
    C_afd180_1* m80;
    char _88[0x1d8];
    C_afd180_5 m260;
    char _261[0x6f];
    C_afd180_6 m2d0;
    char _2d1[0x107];
    float m3d8;
    char _3dc[0x1c];
    C_afd180_4* m3f8;
    unsigned m400;
};
struct C_afd180_3 {
    V4 m0;
};
struct C_afd180_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*) noexcept;
    char _0[0xb0];
    C_afd180_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_afd180_2 {
    void sub_10e98c0(unsigned) noexcept;
};
struct C_afd180_4 {
    char _0[0x8];
    C_afd180_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
extern C_afd180_3 data_1cc6e10;
void C_afd180::f_afd180() noexcept {
    float s0_1;
    C_afd180_1* x0_1;
    C_afd180_2* x0_2;
    C_afd180_1* x20_1;
    C_afd180_3* x8_2;
    C_afd180_4* x8_3;
    unsigned x9_1;
    x0_1 = m80;
    if (!x0_1) {
        goto Lafd204;
    }
n1:;
    x0_1->sub_0fb68e0(&m260);
    x20_1 = m80;
    if (!x20_1) {
        goto Lafd204;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto Lafd1f8;
    }
Lafd1b0:;
    x8_2 = &x20_1->mb0;
Lafd1b4:;
    s0_1 = vGet(x8_2->m0, 1);
    x8_3 = m3f8;
    m3d8 = s0_1;
    if (!x8_3) {
        goto Lafd1e4;
    }
n4:;
    x9_1 = m400;
    if (x9_1 != x8_3->m130) {
        goto Lafd1e4;
    }
n5:;
    x0_2 = x8_3->m8;
    if (!x0_2) {
        goto Lafd1e4;
    }
n6:;
    x0_2->sub_10e98c0(x8_3->m58);
Lafd1e4:;
    m2d0.sub_0afd220(0);
    return;
Lafd1f8:;
    x20_1->sub_0fb63e0();
    goto Lafd1b0;
Lafd204:;
    x8_2 = &data_1cc6e10;
    goto Lafd1b4;
}
}

namespace at_afdd40 {
struct C_afdd40 {
    void f_afdd40();
    char _0[0x3d0];
    float m3d0;
    signed char m3d4;
    signed char m3d5;
};
void C_afdd40::f_afdd40() {
    if ((int)m3d4 >= (int)m3d5) {
        m3d0 = 0.125f;
        *(unsigned short*)((char*)this + 980) = 2048;
    }
}
}

}
// family 0x0af0700 _ZN3per9at_af07008C_af07008f_af0700EPv
// family 0x0af2240 _ZN3per9at_af22408C_af22408f_af2240EPNS0_10C_af2240_5EPNS0_10C_af2240_6E
// family 0x0af29d0 _ZN3per9at_af29d08C_af29d08f_af29d0Ev
// family 0x0af5440 _ZN3per9at_af54408C_af54408f_af5440Ev
// family 0x0af5690 _ZN3per9at_af56908C_af56908f_af5690Ev
// family 0x0af5c80 _ZN3per9at_af5c808C_af5c808f_af5c80Ev
// family 0x0af5fd0 _ZN3per9at_af5fd08C_af5fd08f_af5fd0Ev
// family 0x0af60d0 _ZN3per9at_af60d08C_af60d08f_af60d0Ev
// family 0x0af61d0 _ZN3per9at_af61d08C_af61d08f_af61d0Ev
// family 0x0af6200 _ZN3per9at_af62008C_af62008f_af6200Ev
// family 0x0af6340 _ZN3per9at_af63408C_af63408f_af6340Ev
// family 0x0af6710 _ZN3per9at_af67108C_af67108f_af6710EPvPNS0_10C_af6710_2E
// family 0x0af6780 _ZN3per9at_af67808f_af6780EPNS0_10C_af6780_2EPNS0_10C_af6780_3E
// family 0x0af72c0 _ZN3per9at_af72c08C_af72c08f_af72c0Ev
// family 0x0af8e10 _ZN3per9at_af8e108C_af8e108f_af8e10Ev
// family 0x0af9460 _ZN3per9at_af94608C_af94608f_af9460Ev
// family 0x0afa220 _ZN3per9at_afa2208f_afa220EPNS0_10C_afa220_5E
// family 0x0afa3e0 _ZN3per9at_afa3e08C_afa3e08f_afa3e0Ev
// family 0x0afa470 _ZN3per9at_afa4708C_afa4708f_afa470Ev
// family 0x0afa540 _ZN3per9at_afa5408C_afa5408f_afa540Ev
// family 0x0afa560 _ZN3per9at_afa5608C_afa5608f_afa560Ev
// family 0x0afa5e0 _ZN3per9at_afa5e08C_afa5e08f_afa5e0Ev
// family 0x0afc2b0 _ZN3per9at_afc2b08C_afc2b08f_afc2b0EPv
// family 0x0afd180 _ZN3per9at_afd1808C_afd1808f_afd180Ev
// family 0x0afdd40 _ZN3per9at_afdd408C_afdd408f_afdd40Ev
