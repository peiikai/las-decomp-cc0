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

namespace per {
namespace at_be1080 {
struct C_be1080_4;
struct C_be1080;
struct C_be1080_1;
struct C_be1080_2;
struct C_be1080_3;
struct C_be1080_4 {
};
struct C_be1080 {
    unsigned sub_0bdfc20(unsigned) noexcept;
    void sub_0be0190(unsigned) noexcept;
    void f_be1080(unsigned p1);
    char _0[0x2b0];
    C_be1080_4 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0x20a];
    unsigned char m4c8;
    char _4c9[0x7];
    unsigned char m4d0;
};
struct C_be1080_1 {
    void sub_0bdca30(unsigned) noexcept;
};
struct C_be1080_2 {
    char _0[0x4b8];
    C_be1080_3* m4b8;
    Owner* m4c0;
};
struct C_be1080_3 {
    char _0[0x1b8c];
    unsigned m1b8c;
    char _1b90[0x319];
    unsigned char m1ea9;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_be1080::f_be1080(unsigned p1) {
    C_be1080_1* ad0 = (C_be1080_1*)&m2b0;
    if (m2bd != 0) {
        return;
    }
    if (sub_0bdfc20(p1) >> 0 & 1) {
        sub_0be0190(p1);
        m4d0 = p1;
        ad0->sub_0bdca30(1);
        C_be1080_2* x20_2 = (C_be1080_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_be1080_3* x21_3 = x20_2->m4b8;
        Owner* x20_3 = x20_2->m4c0;
        if (x20_3) {
            x20_3->__add_shared();
            x20_3->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_3);
        if (x20_3) {
            x20_3->__release_shared();
        }
        if (x22_1) {
            x21_3->m1ea9 = 5;
            x21_3->m1b8c = x21_3->m1b8c | 16;
            m4c8 = 1;
        }
        if (x20_3) {
            x20_3->__release_shared();
        }
        return;
    }
    ad0->sub_0bdca30(2);
}
}

namespace at_be1b60 {
struct C_be1b60 {
    void* sub_001bdb0(void*);
    void* f_be1b60(void* x1);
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
    void* m3c0;
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    void* m3e8;
    void* m3f0;
    void* m3f8;
    void* m400;
    void* m408;
    unsigned m410;
    unsigned m414;
    unsigned m418;
};
extern char data_1b537d0;
extern char data_1c05bf0;
extern char data_1c05d28;
void* C_be1b60::f_be1b60(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1c05bf0;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2b0 = &data_1c05d28;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m388 = &data_1b537d0;
    m390 = 0;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = nullptr;
    m3b8 = nullptr;
    m3c0 = nullptr;
    m3c8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = nullptr;
    m3e8 = nullptr;
    m3f0 = nullptr;
    m3f8 = nullptr;
    m400 = nullptr;
    m408 = nullptr;
    m410 = 0;
    m414 = 50331649;
    m418 = 0;
    ma4 = ma4 | 4096;
    return x0_1;
}
}

namespace at_be2160 {
struct C_be2160_1;
struct C_be2160;
struct C_be2160_1 {
    void sub_002c060(unsigned);
};
struct C_be2160 {
    void sub_001de40() noexcept;
    void f_be2160() noexcept;
    char _0[0x260];
    C_be2160_1 m260;
    char _261[0x1b6];
    unsigned char m417;
};
void C_be2160::f_be2160() noexcept {
    m260.sub_002c060(m417);
    sub_001de40();
}
}

namespace at_be23b0 {
struct C_be23b0 {
    void sub_0fac040();
    void f_be23b0();
    char _0[0x414];
    unsigned char m414;
};
void C_be23b0::f_be23b0() {
    if (m414 != 0) {
        return;
    }
    sub_0fac040();
}
}

namespace at_be2770 {
struct C_be2770;
struct C_be2770_1;
struct C_be2770_3;
struct C_be2770_2;
struct C_be2770 {
    C_be2770_1 f_be2770();
    char _0[0x8];
    C_be2770_2* m8;
};
struct C_be2770_1 {
    C_be2770_1() {}
    C_be2770_1(const C_be2770_1&);
    void* m0;
};
struct C_be2770_3 {
    void sub_0be27c0();
};
struct C_be2770_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_be2770_3 m2b0;
    char _2b1[0x163];
    unsigned char m414;
};
C_be2770_1 C_be2770::f_be2770() {
    C_be2770_1 result;
    C_be2770_2* x20_1 = m8;
    if ((x20_1->m40 & 0xc0000117) == 279) {
        x20_1->m2b0.sub_0be27c0();
        x20_1->m414 = 0;
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_be3710 {
struct C_be3710_4;
struct C_be3710_5;
struct C_be3710;
struct C_be3710_1;
struct C_be3710_2;
struct C_be3710_3;
struct C_be3710_4 {
};
struct C_be3710_5 {
};
struct C_be3710 {
    void f_be3710();
    char _0[0x1b0];
    C_be3710_4 m1b0;
    char _1b1[0xff];
    C_be3710_5 m2b0;
    char _2b1[0x12f];
    void* m3e0;
    Owner* m3e8;
    char _3f0[0x10];
    void* m400;
    Owner* m408;
};
struct C_be3710_1 {
    void sub_0e3ea00(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_be3710_2 {
    void* m0;
    Owner* m8;
};
struct C_be3710_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16cedd5;
void C_be3710::f_be3710() {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x2_1;
    void* x4_1;
    void* x8_1;
    void* x8_6;
    Owner* x9_3;
    C_be3710_1 fr20;
    C_be3710_2 fr10;
    C_be3710_3 fr0;
    x8_1 = m3e0;
    x19_1 = m3e8;
    x2_1 = &m1b0;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr0.m0 = &data_16cedd5;
    x4_1 = &m2b0;
    fr0.m8 = 17;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr20.sub_0e3ea00(this, x2_1, &fr10, x4_1, &fr0);
    c4.on = false;
    }
    x8_6 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x19_2 = m408;
    m400 = x8_6;
    m408 = x9_3;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr10.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_be38b0 {
struct C_be38b0_2;
struct C_be38b0;
struct C_be38b0_1;
struct C_be38b0_2 {
    void sub_0be2810(unsigned);
};
struct C_be38b0 {
    void f_be38b0();
    char _0[0x2b0];
    C_be38b0_2 m2b0;
    char _2b1[0x15f];
    float m410;
    char _414[0x1];
    unsigned char m415;
};
struct C_be38b0_1 {
    float m0;
};
extern C_be38b0_1 data_1cc6e88;
void C_be38b0::f_be38b0() {
    if (m415 == 0) {
        return;
    }
    float s0_2 = m410 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m410 = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    m2b0.sub_0be2810(1);
}
}

namespace at_be3910 {
struct C_be3910;
struct C_be3910_1;
struct C_be3910_2;
struct C_be3910_3;
struct C_be3910_4;
struct C_be3910 {
    void sub_0be3b80(unsigned);
    void f_be3910();
    char _0[0x400];
    C_be3910_3* m400;
    char _408[0xe];
    unsigned char m416;
};
struct C_be3910_1 {
    void* m0;
    unsigned long m8;
};
struct C_be3910_2 {
    void* m0;
    unsigned long m8;
};
struct C_be3910_3 {
    char _0[0x58];
    C_be3910_4* m58;
};
struct C_be3910_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e6ef9;
void C_be3910::f_be3910() {
    C_be3910_1 fr10;
    C_be3910_2 fr0;
    if (m416 != 0) {
        C_be3910_3* x20_1 = m400;
        fr0.m0 = &data_16e6ef9;
        fr0.m8 = 4;
        C_be3910_4* x0_1 = x20_1->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_be3910_4* x0_2 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
        }
    }
    sub_0be3b80(1);
}
}

namespace at_be39a0 {
struct C_be39a0_2;
struct C_be39a0;
struct C_be39a0_1;
struct C_be39a0_2 {
    void sub_0be2810(unsigned);
};
struct C_be39a0 {
    void f_be39a0();
    char _0[0x2b0];
    C_be39a0_2 m2b0;
    char _2b1[0x12f];
    C_be39a0_1* m3e0;
};
struct C_be39a0_1 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual unsigned v22();
    virtual unsigned v23(unsigned);
};
void C_be39a0::f_be39a0() {
    unsigned x8_3 = m3e0->v20();
    C_be39a0_1* x0_3 = m3e0;
    if (x8_3 >> 0 & 1) {
        if ((int)x0_3->v22() >= 10) {
            m2b0.sub_0be2810(2);
            return;
        }
        return;
    }
    if (!(x0_3->v23(0) >> 0 & 1)) {
        return;
    }
    m2b0.sub_0be2810(2);
}
}

namespace at_be3a20 {
struct C_be3a20;
struct C_be3a20_1;
struct C_be3a20_2;
struct C_be3a20_3;
struct C_be3a20_4;
struct C_be3a20_5;
struct C_be3a20_6;
struct C_be3a20_7;
struct C_be3a20 {
    void f_be3a20();
    char _0[0x3d0];
    C_be3a20_6* m3d0;
    char _3d8[0x8];
    C_be3a20_7* m3e0;
    char _3e8[0x8];
    C_be3a20_5* m3f0;
    char _3f8[0x8];
    C_be3a20_3* m400;
    char _408[0xe];
    unsigned char m416;
};
struct C_be3a20_1 {
    void* m0;
    unsigned long m8;
};
struct C_be3a20_2 {
    void* m0;
    unsigned long m8;
};
struct C_be3a20_3 {
    char _0[0x58];
    C_be3a20_4* m58;
};
struct C_be3a20_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_be3a20_5 {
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
struct C_be3a20_6 {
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
struct C_be3a20_7 {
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
extern char data_16b6d64;
extern char data_16dc7b9;
void C_be3a20::f_be3a20() {
    C_be3a20_1 fr10;
    C_be3a20_2 fr0;
    if (m416 != 0) {
        C_be3a20_3* x20_1 = m400;
        fr0.m0 = &data_16b6d64;
        fr0.m8 = 8;
        C_be3a20_4* x0_1 = x20_1->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_be3a20_4* x0_2 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
        }
    }
    C_be3a20_5* x0_3 = m3f0;
    x0_3->v21(0);
    C_be3a20_6* x0_4 = m3d0;
    bool x8_7 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_7 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
    C_be3a20_7* x0_5 = m3e0;
    bool x8_9 = isActive((const void*)x0_5);
    x0_5->m40 = x0_5->m40 & 0xfffffffe;
    if (x8_9 != isActive((const void*)x0_5)) {
        [&]() INLINE noexcept { x0_5->v10(); }();
    }
}
}

namespace at_be3b20 {
struct C_be3b20;
struct C_be3b20_1;
struct C_be3b20_2;
struct C_be3b20_3;
struct C_be3b20 {
    void sub_0fac040();
    void f_be3b20();
    char _0[0x400];
    C_be3b20_2* m400;
};
struct C_be3b20_1 {
    void* m0;
    unsigned long m8;
};
struct C_be3b20_2 {
    char _0[0x58];
    C_be3b20_3* m58;
};
struct C_be3b20_3 {
    unsigned sub_10d5400(void*, void*);
};
extern char data_16b6d64;
extern char data_16dc7b9;
void C_be3b20::f_be3b20() {
    C_be3b20_1 fr0;
    C_be3b20_2* x8_1 = m400;
    fr0.m0 = &data_16b6d64;
    fr0.m8 = 8;
    C_be3b20_3* x0_1 = x8_1->m58;
    if (!x0_1 || !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        sub_0fac040();
    }
}
}

namespace at_be46e0 {
struct C_be46e0_2;
struct C_be46e0;
struct C_be46e0_1;
struct C_be46e0_3;
struct C_be46e0_4;
struct C_be46e0_2 {
};
struct C_be46e0 {
    void sub_001da50();
    void f_be46e0();
    void* m0;
    char _8[0x2c8];
    void* m2d0;
    char _2d8[0x8];
    C_be46e0_2 m2e0;
    char _2e1[0x1f];
    C_be46e0_1* m300;
    char _308[0x1b0];
    Owner* m4b8;
    char _4c0[0x8];
    Owner* m4c8;
    char _4d0[0x8];
    C_be46e0_3* m4d8;
    char _4e0[0x8];
    C_be46e0_4* m4e8;
    char _4f0[0x8];
    Owner* m4f8;
    char _500[0x8];
    Owner* m508;
    char _510[0x8];
    Owner* m518;
    char _520[0x8];
    Owner* m528;
    char _530[0x8];
    Owner* m538;
    char _540[0x8];
    Owner* m548;
    char _550[0x8];
    Owner* m558;
    char _560[0x8];
    Owner* m568;
    char _570[0x8];
    Owner* m578;
};
struct C_be46e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_be46e0_3 {
    void sub_0022240();
};
struct C_be46e0_4 {
    void sub_0022240();
};
extern char data_1b52ef0;
extern char data_1c05dd8;
void C_be46e0::f_be46e0() {
    Owner* x20_1 = m578;
    m0 = &data_1c05dd8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m568;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m558;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m548;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m538;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m528;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m518;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m508;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m4f8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    m4e8->sub_0022240();
    m4d8->sub_0022240();
    Owner* x20_10 = m4c8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m4b8;
    if (x20_11) {
        x20_11->__release_shared();
    }
    C_be46e0_1* x0_3p = m300;
    m2d0 = &data_1b52ef0;
    if ((void*)&m2e0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    sub_001da50();
}
}

namespace at_be60f0 {
struct C_be60f0;
struct C_be60f0_1;
struct C_be60f0_2;
struct C_be60f0 {
    void sub_001de40() noexcept;
    void f_be60f0() noexcept;
    char _0[0x58c];
    unsigned char m58c;
};
struct C_be60f0_1 {
    char _0[0x4b8];
    C_be60f0_2* m4b8;
    Owner* m4c0;
};
struct C_be60f0_2 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_be60f0::f_be60f0() noexcept {
    C_be60f0_1* x20_1 = (C_be60f0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_be60f0_2* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1 && m58c != 0) {
        unsigned x8_5 = x21_2->m1b8c;
        if (x8_5 >> 22 & 1) {
            x21_2->m1b8c = x8_5 & 0xffbfffff;
        }
    }
    sub_001de40();
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_be6370 {
struct C_be6370_3;
struct C_be6370_2;
struct C_be6370;
struct C_be6370_1;
struct C_be6370_4;
struct C_be6370_3 {
    void sub_0be63f0(unsigned);
};
struct C_be6370_2 {
};
struct C_be6370 {
    void sub_0be63c0();
    void f_be6370();
    char _0[0x80];
    C_be6370_1* m80;
    char _88[0x1d8];
    C_be6370_2 m260;
    char _261[0x6f];
    C_be6370_3 m2d0;
    char _2d1[0x24f];
    C_be6370_4* m520;
    char _528[0x64];
    unsigned char m58c;
};
struct C_be6370_1 {
    void sub_0fb68e0(void*);
};
struct C_be6370_4 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16ff6dc;
void C_be6370::f_be6370() {
    C_be6370_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m520->m2b8 = &data_16ff6dc;
    sub_0be63c0();
    m58c = 0;
    m2d0.sub_0be63f0(0);
}
}

namespace at_be63c0 {
struct C_be63c0 {
    void sub_0be65b0(float);
    void sub_0be66f0(unsigned, unsigned);
    void f_be63c0();
};
void C_be63c0::f_be63c0() {
    sub_0be65b0(0.0f);
    sub_0be66f0(0, 0);
}
}

namespace at_be65b0 {
struct C_be65b0;
struct C_be65b0_1;
struct C_be65b0_2;
struct C_be65b0 {
    void f_be65b0(float s0);
    char _0[0x550];
    C_be65b0_1* m550;
    char _558[0x8];
    void* m560;
    Owner* m568;
};
struct C_be65b0_1 {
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
    virtual void v18(void*, float);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual float v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
};
struct C_be65b0_2 {
    void* m0;
    Owner* m8;
};
void C_be65b0::f_be65b0(float s0) {
    float s0_2;
    C_be65b0_1* x0_1;
    C_be65b0_1* x0_2;
    C_be65b0_1* x0_3;
    Owner* x20_1;
    Owner* x8_6;
    C_be65b0_2 fr0;
    x0_1 = m550;
    s0_2 = x0_1->v24() - s0;
    if (!(s0_2 <= 1.1920928955078125e-07f) || !(s0_2 >= -1.1920928955078125e-07f)) {
        x0_2 = m550;
        fr0.m0 = m560;
        x8_6 = m568;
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
        x0_2->v18(&fr0, s0);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x0_3 = m550;
        x0_3->v28();
    }
}
}

namespace at_be6c40 {
struct C_be6c40;
struct C_be6c40_1;
struct C_be6c40_3;
struct C_be6c40_2;
struct C_be6c40 {
    C_be6c40_1 f_be6c40();
    char _0[0x8];
    C_be6c40_2* m8;
};
struct C_be6c40_1 {
    C_be6c40_1() {}
    C_be6c40_1(const C_be6c40_1&);
    void* m0;
};
struct C_be6c40_3 {
    void sub_0be6c90();
};
struct C_be6c40_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x28c];
    C_be6c40_3 m2d0;
};
C_be6c40_1 C_be6c40::f_be6c40() {
    C_be6c40_1 result;
    C_be6c40_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m2d0.sub_0be6c90();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_be7190 {
struct C_be7190_6;
struct C_be7190;
struct C_be7190_1;
struct C_be7190_2;
struct C_be7190_3;
struct C_be7190_4;
struct C_be7190_5;
struct C_be7190_6 {
    void sub_0be63f0(unsigned);
};
struct C_be7190 {
    void f_be7190();
    char _0[0x80];
    C_be7190_5* m80;
    char _88[0x248];
    C_be7190_6 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
};
struct C_be7190_1 {
    float m0;
};
struct C_be7190_2 {
    char _0[0x4b8];
    C_be7190_3* m4b8;
    Owner* m4c0;
};
struct C_be7190_3 {
    char _0[0x80];
    C_be7190_4* m80;
};
struct C_be7190_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_be7190_1 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_be7190_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_be7190_1 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_be7190_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_be7190::f_be7190() {
    C_be7190_1* x8_5;
    C_be7190_1* x8_7;
    C_be7190_2* x20_1 = (C_be7190_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_be7190_3* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1) {
        C_be7190_4* x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x8_5 = &x21_3->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        float s8_1 = x8_5->m0;
        C_be7190_5* x21_4 = m80;
        if (x21_4) {
            if (x21_4->me0 != 0) {
                [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
            }
            x8_7 = &x21_4->mb0;
        } else {
            x8_7 = &data_1cc6e10;
        }
        float s0_2 = s8_1 - x8_7->m0;
        float s0_3 = (s0_2 > 0.0f ? s0_2 : -s0_2);
        if (!(s0_3 <= 1.7999999523162842f)) {
            if (s0_3 >= 3.0f && m2dd != 0) {
                m2d0.sub_0be63f0(0);
            }
        } else {
            if (m2dd != 2) {
                m2d0.sub_0be63f0(2);
            }
        }
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_be73c0 {
struct C_be73c0 {
    void sub_0be7b40();
    void f_be73c0();
    char _0[0x580];
    float m580;
    unsigned char m584;
};
void C_be73c0::f_be73c0() {
    sub_0be7b40();
    m580 = 0.2f;
    m584 = 1;
}
}

namespace at_be7400 {
struct C_be7400_2;
struct C_be7400;
struct C_be7400_1;
struct C_be7400_2 {
    void sub_0be63f0(unsigned);
};
struct C_be7400 {
    void f_be7400();
    char _0[0x2d0];
    C_be7400_2 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x2a2];
    float m580;
    unsigned char m584;
};
struct C_be7400_1 {
    float m0;
};
extern C_be7400_1 data_1cc6e88;
void C_be7400::f_be7400() {
    float s0_1;
    float s0_2;
    float s0_3;
    s0_1 = m580;
    if (m584 != 0) {
        goto Lbe7424;
    }
n1:;
    if (!(s0_1 <= 0.0f)) {
        goto Lbe7420;
    }
Lbe7414:;
    if (m2dd != 3) {
        goto Lbe7448;
    }
Lbe7420:;
    return;
Lbe7424:;
    s0_2 = s0_1 - data_1cc6e88.m0;
    s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m580 = s0_3;
    if (s0_3 <= 0.0f) {
        goto Lbe7414;
    }
    goto Lbe7420;
Lbe7448:;
    m2d0.sub_0be63f0(3);
}
}

namespace at_be7460 {
struct C_be7460;
struct C_be7460_1;
struct C_be7460_2;
struct C_be7460_3;
struct C_be7460_4;
struct C_be7460 {
    void f_be7460();
    char _0[0x2ac];
    unsigned m2ac;
    char _2b0[0x290];
    C_be7460_3* m540;
    char _548[0x44];
    unsigned char m58c;
};
struct C_be7460_1 {
    void* m0;
    unsigned long m8;
};
struct C_be7460_2 {
    void* m0;
    unsigned long m8;
};
struct C_be7460_3 {
    char _0[0x58];
    C_be7460_4* m58;
};
struct C_be7460_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16b6f3c;
extern char data_16dc7b9;
void C_be7460::f_be7460() {
    C_be7460_1 fr10;
    C_be7460_2 fr0;
    C_be7460_3* x20_1 = m540;
    m2ac = 0;
    fr0.m0 = &data_16b6f3c;
    fr0.m8 = 4;
    C_be7460_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_be7460_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m58c = 0;
}
}

namespace at_be7960 {
struct C_be7960;
struct C_be7960_1;
struct C_be7960 {
    void f_be7960();
    char _0[0x520];
    C_be7960_1* m520;
};
struct C_be7960_1 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16ff6dc;
void C_be7960::f_be7960() {
    m520->m2b8 = &data_16ff6dc;
}
}

namespace at_be7980 {
struct C_be7980 {
    void f_be7980();
    char _0[0x580];
    float m580;
    unsigned char m584;
};
void C_be7980::f_be7980() {
    m580 = 1.0f;
    m584 = 1;
}
}

namespace at_be79a0 {
struct C_be79a0_2;
struct C_be79a0;
struct C_be79a0_1;
struct C_be79a0_2 {
    void sub_0be63f0(unsigned);
};
struct C_be79a0 {
    void f_be79a0();
    char _0[0x2d0];
    C_be79a0_2 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x2a2];
    float m580;
    unsigned char m584;
};
struct C_be79a0_1 {
    float m0;
};
extern C_be79a0_1 data_1cc6e88;
void C_be79a0::f_be79a0() {
    float s0_1;
    float s0_2;
    float s0_3;
    s0_1 = m580;
    if (m584 != 0) {
        goto Lbe79c4;
    }
n1:;
    if (!(s0_1 <= 0.0f)) {
        goto Lbe79c0;
    }
Lbe79b4:;
    if (m2dd != 5) {
        goto Lbe79e8;
    }
Lbe79c0:;
    return;
Lbe79c4:;
    s0_2 = s0_1 - data_1cc6e88.m0;
    s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m580 = s0_3;
    if (s0_3 <= 0.0f) {
        goto Lbe79b4;
    }
    goto Lbe79c0;
Lbe79e8:;
    m2d0.sub_0be63f0(5);
}
}

namespace at_be7a00 {
struct C_be7a00;
struct C_be7a00_1;
struct C_be7a00_2;
struct C_be7a00_3;
struct C_be7a00_4;
struct C_be7a00 {
    void f_be7a00();
    char _0[0x540];
    C_be7a00_3* m540;
};
struct C_be7a00_1 {
    void* m0;
    unsigned long m8;
};
struct C_be7a00_2 {
    void* m0;
    unsigned long m8;
};
struct C_be7a00_3 {
    char _0[0x58];
    C_be7a00_4* m58;
};
struct C_be7a00_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16de788;
void C_be7a00::f_be7a00() {
    C_be7a00_1 fr10;
    C_be7a00_2 fr0;
    C_be7a00_3* x19_1 = m540;
    fr0.m0 = &data_16de788;
    fr0.m8 = 2;
    C_be7a00_4* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_be7a00_4* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_be7a80 {
struct C_be7a80_1;
struct C_be7a80;
struct C_be7a80_1 {
    void sub_0be63f0(unsigned);
};
struct C_be7a80 {
    unsigned sub_0cc7390(unsigned);
    void f_be7a80();
    char _0[0x2d0];
    C_be7a80_1 m2d0;
    char _2d1[0x7];
    unsigned m2d8;
    char _2dc[0x1];
    unsigned char m2dd;
};
void C_be7a80::f_be7a80() {
    if (!(sub_0cc7390(m2d8) >> 0 & 1) || m2dd == 6) {
        return;
    }
    m2d0.sub_0be63f0(6);
}
}

namespace at_be7ad0 {
struct C_be7ad0 {
    void f_be7ad0();
    char _0[0x580];
    float m580;
    unsigned char m584;
};
void C_be7ad0::f_be7ad0() {
    m580 = 0.2f;
    m584 = 1;
}
}

namespace at_be7af0 {
struct C_be7af0_2;
struct C_be7af0;
struct C_be7af0_1;
struct C_be7af0_2 {
    void sub_0be63f0(unsigned);
};
struct C_be7af0 {
    void f_be7af0();
    char _0[0x2d0];
    C_be7af0_2 m2d0;
    char _2d1[0xc];
    unsigned char m2dd;
    char _2de[0x2a2];
    float m580;
    unsigned char m584;
};
struct C_be7af0_1 {
    float m0;
};
extern C_be7af0_1 data_1cc6e88;
void C_be7af0::f_be7af0() {
    float s0_1;
    float s0_2;
    float s0_3;
    s0_1 = m580;
    if (m584 != 0) {
        goto Lbe7b08;
    }
n1:;
    if (s0_1 <= 0.0f) {
        goto Lbe7b28;
    }
Lbe7b04:;
    return;
Lbe7b08:;
    s0_2 = s0_1 - data_1cc6e88.m0;
    s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m580 = s0_3;
    if (!(s0_3 <= 0.0f)) {
        goto Lbe7b04;
    }
Lbe7b28:;
    if (m2dd == 0) {
        goto Lbe7b04;
    }
n4:;
    m2d0.sub_0be63f0(0);
}
}

namespace at_be7b40 {
struct C_be7b40 {
    void sub_0be65b0(float);
    void sub_0be66f0(unsigned, unsigned);
    void f_be7b40();
};
void C_be7b40::f_be7b40() {
    sub_0be65b0(1.0f);
    sub_0be66f0(1, 1);
}
}

namespace at_be7cb0 {
struct C_be7cb0_0;
struct C_be7cb0_1;
struct C_be7cb0_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_be7cb0_1 {
    unsigned short m0;
};
void sub_0be4300(void*) noexcept;
void sub_0be7da0(void*, unsigned, void*);
LOCAL void f_be7cb0(C_be7cb0_0* x0, C_be7cb0_1* x1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    unsigned x21_1;
    void* x22_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x1->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_0be4300(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0be7da0(x22_2, x21_1, x3);
        cw.on = false;
    }
    sub_0be4300(x19_1);
}
}

namespace at_bea660 {
struct C_bea660_4;
struct C_bea660;
struct C_bea660_2;
struct C_bea660_1;
struct C_bea660_3;
struct C_bea660_4 {
    V4 sub_07c5d80(float);
};
struct C_bea660 {
    float sub_0cc3fe0();
    void f_bea660();
    char _0[0x80];
    C_bea660_1* m80;
    char _88[0x2a0];
    C_bea660_4 m328;
    char _329[0x3];
    float m32c;
};
struct C_bea660_2 {
    V4 m0;
};
struct C_bea660_1 {
    V4 sub_0fb63e0();
    void sub_0fb6e00(void*);
    char _0[0xb0];
    C_bea660_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_bea660_3 {
    V4 m0;
};
extern C_bea660_2 data_1cc6e10;
void C_bea660::f_bea660() {
    C_bea660_1* x0_2;
    C_bea660_2* x8_2;
    C_bea660_3 fr0;
    sub_0cc3fe0();
    m328.sub_07c5d80(1.0f);
    C_bea660_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x0_2 = m80;
        x8_2 = &x20_1->mb0;
    } else {
        x0_2 = nullptr;
        x8_2 = &data_1cc6e10;
    }
    fr0.m0 = vAdd(x8_2->m0, vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m32c));
    if (x0_2) {
        x0_2->sub_0fb6e00(&fr0);
    }
}
}

namespace at_bea930 {
struct C_bea930_0;
struct C_bea930_1;
struct C_bea930_2;
struct C_bea930_3;
struct C_bea930_4;
struct C_bea930_0 {
    void* m0;
    unsigned long m8;
};
struct C_bea930_1 {
    void* m0;
    unsigned long m8;
};
struct C_bea930_2 {
    char _0[0x58];
    C_bea930_3* m58;
};
struct C_bea930_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_bea930_4 {
    char _0[0x318];
    C_bea930_2* m318;
};
unsigned sub_0cc4340(unsigned, void*);
extern char data_16c0f14;
extern char data_16dc7b9;
bool f_bea930(C_bea930_4* x0, void* x1) {
    C_bea930_0 fr10;
    C_bea930_1 fr0;
    unsigned x0_1 = sub_0cc4340((unsigned)(unsigned long)x0, x1);
    if (x0_1 >> 0 & 1) {
        C_bea930_2* x20_2 = x0->m318;
        fr0.m0 = &data_16c0f14;
        fr0.m8 = 3;
        C_bea930_3* x0_2 = x20_2->m58;
        if (x0_2) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4ee0(&fr10, &fr0);
            C_bea930_3* x0_3 = x20_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4410(&fr10, &fr0);
        }
    }
    return (bool)(x0_1 & 1 & 1);
}
}

namespace at_bea9c0 {
struct C_bea9c0;
struct C_bea9c0_1;
struct C_bea9c0_2;
struct C_bea9c0_3;
struct C_bea9c0_4;
struct C_bea9c0 {
    void f_bea9c0();
    char _0[0x305];
    unsigned char m305;
    char _306[0x12];
    C_bea9c0_3* m318;
};
struct C_bea9c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_bea9c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_bea9c0_3 {
    char _0[0x58];
    C_bea9c0_4* m58;
};
struct C_bea9c0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_bea9c0::f_bea9c0() {
    C_bea9c0_1 fr10;
    C_bea9c0_2 fr0;
    m305 = 1;
    C_bea9c0_3* x8_2 = m318;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    C_bea9c0_4* x0_1 = x8_2->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_beaa20 {
struct C_beaa20;
struct C_beaa20_1;
struct C_beaa20_2;
struct C_beaa20_3;
struct C_beaa20_4;
struct C_beaa20 {
    void f_beaa20();
    char _0[0x318];
    C_beaa20_3* m318;
};
struct C_beaa20_1 {
    void* m0;
    unsigned long m8;
};
struct C_beaa20_2 {
    void* m0;
    unsigned long m8;
};
struct C_beaa20_3 {
    char _0[0x58];
    C_beaa20_4* m58;
};
struct C_beaa20_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_beaa20::f_beaa20() {
    C_beaa20_1 fr10;
    C_beaa20_2 fr0;
    C_beaa20_3* x8_1 = m318;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    C_beaa20_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_beb420 {
struct C_beb420;
struct C_beb420_1;
struct C_beb420_3;
struct C_beb420_2;
struct C_beb420 {
    C_beb420_1 f_beb420();
    char _0[0x8];
    C_beb420_2* m8;
};
struct C_beb420_1 {
    C_beb420_1() {}
    C_beb420_1(const C_beb420_1&);
    void* m0;
};
struct C_beb420_3 {
    void sub_0beb470();
};
struct C_beb420_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x2fc];
    C_beb420_3 m340;
};
C_beb420_1 C_beb420::f_beb420() {
    C_beb420_1 result;
    C_beb420_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m340.sub_0beb470();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_beba70 {
struct C_beba70_2;
struct C_beba70;
struct C_beba70_1;
struct C_beba70_2 {
};
struct C_beba70 {
    void f_beba70();
    char _0[0x340];
    C_beba70_2 m340;
    char _341[0x3f];
    C_beba70* m380;
    Method m388;
    Method m398;
    Method m3a8;
    Method m3b8;
    Method m3c8;
    Method m3d8;
    Method m3e8;
    Method m3f8;
    Method m408;
    Method m418;
    Method m428;
    Method m438;
    Method m448;
    Method m458;
    Method m468;
    char _478[0x8];
    unsigned char m480;
    char _481[0x7];
    void* m488;
    void* m490;
    void* m498;
    void* m4a0;
    void* m4a8;
};
struct C_beba70_1 {
    void sub_0beaeb0(unsigned);
};
struct At { void sub_0bebb90(); void sub_0bebba0(); void sub_0bebc20(); void sub_0bebc60(); void sub_0bebed0(); void sub_0bebf30(); void sub_0bec010(); void sub_0bec070(); void sub_0bec160(); };
extern char data_16b86fd;
extern char data_16c9e40;
extern char data_16d2952;
extern char data_16d4204;
extern char data_16d45e3;
void C_beba70::f_beba70() {
    C_beba70_1* ad0 = (C_beba70_1*)&m340;
    m380 = this;
    m388 = (Method)nullptr;
    m398 = (Method)&At::sub_0bebb90;
    m3a8 = (Method)nullptr;
    m488 = &data_16d2952;
    m3b8 = (Method)&At::sub_0bebba0;
    m3c8 = (Method)&At::sub_0bebc20;
    m3d8 = (Method)nullptr;
    m490 = &data_16d45e3;
    m3e8 = (Method)&At::sub_0bebc60;
    m3f8 = (Method)&At::sub_0bebed0;
    m408 = (Method)nullptr;
    m498 = &data_16c9e40;
    m418 = (Method)&At::sub_0bebf30;
    m428 = (Method)&At::sub_0bec010;
    m438 = (Method)nullptr;
    m4a0 = &data_16d4204;
    m448 = (Method)&At::sub_0bec070;
    m480 = 0;
    m458 = (Method)&At::sub_0bec160;
    m468 = (Method)nullptr;
    m4a8 = &data_16b86fd;
    ad0->sub_0beaeb0(0);
}
}

namespace at_bebba0 {
struct C_bebba0;
struct C_bebba0_1;
struct C_bebba0_2;
struct C_bebba0_3;
struct C_bebba0_4;
struct C_bebba0 {
    void f_bebba0();
    char _0[0x318];
    C_bebba0_3* m318;
    char _320[0x1c8];
    unsigned short m4e8;
};
struct C_bebba0_1 {
    void* m0;
    unsigned long m8;
};
struct C_bebba0_2 {
    void* m0;
    unsigned long m8;
};
struct C_bebba0_3 {
    char _0[0x58];
    C_bebba0_4* m58;
};
struct C_bebba0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_bebba0::f_bebba0() {
    C_bebba0_1 fr10;
    C_bebba0_2 fr0;
    C_bebba0_3* x20_1 = m318;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    C_bebba0_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_bebba0_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m4e8 = 0;
}
}

namespace at_bebc20 {
struct C_bebc20 {
    void sub_0cc6af0();
    void f_bebc20();
    char _0[0x4e8];
    unsigned short m4e8;
};
void C_bebc20::f_bebc20() {
    sub_0cc6af0();
    unsigned x8_1 = m4e8;
    if (x8_1 <= 7) {
        m4e8 = x8_1 + 1;
    }
}
}

namespace at_bebed0 {
struct C_bebed0_1;
struct C_bebed0;
struct C_bebed0_1 {
    void sub_0beaeb0(unsigned);
};
struct C_bebed0 {
    void sub_0bec190();
    void f_bebed0();
    char _0[0x340];
    C_bebed0_1 m340;
    char _341[0x173];
    short m4b4;
    short m4b6;
};
void C_bebed0::f_bebed0() {
    sub_0bec190();
    unsigned x8_1 = (unsigned)m4b4;
    unsigned x9_1 = (unsigned)m4b6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m4b4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    m340.sub_0beaeb0(3);
}
}

namespace at_bec010 {
struct C_bec010_1;
struct C_bec010;
struct C_bec010_1 {
    void sub_0beaeb0(unsigned);
};
struct C_bec010 {
    void sub_0bec190();
    void f_bec010();
    char _0[0x340];
    C_bec010_1 m340;
    char _341[0x173];
    short m4b4;
    short m4b6;
};
void C_bec010::f_bec010() {
    sub_0bec190();
    unsigned x8_1 = (unsigned)m4b4;
    unsigned x9_1 = (unsigned)m4b6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m4b4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    m340.sub_0beaeb0(4);
}
}

namespace at_bec160 {
struct C_bec160 {
    void sub_0fac040();
    void f_bec160();
    char _0[0x4b4];
    short m4b4;
    short m4b6;
};
void C_bec160::f_bec160() {
    unsigned x8_1 = (unsigned)m4b4;
    unsigned x9_1 = (unsigned)m4b6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m4b4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    sub_0fac040();
}
}

namespace at_bec190 {
struct C_bec190;
struct C_bec190_1;
struct C_bec190 {
    void f_bec190();
    char _0[0x308];
    C_bec190_1* m308;
    char _310[0x1d0];
    float m4e0;
    short m4e4;
    short m4e6;
};
struct C_bec190_1 {
    void sub_0bec230(float);
};
float lib_sinf(float) noexcept __asm__("sinf");
void C_bec190::f_bec190() {
    float s0_4;
    unsigned x9_1 = (unsigned)m4e4;
    unsigned x8_1 = (unsigned)m4e6;
    if ((int)x9_1 < (int)x8_1) {
        float s0_2 = 0.0f;
        m4e4 = x9_1 + 1;
        if (x8_1 != 0) {
            unsigned x9_3 = (unsigned)(short)(x9_1 + 1);
            if (x9_3 != 0) {
                if ((int)x9_3 < (int)x8_1) {
                    s0_2 = (float)(int)x9_3 * m4e0 * 1.5707963705062866f;
                } else {
                    s0_2 = 1.5707963705062866f;
                }
            }
        }
        float s0_3 = sinf(s0_2);
        s0_4 = s0_3 + (1.0f - s0_3) * 9.999999747378752e-05f;
    } else {
        s0_4 = 1.0f;
    }
    m308->sub_0bec230(s0_4);
}
}

namespace at_bec500 {
struct C_bec500_3;
struct C_bec500;
struct C_bec500_1;
struct C_bec500_2;
struct C_bec500_3 {
    void sub_0beaeb0(unsigned);
};
struct C_bec500 {
    void sub_0cc40d0(unsigned, void*);
    void f_bec500(unsigned long x1, void* x2, C_bec500_1* x3);
    char _0[0x328];
    unsigned char m328;
    char _329[0x3];
    unsigned m32c;
    unsigned long m330;
    unsigned m338;
    float m33c;
    C_bec500_3 m340;
    char _341[0x18f];
    void* m4d0;
    void* m4d8;
};
struct C_bec500_1 {
    void* m0;
    void* m8;
};
struct C_bec500_2 {
    float m0;
};
extern C_bec500_2 data_1cc6e7c;
void C_bec500::f_bec500(unsigned long x1, void* x2, C_bec500_1* x3) {
    sub_0cc40d0((unsigned)x1, x2);
    m330 = 0x3f80000041f00000ul;
    float s0_2 = 30.0f / data_1cc6e7c.m0;
    m338 = 0;
    m328 = 1;
    m32c = 0;
    m33c = s0_2;
    m4d8 = x3->m8;
    m4d0 = x3->m0;
    m340.sub_0beaeb0(1);
}
}

namespace at_bec570 {
struct C_bec570 {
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
    void sub_0fac040();
    void f_bec570();
    char _8[0x38];
    unsigned m40;
    char _44[0x309];
    unsigned char m34d;
    char _34e[0x19a];
    unsigned short m4e8;
};
void C_bec570::f_bec570() {
    if (m40 >> 31 & 1 || m34d != 1 || m4e8 > 7) {
        return;
    }
    v43();
    sub_0fac040();
}
}

}
// family 0x0be1080 _ZN3per9at_be10808C_be10808f_be1080Ej
// family 0x0be1b60 _ZN3per9at_be1b608C_be1b608f_be1b60EPv
// family 0x0be2160 _ZN3per9at_be21608C_be21608f_be2160Ev
// family 0x0be23b0 _ZN3per9at_be23b08C_be23b08f_be23b0Ev
// family 0x0be2770 _ZN3per9at_be27708C_be27708f_be2770Ev
// family 0x0be3710 _ZN3per9at_be37108C_be37108f_be3710Ev
// family 0x0be38b0 _ZN3per9at_be38b08C_be38b08f_be38b0Ev
// family 0x0be3910 _ZN3per9at_be39108C_be39108f_be3910Ev
// family 0x0be39a0 _ZN3per9at_be39a08C_be39a08f_be39a0Ev
// family 0x0be3a20 _ZN3per9at_be3a208C_be3a208f_be3a20Ev
// family 0x0be3b20 _ZN3per9at_be3b208C_be3b208f_be3b20Ev
// family 0x0be46e0 _ZN3per9at_be46e08C_be46e08f_be46e0Ev
// family 0x0be60f0 _ZN3per9at_be60f08C_be60f08f_be60f0Ev
// family 0x0be6370 _ZN3per9at_be63708C_be63708f_be6370Ev
// family 0x0be63c0 _ZN3per9at_be63c08C_be63c08f_be63c0Ev
// family 0x0be65b0 _ZN3per9at_be65b08C_be65b08f_be65b0Ef
// family 0x0be6c40 _ZN3per9at_be6c408C_be6c408f_be6c40Ev
// family 0x0be7190 _ZN3per9at_be71908C_be71908f_be7190Ev
// family 0x0be73c0 _ZN3per9at_be73c08C_be73c08f_be73c0Ev
// family 0x0be7400 _ZN3per9at_be74008C_be74008f_be7400Ev
// family 0x0be7460 _ZN3per9at_be74608C_be74608f_be7460Ev
// family 0x0be7960 _ZN3per9at_be79608C_be79608f_be7960Ev
// family 0x0be7980 _ZN3per9at_be79808C_be79808f_be7980Ev
// family 0x0be79a0 _ZN3per9at_be79a08C_be79a08f_be79a0Ev
// family 0x0be7a00 _ZN3per9at_be7a008C_be7a008f_be7a00Ev
// family 0x0be7a80 _ZN3per9at_be7a808C_be7a808f_be7a80Ev
// family 0x0be7ad0 _ZN3per9at_be7ad08C_be7ad08f_be7ad0Ev
// family 0x0be7af0 _ZN3per9at_be7af08C_be7af08f_be7af0Ev
// family 0x0be7b40 _ZN3per9at_be7b408C_be7b408f_be7b40Ev
// family 0x0be7cb0 _ZN3per9at_be7cb08f_be7cb0EPNS0_10C_be7cb0_0EPNS0_10C_be7cb0_1EPvS5_
// family 0x0bea660 _ZN3per9at_bea6608C_bea6608f_bea660Ev
// family 0x0bea930 _ZN3per9at_bea9308f_bea930EPNS0_10C_bea930_4EPv
// family 0x0bea9c0 _ZN3per9at_bea9c08C_bea9c08f_bea9c0Ev
// family 0x0beaa20 _ZN3per9at_beaa208C_beaa208f_beaa20Ev
// family 0x0beb420 _ZN3per9at_beb4208C_beb4208f_beb420Ev
// family 0x0beba70 _ZN3per9at_beba708C_beba708f_beba70Ev
// family 0x0bebba0 _ZN3per9at_bebba08C_bebba08f_bebba0Ev
// family 0x0bebc20 _ZN3per9at_bebc208C_bebc208f_bebc20Ev
// family 0x0bebed0 _ZN3per9at_bebed08C_bebed08f_bebed0Ev
// family 0x0bec010 _ZN3per9at_bec0108C_bec0108f_bec010Ev
// family 0x0bec160 _ZN3per9at_bec1608C_bec1608f_bec160Ev
// family 0x0bec190 _ZN3per9at_bec1908C_bec1908f_bec190Ev
// family 0x0bec500 _ZN3per9at_bec5008C_bec5008f_bec500EmPvPNS0_10C_bec500_1E
// family 0x0bec570 _ZN3per9at_bec5708C_bec5708f_bec570Ev
