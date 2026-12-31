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
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_f00ef0 {
struct C_f00ef0;
struct C_f00ef0_1;
struct C_f00ef0_2;
struct C_f00ef0_3;
struct C_f00ef0_4;
struct C_f00ef0 {
    void f_f00ef0();
    char _0[0xa50];
    C_f00ef0_1* ma50;
    char _a58[0x10];
    C_f00ef0_2* ma68;
    char _a70[0x10];
    C_f00ef0_3* ma80;
    char _a88[0x10];
    C_f00ef0_4* ma98;
};
struct C_f00ef0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f00ef0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f00ef0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f00ef0_4 {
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
void C_f00ef0::f_f00ef0() {
    ma98->v4(1);
    ma98->v24(1.0f);
    ma50->v4(0);
    ma68->v4(0);
    ma80->v4(0);
}
}

namespace at_f00f70 {
struct C_f00f70;
struct C_f00f70_1;
struct C_f00f70_2;
struct C_f00f70_3;
struct C_f00f70_4;
struct C_f00f70 {
    void f_f00f70();
    char _0[0xa50];
    C_f00f70_1* ma50;
    char _a58[0x10];
    C_f00f70_2* ma68;
    char _a70[0x10];
    C_f00f70_3* ma80;
    char _a88[0x10];
    C_f00f70_4* ma98;
};
struct C_f00f70_1 {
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
struct C_f00f70_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f00f70_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f00f70_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f00f70::f_f00f70() {
    ma50->v4(1);
    ma50->v24(1.0f);
    ma68->v4(0);
    ma80->v4(0);
    ma98->v4(0);
}
}

namespace at_f010d0 {
struct C_f010d0_2;
struct C_f010d0;
struct C_f010d0_1;
struct C_f010d0_2 {
    void sub_0efa150(unsigned) noexcept;
};
struct C_f010d0 {
    void sub_0f00f70() noexcept;
    void sub_0f011b0(void*) noexcept;
    void f_f010d0(void* x1);
    char _0[0x80];
    C_f010d0_2 m80;
    char _81[0xc];
    unsigned char m8d;
    char _8e[0x11c9];
    unsigned char m1257;
};
struct C_f010d0_1 {
    char _0[0x510];
    unsigned char m510;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_f010d0::f_f010d0(void* x1) {
    if (m8d != 0) {
        return;
    }
    m1257 = 1;
    sub_0f00f70();
    sub_0f011b0(x1);
    ((C_f010d0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m510 = 1;
    m80.sub_0efa150(41);
}
}

namespace at_f011b0 {
struct C_f011b0_0;
struct C_f011b0_1;
struct C_f011b0_2;
struct C_f011b0_3;
struct C_f011b0_4;
struct C_f011b0_5;
struct C_f011b0_6;
struct C_f011b0_7;
struct C_f011b0_8;
struct C_f011b0_9;
struct C_f011b0_10;
struct C_f011b0_11;
struct C_f011b0_12;
struct C_f011b0_0 {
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
struct C_f011b0_1 {
    char _0[0x191];
    unsigned char m191;
};
struct C_f011b0_2 {
    char _0[0x108];
};
struct C_f011b0_3 {
    char _0[0xf0];
};
struct C_f011b0_4 {
    char _0[0xab0];
    C_f011b0_5* mab0;
    char _ab8[0x10];
    C_f011b0_6* mac8;
    char _ad0[0x10];
    C_f011b0_7* mae0;
    char _ae8[0x10];
    C_f011b0_8* maf8;
    char _b00[0x10];
    C_f011b0_9* mb10;
    char _b18[0x178];
    unsigned char mc90;
    char _c91[0x2f];
    C_f011b0_0* mcc0;
    char _cc8[0x10];
    C_f011b0_10* mcd8;
    char _ce0[0x10];
    C_f011b0_11* mcf0;
    char _cf8[0x10];
    C_f011b0_12* md08;
    unsigned char md10;
    char _d11[0x3df];
    C_f011b0_1* m10f0;
};
struct C_f011b0_5 {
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
struct C_f011b0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f011b0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f011b0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f011b0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f011b0_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f011b0_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f011b0_12 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void sub_0908e90(void*, void*);
void sub_0e6bda0(void*, void*);
void sub_0e6c230(void*) noexcept;
void sub_10de6f0(void*, void*);
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void f_f011b0(C_f011b0_4* x0, void* x1) {
    C_f011b0_0* x0_12;
    C_f011b0_1* x20_1;
    C_f011b0_2 frf8;
    C_f011b0_3 fr8;
    x20_1 = x0->m10f0;
    (unsigned long)__builtin_memset(&frf8, 0, 264);
    sub_0e6bda0(&fr8, &frf8);
    {
    auto c2_ = [&]() INLINE {
        sub_0e6c230(&fr8);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    sub_0908e90(&fr8, x1);
    x20_1->m191 = 1;
    sub_10de6f0(x20_1, &frf8);
    c2.on = false;
    }
    sub_0e6c230(&fr8);
    x0->mab0->v4(1);
    x0->mab0->v24(1.0f);
    x0->mac8->v4(0);
    x0->mae0->v4(0);
    x0->maf8->v4(0);
    x0->mb10->v4(0);
    x0_12 = x0->mcc0;
    x0->mc90 = 1;
    x0_12->v4(1);
    x0->mcd8->v4(0);
    x0->mcf0->v4(0);
    x0->md08->v4(0);
    x0->mcc0->v24(1.0f);
    x0->md10 = 1;
}
}

namespace at_f01330 {
struct C_f01330;
struct C_f01330_1;
struct C_f01330_2;
struct C_f01330_3;
struct C_f01330_4;
struct C_f01330_5;
struct C_f01330 {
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
    virtual unsigned v12();
    void f_f01330();
    char _8[0x124b];
    unsigned char m1253;
};
struct C_f01330_1 {
    char _0[0x510];
    unsigned char m510;
};
struct C_f01330_2 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f01330_3 {
    unsigned char m0;
};
struct C_f01330_4 {
    void sub_091f1b0();
};
struct C_f01330_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0007370();
void sub_001bcf0();
void sub_0ce8540();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f01330_2 data_1c971c0;
extern C_f01330_3 data_1cab1d8;
extern C_f01330_4 data_1cb9fc0;
extern C_f01330_5 data_1cbac92;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_f01330::f_f01330() {
    sub_0ce8540();
    if (data_1cbac92.m0 != 0) {
        data_1cb9fc0.sub_091f1b0();
    }
    if (m1253 != 1) {
        ((C_f01330_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m510 = 0;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c10_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        data_1c971c0.sub_0ecc6e0();
        c10.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(v12());
}
}

namespace at_f02420 {
struct C_f02420_2;
struct C_f02420;
struct C_f02420_1;
struct C_f02420_3;
struct C_f02420_2 {
    void sub_0f024d0();
};
struct C_f02420 {
    void f_f02420();
    char _0[0x80];
    C_f02420_2 m80;
    char _81[0xb87];
    unsigned char mc08;
    char _c09[0x2f];
    C_f02420_1* mc38;
    char _c40[0x28];
    C_f02420_3* mc68;
};
struct C_f02420_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f02420_3 {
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
void C_f02420::f_f02420() {
    m80.sub_0f024d0();
    if (mc08 != 0) {
        C_f02420_1* x0_2 = mc38;
        if (x0_2->m24 == 0) {
            return;
        }
        float s8_1 = x0_2->m20;
        float s0_1 = (float)(x0_2->sub_114c910() & 65535);
        if (s8_1 == s0_1) {
            mc38->v4(0, s0_1);
            mc68->v4(1);
            mc68->v24(1.0f);
            return;
        }
        return;
    }
}
}

namespace at_f02780 {
struct C_f02780_1;
struct C_f02780_2;
struct C_f02780_3;
struct C_f02780;
struct C_f02780_4;
struct C_f02780_5;
struct C_f02780_1 {
    void sub_0f39d80();
};
struct C_f02780_2 {
    void sub_0f39d80();
};
struct C_f02780_3 {
    void sub_0f39d80();
};
struct C_f02780 {
    void f_f02780();
    char _0[0x230];
    unsigned m230;
    char _234[0xc];
    C_f02780_1 m240;
    char _241[0xef];
    C_f02780_2 m330;
    char _331[0xef];
    C_f02780_3 m420;
    char _421[0x87f];
    C_f02780_4* mca0;
    char _ca8[0x10];
    C_f02780_5* mcb8;
};
struct C_f02780_4 {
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
struct C_f02780_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f02780::f_f02780() {
    mca0->v4(1);
    mcb8->v4(0);
    mca0->v24(1.0f);
    m230 = 0xffffffff;
    m240.sub_0f39d80();
    m330.sub_0f39d80();
    m420.sub_0f39d80();
}
}

namespace at_f02800 {
struct C_f02800_2;
struct C_f02800;
struct C_f02800_1;
struct C_f02800_2 {
    void sub_0f02520(unsigned);
};
struct C_f02800 {
    void f_f02800();
    char _0[0x80];
    C_f02800_2 m80;
    char _81[0xc1f];
    C_f02800_1* mca0;
};
struct C_f02800_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f02800::f_f02800() {
    C_f02800_1* x0_1 = mca0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f02520(2);
        return;
    }
}
}

namespace at_f02f20 {
struct C_f02f20_0;
struct C_f02f20_1;
struct C_f02f20_2;
struct C_f02f20_3;
struct C_f02f20_0 {
    void sub_0f02520(unsigned);
};
struct C_f02f20_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f02f20_2 {
    void sub_0f03100(unsigned);
};
struct C_f02f20_3 {
    char _0[0x80];
    C_f02f20_0 m80;
    char _81[0x1af];
    unsigned m230;
    int m234;
    char _238[0x318];
    C_f02f20_2* m550;
    char _558[0x814];
    unsigned md6c;
};
void f_f02f20(C_f02f20_3* x0) {
    C_f02f20_0* x0_3;
    unsigned long x8_1 = (long)x0->m234;
    if (!(x8_1 >> 31 & 1)) {
        C_f02f20_1* x0_1 = *(C_f02f20_1**)((char*)(x8_1 * 240 + (unsigned long)x0) + 784);
        if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
            x0_3 = &x0->m80;
            if (x0->md6c == (unsigned)x0->m234) {
                x0_3->sub_0f02520(0);
                unsigned x1_2 = (unsigned)x0->m234;
                C_f02f20_2* x0_4 = x0->m550;
                x0->m230 = x1_2;
                if (x0_4) {
                    x0_4->sub_0f03100(x1_2);
                    return;
                }
                return;
            }
            x0_3->sub_0f02520(5);
            return;
        }
        return;
    }
    x0_3 = &x0->m80;
    x0_3->sub_0f02520(5);
}
}

namespace at_f02fd0 {
struct C_f02fd0_2;
struct C_f02fd0_1;
struct C_f02fd0;
struct C_f02fd0_2 {
    void sub_0f5be80();
};
struct C_f02fd0_1 {
    void sub_0f02520(unsigned);
};
struct C_f02fd0 {
    void sub_0f03160(unsigned);
    void f_f02fd0();
    char _0[0x80];
    C_f02fd0_1 m80;
    char _81[0x4df];
    C_f02fd0_2 m560;
    char _561[0x6f];
    unsigned char m5d0;
};
void C_f02fd0::f_f02fd0() {
    m560.sub_0f5be80();
    if (m5d0 != 0) {
        return;
    }
    m80.sub_0f02520(2);
    sub_0f03160(2);
}
}

namespace at_f03020 {
struct C_f03020;
struct C_f03020_1;
struct C_f03020_2;
struct C_f03020 {
    void f_f03020();
    char _0[0xca0];
    C_f03020_1* mca0;
    char _ca8[0x10];
    C_f03020_2* mcb8;
};
struct C_f03020_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f03020_2 {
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
void C_f03020::f_f03020() {
    mca0->v4(0);
    mcb8->v4(1);
    mcb8->v24(1.0f);
}
}

namespace at_f03080 {
struct C_f03080_3;
struct C_f03080;
struct C_f03080_1;
struct C_f03080_2;
struct C_f03080_3 {
    void sub_0f02520(unsigned);
};
struct C_f03080 {
    void f_f03080();
    char _0[0x80];
    C_f03080_3 m80;
    char _81[0x1af];
    unsigned m230;
    unsigned m234;
    char _238[0x318];
    C_f03080_2* m550;
    char _558[0x760];
    C_f03080_1* mcb8;
};
struct C_f03080_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f03080_2 {
    void sub_0f03100(unsigned);
};
void C_f03080::f_f03080() {
    C_f03080_1* x0_1 = mcb8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_f03080_2* x0_3 = m550;
        unsigned x8_2 = m234;
        unsigned x1_1 = ((int)x8_2 < 0 ? 4 : x8_2);
        m230 = x1_1;
        if (x0_3) {
            x0_3->sub_0f03100(x1_1);
        }
        m80.sub_0f02520(0);
        return;
    }
}
}

namespace at_f03160 {
struct C_f03160_1;
struct C_f03160_2;
struct C_f03160_3;
struct C_f03160;
struct C_f03160_1 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_f03160_2 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_f03160_3 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_f03160 {
    void f_f03160(unsigned p1);
    char _0[0x234];
    unsigned m234;
    char _238[0x8];
    C_f03160_1 m240;
    char _241[0xef];
    C_f03160_2 m330;
    char _331[0xef];
    C_f03160_3 m420;
};
void C_f03160::f_f03160(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 <= 2) {
        m234 = (unsigned)x1;
        if ((unsigned)x1 != 0) {
            m240.sub_0f39d80();
            if ((unsigned)x1 == 1) {
                m330.sub_0f39d10();
                m420.sub_0f39d80();
                return;
            }
            m330.sub_0f39d80();
            m420.sub_0f39d10();
            return;
        }
        m240.sub_0f39d10();
        m330.sub_0f39d80();
        m420.sub_0f39d80();
        return;
    }
}
}

namespace at_f03330 {
struct C_f03330_3;
struct C_f03330;
struct C_f03330_1;
struct C_f03330_2;
struct C_f03330_4;
struct C_f03330_3 {
};
struct C_f03330 {
    void f_f03330(C_f03330_2* x1);
    char _0[0xa80];
    C_f03330_3 ma80;
    char _a81[0x2df];
    C_f03330_4* md60;
};
struct C_f03330_1 {
    void sub_0f00d00(void*, void*, unsigned);
    char _0[0x208];
};
struct C_f03330_2 {
    void* m0;
};
struct C_f03330_4 {
    void sub_10de6f0(void*);
};
void C_f03330::f_f03330(C_f03330_2* x1) {
    C_f03330_1 fr8;
    if (x1->m0) {
        (unsigned long)__builtin_memset(&fr8, 0, 520);
        fr8.sub_0f00d00(x1, &ma80, 0);
        md60->sub_10de6f0(&fr8);
    }
}
}

namespace at_f033a0 {
struct C_f033a0;
struct C_f033a0_1;
struct C_f033a0_2;
struct C_f033a0_3;
struct C_f033a0_4;
struct C_f033a0_5;
struct C_f033a0_6;
struct C_f033a0 {
    void f_f033a0();
    char _0[0xcd0];
    C_f033a0_1* mcd0;
    char _cd8[0x10];
    C_f033a0_2* mce8;
    char _cf0[0x10];
    C_f033a0_3* md00;
    char _d08[0x10];
    C_f033a0_4* md18;
    char _d20[0x10];
    C_f033a0_5* md30;
    char _d38[0x10];
    C_f033a0_6* md48;
};
struct C_f033a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f033a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f033a0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f033a0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f033a0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f033a0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f033a0::f_f033a0() {
    mcd0->v4(0);
    mce8->v4(0);
    md00->v4(0);
    md18->v4(0);
    md30->v4(0);
    md48->v4(0);
}
}

namespace at_f03430 {
struct C_f03430_4;
struct C_f03430_7;
struct C_f03430;
struct C_f03430_1;
struct C_f03430_2;
struct C_f03430_3;
struct C_f03430_5;
struct C_f03430_6;
struct C_f03430_4 {
    void sub_0f02520(unsigned);
};
struct C_f03430_7 {
};
struct C_f03430 {
    void sub_0f03160(unsigned);
    void sub_0f03330(unsigned);
    void sub_0f033a0();
    void f_f03430(unsigned long x1, C_f03430_2* x2, C_f03430_3* x3);
    char _0[0x70];
    unsigned char m70;
    char _71[0xf];
    C_f03430_4 m80;
    char _81[0xc];
    unsigned char m8d;
    char _8e[0x1aa];
    unsigned m238;
    char _23c[0xec];
    C_f03430_5* m328;
    char _330[0xe8];
    C_f03430_6* m418;
    char _420[0x7e8];
    unsigned char mc08;
    char _c09[0xb7];
    C_f03430_7 mcc0;
};
struct C_f03430_1 {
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
struct C_f03430_2 {
    void* m0;
};
struct C_f03430_3 {
    void* m0;
};
struct C_f03430_5 {
    void sub_0f39e60(void*);
};
struct C_f03430_6 {
    void sub_0f39e60(void*);
};
void C_f03430::f_f03430(unsigned long x1, C_f03430_2* x2, C_f03430_3* x3) {
    m238 = 2;
    sub_0f03330((unsigned)x1);
    if (x2->m0) {
        m328->sub_0f39e60(x2);
    }
    if (x3->m0) {
        m418->sub_0f39e60(x3);
    }
    sub_0f033a0();
    (*(C_f03430_1**)((char*)((long)(int)m238 * 24 + (unsigned long)&mcc0) + 16))->v4(1);
    (*(C_f03430_1**)((char*)((long)(int)m238 * 24 + (unsigned long)&mcc0) + 16))->v24(1.0f);
    if (m8d == 0) {
        m70 = 1;
        mc08 = 0;
        m80.sub_0f02520(1);
    }
    sub_0f03160(0);
}
}

namespace at_f03500 {
struct C_f03500_4;
struct C_f03500_7;
struct C_f03500;
struct C_f03500_1;
struct C_f03500_2;
struct C_f03500_3;
struct C_f03500_5;
struct C_f03500_6;
struct C_f03500_4 {
    void sub_0f02520(unsigned);
};
struct C_f03500_7 {
};
struct C_f03500 {
    void sub_0f03160(unsigned);
    void sub_0f033a0();
    void f_f03500(C_f03500_2* x1, C_f03500_3* x2, unsigned p3);
    char _0[0x70];
    unsigned char m70;
    char _71[0xf];
    C_f03500_4 m80;
    char _81[0xc];
    unsigned char m8d;
    char _8e[0x1aa];
    unsigned m238;
    char _23c[0xec];
    C_f03500_5* m328;
    char _330[0xe8];
    C_f03500_6* m418;
    char _420[0x7e8];
    unsigned char mc08;
    char _c09[0x117];
    C_f03500_7 md20;
};
struct C_f03500_1 {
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
struct C_f03500_2 {
    void* m0;
};
struct C_f03500_3 {
    void* m0;
};
struct C_f03500_5 {
    void sub_0f39e60(unsigned);
};
struct C_f03500_6 {
    void sub_0f39e60(void*);
};
void C_f03500::f_f03500(C_f03500_2* x1, C_f03500_3* x2, unsigned p3) {
    m238 = 2;
    if (x1->m0) {
        m328->sub_0f39e60((unsigned)(unsigned long)x1);
    }
    if (x2->m0) {
        m418->sub_0f39e60(x2);
    }
    sub_0f033a0();
    (*(C_f03500_1**)((char*)((long)(int)m238 * 24 + (unsigned long)&md20) - 32))->v4(1);
    (*(C_f03500_1**)((char*)((long)(int)m238 * 24 + (unsigned long)&md20) - 32))->v24(1.0f);
    if (m8d == 0) {
        m70 = 1;
        mc08 = 0;
        m80.sub_0f02520(1);
    }
    sub_0f03160(p3);
}
}

namespace at_f035d0 {
struct C_f035d0_5;
struct C_f035d0_9;
struct C_f035d0;
struct C_f035d0_1;
struct C_f035d0_2;
struct C_f035d0_3;
struct C_f035d0_4;
struct C_f035d0_6;
struct C_f035d0_7;
struct C_f035d0_8;
struct C_f035d0_5 {
    void sub_0f02520(unsigned);
};
struct C_f035d0_9 {
};
struct C_f035d0 {
    void sub_0f03160(unsigned);
    void sub_0f033a0();
    void f_f035d0(C_f035d0_2* x1, C_f035d0_3* x2, C_f035d0_4* x3);
    char _0[0x70];
    unsigned char m70;
    char _71[0xf];
    C_f035d0_5 m80;
    char _81[0xc];
    unsigned char m8d;
    char _8e[0x1aa];
    unsigned m238;
    char _23c[0xec];
    C_f035d0_6* m328;
    char _330[0xe8];
    C_f035d0_7* m418;
    char _420[0xe8];
    C_f035d0_8* m508;
    char _510[0x6f8];
    unsigned char mc08;
    char _c09[0x117];
    C_f035d0_9 md20;
};
struct C_f035d0_1 {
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
struct C_f035d0_2 {
    void* m0;
};
struct C_f035d0_3 {
    void* m0;
};
struct C_f035d0_4 {
    void* m0;
};
struct C_f035d0_6 {
    void sub_0f39e60(unsigned);
};
struct C_f035d0_7 {
    void sub_0f39e60(void*);
};
struct C_f035d0_8 {
    void sub_0f39e60(void*);
};
void C_f035d0::f_f035d0(C_f035d0_2* x1, C_f035d0_3* x2, C_f035d0_4* x3) {
    m238 = 3;
    if (x1->m0) {
        m328->sub_0f39e60((unsigned)(unsigned long)x1);
    }
    if (x2->m0) {
        m418->sub_0f39e60(x2);
    }
    if (x3->m0) {
        m508->sub_0f39e60(x3);
    }
    sub_0f033a0();
    (*(C_f035d0_1**)((char*)((long)(int)m238 * 24 + (unsigned long)&md20) - 32))->v4(1);
    (*(C_f035d0_1**)((char*)((long)(int)m238 * 24 + (unsigned long)&md20) - 32))->v24(1.0f);
    if (m8d == 0) {
        m70 = 1;
        mc08 = 0;
        m80.sub_0f02520(1);
    }
    sub_0f03160(0);
}
}

namespace at_f03df0 {
struct C_f03df0_2;
struct C_f03df0;
struct C_f03df0_3;
struct C_f03df0_1;
struct C_f03df0_2 {
};
struct C_f03df0 {
    void* f_f03df0();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    C_f03df0_2 m30;
};
struct C_f03df0_3 {
    void sub_0f03b60(void*);
};
struct C_f03df0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    C_f03df0_3 m30;
};
extern char data_1c2b2b8;
void* C_f03df0::f_f03df0() {
    C_f03df0_1* x0_2;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = x0_2->m18;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f03df0_1*)::operator new(96);
    x0_2->m0 = &data_1c2b2b8;
    x0_2->m10 = m10;
    x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m20 = m20;
    x0_2->m28 = m28;
    cw.on = true;
    x0_2->m30.sub_0f03b60(&m30);
    cw.on = false;
    return x0_2;
}
}

namespace at_f03ec0 {
struct C_f03ec0_2;
struct C_f03ec0;
struct C_f03ec0_3;
struct C_f03ec0_1;
struct C_f03ec0_2 {
};
struct C_f03ec0 {
    void f_f03ec0(C_f03ec0_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    C_f03ec0_2 m30;
};
struct C_f03ec0_3 {
    void sub_0f03b60(void*);
};
struct C_f03ec0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    C_f03ec0_3 m30;
};
extern char data_1c2b2b8;
LOCAL void C_f03ec0::f_f03ec0(C_f03ec0_1* x1) {
    Owner* x8_4;
    x1->m0 = &data_1c2b2b8;
    x1->m10 = m10;
    x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m20 = m20;
    x1->m28 = m28;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = x1->m18;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x1->m30.sub_0f03b60(&m30);
    cw.on = false;
}
}

namespace at_f04010 {
struct C_f04010_2;
struct C_f04010;
struct C_f04010_1;
struct C_f04010_2 {
};
struct C_f04010 {
    void f_f04010();
    char _0[0x18];
    Owner* m18;
    char _20[0x10];
    C_f04010_2 m30;
    char _31[0x1f];
    C_f04010_1* m50;
};
struct C_f04010_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_f04010::f_f04010() {
    void* x8_1 = &m30;
    C_f04010_1* x0_1p = m50;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_1 = m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_f04c70 {
struct C_f04c70_2;
struct C_f04c70;
struct C_f04c70_3;
struct C_f04c70_1;
struct C_f04c70_2 {
};
struct C_f04c70 {
    void* f_f04c70();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
    char _54[0xc];
    C_f04c70_2 m60;
};
struct C_f04c70_3 {
    void sub_0f03b60(void*);
};
struct C_f04c70_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
    char _54[0xc];
    C_f04c70_3 m60;
};
extern char data_1c2b300;
void* C_f04c70::f_f04c70() {
    C_f04c70_1* x0_2;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = x0_2->m18;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f04c70_1*)::operator new(144);
    x0_2->m0 = &data_1c2b300;
    x0_2->m10 = m10;
    x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m20 = m20;
    x0_2->m28 = m28;
    x0_2->m30 = m30;
    x0_2->m38 = m38;
    x0_2->m40 = m40;
    x0_2->m48 = m48;
    x0_2->m50 = m50;
    cw.on = true;
    x0_2->m60.sub_0f03b60(&m60);
    cw.on = false;
    return x0_2;
}
}

namespace at_f04d70 {
struct C_f04d70_2;
struct C_f04d70;
struct C_f04d70_3;
struct C_f04d70_1;
struct C_f04d70_2 {
};
struct C_f04d70 {
    void f_f04d70(C_f04d70_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
    char _54[0xc];
    C_f04d70_2 m60;
};
struct C_f04d70_3 {
    void sub_0f03b60(void*);
};
struct C_f04d70_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
    char _54[0xc];
    C_f04d70_3 m60;
};
extern char data_1c2b300;
LOCAL void C_f04d70::f_f04d70(C_f04d70_1* x1) {
    Owner* x8_4;
    x1->m0 = &data_1c2b300;
    x1->m10 = m10;
    x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m20 = m20;
    x1->m28 = m28;
    x1->m30 = m30;
    x1->m38 = m38;
    x1->m40 = m40;
    x1->m48 = m48;
    x1->m50 = m50;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = x1->m18;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x1->m60.sub_0f03b60(&m60);
    cw.on = false;
}
}

namespace at_f059f0 {
struct C_f059f0_2;
struct C_f059f0;
struct C_f059f0_3;
struct C_f059f0_1;
struct C_f059f0_2 {
};
struct C_f059f0 {
    void* f_f059f0();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    char _48[0x8];
    C_f059f0_2 m50;
};
struct C_f059f0_3 {
    void sub_0f03b60(void*);
};
struct C_f059f0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    char _48[0x8];
    C_f059f0_3 m50;
};
extern char data_1c2b348;
void* C_f059f0::f_f059f0() {
    C_f059f0_1* x0_2;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = x0_2->m18;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f059f0_1*)::operator new(128);
    x0_2->m0 = &data_1c2b348;
    x0_2->m10 = m10;
    x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m20 = m20;
    x0_2->m28 = m28;
    x0_2->m30 = m30;
    x0_2->m38 = m38;
    x0_2->m40 = m40;
    cw.on = true;
    x0_2->m50.sub_0f03b60(&m50);
    cw.on = false;
    return x0_2;
}
}

namespace at_f05ae0 {
struct C_f05ae0_2;
struct C_f05ae0;
struct C_f05ae0_3;
struct C_f05ae0_1;
struct C_f05ae0_2 {
};
struct C_f05ae0 {
    void f_f05ae0(C_f05ae0_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    char _48[0x8];
    C_f05ae0_2 m50;
};
struct C_f05ae0_3 {
    void sub_0f03b60(void*);
};
struct C_f05ae0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    char _48[0x8];
    C_f05ae0_3 m50;
};
extern char data_1c2b348;
LOCAL void C_f05ae0::f_f05ae0(C_f05ae0_1* x1) {
    Owner* x8_4;
    x1->m0 = &data_1c2b348;
    x1->m10 = m10;
    x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m20 = m20;
    x1->m28 = m28;
    x1->m30 = m30;
    x1->m38 = m38;
    x1->m40 = m40;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = x1->m18;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x1->m50.sub_0f03b60(&m50);
    cw.on = false;
}
}

namespace at_f05c40 {
struct C_f05c40_2;
struct C_f05c40;
struct C_f05c40_1;
struct C_f05c40_2 {
};
struct C_f05c40 {
    void f_f05c40();
    char _0[0x18];
    Owner* m18;
    char _20[0x30];
    C_f05c40_2 m50;
    char _51[0x1f];
    C_f05c40_1* m70;
};
struct C_f05c40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_f05c40::f_f05c40() {
    void* x8_1 = &m50;
    C_f05c40_1* x0_1p = m70;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_1 = m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_f06010 {
struct C_f06010_2;
struct C_f06010_3;
struct C_f06010_4;
struct C_f06010_5;
struct C_f06010_1;
struct C_f06010;
struct C_f06010_2 {
    void sub_0f39d80();
};
struct C_f06010_3 {
    void sub_0f39d80();
};
struct C_f06010_4 {
    void sub_0f39d80();
};
struct C_f06010_5 {
    void sub_0f5e520();
};
struct C_f06010_1 {
    void sub_0f02520(unsigned);
};
struct C_f06010 {
    void f_f06010();
    char _0[0x80];
    C_f06010_1 m80;
    char _81[0x1bf];
    C_f06010_2 m240;
    char _241[0xef];
    C_f06010_3 m330;
    char _331[0xef];
    C_f06010_4 m420;
    char _421[0x13f];
    C_f06010_5 m560;
};
void C_f06010::f_f06010() {
    m240.sub_0f39d80();
    m330.sub_0f39d80();
    m420.sub_0f39d80();
    m560.sub_0f5e520();
    m80.sub_0f02520(4);
}
}

namespace at_f0c070 {
struct C_f0c070;
struct C_f0c070_1;
struct C_f0c070_3;
struct C_f0c070_2;
struct C_f0c070 {
    void sub_0f15ce0(unsigned, unsigned, unsigned, void*, void*);
    void f_f0c070();
};
struct C_f0c070_1 {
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
};
struct C_f0c070_3 {
    void sub_0cdc9d0(unsigned, unsigned, void*);
};
struct C_f0c070_2 {
    char _0[0x8];
    C_f0c070_3 m8;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_f0c070::f_f0c070() {
    C_f0c070_1 fr0;
    C_f0c070_2* x20_1 = (C_f0c070_2*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    unsigned long x27_1 = 0;
    C_f0c070_3* x21_1 = &x20_1->m8;
    void* x22_2 = &fr0.m48;
    void* x23_1 = &fr0.m18;
    void* x24_1 = &fr0.m30;
    fr0.m50 = nullptr;
    fr0.m58 = nullptr;
    fr0.m40 = nullptr;
    fr0.m48 = nullptr;
    fr0.m30 = nullptr;
    fr0.m38 = nullptr;
    fr0.m20 = nullptr;
    fr0.m28 = nullptr;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    do {
        unsigned long x25_1 = (unsigned)x27_1 & 7;
        if (*(unsigned*)((char*)((char*)x20_1 + ((x27_1 & 0x7fffffff8ul | x25_1) << 2)) + 8) != 0xffffffff) {
            unsigned long x26_1 = x27_1 >> 3;
            x21_1->sub_0cdc9d0((unsigned)x25_1, (unsigned)x26_1, &fr0);
            sub_0f15ce0((unsigned)x25_1, (unsigned)x26_1, 0, &fr0, x21_1);
            sub_0f15ce0((unsigned)x25_1, (unsigned)x26_1, 3, x22_2, x21_1);
            sub_0f15ce0((unsigned)x25_1, (unsigned)x26_1, 1, x23_1, x21_1);
            sub_0f15ce0((unsigned)x25_1, (unsigned)x26_1, 2, x24_1, x21_1);
        }
        x27_1 = x27_1 + 1;
    } while (x27_1 != 64);
}
}

namespace at_f0c930 {
struct C_f0c930;
struct C_f0c930_1;
struct C_f0c930 {
    void* f_f0c930();
    char _0[0x7a40];
    unsigned long m7a40;
};
struct C_f0c930_1 {
    char _0[0x1690];
    unsigned long m1690;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void* C_f0c930::f_f0c930() {
    C_f0c930_1* x9_1 = (C_f0c930_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    unsigned long x8_1 = m7a40;
    x9_1->m1690 = x9_1->m1690 + x8_1;
    m7a40 = 0;
    return this;
}
}

namespace at_f0d620 {
struct C_f0d620_5;
struct C_f0d620_3;
struct C_f0d620;
struct C_f0d620_1;
struct C_f0d620_2;
struct C_f0d620_4;
struct C_f0d620_6;
struct C_f0d620_7;
struct C_f0d620_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0d620_7* v9();
};
struct C_f0d620_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0d620_6* v9();
};
struct C_f0d620 {
    void sub_0f0df30();
    void f_f0d620();
    char _0[0x2d8];
    C_f0d620_3 m2d8;
    char _2e0[0x4ba8];
    C_f0d620_4* m4e88;
    char _4e90[0x1b60];
    C_f0d620_5 m69f0;
    char _69f8[0x10a5];
    unsigned char m7a9d;
    char _7a9e[0x1];
    unsigned char m7a9f;
};
struct C_f0d620_1 {
    char _0[0x58];
    unsigned char m58;
    unsigned char m59;
};
struct C_f0d620_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f0d620_4 {
    void sub_0f665f0();
};
struct C_f0d620_6 {
    char _0[0x18];
    C_f0d620_2* m18;
};
struct C_f0d620_7 {
    char _0[0x18];
    C_f0d620_1* m18;
};
void C_f0d620::f_f0d620() {
    m7a9d = 0;
    sub_0f0df30();
    C_f0d620_1* x8_5 = itself(m69f0).v9()->m18;
    x8_5->m58 = x8_5->m58 | 2;
    itself(m69f0).v9()->m18->m59 = 0;
    C_f0d620_2* x8_11 = itself(m2d8).v9()->m18;
    x8_11->m58 = x8_11->m58 & 254;
    m7a9f = 0;
    m4e88->sub_0f665f0();
}
}

namespace at_f0d7d0 {
struct C_f0d7d0;
struct C_f0d7d0_1;
struct C_f0d7d0_2;
struct C_f0d7d0 {
    void sub_0f0de30();
    void f_f0d7d0();
    char _0[0x7a9d];
    unsigned char m7a9d;
};
struct C_f0d7d0_1 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f0d7d0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_f0d7d0_1 data_1c971c0;
extern C_f0d7d0_2 data_1cab1d8;
void C_f0d7d0::f_f0d7d0() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(39);
    m7a9d = 0;
    sub_0f0de30();
}
}

namespace at_f0d880 {
struct C_f0d880_4;
struct C_f0d880_3;
struct C_f0d880;
struct C_f0d880_1;
struct C_f0d880_2;
struct C_f0d880_5;
struct C_f0d880_6;
struct C_f0d880_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0d880_6* v9();
};
struct C_f0d880_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0d880_5* v9();
};
struct C_f0d880 {
    void sub_0f0df30();
    void f_f0d880();
    char _0[0x2d8];
    C_f0d880_3 m2d8;
    char _2e0[0x6710];
    C_f0d880_4 m69f0;
};
struct C_f0d880_1 {
    char _0[0x58];
    unsigned char m58;
    unsigned char m59;
};
struct C_f0d880_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f0d880_5 {
    char _0[0x18];
    C_f0d880_2* m18;
};
struct C_f0d880_6 {
    char _0[0x18];
    C_f0d880_1* m18;
};
void C_f0d880::f_f0d880() {
    sub_0f0df30();
    C_f0d880_1* x8_4 = itself(m69f0).v9()->m18;
    x8_4->m58 = x8_4->m58 | 2;
    itself(m69f0).v9()->m18->m59 = 0;
    C_f0d880_2* x8_10 = itself(m2d8).v9()->m18;
    x8_10->m58 = x8_10->m58 & 254;
}
}

namespace at_f0d900 {
struct C_f0d900_7;
struct C_f0d900_6;
struct C_f0d900;
struct C_f0d900_1;
struct C_f0d900_2;
struct C_f0d900_3;
struct C_f0d900_4;
struct C_f0d900_5;
struct C_f0d900_7 {
    void sub_0f569c0();
};
struct C_f0d900_6 {
    void sub_0f0afa0(unsigned);
};
struct C_f0d900 {
    void f_f0d900();
    char _0[0x80];
    C_f0d900_6 m80;
    char _81[0x5a57];
    C_f0d900_7 m5ad8;
};
struct C_f0d900_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_f0d900_2 {
    char _0[0x70];
    unsigned char m70;
};
struct C_f0d900_3 {
    void sub_0846e20(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_f0d900_2* m18;
    C_f0d900_1* m20;
};
struct C_f0d900_4 {
    void sub_0ecc6e0();
};
struct C_f0d900_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bc34c8;
extern C_f0d900_4 data_1c971c0;
extern C_f0d900_5 data_1cab1d8;
void C_f0d900::f_f0d900() {
    C_f0d900_1* x19_2;
    C_f0d900_1* x20_1;
    unsigned x21_1;
    C_f0d900_2* x8_5;
    C_f0d900_3 fr8;
    m5ad8.sub_0f569c0();
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n12;
    }
Lf0d934:;
    fr8.sub_0846e20(&data_1c971c0, 40);
    x8_5 = fr8.m18;
    if (!x8_5) {
        goto Lf0d988;
    }
n2:;
    x20_1 = fr8.m20;
    if (!x20_1) {
        goto Lf0da08;
    }
n3:;
    ((Owner*)x20_1)->__add_shared();
    x21_1 = x8_5->m70;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lf0da14;
    }
n4:;
    if (x21_1 != 0) {
        goto Lf0d994;
    }
Lf0d988:;
    m80.sub_0f0afa0(1);
Lf0d994:;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bc34c8;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n8;
    }
Lf0d9a8:;
    if (fr8.m10 == 0) {
        goto Lf0d9b8;
    }
Lf0d9b0:;
    fr8.m8->unlock();
Lf0d9b8:;
    return;
n8:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto Lf0d9b0;
    }
    goto Lf0d9b8;
Lf0da08:;
    if (x8_5->m70 != 0) {
        goto Lf0d994;
    }
    goto Lf0d988;
Lf0da14:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1 != 0) {
        goto Lf0d994;
    }
    goto Lf0d988;
n12:;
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
    goto Lf0d934;
}
}

namespace at_f0dce0 {
struct C_f0dce0_0;
struct C_f0dce0_1;
struct C_f0dce0_2;
struct C_f0dce0_0 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_f0dce0_1 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f0dce0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
unsigned sub_0f8c520();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f0dce0_1 data_1c971c0;
extern C_f0dce0_2 data_1cab1d8;
void f_f0dce0() {
    Owner* x19_3;
    C_f0dce0_0 fr0;
    if (!(sub_0f8c520() >> 0 & 1)) {
        if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            {
            auto c11_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab1d8);
            };
            Guard<decltype(c11_)> c11{c11_, true};
            data_1c971c0.sub_0ecc6e0();
            c11.on = false;
            }
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        data_1c971c0.sub_0eda1b0(1);
        if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            {
            auto c12_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab1d8);
            };
            Guard<decltype(c12_)> c12{c12_, true};
            data_1c971c0.sub_0ecc6e0();
            c12.on = false;
            }
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        fr0.sub_0ed9c00(&data_1c971c0, 2);
        x19_3 = fr0.m8;
        if (x19_3) {
            x19_3->__release_shared();
        }
    }
}
}

namespace at_f0de30 {
struct C_f0de30_3;
struct C_f0de30_5;
struct C_f0de30;
struct C_f0de30_1;
struct C_f0de30_2;
struct C_f0de30_4;
struct C_f0de30_6;
struct C_f0de30_7;
struct C_f0de30_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0de30_6* v9();
};
struct C_f0de30_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0de30_7* v9();
};
struct C_f0de30 {
    void f_f0de30();
    char _0[0x2d8];
    C_f0de30_3 m2d8;
    char _2e0[0x4ba8];
    C_f0de30_4* m4e88;
    char _4e90[0x8c];
    unsigned char m4f1c;
    char _4f1d[0x1ad3];
    C_f0de30_5 m69f0;
    char _69f8[0xf80];
    unsigned m7978;
    unsigned m797c;
    char _7980[0xce];
    unsigned char m7a4e;
    char _7a4f[0x1];
    unsigned long m7a50;
    unsigned char m7a58;
    char _7a59[0x46];
    unsigned char m7a9f;
};
struct C_f0de30_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f0de30_2 {
    char _0[0x58];
    unsigned char m58;
    unsigned char m59;
};
struct C_f0de30_4 {
    void sub_0f66490(unsigned, unsigned);
    void sub_0f665f0();
};
struct C_f0de30_6 {
    char _0[0x18];
    C_f0de30_1* m18;
};
struct C_f0de30_7 {
    char _0[0x18];
    C_f0de30_2* m18;
};
void C_f0de30::f_f0de30() {
    unsigned x20_1 = m7a4e;
    C_f0de30_1* x8_4 = itself(m2d8).v9()->m18;
    x8_4->m58 = x8_4->m58 & 254 | x20_1;
    unsigned long x21_1 = m7a50;
    C_f0de30_2* x8_8 = itself(m69f0).v9()->m18;
    x8_8->m58 = x8_8->m58 | 2;
    itself(m69f0).v9()->m18->m59 = (unsigned)x21_1;
    if (m7a58 != 0) {
        unsigned x1_1 = m7978;
        unsigned x2_1 = m797c;
        m7a9f = 1;
        if (m4f1c != 0) {
            m4e88->sub_0f66490(x1_1, x2_1);
            return;
        }
        return;
    }
    m7a9f = 0;
    m4e88->sub_0f665f0();
}
}

namespace at_f0df30 {
struct C_f0df30_1;
struct C_f0df30_2;
struct C_f0df30;
struct C_f0df30_3;
struct C_f0df30_4;
struct C_f0df30_5;
struct C_f0df30_6;
struct C_f0df30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0df30_3* v9();
};
struct C_f0df30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0df30_4* v9();
};
struct C_f0df30 {
    void f_f0df30();
    char _0[0x2d8];
    C_f0df30_1 m2d8;
    char _2e0[0x6710];
    C_f0df30_2 m69f0;
    char _69f8[0x1056];
    unsigned char m7a4e;
    char _7a4f[0x1];
    void* m7a50;
    unsigned char m7a58;
    char _7a59[0x46];
    unsigned char m7a9f;
};
struct C_f0df30_3 {
    char _0[0x18];
    C_f0df30_5* m18;
};
struct C_f0df30_4 {
    char _0[0x18];
    C_f0df30_6* m18;
};
struct C_f0df30_5 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f0df30_6 {
    char _0[0x59];
    unsigned char m59;
};
void C_f0df30::f_f0df30() {
    m7a4e = itself(m2d8).v9()->m18->m58 & 1;
    m7a50 = (void*)(unsigned long)itself(m69f0).v9()->m18->m59;
    m7a58 = m7a9f;
}
}

namespace at_f0e180 {
struct C_f0e180;
struct C_f0e180_1;
struct C_f0e180 {
    void f_f0e180();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_f0e180_1* m20;
};
struct C_f0e180_1 {
    void sub_0ec3150();
};
extern char data_1c2b4b0;
void C_f0e180::f_f0e180() {
    m0 = &data_1c2b4b0;
    m20->sub_0ec3150();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_f0e1d0 {
struct C_f0e1d0;
struct C_f0e1d0_1;
struct C_f0e1d0 {
    void f_f0e1d0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_f0e1d0_1* m20;
};
struct C_f0e1d0_1 {
    void sub_0ec3150();
};
extern char data_1c2b4b0;
void C_f0e1d0::f_f0e1d0() {
    m0 = &data_1c2b4b0;
    m20->sub_0ec3150();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_f0e2f0 {
struct C_f0e2f0_3;
struct C_f0e2f0;
struct C_f0e2f0_1;
struct C_f0e2f0_2;
struct C_f0e2f0_3 {
    void sub_0f36630();
};
struct C_f0e2f0 {
    void f_f0e2f0();
    char _0[0x8];
    C_f0e2f0_1* m8;
    C_f0e2f0_1* m10;
    char _18[0x110];
    C_f0e2f0_3 m128;
    char _129[0x147];
    unsigned char m270;
};
struct C_f0e2f0_1 {
    C_f0e2f0_2* m0;
    char _8[0x8];
};
struct C_f0e2f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_f0e2f0::f_f0e2f0() {
    C_f0e2f0_1* x20_1 = m8;
    C_f0e2f0_1* x21_1 = m10;
    if (x20_1 != x21_1) {
        do {
            C_f0e2f0_2* x0_1 = x20_1->m0;
            x20_1 = x20_1 + 1;
            x0_1->v5();
        } while (x21_1 != x20_1);
    }
    if (m270 != 0) {
        m128.sub_0f36630();
        return;
    }
}
}

namespace at_f0e6d0 {
struct C_f0e6d0;
struct C_f0e6d0_1;
struct C_f0e6d0_2;
struct C_f0e6d0_3;
struct C_f0e6d0_4;
struct C_f0e6d0_5;
struct C_f0e6d0_6;
struct C_f0e6d0 {
    void f_f0e6d0(C_f0e6d0_4* x1);
    char _0[0x8];
    C_f0e6d0_1* m8;
};
struct C_f0e6d0_1 {
    char _0[0x7a9e];
    unsigned char m7a9e;
};
struct C_f0e6d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0e6d0_5* v9(void*);
    char _8[0xe0];
    C_f0e6d0_3* me8;
};
struct C_f0e6d0_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f0e6d0_4 {
    C_f0e6d0_2* m0;
};
struct C_f0e6d0_5 {
    char _0[0x18];
    C_f0e6d0_6* m18;
};
struct C_f0e6d0_6 {
    char _0[0x59];
    unsigned char m59;
};
void C_f0e6d0::f_f0e6d0(C_f0e6d0_4* x1) {
    C_f0e6d0_1* x20_1 = m8;
    C_f0e6d0_2* x0_1 = x1->m0;
    if (x0_1->v9(x1)->m18->m59 != 0) {
        unsigned long x8_6 = x20_1->m7a9e;
        C_f0e6d0_3* x9_2 = x1->m0->me8;
        x9_2->m58 = x9_2->m58 & 254 | (unsigned)x8_6;
    }
}
}

namespace at_f0f140 {
struct C_f0f140;
struct C_f0f140_1;
struct C_f0f140_2;
struct C_f0f140_3;
struct C_f0f140 {
    void f_f0f140();
    C_f0f140_1* m0;
};
struct C_f0f140_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f0f140_3* v9();
    void sub_0f59540();
};
struct C_f0f140_2 {
    char _0[0x58];
    unsigned char m58;
    unsigned char m59;
};
struct C_f0f140_3 {
    char _0[0x18];
    C_f0f140_2* m18;
};
void C_f0f140::f_f0f140() {
    m0->sub_0f59540();
    C_f0f140_1* x19_2 = m0;
    C_f0f140_2* x8_3 = x19_2->v9()->m18;
    x8_3->m58 = x8_3->m58 | 2;
    x19_2->v9()->m18->m59 = 0;
}
}

}
// family 0x0f00ef0 _ZN3per9at_f00ef08C_f00ef08f_f00ef0Ev
// family 0x0f00f70 _ZN3per9at_f00f708C_f00f708f_f00f70Ev
// family 0x0f010d0 _ZN3per9at_f010d08C_f010d08f_f010d0EPv
// family 0x0f011b0 _ZN3per9at_f011b08f_f011b0EPNS0_10C_f011b0_4EPv
// family 0x0f01330 _ZN3per9at_f013308C_f013308f_f01330Ev
// family 0x0f02420 _ZN3per9at_f024208C_f024208f_f02420Ev
// family 0x0f02780 _ZN3per9at_f027808C_f027808f_f02780Ev
// family 0x0f02800 _ZN3per9at_f028008C_f028008f_f02800Ev
// family 0x0f02f20 _ZN3per9at_f02f208f_f02f20EPNS0_10C_f02f20_3E
// family 0x0f02fd0 _ZN3per9at_f02fd08C_f02fd08f_f02fd0Ev
// family 0x0f03020 _ZN3per9at_f030208C_f030208f_f03020Ev
// family 0x0f03080 _ZN3per9at_f030808C_f030808f_f03080Ev
// family 0x0f03160 _ZN3per9at_f031608C_f031608f_f03160Ej
// family 0x0f03330 _ZN3per9at_f033308C_f033308f_f03330EPNS0_10C_f03330_2E
// family 0x0f033a0 _ZN3per9at_f033a08C_f033a08f_f033a0Ev
// family 0x0f03430 _ZN3per9at_f034308C_f034308f_f03430EmPNS0_10C_f03430_2EPNS0_10C_f03430_3E
// family 0x0f03500 _ZN3per9at_f035008C_f035008f_f03500EPNS0_10C_f03500_2EPNS0_10C_f03500_3Ej
// family 0x0f035d0 _ZN3per9at_f035d08C_f035d08f_f035d0EPNS0_10C_f035d0_2EPNS0_10C_f035d0_3EPNS0_10C_f035d0_4E
// family 0x0f03df0 _ZN3per9at_f03df08C_f03df08f_f03df0Ev
// family 0x0f03ec0 _ZN3per9at_f03ec08C_f03ec08f_f03ec0EPNS0_10C_f03ec0_1E
// family 0x0f04010 _ZN3per9at_f040108C_f040108f_f04010Ev
// family 0x0f04c70 _ZN3per9at_f04c708C_f04c708f_f04c70Ev
// family 0x0f04d70 _ZN3per9at_f04d708C_f04d708f_f04d70EPNS0_10C_f04d70_1E
// family 0x0f059f0 _ZN3per9at_f059f08C_f059f08f_f059f0Ev
// family 0x0f05ae0 _ZN3per9at_f05ae08C_f05ae08f_f05ae0EPNS0_10C_f05ae0_1E
// family 0x0f05c40 _ZN3per9at_f05c408C_f05c408f_f05c40Ev
// family 0x0f06010 _ZN3per9at_f060108C_f060108f_f06010Ev
// family 0x0f0c070 _ZN3per9at_f0c0708C_f0c0708f_f0c070Ev
// family 0x0f0c930 _ZN3per9at_f0c9308C_f0c9308f_f0c930Ev
// family 0x0f0d620 _ZN3per9at_f0d6208C_f0d6208f_f0d620Ev
// family 0x0f0d7d0 _ZN3per9at_f0d7d08C_f0d7d08f_f0d7d0Ev
// family 0x0f0d880 _ZN3per9at_f0d8808C_f0d8808f_f0d880Ev
// family 0x0f0d900 _ZN3per9at_f0d9008C_f0d9008f_f0d900Ev
// family 0x0f0dce0 _ZN3per9at_f0dce08f_f0dce0Ev
// family 0x0f0de30 _ZN3per9at_f0de308C_f0de308f_f0de30Ev
// family 0x0f0df30 _ZN3per9at_f0df308C_f0df308f_f0df30Ev
// family 0x0f0e180 _ZN3per9at_f0e1808C_f0e1808f_f0e180Ev
// family 0x0f0e1d0 _ZN3per9at_f0e1d08C_f0e1d08f_f0e1d0Ev
// family 0x0f0e2f0 _ZN3per9at_f0e2f08C_f0e2f08f_f0e2f0Ev
// family 0x0f0e6d0 _ZN3per9at_f0e6d08C_f0e6d08f_f0e6d0EPNS0_10C_f0e6d0_4E
// family 0x0f0f140 _ZN3per9at_f0f1408C_f0f1408f_f0f140Ev
