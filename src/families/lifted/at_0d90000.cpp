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
namespace at_d91ee0 {
struct C_d91ee0_0;
struct C_d91ee0_1;
struct C_d91ee0_2;
struct C_d91ee0_3;
struct C_d91ee0_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_d91ee0_1 {
    void* m0;
};
struct C_d91ee0_2 {
    C_d91ee0_3* m0;
};
struct C_d91ee0_3 {
    char _0[0x30];
    void* m30;
};
C_d91ee0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_d91ee0(C_d91ee0_2* x0, unsigned p1) {
    unsigned char frc_; C_d91ee0_0& frc = *(C_d91ee0_0*)&frc_;
    frc.m0 = p1;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc) & 1;
    }
    C_d91ee0_1* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_d92460 {
struct C_d92460_0 {
    char _0[0x15b3];
    unsigned char m15b3;
};
unsigned sub_0d92480(unsigned);
unsigned f_d92460(C_d92460_0* x0) {
    if (x0->m15b3 == 0) {
        return 0;
    }
    return sub_0d92480((unsigned)(unsigned long)x0);
}
}

namespace at_d928b0 {
struct C_d928b0;
struct C_d928b0_1;
struct C_d928b0_2;
struct C_d928b0 {
    unsigned f_d928b0();
    char _0[0x15b6];
    unsigned char m15b6;
    unsigned char m15b7;
    unsigned char m15b8;
    unsigned char m15b9;
    unsigned char m15ba;
    unsigned char m15bb;
    unsigned char m15bc;
    unsigned char m15bd;
    unsigned char m15be;
    char _15bf[0x3];
    unsigned char m15c2;
    unsigned char m15c3;
    unsigned char m15c4;
};
struct C_d928b0_1 {
    unsigned char m0;
};
struct C_d928b0_2 {
    unsigned char m0;
};
C_d928b0_2* sub_0d929f0(unsigned);
extern C_d928b0_1 data_17021db;
extern C_d928b0_1 data_17021dc;
extern C_d928b0_1 data_17021dd;
extern C_d928b0_1 data_17021de;
extern C_d928b0_1 data_17021df;
extern C_d928b0_1 data_17021e0;
extern C_d928b0_1 data_17021e1;
extern C_d928b0_1 data_17021e2;
extern C_d928b0_1 data_17021e3;
extern C_d928b0_1 data_17021e4;
extern C_d928b0_1 data_17021e5;
extern C_d928b0_1 data_17021e6;
unsigned C_d928b0::f_d928b0() {
    C_d928b0_1* x8_4;
    if (m15b6 != 0) {
        x8_4 = &data_17021db;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15b7 != 0) {
        x8_4 = &data_17021dc;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15b8 != 0) {
        x8_4 = &data_17021dd;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15b9 != 0) {
        x8_4 = &data_17021de;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15bb != 0) {
        x8_4 = &data_17021df;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15ba != 0) {
        x8_4 = &data_17021e0;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15bc != 0) {
        x8_4 = &data_17021e1;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15bd != 0) {
        x8_4 = &data_17021e2;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15be != 0) {
        x8_4 = &data_17021e3;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15c2 != 0) {
        x8_4 = &data_17021e4;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15c3 != 0) {
        x8_4 = &data_17021e5;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    if (m15c4 != 0) {
        x8_4 = &data_17021e6;
        return sub_0d929f0(x8_4->m0)->m0;
    }
    return 0;
}
}

namespace at_d929f0 {
struct C_d929f0;
struct C_d929f0_1;
struct C_d929f0 {
    void* sub_0d92a70();
    void* f_d929f0();
};
struct C_d929f0_1 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d929f0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16c6981;
extern char data_1b50ee0;
void* C_d929f0::f_d929f0() {
    void* x0_1;
    C_d929f0_1* x0_4;
    x0_1 = sub_0d92a70();
    if (x0_1) {
        return ((char*)x0_1 + 17);
    }
    x0_4 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16c6981);
    cw.on = false;
    x0_4->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_4, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
}
}

namespace at_d936c0 {
struct C_d936c0;
struct C_d936c0_1;
struct C_d936c0_2;
struct C_d936c0_3;
struct C_d936c0 {
    unsigned f_d936c0(C_d936c0_3* x1);
    char _0[0x8];
    C_d936c0_2* m8;
};
struct C_d936c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(void*);
};
struct C_d936c0_2 {
    char _0[0x20];
    C_d936c0_1* m20;
};
struct C_d936c0_3 {
    unsigned sub_0d92480();
    char _0[0x15b3];
    unsigned char m15b3;
};
unsigned C_d936c0::f_d936c0(C_d936c0_3* x1) {
    unsigned x0_1;
    C_d936c0_1* x0_4;
    C_d936c0_2* x20_1;
    if (x1->m15b3 != 0) {
        goto Ld936e8;
    }
Ld936d8:;
    x0_1 = 0;
Ld936dc:;
    return x0_1;
Ld936e8:;
    x20_1 = m8;
    if (!(x1->sub_0d92480() >> 0 & 1)) {
        goto Ld936d8;
    }
n2:;
    x0_4 = x20_1->m20;
    if (x0_4 && !(x0_4->v6(x1) >> 0 & 1)) {
        goto Ld936d8;
    }
Ld93718:;
    x0_1 = 1;
    goto Ld936dc;
}
}

namespace at_d93bd0 {
struct C_d93bd0;
struct C_d93bd0_1;
struct C_d93bd0_2;
struct C_d93bd0_3;
struct C_d93bd0 {
    unsigned f_d93bd0(C_d93bd0_3* x1);
    char _0[0x8];
    C_d93bd0_2* m8;
};
struct C_d93bd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(void*);
};
struct C_d93bd0_2 {
    char _0[0x20];
    C_d93bd0_1* m20;
};
struct C_d93bd0_3 {
    unsigned sub_0d8e250();
    char _0[0x15b2];
    unsigned char m15b2;
    char _15b3[0x14d];
    unsigned m1700;
    char _1704[0x244];
    void* m1948;
    char _1950[0x23c];
    unsigned char m1b8c;
};
unsigned C_d93bd0::f_d93bd0(C_d93bd0_3* x1) {
    unsigned x0_1;
    C_d93bd0_1* x0_2;
    C_d93bd0_2* x20_1;
    if (x1->m15b2 != 0) {
        goto Ld93bf8;
    }
Ld93be8:;
    x0_1 = 0;
Ld93bec:;
    return x0_1;
Ld93bf8:;
    x20_1 = m8;
    if ((unsigned long)x1->m1b8c >> 2 & 1 && !(x1->sub_0d8e250() >> 0 & 1) || x1->m1948 || (x1->m1700 & 960) == 384) {
        goto Ld93be8;
    }
n4:;
    x0_2 = x20_1->m20;
    if (x0_2 && !(x0_2->v6(x1) >> 0 & 1)) {
        goto Ld93be8;
    }
Ld93c40:;
    x0_1 = 1;
    goto Ld93bec;
}
}

namespace at_d94c30 {
struct C_d94c30;
struct C_d94c30_1;
struct C_d94c30_2;
struct C_d94c30_3;
struct C_d94c30 {
    void sub_0d94b00();
    void f_d94c30();
    char _0[0x8];
    C_d94c30_1* m8;
    char _10[0x13];
    unsigned char m23;
    char _24[0x1];
    unsigned char m25;
    char _26[0x2];
    unsigned m28;
    unsigned short m2c;
    char _2e[0x1];
    unsigned char m2f;
};
struct C_d94c30_1 {
    char _0[0x30];
    C_d94c30_2* m30;
    char _38[0x8];
    C_d94c30_3* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d94c30_2 {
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
struct C_d94c30_3 {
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
void C_d94c30::f_d94c30() {
    sub_0d94b00();
    C_d94c30_1* x21_1 = m8;
    if (x21_1->m91 != 0) {
        C_d94c30_2* x0_1 = x21_1->m30;
        x21_1->m91 = 0;
        x0_1->v21(0);
        C_d94c30_3* x8_4 = x21_1->m40;
        void* x20_1 = x21_1->m48;
        if (isAlive(Copy((const void*)x8_4, (Owner*)x20_1))) {
            C_d94c30_3* x0_2 = x21_1->m40;
            x0_2->v21(0);
        }
    }
    *(unsigned short*)((char*)this + 33) = 0;
    m25 = 0;
    m23 = 0;
    m2f = 0;
    m2c = 0;
    m28 = 0;
}
}

namespace at_d956d0 {
struct C_d956d0;
struct C_d956d0_1;
struct C_d956d0_2;
struct C_d956d0_3;
struct C_d956d0_4;
struct C_d956d0_5;
struct C_d956d0_6;
struct C_d956d0 {
    void sub_0d94b00();
    void f_d956d0();
    C_d956d0_5* m0;
    char _8[0x10];
    C_d956d0_1* m18;
    char _20[0xb];
    unsigned char m2b;
};
struct C_d956d0_1 {
    char _0[0x30];
    C_d956d0_2* m30;
    char _38[0x8];
    C_d956d0_3* m40;
    C_d956d0_4* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d956d0_2 {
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
struct C_d956d0_3 {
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
struct C_d956d0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_d956d0_5 {
    void sub_0dd37a0();
    char _0[0x1ba8];
    C_d956d0_6* m1ba8;
};
struct C_d956d0_6 {
    unsigned char m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_d956d0::f_d956d0() {
    sub_0d94b00();
    if (m0->m1ba8->m0 != 0) {
        C_d956d0_1* x20_1 = m18;
        if (x20_1->m91 != 0) {
            C_d956d0_2* x0_2 = x20_1->m30;
            x20_1->m91 = 0;
            x0_2->v21(0);
            C_d956d0_3* x9_1 = x20_1->m40;
            C_d956d0_4* x8_8 = x20_1->m48;
            if (x8_8) {
                ((Owner*)x8_8)->__add_shared();
            }
            bool x9_199 = isAlive((const void*)x9_1);
            if (x8_8 && !__atomic_fetch_sub((unsigned long*)((char*)x8_8 + 8), 1, __ATOMIC_ACQ_REL)) {
                x8_8->v2();
                x20_1 = x20_1;
                ((Owner*)x8_8)->__release_weak();
            }
            if (x9_199) {
                C_d956d0_3* x0_3 = x20_1->m40;
                x0_3->v21(0);
            }
        }
    }
    [&]() INLINE noexcept { m0->sub_0dd37a0(); }();
    *(unsigned short*)((char*)this + 37) = 1;
    m2b = 0;
}
}

namespace at_d957e0 {
struct C_d957e0_6;
struct C_d957e0;
struct C_d957e0_1;
struct C_d957e0_2;
struct C_d957e0_3;
struct C_d957e0_4;
struct C_d957e0_5;
struct C_d957e0_7;
struct C_d957e0_6 {
};
struct C_d957e0 {
    void sub_0d94b00();
    void f_d957e0();
    C_d957e0_5* m0;
    char _8[0x10];
    C_d957e0_1* m18;
    char _20[0xb];
    unsigned char m2b;
    char _2c[0x14];
    C_d957e0_6 m40;
};
struct C_d957e0_1 {
    char _0[0x30];
    C_d957e0_2* m30;
    char _38[0x8];
    C_d957e0_3* m40;
    C_d957e0_4* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d957e0_2 {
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
struct C_d957e0_3 {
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
struct C_d957e0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_d957e0_5 {
    void sub_0d99670(void*);
    char _0[0x1ba8];
    C_d957e0_7* m1ba8;
};
struct C_d957e0_7 {
    unsigned char m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_d957e0::f_d957e0() {
    sub_0d94b00();
    if (m0->m1ba8->m0 != 0) {
        C_d957e0_1* x20_1 = m18;
        if (x20_1->m91 != 0) {
            C_d957e0_2* x0_2 = x20_1->m30;
            x20_1->m91 = 0;
            x0_2->v21(0);
            C_d957e0_3* x9_1 = x20_1->m40;
            C_d957e0_4* x8_8 = x20_1->m48;
            if (x8_8) {
                ((Owner*)x8_8)->__add_shared();
            }
            bool x9_199 = isAlive((const void*)x9_1);
            if (x8_8 && !__atomic_fetch_sub((unsigned long*)((char*)x8_8 + 8), 1, __ATOMIC_ACQ_REL)) {
                x8_8->v2();
                x20_1 = x20_1;
                ((Owner*)x8_8)->__release_weak();
            }
            if (x9_199) {
                C_d957e0_3* x0_3 = x20_1->m40;
                x0_3->v21(0);
            }
        }
    }
    [&]() INLINE noexcept { m0->sub_0d99670(&m40); }();
    *(unsigned short*)((char*)this + 41) = 1;
    m2b = 0;
}
}

namespace at_d958f0 {
struct C_d958f0;
struct C_d958f0_1;
struct C_d958f0_2;
struct C_d958f0 {
    void sub_0d94b00() noexcept;
    void f_d958f0() noexcept;
    C_d958f0_1* m0;
    char _8[0x25];
    unsigned char m2d;
};
struct C_d958f0_1 {
    void sub_0d3e390(unsigned, unsigned);
    char _0[0x1568];
    C_d958f0_2* m1568;
    char _1570[0x61c];
    unsigned m1b8c;
};
struct C_d958f0_2 {
    void sub_0ded130(unsigned, unsigned, float) noexcept;
    void sub_0ded260() noexcept;
};
void C_d958f0::f_d958f0() noexcept {
    sub_0d94b00();
    C_d958f0_1* x20_1 = m0;
    x20_1->m1b8c = x20_1->m1b8c & 0xfffffffd;
    x20_1->sub_0d3e390(0, 0);
    if (!((unsigned long)*(unsigned char*)((char*)x20_1 + 7052) >> 1 & 1)) {
        x20_1->sub_0d3e390(1, 0);
    }
    x20_1->m1568->sub_0ded260();
    x20_1->m1568->sub_0ded130(102, 0, 0.0f);
    m2d = 0;
    *(unsigned short*)((char*)this + 43) = 256;
}
}

namespace at_d95980 {
struct C_d95980;
struct C_d95980_1;
struct C_d95980_2;
struct C_d95980 {
    void sub_0d94b00() noexcept;
    void f_d95980(C_d95980_2* x1) noexcept;
    C_d95980_1* m0;
    char _8[0x27];
    unsigned char m2f;
    unsigned char m30;
};
struct C_d95980_1 {
    void sub_0de5cf0(unsigned);
};
struct C_d95980_2 {
    unsigned char m0;
};
void C_d95980::f_d95980(C_d95980_2* x1) noexcept {
    unsigned x8_2;
    sub_0d94b00();
    unsigned x8_1 = x1->m0;
    C_d95980_1* x0_1 = m0;
    if (x8_1 != 0) {
        x0_1->sub_0de5cf0(0);
        x8_2 = 1;
    } else {
        x0_1->sub_0de5cf0(1);
        x8_2 = 0;
    }
    m30 = x8_2;
    m2f = 1;
}
}

namespace at_d959e0 {
struct C_d959e0;
struct C_d959e0_1;
struct C_d959e0_2;
struct C_d959e0_3;
struct C_d959e0_4;
struct C_d959e0 {
    V4 f_d959e0(unsigned long x1, bool p2);
    char _0[0x4];
    float m4;
};
struct C_d959e0_1 {
    C_d959e0_3* sub_0d95ad0(unsigned long);
};
struct C_d959e0_2 {
    C_d959e0_3* sub_0d95ad0(unsigned long);
};
struct C_d959e0_3 {
    C_d959e0_4* m0;
};
struct C_d959e0_4 {
    float m0;
};
extern C_d959e0_1 data_1c1b758;
extern C_d959e0_2 data_1c1b778;
V4 C_d959e0::f_d959e0(unsigned long x1, bool p2) {
    unsigned long x19_2 = (unsigned long)(p2 ? 2 : 0) & 0xfffffffffffffffeul | x1 >> 0 & 1;
    V4 q0_3 = vMix(vOne(data_1c1b758.sub_0d95ad0(x19_2)->m0->m0), vOne(1.0f), 0, 4, 2, 3);
    V4 q0_5 = vMix(vSet(q0_3, 2, data_1c1b758.sub_0d95ad0(x19_2)->m0->m0), vOne(0.0f), 0, 1, 2, 4);
    if (m4 < 0.0f) {
        V4 sp0qa = q0_5;
        if (vabds_f32(1.0f, data_1c1b778.sub_0d95ad0(x19_2)->m0->m0) < 9.999999747378752e-05f) {
            q0_5 = sp0qa;
        } else {
            q0_5 = vSet(sp0qa, 1, data_1c1b778.sub_0d95ad0(x19_2)->m0->m0);
        }
    }
    return q0_5;
}
}

namespace at_d96470 {
struct C_d96470;
struct C_d96470_1;
struct C_d96470_2;
struct C_d96470_3;
struct C_d96470 {
    unsigned f_d96470();
    char _0[0x8];
    C_d96470_2* m8;
};
struct C_d96470_1 {
    C_d96470_3* m0;
};
struct C_d96470_2 {
    char _0[0xc0];
    unsigned char mc0;
};
struct C_d96470_3 {
    char _0[0x84];
    short m84;
};
extern __attribute__((aligned(8))) C_d96470_1 data_1cc1368;
unsigned C_d96470::f_d96470() {
    if (m8->mc0 == 2 && (int)data_1cc1368.m0->m84 < 1) {
        return 1;
    }
    return 0;
}
}

namespace at_d96540 {
struct C_d96540;
struct C_d96540_1;
struct C_d96540 {
    unsigned long f_d96540();
    char _0[0x8];
    C_d96540_1* m8;
};
struct C_d96540_1 {
    char _0[0xb0];
    unsigned char mb0;
};
unsigned long C_d96540::f_d96540() {
    return (unsigned long)(m8->mb0 != 0);
}
}

namespace at_d96560 {
struct C_d96560_3;
struct C_d96560_2;
struct C_d96560;
struct C_d96560_4;
struct C_d96560_1;
struct C_d96560_3 {
    void sub_0d28640();
};
struct C_d96560_2 {
    void sub_0d28640();
};
struct C_d96560 {
    void f_d96560();
    C_d96560_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_d96560_2 m40;
    char _41[0x17];
    void* m58;
    char _60[0x8];
    C_d96560_3 m68;
    char _69[0x67];
    Owner* md0;
    char _d8[0x8];
    Owner* me0;
};
struct C_d96560_4 {
};
struct C_d96560_1 {
    char _0[0xa8];
    C_d96560_4 ma8;
};
extern char data_1c1b3d0;
extern C_d96560_1 data_1c1b420;
extern C_d96560_1 data_1c1b7a8;
void C_d96560::f_d96560() {
    Owner* x20_1 = me0;
    m0 = &data_1c1b7a8;
    m8 = &data_1c1b7a8.ma8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = md0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m58 = &data_1c1b3d0;
    m68.sub_0d28640();
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_d972c0 {
struct C_d972c0;
struct C_d972c0_1;
struct C_d972c0_2;
struct C_d972c0 {
    void f_d972c0(C_d972c0_2* x1);
    char _0[0xb0];
    unsigned char mb0;
    unsigned char mb1;
    char _b2[0xa];
    unsigned mbc;
    char _c0[0x8];
    void* mc8;
    Owner* md0;
    void* md8;
    Owner* me0;
};
struct C_d972c0_1 {
    void sub_0d3e980(unsigned);
    char _0[0x1c0];
    unsigned m1c0;
};
struct C_d972c0_2 {
    char _0[0x2d8];
    C_d972c0_1* m2d8;
    char _2e0[0x18ac];
    unsigned m1b8c;
};
LOCAL void C_d972c0::f_d972c0(C_d972c0_2* x1) {
    Owner* x21_1 = md0;
    mc8 = nullptr;
    md0 = nullptr;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = me0;
    md8 = nullptr;
    me0 = nullptr;
    if (x21_2) {
        x21_2->__release_shared();
    }
    mb0 = 1;
    C_d972c0_1* x0_1 = x1->m2d8;
    if (mb1 != 0) {
        x0_1->m1c0 = mbc;
    }
    x1->m1b8c = x1->m1b8c & 0xffffdfff;
    x0_1->sub_0d3e980(262144);
}
}

namespace at_d98840 {
struct C_d98840;
struct C_d98840_1;
struct C_d98840_2;
struct C_d98840 {
    unsigned f_d98840(C_d98840_2* x1);
    char _0[0x8];
    C_d98840_1* m8;
};
struct C_d98840_1 {
    char _0[0x90];
    unsigned char m90;
    char _91[0x3];
    unsigned m94;
};
struct C_d98840_2 {
    char _0[0x1ad4];
    unsigned m1ad4;
};
unsigned C_d98840::f_d98840(C_d98840_2* x1) {
    C_d98840_1* x8_1 = m8;
    if (x8_1->m90 != 0) {
        x1->m1ad4 = x8_1->m94;
        return x8_1->m90 != 0;
    }
    return 0;
}
}

namespace at_d98870 {
struct C_d98870_3;
struct C_d98870_2;
struct C_d98870;
struct C_d98870_4;
struct C_d98870_1;
struct C_d98870_3 {
    void sub_0d28640();
};
struct C_d98870_2 {
    void sub_0d28640();
};
struct C_d98870 {
    void f_d98870();
    C_d98870_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_d98870_2 m40;
    char _41[0x17];
    void* m58;
    char _60[0x8];
    C_d98870_3 m68;
    char _69[0x1f];
    Owner* m88;
};
struct C_d98870_4 {
};
struct C_d98870_1 {
    char _0[0xa8];
    C_d98870_4 ma8;
};
extern char data_1c1b3d0;
extern C_d98870_1 data_1c1b420;
extern C_d98870_1 data_1c1b8f8;
void C_d98870::f_d98870() {
    m0 = &data_1c1b8f8;
    m8 = &data_1c1b8f8.ma8;
    Owner* x0_1 = m88;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m58 = &data_1c1b3d0;
    m68.sub_0d28640();
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_4 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_4) {
        m18 = x0_4;
        ::operator delete(x0_4);
        return;
    }
}
}

namespace at_d99070 {
struct C_d99070;
struct C_d99070_1;
struct C_d99070 {
    void f_d99070(C_d99070_1* x1) noexcept;
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_d99070_1 {
    void sub_0d38e70();
    char _0[0x1b8c];
    unsigned m1b8c;
};
void C_d99070::f_d99070(C_d99070_1* x1) noexcept {
    x1->m1b8c = x1->m1b8c | 2;
    x1->sub_0d38e70();
    Owner* x0_2 = m88;
    m80 = nullptr;
    m88 = nullptr;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_d99340 {
struct C_d99340_1;
struct C_d99340;
struct C_d99340_1 {
    void sub_0d28640();
};
struct C_d99340 {
    void f_d99340();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_d99340_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1ba48;
void C_d99340::f_d99340() {
    m0 = &data_1c1ba48;
    m8 = ((char*)&data_1c1ba48 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_d994d0 {
struct C_d994d0_2;
struct C_d994d0;
struct C_d994d0_1;
struct C_d994d0_2 {
};
struct C_d994d0 {
    void f_d994d0(C_d994d0_1* x1) noexcept;
    char _0[0x60];
    C_d994d0_2 m60;
    char _61[0xf];
    unsigned char m70;
};
struct C_d994d0_1 {
    void sub_0d99670(void*);
};
void C_d994d0::f_d994d0(C_d994d0_1* x1) noexcept {
    m70 = 0;
    x1->sub_0d99670(&m60);
}
}

namespace at_d99500 {
struct C_d99500;
struct C_d99500_1;
struct C_d99500_2;
struct C_d99500 {
    void f_d99500(C_d99500_2* x1);
    char _0[0x70];
    unsigned char m70;
};
struct C_d99500_1 {
    void sub_0d62420();
};
struct C_d99500_2 {
    void sub_0d995b0();
    char _0[0x448];
    C_d99500_1* m448;
    Owner* m450;
};
LOCAL void C_d99500::f_d99500(C_d99500_2* x1) {
    Owner* x0_2;
    Owner* x0_3;
    C_d99500_1* x20_1;
    if (m70 == 0) {
        x0_2 = x1->m450;
        if (x0_2) {
            x0_3 = x0_2->lock();
            if (x0_3) {
                x20_1 = x1->m448;
                x0_3->__release_shared();
            } else {
Ld99570:;
                x20_1 = nullptr;
            }
        } else {
            goto Ld99570;
        }
        [&]() INLINE noexcept { x20_1->sub_0d62420(); }();
    }
    [&]() INLINE noexcept { x1->sub_0d995b0(); }();
}
}

namespace at_d995b0 {
struct C_d995b0;
struct C_d995b0_1;
struct C_d995b0_2;
struct C_d995b0 {
    void sub_0d38e70();
    void f_d995b0();
    char _0[0x448];
    C_d995b0_1* m448;
    Owner* m450;
    char _458[0x1734];
    unsigned m1b8c;
};
struct C_d995b0_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x274];
    C_d995b0_2* m2b8;
    char _2c0[0x218];
    unsigned char m4d8;
};
struct C_d995b0_2 {
    char _0[0x40];
    unsigned m40;
};
void C_d995b0::f_d995b0() {
    Owner* x0_1;
    Owner* x0_2;
    C_d995b0_1* x21_1;
    x0_1 = m450;
    if (!x0_1) {
        goto Ld99648;
    }
n1:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto Ld99648;
    }
n2:;
    x21_1 = m448;
    x0_2->__release_shared();
Ld995f4:;
    if ((x21_1->m40 & 1073741847) != 23 || (x21_1->m2b8->m40 & 1073741847) != 23) {
        goto Ld99628;
    }
n5:;
    x21_1->m4d8 = 1;
Ld99628:;
    m1b8c = m1b8c | 2;
    sub_0d38e70();
    return;
Ld99648:;
    x21_1 = nullptr;
    goto Ld995f4;
}
}

namespace at_d9bbb0 {
struct C_d9bbb0 {
    unsigned sub_0d9bca0();
    void f_d9bbb0();
    char _0[0x1b1];
    unsigned char m1b1;
};
void C_d9bbb0::f_d9bbb0() {
    if (!(sub_0d9bca0() >> 0 & 1)) {
        m1b1 = 1;
    }
}
}

namespace at_d9bc80 {
struct C_d9bc80;
struct C_d9bc80_1;
struct C_d9bc80 {
    unsigned long f_d9bc80();
    char _0[0x8];
    C_d9bc80_1* m8;
};
struct C_d9bc80_1 {
    char _0[0x1b1];
    unsigned char m1b1;
};
unsigned long C_d9bc80::f_d9bc80() {
    return (unsigned long)(m8->m1b1 != 0);
}
}

namespace at_d9c430 {
struct C_d9c430_3;
struct C_d9c430_2;
struct C_d9c430;
struct C_d9c430_1;
struct C_d9c430_3 {
    void sub_0d28640();
};
struct C_d9c430_2 {
};
struct C_d9c430 {
    void f_d9c430();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_d9c430_2 m40;
    char _41[0x1f];
    C_d9c430_1* m60;
    char _68[0x110];
    void* m178;
    char _180[0x8];
    C_d9c430_3 m188;
    char _189[0x1f];
    Owner* m1a8;
};
struct C_d9c430_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1bb50;
void C_d9c430::f_d9c430() {
    m0 = &data_1c1bb50;
    m8 = ((char*)&data_1c1bb50 + 168);
    Owner* x0_1 = m1a8;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m178 = &data_1c1b3d0;
    m188.sub_0d28640();
    C_d9c430_1* x0_3p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    void* x0_4 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_4) {
        m18 = x0_4;
        ::operator delete(x0_4);
        return;
    }
}
}

namespace at_d9c980 {
struct C_d9c980;
struct C_d9c980_1;
struct C_d9c980_2;
struct C_d9c980_3;
struct C_d9c980_4;
struct C_d9c980_5;
struct C_d9c980_6;
struct C_d9c980_7;
struct C_d9c980_8;
struct C_d9c980_9;
struct C_d9c980 {
    void f_d9c980(C_d9c980_6* x1) noexcept;
    char _0[0x170];
    C_d9c980_5* m170;
    char _178[0x28];
    void* m1a0;
    Owner* m1a8;
};
struct C_d9c980_1 {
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
struct C_d9c980_2 {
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
struct C_d9c980_3 {
    char _0[0x30];
    C_d9c980_1* m30;
    char _38[0x8];
    C_d9c980_2* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d9c980_4 {
    char _0[0x8];
    C_d9c980_7* m8;
    void* m10;
};
struct C_d9c980_5 {
    char _0[0x1990];
    void* m1990;
    Owner* m1998;
    char _19a0[0x210];
    C_d9c980_8* m1bb0;
};
struct C_d9c980_6 {
    void sub_0d38e70();
    char _0[0x3a8];
    C_d9c980_9* m3a8;
    char _3b0[0x17dc];
    unsigned m1b8c;
};
struct C_d9c980_7 {
    void sub_0d66590(void*);
};
struct C_d9c980_8 {
    char _0[0x8];
    C_d9c980_4* m8;
};
struct C_d9c980_9 {
    char _0[0x248];
    C_d9c980_3* m248;
};
void C_d9c980::f_d9c980(C_d9c980_6* x1) noexcept {
    Owner* x0_3;
    Owner* x0_4;
    C_d9c980_1* x0_5;
    C_d9c980_2* x0_6;
    void* x20_2;
    C_d9c980_3* x21_1;
    C_d9c980_2* x8_11;
    C_d9c980_4* x8_3;
    C_d9c980_5* x8_8;
    x8_3 = m170->m1bb0->m8;
    x8_3->m8->sub_0d66590(x8_3->m10);
    x1->m1b8c = x1->m1b8c | 2;
    x1->sub_0d38e70();
    x21_1 = x1->m3a8->m248;
    if (x21_1->m91 != 0) {
        x0_5 = x21_1->m30;
        x21_1->m91 = 0;
        x0_5->v21(0);
        x8_11 = x21_1->m40;
        x20_2 = x21_1->m48;
        if (isAlive(Copy((const void*)x8_11, (Owner*)x20_2))) {
            x0_6 = x21_1->m40;
            x0_6->v21(0);
        }
    }
    x8_8 = m170;
    x8_8->m1990 = nullptr;
    x0_3 = x8_8->m1998;
    x8_8->m1998 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    m1a0 = nullptr;
    x0_4 = m1a8;
    m1a8 = nullptr;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_d9ce30 {
struct C_d9ce30_1;
struct C_d9ce30;
struct C_d9ce30_1 {
    void sub_0d28640();
};
struct C_d9ce30 {
    void f_d9ce30();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_d9ce30_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1bc88;
void C_d9ce30::f_d9ce30() {
    m0 = &data_1c1bc88;
    m8 = ((char*)&data_1c1bc88 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_d9d1f0 {
struct C_d9d1f0;
struct C_d9d1f0_1;
struct C_d9d1f0_2;
struct C_d9d1f0 {
    void f_d9d1f0(C_d9d1f0_1* x1) noexcept;
    char _0[0x58];
    signed char m58;
    unsigned char m59;
};
struct C_d9d1f0_1 {
    C_d9d1f0_2* sub_0d521f0(unsigned);
    void sub_0d9d250();
};
struct C_d9d1f0_2 {
    void sub_0d5bce0();
};
void C_d9d1f0::f_d9d1f0(C_d9d1f0_1* x1) noexcept {
    x1->sub_0d9d250();
    unsigned x1_1 = (unsigned)m58;
    if (!(x1_1 >> 31 & 1) && m59 == 0) {
        x1->sub_0d521f0(x1_1)->sub_0d5bce0();
    }
}
}

namespace at_d9d250 {
struct C_d9d250;
struct C_d9d250_1;
struct C_d9d250_2;
struct C_d9d250 {
    void sub_0d38e70();
    void f_d9d250();
    char _0[0x1b8c];
    unsigned m1b8c;
    char _1b90[0x28];
    C_d9d250_2* m1bb8;
};
struct C_d9d250_1 {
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
    virtual void v20(unsigned, unsigned);
    char _8[0x38];
    unsigned m40;
};
struct C_d9d250_2 {
    char _0[0x8];
    C_d9d250_1* m8;
    Owner* m10;
};
void C_d9d250::f_d9d250() {
    Owner* x19_1;
    C_d9d250_1* x21_1;
    C_d9d250_2* x8_1;
    bool x8_3;
    x8_1 = m1bb8;
    x21_1 = x8_1->m8;
    x19_1 = x8_1->m10;
    if (x19_1) {
        x19_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        x8_3 = isActive((const void*)x21_1);
        x21_1->m40 = x21_1->m40 & 0xfffffffe;
        if (x8_3 != isActive((const void*)x21_1)) {
            [&]() INLINE noexcept { x21_1->v10(); }();
        }
        cw.on = true;
        x21_1->v20(0, 0);
        cw.on = false;
    }
    m1b8c = m1b8c | 2;
    cw.on = true;
    sub_0d38e70();
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_d9e180 {
struct C_d9e180;
struct C_d9e180_1;
struct C_d9e180_2;
struct C_d9e180_3;
struct C_d9e180 {
    C_d9e180_2* sub_0d521f0(void*);
    void f_d9e180(void* x1);
    char _0[0x15ba];
    unsigned char m15ba;
    char _15bb[0x3e9];
    float m19a4;
    char _19a8[0x4];
    unsigned char m19ac;
};
struct C_d9e180_1 {
    void sub_0d8f9e0(void*);
    char _0[0x8];
    Owner* m8;
};
struct C_d9e180_2 {
    unsigned sub_0d5e860();
    void sub_0d5faa0(void*);
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_d9e180_3* m2a8;
    char _2b0[0x6d];
    unsigned char m31d;
};
struct C_d9e180_3 {
    char _0[0x40];
    unsigned m40;
};
void sub_0df85b0(unsigned);
void C_d9e180::f_d9e180(void* x1) {
    C_d9e180_1 fr0;
    if (m15ba != 0) {
        float s0_1 = m19a4;
        if ((!(s0_1 >= -1.1920928955078125e-07f) || !(s0_1 <= 1.1920928955078125e-07f)) && m19ac == 0) {
            C_d9e180_2* x0_2 = sub_0d521f0(x1);
            if ((x0_2->m40 & 1073741847) == 23 && (x0_2->m2a8->m40 & 1073741847) == 23 && x0_2->m31d <= 1 && !(x0_2->sub_0d5e860() >> 0 & 1)) {
                fr0.sub_0d8f9e0(this);
                x0_2->sub_0d5faa0(&fr0);
                sub_0df85b0(0xffffffff);
                Owner* x19_2 = fr0.m8;
                if (x19_2) {
                    x19_2->__release_shared();
                }
            }
        }
    }
}
}

}
// family 0x0d91ee0 _ZN3per9at_d91ee08f_d91ee0EPNS0_10C_d91ee0_2Ej
// family 0x0d92460 _ZN3per9at_d924608f_d92460EPNS0_10C_d92460_0E
// family 0x0d928b0 _ZN3per9at_d928b08C_d928b08f_d928b0Ev
// family 0x0d929f0 _ZN3per9at_d929f08C_d929f08f_d929f0Ev
// family 0x0d936c0 _ZN3per9at_d936c08C_d936c08f_d936c0EPNS0_10C_d936c0_3E
// family 0x0d93bd0 _ZN3per9at_d93bd08C_d93bd08f_d93bd0EPNS0_10C_d93bd0_3E
// family 0x0d94c30 _ZN3per9at_d94c308C_d94c308f_d94c30Ev
// family 0x0d956d0 _ZN3per9at_d956d08C_d956d08f_d956d0Ev
// family 0x0d957e0 _ZN3per9at_d957e08C_d957e08f_d957e0Ev
// family 0x0d958f0 _ZN3per9at_d958f08C_d958f08f_d958f0Ev
// family 0x0d95980 _ZN3per9at_d959808C_d959808f_d95980EPNS0_10C_d95980_2E
// family 0x0d959e0 _ZN3per9at_d959e08C_d959e08f_d959e0Emb
// family 0x0d96470 _ZN3per9at_d964708C_d964708f_d96470Ev
// family 0x0d96540 _ZN3per9at_d965408C_d965408f_d96540Ev
// family 0x0d96560 _ZN3per9at_d965608C_d965608f_d96560Ev
// family 0x0d972c0 _ZN3per9at_d972c08C_d972c08f_d972c0EPNS0_10C_d972c0_2E
// family 0x0d98840 _ZN3per9at_d988408C_d988408f_d98840EPNS0_10C_d98840_2E
// family 0x0d98870 _ZN3per9at_d988708C_d988708f_d98870Ev
// family 0x0d99070 _ZN3per9at_d990708C_d990708f_d99070EPNS0_10C_d99070_1E
// family 0x0d99340 _ZN3per9at_d993408C_d993408f_d99340Ev
// family 0x0d994d0 _ZN3per9at_d994d08C_d994d08f_d994d0EPNS0_10C_d994d0_1E
// family 0x0d99500 _ZN3per9at_d995008C_d995008f_d99500EPNS0_10C_d99500_2E
// family 0x0d995b0 _ZN3per9at_d995b08C_d995b08f_d995b0Ev
// family 0x0d9bbb0 _ZN3per9at_d9bbb08C_d9bbb08f_d9bbb0Ev
// family 0x0d9bc80 _ZN3per9at_d9bc808C_d9bc808f_d9bc80Ev
// family 0x0d9c430 _ZN3per9at_d9c4308C_d9c4308f_d9c430Ev
// family 0x0d9c980 _ZN3per9at_d9c9808C_d9c9808f_d9c980EPNS0_10C_d9c980_6E
// family 0x0d9ce30 _ZN3per9at_d9ce308C_d9ce308f_d9ce30Ev
// family 0x0d9d1f0 _ZN3per9at_d9d1f08C_d9d1f08f_d9d1f0EPNS0_10C_d9d1f0_1E
// family 0x0d9d250 _ZN3per9at_d9d2508C_d9d2508f_d9d250Ev
// family 0x0d9e180 _ZN3per9at_d9e1808C_d9e1808f_d9e180EPv
