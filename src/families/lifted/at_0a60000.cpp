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
namespace at_a62100 {
struct C_a62100_2;
struct C_a62100;
struct C_a62100_1;
struct C_a62100_2 {
    void sub_0a62170();
};
struct C_a62100 {
    void sub_0fac040();
    void f_a62100();
    char _0[0x2b0];
    C_a62100_2 m2b0;
    char _2b1[0x16f];
    float m420;
    unsigned char m424;
};
struct C_a62100_1 {
    float m0;
};
extern C_a62100_1 data_1cc6e88;
void C_a62100::f_a62100() {
    if (!(m420 <= 0.0f)) {
        m2b0.sub_0a62170();
        if (m424 != 0) {
            float s0_3 = m420 - data_1cc6e88.m0;
            m420 = (s0_3 < 0.0f ? 0.0f : s0_3);
        }
        return;
    }
    sub_0fac040();
}
}

namespace at_a628c0 {
struct C_a628c0;
struct C_a628c0_1;
struct C_a628c0_2;
struct C_a628c0_3;
struct C_a628c0_4;
struct C_a628c0 {
    void f_a628c0();
    char _0[0x3e0];
    C_a628c0_3* m3e0;
};
struct C_a628c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a628c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_a628c0_3 {
    char _0[0x58];
    C_a628c0_4* m58;
};
struct C_a628c0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_a628c0::f_a628c0() {
    C_a628c0_1 fr10;
    C_a628c0_2 fr0;
    C_a628c0_3* x8_1 = m3e0;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    C_a628c0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_a62920 {
struct C_a62920;
struct C_a62920_1;
struct C_a62920_2;
struct C_a62920_3;
struct C_a62920_4;
struct C_a62920_5;
struct C_a62920_6;
struct C_a62920 {
    void f_a62920();
    char _0[0x3b0];
    C_a62920_5* m3b0;
    char _3b8[0x8];
    C_a62920_6* m3c0;
    char _3c8[0x18];
    C_a62920_3* m3e0;
};
struct C_a62920_1 {
    void* m0;
    unsigned long m8;
};
struct C_a62920_2 {
    void* m0;
    unsigned long m8;
};
struct C_a62920_3 {
    char _0[0x58];
    C_a62920_4* m58;
};
struct C_a62920_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_a62920_5 {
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
struct C_a62920_6 {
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
extern char data_16c0f14;
extern char data_16dc7b9;
void C_a62920::f_a62920() {
    C_a62920_1 fr10;
    C_a62920_2 fr0;
    m3b0->v21(0);
    m3c0->v21(0);
    C_a62920_3* x19_2 = m3e0;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    C_a62920_4* x0_3 = x19_2->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4ee0(&fr10, &fr0);
        C_a62920_4* x0_4 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_a629d0 {
struct C_a629d0_1;
struct C_a629d0;
struct C_a629d0_1 {
    void sub_0a621c0(unsigned);
};
struct C_a629d0 {
    void f_a629d0();
    char _0[0x2b0];
    C_a629d0_1 m2b0;
};
void C_a629d0::f_a629d0() {
    m2b0.sub_0a621c0(2);
}
}

namespace at_a632d0 {
struct C_a632d0_0 {
    void* m0;
    Owner* m8;
};
void sub_0a60aa0(void*);
bool sub_0a633a0(void*, void*);
bool f_a632d0(C_a632d0_0* x0, void* x1) {
    Owner* x19_1;
    bool x20_2;
    void* x21_2;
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
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x20_2 = 0;
    } else {
        x20_2 = sub_0a633a0(x21_2, x1);
    }
    sub_0a60aa0(x19_1);
    return x20_2;
}
}

namespace at_a633a0 {
struct C_a633a0_3;
struct C_a633a0;
struct C_a633a0_1;
struct C_a633a0_2;
struct C_a633a0_4;
struct C_a633a0_5;
struct C_a633a0_3 {
    void sub_0a621c0(unsigned);
};
struct C_a633a0 {
    unsigned long f_a633a0(C_a633a0_2* x1);
    char _0[0x2b0];
    C_a633a0_3 m2b0;
    char _2b1[0x11f];
    C_a633a0_4* m3d0;
    char _3d8[0x8];
    C_a633a0_1* m3e0;
    char _3e8[0x8];
    unsigned char m3f0;
    char _3f1[0x3];
    unsigned m3f4;
};
struct C_a633a0_1 {
    char _0[0x58];
    void* m58;
    char _60[0x8];
    C_a633a0_5* m68;
};
struct C_a633a0_2 {
    char _0[0xac];
    unsigned short mac;
};
struct C_a633a0_4 {
    char _0[0xdb];
    unsigned char mdb;
};
struct C_a633a0_5 {
    char _0[0x70];
    unsigned short m70;
};
unsigned long C_a633a0::f_a633a0(C_a633a0_2* x1) {
    unsigned x21_1 = m3d0->mdb;
    m3f0 = 0;
    m3f4 = 0;
    m2b0.sub_0a621c0(1);
    C_a633a0_1* x8_2 = m3e0;
    if (x8_2->m58) {
        x8_2->m68->m70 = x1->mac & 63;
    }
    return (unsigned long)(x21_1 == 0);
}
}

namespace at_a64810 {
struct C_a64810 {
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
    void f_a64810();
    char _8[0x408];
    unsigned char m410;
};
void C_a64810::f_a64810() {
    if (m410 != 0) {
        return;
    }
    v24();
}
}

namespace at_a64830 {
struct C_a64830 {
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
    void f_a64830();
    char _8[0x408];
    unsigned char m410;
};
void C_a64830::f_a64830() {
    if (m410 != 0) {
        return;
    }
    v25();
}
}

namespace at_a64850 {
struct C_a64850_8;
struct C_a64850_7;
struct C_a64850;
struct C_a64850_1;
struct C_a64850_2;
struct C_a64850_3;
struct C_a64850_4;
struct C_a64850_5;
struct C_a64850_6;
struct C_a64850_8 {
    void sub_0a64960(unsigned) noexcept;
};
struct C_a64850_7 {
};
struct C_a64850 {
    void f_a64850() noexcept;
    char _0[0x80];
    C_a64850_5* m80;
    C_a64850_6* m88;
    char _90[0x1d0];
    C_a64850_7 m260;
    char _261[0x47];
    C_a64850_1* m2a8;
    char _2b0[0x8];
    C_a64850_2* m2b8;
    char _2c0[0x30];
    C_a64850_3* m2f0;
    char _2f8[0x8];
    C_a64850_4* m300;
    char _308[0x28];
    C_a64850_8 m330;
};
struct C_a64850_1 {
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
struct C_a64850_2 {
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
struct C_a64850_3 {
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
struct C_a64850_4 {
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
struct C_a64850_5 {
    void sub_0fb68e0(void*) noexcept;
};
struct C_a64850_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_a64850::f_a64850() noexcept {
    C_a64850_1* x0_1;
    C_a64850_2* x0_2;
    C_a64850_3* x0_3;
    C_a64850_4* x0_4;
    C_a64850_5* x0_5;
    C_a64850_6* x20_1;
    C_a64850_5* x21_1;
    unsigned x8_1;
    x0_1 = m2a8;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        goto La64920;
    }
La64888:;
    x0_2 = m2b8;
    x0_2->v21(0);
    x0_3 = m2f0;
    x0_3->v21(0);
    x0_4 = m300;
    x0_4->v21(0);
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto La648f4;
    }
n2:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto La64930;
    }
La648f4:;
    if (!x21_1) {
        goto La64908;
    }
La648f8:;
    x0_5 = m80;
    if (!x0_5) {
        goto La64908;
    }
n5:;
    x0_5->sub_0fb68e0(&m260);
La64908:;
    m330.sub_0a64960(0);
    return;
La64920:;
    x0_1->v10();
    goto La64888;
La64930:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto La648f8;
    }
    goto La64908;
}
}

namespace at_a64ee0 {
struct C_a64ee0_1;
struct C_a64ee0;
struct C_a64ee0_1 {
    void sub_0a64960(unsigned);
    void sub_0a64f30();
};
struct C_a64ee0 {
    void f_a64ee0();
    char _0[0x330];
    C_a64ee0_1 m330;
    char _331[0xc];
    unsigned char m33d;
    char _33e[0xc2];
    unsigned char m400;
};
void C_a64ee0::f_a64ee0() {
    unsigned x1_1 = m400;
    if (x1_1 <= 1) {
        if (m33d != x1_1) {
            m330.sub_0a64960(x1_1);
        }
        m400 = 2;
    }
    m330.sub_0a64f30();
}
}

namespace at_a66350 {
struct C_a66350 {
    void f_a66350();
    char _0[0x404];
    float m404;
    unsigned short m408;
    unsigned short m40a;
};
void C_a66350::f_a66350() {
    float s0_2;
    unsigned x8_1 = m40a;
    if (x8_1 != 0) {
        s0_2 = 1.0f / (float)(int)(short)x8_1;
    } else {
        s0_2 = 0.0f;
    }
    m404 = s0_2;
    m408 = 0;
}
}

namespace at_a66380 {
struct C_a66380 {
    void f_a66380();
    char _0[0x400];
    unsigned char m400;
    char _401[0x7];
    short m408;
    short m40a;
};
void C_a66380::f_a66380() {
    unsigned x8_1 = (unsigned)m408;
    if ((int)x8_1 >= (int)m40a) {
        m400 = 1;
        return;
    }
    m408 = x8_1 + 1;
}
}

namespace at_a665b0 {
struct C_a665b0;
struct C_a665b0_1;
struct C_a665b0_2;
struct C_a665b0_3;
struct C_a665b0_4;
struct C_a665b0 {
    bool sub_0a67100() noexcept;
    void f_a665b0() noexcept;
    char _0[0x80];
    C_a665b0_2* m80;
    char _88[0x230];
    C_a665b0_1* m2b8;
    char _2c0[0x14c];
    float m40c;
};
struct C_a665b0_1 {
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
    virtual bool v22();
};
struct C_a665b0_2 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a665b0_3 {
    V4 m0;
};
struct C_a665b0_4 {
    V4 m0;
};
extern C_a665b0_4 data_1cc6e10;
void C_a665b0::f_a665b0() noexcept {
    V4 q0_5;
    V4 q1_2;
    C_a665b0_1* x0_1;
    C_a665b0_1* x0_5;
    C_a665b0_2* x20_1;
    C_a665b0_2* x8_6;
    C_a665b0_3 fr10;
    x0_1 = m2b8;
    if (x0_1->v22() || !sub_0a67100()) {
        goto La665f8;
    }
n2:;
    x0_5 = m2b8;
    x0_5->v21(1);
La665f8:;
    q1_2 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(-m40c), 0, 4, 2, 3);
    x20_1 = m80;
    if (!x20_1) {
        goto La6666c;
    }
n3:;
    if (x20_1->me0 != 0) {
        goto La66640;
    }
n4:;
    fr10.m0 = vAdd(q1_2, x20_1->mb0);
La66624:;
    x20_1->sub_0fb6e00(&fr10);
La66630:;
    return;
La66640:;
    x20_1->sub_0fb63e0();
    x8_6 = m80;
    q0_5 = x20_1->mb0;
    x20_1 = x8_6;
    fr10.m0 = vAdd(q1_2, q0_5);
    if (x8_6) {
        goto La66624;
    }
    goto La66630;
La6666c:;
    fr10.m0 = vAdd(q1_2, data_1cc6e10.m0);
    goto La66630;
}
}

namespace at_a66690 {
struct C_a66690_4;
struct C_a66690_5;
struct C_a66690;
struct C_a66690_1;
struct C_a66690_2;
struct C_a66690_3;
struct C_a66690_4 {
};
struct C_a66690_5 {
};
struct C_a66690 {
    void f_a66690() noexcept;
    char _0[0x1b0];
    C_a66690_4 m1b0;
    char _1b1[0x15f];
    C_a66690_1* m310;
    Owner* m318;
    char _320[0x10];
    C_a66690_5 m330;
};
struct C_a66690_1 {
    void sub_0e3de50(void*);
};
struct C_a66690_2 {
    void sub_0e24ae0(void*, void*, void*);
    C_a66690_1* m0;
    Owner* m8;
};
struct C_a66690_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16ebea1;
void C_a66690::f_a66690() noexcept {
    Owner* x19_2;
    C_a66690_1* x20_1;
    Owner* x20_2;
    void* x3_1;
    Owner* x8_4;
    C_a66690_2 fr10;
    C_a66690_3 fr0;
    fr0.m0 = &data_16ebea1;
    x3_1 = &m1b0;
    fr0.m8 = 28;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    x20_1 = fr10.m0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->sub_0e3de50(&m330);
    c4.on = false;
    }
    x8_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    m310 = x20_1;
    x20_2 = m318;
    m318 = x8_4;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a667d0 {
struct C_a667d0;
struct C_a667d0_1;
struct C_a667d0_2;
struct C_a667d0 {
    void f_a667d0() noexcept;
    char _0[0x320];
    void* m320;
    Owner* m328;
};
struct C_a667d0_1 {
    void sub_0a668b0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_a667d0_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16ea35a;
void C_a667d0::f_a667d0() noexcept {
    C_a667d0_1 fr10;
    C_a667d0_2 fr0;
    fr0.m0 = &data_16ea35a;
    fr0.m8 = 24;
    fr10.sub_0a668b0(this, &fr0);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m328;
    m320 = x8_4;
    m328 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a67410 {
struct C_a67410_0 {
    void* m0;
    Owner* m8;
};
void sub_018f530(void*);
Two sub_0a674f0(void*, void*);
Two f_a67410(C_a67410_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_2;
    Two x21_3;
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
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_3.b = 0; x21_3.a = 3;
    } else {
        new ((void*)&x21_3) Two(sub_0a674f0(x21_2, x1));
    }
    sub_018f530(x19_1);
    return x21_3;
}
}

namespace at_a67720 {
struct C_a67720;
struct C_a67720_1;
struct C_a67720_3;
struct C_a67720_2;
struct C_a67720 {
    void f_a67720(C_a67720_2* x1) noexcept;
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x27e];
    C_a67720_1* m320;
};
struct C_a67720_1 {
    char _0[0xc0];
    unsigned long mc0;
};
struct C_a67720_3 {
    void sub_0154460(unsigned);
};
struct C_a67720_2 {
    char _0[0x20];
    C_a67720_3 m20;
};
void C_a67720::f_a67720(C_a67720_2* x1) noexcept {
    C_a67720_1* x8_1 = m320;
    if ((int)*(short*)((char*)x8_1 + 196) >= (int)*(short*)((char*)x8_1 + 198)) {
        x8_1->mc0 = 0xa00003dcccccdul;
        x1->m20.sub_0154460(ma0);
    }
}
}

namespace at_a678c0 {
struct C_a678c0_0;
struct C_a678c0_1;
struct C_a678c0_2;
struct C_a678c0_0 {
    char _0[0x320];
    C_a678c0_2* m320;
};
struct C_a678c0_1 {
    C_a678c0_0* m0;
    Owner* m8;
};
struct C_a678c0_2 {
    char _0[0xdb];
    unsigned char mdb;
};
void sub_018f530(void*);
unsigned f_a678c0(C_a678c0_1* x0) {
    Owner* x19_1;
    C_a678c0_0* x20_2;
    unsigned x20_3;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        x20_3 = x20_2->m320->mdb == 0;
    }
    sub_018f530(x19_1);
    return x20_3;
}
}

namespace at_a67b50 {
struct C_a67b50_0;
struct C_a67b50_1;
struct C_a67b50_2;
struct C_a67b50_0 {
    void* m0;
    Owner* m8;
};
struct C_a67b50_1 {
    void* m0;
    Owner* m8;
};
struct C_a67b50_2 {
    void* m0;
    Owner* m8;
};
void sub_018f530(void*);
void sub_0a67c70(void*, void*, void*, unsigned);
void f_a67b50(C_a67b50_1* x0, C_a67b50_2* x1, void* x2, unsigned p3) {
    Owner* x19_1;
    void* x22_2;
    C_a67b50_0 fr0;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        Owner* x23_2 = x1->m8;
        fr0.m0 = x1->m0;
        fr0.m8 = x23_2;
        if (x23_2) {
            x23_2->__add_weak();
            sub_0a67c70(x22_2, &fr0, x2, p3 & 1);
            x23_2->__release_weak();
        } else {
            sub_0a67c70(x22_2, &fr0, x2, p3 & 1);
        }
    }
    sub_018f530(x19_1);
}
}

namespace at_a68a00 {
struct C_a68a00 {
    void sub_001bdb0(void*);
    void f_a68a00(void* x1);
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
};
extern char data_1b537d0;
extern char data_1bf1208;
extern char data_1bf1340;
void C_a68a00::f_a68a00(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bf1208;
    m2b0 = &data_1bf1340;
    m388 = &data_1b537d0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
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
    ma4 = x8_7 | 4097;
}
}

namespace at_a692e0 {
struct C_a692e0 {
    void sub_001de40();
    void f_a692e0();
    char _0[0x3b0];
    void* m3b0;
    Owner* m3b8;
    void* m3c0;
    Owner* m3c8;
    void* m3d0;
    void* m3d8;
};
void C_a692e0::f_a692e0() {
    void* x8_1 = m3d0;
    Owner* x20_1 = m3c8;
    m3c0 = nullptr;
    m3d8 = x8_1;
    m3c8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3b8;
    m3b0 = nullptr;
    m3b8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_a69ec0 {
struct C_a69ec0;
struct C_a69ec0_1;
struct C_a69ec0_2;
struct C_a69ec0_3;
struct C_a69ec0 {
    void sub_0a6bb00();
    void f_a69ec0();
    char _0[0x3c0];
    C_a69ec0_2* m3c0;
};
struct C_a69ec0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a69ec0_2 {
    char _0[0x58];
    C_a69ec0_3* m58;
};
struct C_a69ec0_3 {
    unsigned sub_10d5400(void*, void*);
};
extern char data_16c5000;
extern char data_16ea8b1;
void C_a69ec0::f_a69ec0() {
    C_a69ec0_1 fr0;
    C_a69ec0_2* x8_1 = m3c0;
    fr0.m0 = &data_16c5000;
    fr0.m8 = 4;
    C_a69ec0_3* x0_1 = x8_1->m58;
    if (!x0_1 || !(x0_1->sub_10d5400(&data_16ea8b1, &fr0) >> 0 & 1)) {
        sub_0a6bb00();
    }
}
}

namespace at_a6a9a0 {
struct C_a6a9a0;
struct C_a6a9a0_1;
struct C_a6a9a0_2;
struct C_a6a9a0 {
    void sub_0943e90(void*, void*, void*);
    void f_a6a9a0(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_a6a9a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a6a9a0_2 {
    void* m0;
    void* m8;
};
extern char data_16e17ed;
extern char data_1bf1438;
void C_a6a9a0::f_a6a9a0(void* x1) {
    C_a6a9a0_1 fr10;
    C_a6a9a0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e17ed;
    fr10.m8 = 19;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bf1438;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_a6af80 {
struct Own;
struct C_a6af80;
struct C_a6af80_1;
struct C_a6af80_2;
struct C_a6af80_3;
struct C_a6af80_4;
struct C_a6af80_5;
struct C_a6af80_6;
struct C_a6af80_7;
struct C_a6af80 {
    C_a6af80_3 f_a6af80(void* x1);
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_a6af80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_a6af80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_a6af80_3 {
    C_a6af80_3() {}
    C_a6af80_3(const C_a6af80_3&);
    void* m0;
    Owner* m8;
};
struct C_a6af80_4 {
    void sub_016bc80(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_a6af80_1* m20;
    char _28[0x8];
};
struct C_a6af80_5 {
    void sub_0a6be30(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_a6af80_6 {
    void* m0;
    Owner* m8;
};
struct C_a6af80_7 {
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_a6af80_2* m20;
    char _28[0x8];
};
void sub_094f220();
void lib_placed_sub_094f220(void*, void*, void*) __asm__("placed:sub_094f220");
extern char data_1bf17d8;
C_a6af80_3 C_a6af80::f_a6af80(void* x1) {
    C_a6af80_1* x0_4p;
    C_a6af80_2* x0_5p;
    Owner* x19_2;
    Owner* x20_2;
    void* x20_3;
    Owner* x20_4;
    void* x8_2;
    Owner* x8_5;
    Owner* x8_8;
    void* x9_3;
    C_a6af80_3 result;
    C_a6af80_4 fr50;
    C_a6af80_5 fr40;
    C_a6af80_6 fr30;
    C_a6af80_7 fr0;
    fr40.sub_0a6be30(m8, m10);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_5e = fr40.m8;
        if (x20_5e) {
            x20_5e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    new (&fr30) Ret(((Ret (*)(unsigned long, unsigned long))sub_094f220)((unsigned long)this, (unsigned long)x1));
    c4.on = false;
    }
    x8_2 = fr30.m0;
    x20_2 = fr30.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x20_2))) {
        x20_3 = fr30.m0;
        x9_3 = fr40.m0;
        x8_5 = fr40.m8;
        if (x8_5) {
            x8_5->__add_shared();
        }
        fr0.m0 = &data_1bf17d8;
        fr0.m8 = x9_3;
        fr0.m10 = x8_5;
        fr0.m20 = (C_a6af80_2*)&fr0;
        fr50.m0 = &data_1bf17d8;
        fr50.m8 = x9_3;
        fr50.m20 = (C_a6af80_1*)&fr50;
        fr50.m10 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
        fr50.sub_016bc80(((char*)x20_3 + 1024));
        x0_4p = fr50.m20;
        if ((void*)&fr50 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
        x0_5p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_5p) {
            if (x0_5p) {
                x0_5p->v5();
            }
        } else {
            x0_5p->v4();
        }
        x8_8 = fr30.m8;
        fr30.m0 = nullptr;
        fr30.m8 = nullptr;
        result.m0 = x20_3;
        result.m8 = x8_8;
    } else {
        x20_4 = fr30.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_4) {
            x20_4->__release_shared();
        }
    }
    x19_2 = fr40.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    return result;
}
}

namespace at_a6b1e0 {
struct C_a6b1e0;
struct C_a6b1e0_1;
struct C_a6b1e0_2;
struct C_a6b1e0 {
    void sub_0957d80();
    void sub_0a6b2b0(unsigned);
    void f_a6b1e0();
};
struct C_a6b1e0_1 {
    void sub_0a6b450(void*);
    C_a6b1e0_2* m0;
    Owner* m8;
};
struct C_a6b1e0_2 {
    void sub_0a6b5b0();
};
void C_a6b1e0::f_a6b1e0() {
    Owner* x19_2;
    C_a6b1e0_1 fr0;
    sub_0957d80();
    sub_0a6b2b0(1);
    fr0.sub_0a6b450(this);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.m0->sub_0a6b5b0();
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a6b2b0 {
struct C_a6b2b0;
struct C_a6b2b0_1;
struct C_a6b2b0_2;
struct C_a6b2b0_3;
struct C_a6b2b0 {
    void f_a6b2b0(unsigned p1);
    char _0[0xf8];
    void* mf8;
    Owner* m100;
};
struct C_a6b2b0_1 {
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
    char _8[0x3b];
    unsigned char m43;
};
struct C_a6b2b0_2 {
    void sub_0a6bd70(void*);
    C_a6b2b0_1* m0;
    Owner* m8;
};
struct C_a6b2b0_3 {
    void* m0;
    Owner* m8;
};
void C_a6b2b0::f_a6b2b0(unsigned p1) {
    C_a6b2b0_1* x0_2;
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    bool x21_1;
    C_a6b2b0_1* x8_4;
    C_a6b2b0_2 fr10;
    C_a6b2b0_3 fr0;
    x20_1 = m100;
    fr0.m0 = mf8;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr10.sub_0a6bd70(&fr0);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_4 = fr10.m0;
    x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_1 = x8_4 && (x8_4->m43 & 64) == 0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x21_1) {
        x0_2 = fr10.m0;
        x0_2->v21(p1 & 1);
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a6bb00 {
struct C_a6bb00_2;
struct C_a6bb00;
struct C_a6bb00_1;
struct C_a6bb00_3;
struct C_a6bb00_2 {
    void sub_0a69ce0(unsigned);
};
struct C_a6bb00 {
    void f_a6bb00();
    char _0[0x250];
    C_a6bb00_1* m250;
    char _258[0x58];
    C_a6bb00_2 m2b0;
    char _2b1[0xff];
    C_a6bb00_3* m3b0;
};
struct C_a6bb00_1 {
    void sub_0022df0(void*);
};
struct C_a6bb00_3 {
    void sub_0a6b2b0(unsigned);
    void sub_0a6bb50();
};
void C_a6bb00::f_a6bb00() {
    m3b0->sub_0a6b2b0(0);
    m250->sub_0022df0(nullptr);
    m2b0.sub_0a69ce0(2);
    m3b0->sub_0a6bb50();
}
}

namespace at_a6bb50 {
struct C_a6bb50;
struct C_a6bb50_2;
struct C_a6bb50_1;
struct C_a6bb50 {
    void f_a6bb50();
    char _0[0x2e0];
    C_a6bb50_1* m2e0;
    Owner* m2e8;
};
struct C_a6bb50_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_a6bb50_1 {
    char _0[0x8];
    C_a6bb50_2 m8;
};
void C_a6bb50::f_a6bb50() {
    C_a6bb50_1* x0_1 = m2e0;
    if (x0_1) {
        itself(x0_1->m8).v6();
    }
    m2e0 = nullptr;
    Owner* x19_1 = m2e8;
    m2e8 = nullptr;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_a6c590 {
struct C_a6c590;
struct C_a6c590_1;
struct C_a6c590_2;
struct C_a6c590 {
    C_a6c590_1 f_a6c590();
    char _0[0x8];
    void* m8;
};
struct C_a6c590_1 {
    C_a6c590_1() {}
    C_a6c590_1(const C_a6c590_1&);
    void* m0;
    void* m8;
};
struct C_a6c590_2 {
    void sub_0a6c5d0(void*);
    void* m0;
    void* m8;
};
C_a6c590_1 C_a6c590::f_a6c590() {
    C_a6c590_1 result;
    C_a6c590_2 fr0;
    void* x1_1 = m8;
    fr0.sub_0a6c5d0(x1_1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    return result;
}
}

namespace at_a6c5d0 {
struct Own;
struct C_a6c5d0;
struct C_a6c5d0_5;
struct C_a6c5d0_1;
struct C_a6c5d0_2;
struct C_a6c5d0_3;
struct C_a6c5d0_4;
struct C_a6c5d0 {
    void f_a6c5d0(C_a6c5d0_4* x1);
    void* m0;
    Owner* m8;
};
struct C_a6c5d0_5 {
    void sub_0a69ce0(unsigned);
};
struct C_a6c5d0_1 {
    char _0[0x2b0];
    C_a6c5d0_5 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
struct C_a6c5d0_2 {
    void sub_0a6b450(unsigned);
    C_a6c5d0_1* m0;
    Owner* m8;
};
struct C_a6c5d0_3 {
    void sub_0a6c7b0();
    void* m0;
    Owner* m8;
};
struct C_a6c5d0_4 {
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
};
void sub_0a6bb50(void*);
void C_a6c5d0::f_a6c5d0(C_a6c5d0_4* x1) {
    Owner* x19_2;
    Owner* x21_1;
    Owner* x21_2;
    C_a6c5d0_1* x8_1;
    C_a6c5d0_1* x8_4;
    Owner* x8_6;
    void* x8_802;
    void* x9_5;
    Owner* x9_6;
    C_a6c5d0_2 fr10;
    C_a6c5d0_3 fr0;
    fr10.sub_0a6b450((unsigned)(unsigned long)x1);
    x8_1 = fr10.m0;
    x21_1 = fr10.m8;
    if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
La6c64c:;
        m0 = nullptr;
        m8 = nullptr;
    } else {
        x8_4 = fr10.m0;
        if (x8_4->m2bd != 0) {
            goto La6c64c;
        }
        x8_4->m2b0.sub_0a69ce0(1);
        {
        auto c01_ = [&]() INLINE {
            Owner* x20_2e = fr10.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        sub_0a6bb50(x1);
        {
        auto c12_ = [&]() INLINE {
        };
        Guard<decltype(c12_)> c12{c12_, true};
        fr0.sub_0a6c7b0();
        c12.on = false;
        }
        c01.on = false;
        }
        x9_5 = fr0.m0;
        x8_6 = fr0.m8;
        if (x8_6) {
            x8_6->__add_shared();
        }
        x21_2 = x1->m2e8;
        x1->m2e0 = x9_5;
        x1->m2e8 = x8_6;
        if (x21_2) {
            x21_2->__release_shared();
        }
        x8_802 = fr0.m0;
        x9_6 = fr0.m8;
        m0 = x8_802;
        m8 = x9_6;
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a6c820 {
struct C_a6c820_2;
struct C_a6c820;
struct C_a6c820_1;
struct C_a6c820_2 {
};
struct C_a6c820 {
    void f_a6c820();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_a6c820_1* m28;
    void* m30;
    unsigned long m38;
    C_a6c820_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_a6c820_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bf18c8;
void C_a6c820::f_a6c820() {
    m0 = &data_1bf18c8;
    m10 = &data_1b59698;
    m68 = ((char*)&data_1bf18c8 + 88);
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

namespace at_a6c940 {
struct C_a6c940;
struct C_a6c940_1;
struct C_a6c940 {
    void f_a6c940();
    char _0[0x8];
    C_a6c940_1* m8;
    char _10[0x28];
    unsigned m38;
    char _3c[0x24];
    unsigned char m60;
};
struct C_a6c940_1 {
    char _0[0x30];
    void* m30;
};
void C_a6c940::f_a6c940() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0 || m60 != 0) {
        return;
    }
    C_a6c940_1* x8_4 = m8;
    m60 = 1;
    ((void (*)(unsigned long))x8_4->m30)((unsigned long)&m8);
}
}

namespace at_a6c9c0 {
struct C_a6c9c0_2;
struct C_a6c9c0_0;
struct C_a6c9c0_1;
struct C_a6c9c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_a6c9c0_0 {
    char _0[0x8];
    C_a6c9c0_2 m8;
    char _10[0x28];
    unsigned m38;
    char _3c[0x24];
    unsigned char m60;
};
struct C_a6c9c0_1 {
    void* m0;
};
void f_a6c9c0(C_a6c9c0_1* x0) {
    C_a6c9c0_0* x0_1 = (C_a6c9c0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (__atomic_load_n(&x0_1->m38, __ATOMIC_ACQUIRE) == 0 || x0_1->m60 != 0) {
        return;
    }
    x0_1->m60 = 1;
    itself(x0_1->m8).v6();
}
}

namespace at_a6ca00 {
struct C_a6ca00_0 {
    void* m0;
};
unsigned long f_a6ca00(C_a6ca00_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 96);
}
}

namespace at_a6ca20 {
struct C_a6ca20;
struct C_a6ca20_3;
struct C_a6ca20_1;
struct C_a6ca20_2;
struct C_a6ca20 {
    void f_a6ca20();
    C_a6ca20_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_a6ca20_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_a6ca20_3 {
};
struct C_a6ca20_1 {
    char _0[0x58];
    C_a6ca20_3 m58;
};
struct C_a6ca20_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_a6ca20_1 data_1bf18c8;
void C_a6ca20::f_a6ca20() {
    m68 = &data_1bf18c8.m58;
    m0 = &data_1bf18c8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_a6de80 {
struct C_a6de80;
struct C_a6de80_1;
struct C_a6de80_2;
struct C_a6de80_3;
struct C_a6de80_4;
struct C_a6de80 {
    void f_a6de80();
    char _0[0x308];
    C_a6de80_3* m308;
};
struct C_a6de80_1 {
    void* m0;
    unsigned long m8;
};
struct C_a6de80_2 {
    void* m0;
    unsigned long m8;
};
struct C_a6de80_3 {
    char _0[0x58];
    C_a6de80_4* m58;
};
struct C_a6de80_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_a6de80::f_a6de80() {
    C_a6de80_1 fr10;
    C_a6de80_2 fr0;
    C_a6de80_3* x8_1 = m308;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    C_a6de80_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_a6e800 {
struct C_a6e800_2;
struct C_a6e800;
struct C_a6e800_1;
struct C_a6e800_3;
struct C_a6e800_2 {
    unsigned long sub_0a6e830(unsigned, void*);
};
struct C_a6e800 {
    unsigned long f_a6e800(void* x1, C_a6e800_1* x2);
    char _0[0x8];
    C_a6e800_2 m8;
};
struct C_a6e800_1 {
    char _0[0x20];
    C_a6e800_3* m20;
    void* m28;
};
struct C_a6e800_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned long C_a6e800::f_a6e800(void* x1, C_a6e800_1* x2) {
    return m8.sub_0a6e830(x2->m20->md, x2->m28) & 65535;
}
}

namespace at_a6fc00 {
struct C_a6fc00;
struct C_a6fc00_1;
struct C_a6fc00 {
    void sub_001de40();
    void sub_0a70c90();
    void f_a6fc00();
    char _0[0x3b0];
    void* m3b0;
    C_a6fc00_1* m3b8;
    void* m3c0;
    Owner* m3c8;
    char _3d0[0x80];
    void* m450;
    Owner* m458;
};
struct C_a6fc00_1 {
    void sub_0a70d20();
};
void sub_0a70d20(void*);
LOCAL void C_a6fc00::f_a6fc00() {
    sub_0a70c90();
    Owner* x20_1 = m458;
    m450 = nullptr;
    m458 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3c8;
    m3c0 = nullptr;
    m3c8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_a6fc00_1* x0_1 = m3b8;
    m3b0 = nullptr;
    m3b8 = nullptr;
    x0_1->sub_0a70d20();
    sub_0a70d20(nullptr);
    sub_001de40();
}
}

namespace at_a6fcd0 {
struct C_a6fcd0;
struct C_a6fcd0_1;
struct C_a6fcd0_2;
struct C_a6fcd0_3;
struct C_a6fcd0_4;
struct C_a6fcd0 {
    void f_a6fcd0();
    char _0[0x460];
    C_a6fcd0_1* m460;
    unsigned m468;
    char _46c[0x4];
    C_a6fcd0_3* m470;
    unsigned m478;
};
struct C_a6fcd0_1 {
    char _0[0x8];
    C_a6fcd0_2* m8;
    char _10[0x120];
    unsigned m130;
};
struct C_a6fcd0_2 {
    void sub_10ea990(unsigned, float);
};
struct C_a6fcd0_3 {
    char _0[0x8];
    C_a6fcd0_4* m8;
    char _10[0x120];
    unsigned m130;
};
struct C_a6fcd0_4 {
    void sub_10ea990(unsigned, float);
};
void C_a6fcd0::f_a6fcd0() {
    C_a6fcd0_1* x8_1 = m460;
    if (x8_1 && m468 == x8_1->m130) {
        C_a6fcd0_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10ea990(0, 0.0f);
        }
    }
    C_a6fcd0_3* x8_2 = m470;
    if (!x8_2 || m478 != x8_2->m130) {
        return;
    }
    C_a6fcd0_4* x0_2 = x8_2->m8;
    if (x0_2) {
        x0_2->sub_10ea990(0, 0.0f);
        return;
    }
}
}

}
// family 0x0a62100 _ZN3per9at_a621008C_a621008f_a62100Ev
// family 0x0a628c0 _ZN3per9at_a628c08C_a628c08f_a628c0Ev
// family 0x0a62920 _ZN3per9at_a629208C_a629208f_a62920Ev
// family 0x0a629d0 _ZN3per9at_a629d08C_a629d08f_a629d0Ev
// family 0x0a632d0 _ZN3per9at_a632d08f_a632d0EPNS0_10C_a632d0_0EPv
// family 0x0a633a0 _ZN3per9at_a633a08C_a633a08f_a633a0EPNS0_10C_a633a0_2E
// family 0x0a64810 _ZN3per9at_a648108C_a648108f_a64810Ev
// family 0x0a64830 _ZN3per9at_a648308C_a648308f_a64830Ev
// family 0x0a64850 _ZN3per9at_a648508C_a648508f_a64850Ev
// family 0x0a64ee0 _ZN3per9at_a64ee08C_a64ee08f_a64ee0Ev
// family 0x0a66350 _ZN3per9at_a663508C_a663508f_a66350Ev
// family 0x0a66380 _ZN3per9at_a663808C_a663808f_a66380Ev
// family 0x0a665b0 _ZN3per9at_a665b08C_a665b08f_a665b0Ev
// family 0x0a66690 _ZN3per9at_a666908C_a666908f_a66690Ev
// family 0x0a667d0 _ZN3per9at_a667d08C_a667d08f_a667d0Ev
// family 0x0a67410 _ZN3per9at_a674108f_a67410EPNS0_10C_a67410_0EPv
// family 0x0a67720 _ZN3per9at_a677208C_a677208f_a67720EPNS0_10C_a67720_2E
// family 0x0a678c0 _ZN3per9at_a678c08f_a678c0EPNS0_10C_a678c0_1E
// family 0x0a67b50 _ZN3per9at_a67b508f_a67b50EPNS0_10C_a67b50_1EPNS0_10C_a67b50_2EPvj
// family 0x0a68a00 _ZN3per9at_a68a008C_a68a008f_a68a00EPv
// family 0x0a692e0 _ZN3per9at_a692e08C_a692e08f_a692e0Ev
// family 0x0a69ec0 _ZN3per9at_a69ec08C_a69ec08f_a69ec0Ev
// family 0x0a6a9a0 _ZN3per9at_a6a9a08C_a6a9a08f_a6a9a0EPv
// family 0x0a6af80 _ZN3per9at_a6af808C_a6af808f_a6af80EPv
// family 0x0a6b1e0 _ZN3per9at_a6b1e08C_a6b1e08f_a6b1e0Ev
// family 0x0a6b2b0 _ZN3per9at_a6b2b08C_a6b2b08f_a6b2b0Ej
// family 0x0a6bb00 _ZN3per9at_a6bb008C_a6bb008f_a6bb00Ev
// family 0x0a6bb50 _ZN3per9at_a6bb508C_a6bb508f_a6bb50Ev
// family 0x0a6c590 _ZN3per9at_a6c5908C_a6c5908f_a6c590Ev
// family 0x0a6c5d0 _ZN3per9at_a6c5d08C_a6c5d08f_a6c5d0EPNS0_10C_a6c5d0_4E
// family 0x0a6c820 _ZN3per9at_a6c8208C_a6c8208f_a6c820Ev
// family 0x0a6c940 _ZN3per9at_a6c9408C_a6c9408f_a6c940Ev
// family 0x0a6c9c0 _ZN3per9at_a6c9c08f_a6c9c0EPNS0_10C_a6c9c0_1E
// family 0x0a6ca00 _ZN3per9at_a6ca008f_a6ca00EPNS0_10C_a6ca00_0E
// family 0x0a6ca20 _ZN3per9at_a6ca208C_a6ca208f_a6ca20Ev
// family 0x0a6de80 _ZN3per9at_a6de808C_a6de808f_a6de80Ev
// family 0x0a6e800 _ZN3per9at_a6e8008C_a6e8008f_a6e800EPvPNS0_10C_a6e800_1E
// family 0x0a6fc00 _ZN3per9at_a6fc008C_a6fc008f_a6fc00Ev
// family 0x0a6fcd0 _ZN3per9at_a6fcd08C_a6fcd08f_a6fcd0Ev
