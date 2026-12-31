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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_ee23f0 {
struct C_ee23f0;
struct C_ee23f0_1;
struct C_ee23f0_2;
struct C_ee23f0 {
    void f_ee23f0();
    char _0[0xa198];
    C_ee23f0_1* ma198;
    char _a1a0[0x10];
    C_ee23f0_2* ma1b0;
};
struct C_ee23f0_1 {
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
    virtual void v24();
    virtual void v25(unsigned, float);
};
struct C_ee23f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ee23f0::f_ee23f0() {
    ma1b0->v4(0);
    ma198->v4(1);
    ma198->v25(0, 1.0f);
}
}

namespace at_ee2fb0 {
struct C_ee2fb0_1;
struct C_ee2fb0;
struct C_ee2fb0_2;
struct C_ee2fb0_3;
struct C_ee2fb0_1 {
    void sub_0ee1bd0(unsigned);
};
struct C_ee2fb0 {
    void sub_0ee1d50(unsigned);
    void f_ee2fb0();
    char _0[0xf0];
    C_ee2fb0_1 mf0;
    char _f1[0xa05f];
    C_ee2fb0_2* ma150;
    char _a158[0x10];
    C_ee2fb0_3* ma168;
    char _a170[0x49];
    unsigned char ma1b9;
};
struct C_ee2fb0_2 {
    char _0[0x3c];
    float m3c;
};
struct C_ee2fb0_3 {
    char _0[0x3c];
    float m3c;
};
void C_ee2fb0::f_ee2fb0() {
    if (ma150->m3c != 0.0f || ma168->m3c != 0.0f) {
        return;
    }
    sub_0ee1d50(ma1b9);
    mf0.sub_0ee1bd0(2);
}
}

namespace at_ee3aa0 {
struct C_ee3aa0_6;
struct C_ee3aa0;
struct C_ee3aa0_1;
struct C_ee3aa0_2;
struct C_ee3aa0_3;
struct C_ee3aa0_4;
struct C_ee3aa0_5;
struct C_ee3aa0_6 {
    void sub_0ee1bd0(unsigned);
};
struct C_ee3aa0 {
    void f_ee3aa0();
    char _0[0xf0];
    C_ee3aa0_6 mf0;
    char _f1[0xa0c7];
    unsigned char ma1b8;
};
struct C_ee3aa0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_ee3aa0_2 {
    char _0[0x1b54];
    unsigned char m1b54;
};
struct C_ee3aa0_3 {
    void sub_0901050();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_ee3aa0_2* m18;
    C_ee3aa0_1* m20;
};
struct C_ee3aa0_4 {
    void sub_0ecc6e0();
};
struct C_ee3aa0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1b5c568;
extern C_ee3aa0_4 data_1c971c0;
extern C_ee3aa0_5 data_1cab1d8;
void C_ee3aa0::f_ee3aa0() {
    C_ee3aa0_1* x19_1;
    C_ee3aa0_1* x20_1;
    unsigned x21_1;
    C_ee3aa0_2* x8_4;
    C_ee3aa0_3 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n12;
    }
Lee3ac8:;
    fr8.sub_0901050();
    x8_4 = fr8.m18;
    if (!x8_4) {
        goto Lee3b14;
    }
n2:;
    x20_1 = fr8.m20;
    if (!x20_1) {
        goto Lee3b64;
    }
n3:;
    ((Owner*)x20_1)->__add_shared();
    x21_1 = x8_4->m1b54;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lee3b90;
    }
n4:;
    if (x21_1 == 0) {
        goto Lee3b70;
    }
Lee3b14:;
    x19_1 = fr8.m20;
    fr8.m0 = &data_1b5c568;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lee3bb0;
    }
Lee3b40:;
    if (fr8.m10 == 0) {
        goto Lee3b50;
    }
Lee3b48:;
    fr8.m8->unlock();
Lee3b50:;
    return;
Lee3b64:;
    if (x8_4->m1b54 != 0) {
        goto Lee3b14;
    }
Lee3b70:;
    ma1b8 = ma1b8 + 1;
    mf0.sub_0ee1bd0(5);
    goto Lee3b14;
Lee3b90:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1 != 0) {
        goto Lee3b14;
    }
    goto Lee3b70;
Lee3bb0:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (fr8.m10 != 0) {
        goto Lee3b48;
    }
    goto Lee3b50;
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
    goto Lee3ac8;
}
}

namespace at_ee41d0 {
struct C_ee41d0;
struct C_ee41d0_1;
struct C_ee41d0_2;
struct C_ee41d0_3;
struct C_ee41d0 {
    void f_ee41d0(void* x1, C_ee41d0_2* x2);
    char _0[0x8];
    C_ee41d0_3* m8;
};
struct C_ee41d0_1 {
    void sub_0f651f0(void*, unsigned, unsigned);
    void sub_0f65be0();
};
struct C_ee41d0_2 {
    unsigned m0;
};
struct C_ee41d0_3 {
    char _0[0x9910];
    C_ee41d0_1 m9910;
};
void C_ee41d0::f_ee41d0(void* x1, C_ee41d0_2* x2) {
    C_ee41d0_1* x19_1 = &m8->m9910;
    x19_1->sub_0f651f0(x1, x2->m0, 0);
    x19_1->sub_0f65be0();
}
}

namespace at_ee4660 {
struct C_ee4660;
struct C_ee4660_1;
struct C_ee4660_2;
struct C_ee4660_3;
struct C_ee4660_4;
struct C_ee4660 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_ee4660_4* v9();
    void f_ee4660();
    char _8[0x70];
    void* m78;
    Owner* m80;
    void* m88;
    void* m90;
    Owner* m98;
    void* ma0;
    char _a8[0x38];
    unsigned char me0;
};
struct C_ee4660_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_ee4660_2 {
    void* m0;
    unsigned long m8;
};
struct C_ee4660_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_ee4660_4 {
    char _0[0x18];
    C_ee4660_3* m18;
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16bc054;
extern char data_16d6136;
void C_ee4660::f_ee4660() {
    C_ee4660_1 fr18;
    C_ee4660_2 fr8;
    fr8.m0 = &data_16bc054;
    fr8.m8 = 2;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_6 = fr18.m0;
    Owner* x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = m80;
    m78 = x8_6;
    m80 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr18.m8;
    m88 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16d6136;
    fr8.m8 = 3;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_15 = fr18.m0;
    Owner* x9_6 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_3 = m98;
    m90 = x8_15;
    m98 = x9_6;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    me0 = 1;
    C_ee4660_3* x8_22 = v9()->m18;
    x8_22->m58 = x8_22->m58 & 254;
}
}

namespace at_ee4820 {
struct C_ee4820;
struct C_ee4820_1;
struct C_ee4820_2;
struct C_ee4820 {
    void f_ee4820();
    char _0[0x88];
    C_ee4820_1* m88;
    char _90[0x10];
    C_ee4820_2* ma0;
};
struct C_ee4820_1 {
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
struct C_ee4820_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ee4820::f_ee4820() {
    ma0->v4(0);
    m88->v4(1);
    m88->v24(1.0f);
}
}

namespace at_ee4880 {
struct C_ee4880;
struct C_ee4880_1;
struct C_ee4880_2;
struct C_ee4880 {
    void f_ee4880();
    char _0[0x88];
    C_ee4880_1* m88;
    char _90[0x10];
    C_ee4880_2* ma0;
};
struct C_ee4880_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_ee4880_2 {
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
void C_ee4880::f_ee4880() {
    m88->v4(0);
    ma0->v4(1);
    ma0->v24(1.0f);
}
}

namespace at_ee48e0 {
struct C_ee48e0;
struct C_ee48e0_1;
struct C_ee48e0_2;
struct C_ee48e0 {
    void f_ee48e0();
    char _0[0x88];
    C_ee48e0_1* m88;
    char _90[0x10];
    C_ee48e0_2* ma0;
};
struct C_ee48e0_1 {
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
    virtual void v24();
    virtual void v25(unsigned, float);
};
struct C_ee48e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ee48e0::f_ee48e0() {
    ma0->v4(0);
    m88->v4(1);
    m88->v25(0, 1.0f);
}
}

namespace at_ee4940 {
struct C_ee4940;
struct C_ee4940_1;
struct C_ee4940_2;
struct C_ee4940 {
    void f_ee4940();
    char _0[0x88];
    C_ee4940_1* m88;
    char _90[0x10];
    C_ee4940_2* ma0;
};
struct C_ee4940_1 {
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
    virtual void v24();
    virtual void v25(unsigned, float);
};
struct C_ee4940_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ee4940::f_ee4940() {
    ma0->v4(0);
    m88->v4(1);
    m88->v25(0, -1.0f);
}
}

namespace at_ee49a0 {
struct C_ee49a0;
struct C_ee49a0_1;
struct C_ee49a0_2;
struct C_ee49a0 {
    void f_ee49a0();
    char _0[0x88];
    C_ee49a0_1* m88;
    char _90[0x10];
    C_ee49a0_2* ma0;
};
struct C_ee49a0_1 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
};
struct C_ee49a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ee49a0::f_ee49a0() {
    ma0->v4(0);
    m88->v4(1);
    m88->v29();
}
}

namespace at_ee49f0 {
struct C_ee49f0;
struct C_ee49f0_1;
struct C_ee49f0_2;
struct C_ee49f0 {
    void f_ee49f0();
    char _0[0x88];
    C_ee49f0_1* m88;
    char _90[0x10];
    C_ee49f0_2* ma0;
};
struct C_ee49f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_ee49f0_2 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
};
void C_ee49f0::f_ee49f0() {
    m88->v4(0);
    ma0->v4(1);
    ma0->v29();
}
}

namespace at_ee4a40 {
struct C_ee4a40;
struct C_ee4a40_1;
struct C_ee4a40 {
    unsigned long f_ee4a40();
    char _0[0x88];
    C_ee4a40_1* m88;
};
struct C_ee4a40_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
unsigned long C_ee4a40::f_ee4a40() {
    C_ee4a40_1* x0_1 = m88;
    return (unsigned long)(x0_1->m20 == (float)(x0_1->sub_114c910() & 65535));
}
}

namespace at_ee4a80 {
struct C_ee4a80;
struct C_ee4a80_1;
struct C_ee4a80 {
    unsigned long f_ee4a80();
    char _0[0xa0];
    C_ee4a80_1* ma0;
};
struct C_ee4a80_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
unsigned long C_ee4a80::f_ee4a80() {
    C_ee4a80_1* x0_1 = ma0;
    return (unsigned long)(x0_1->m20 == (float)(x0_1->sub_114c910() & 65535));
}
}

namespace at_ee8010 {
struct C_ee8010;
struct C_ee8010_1;
struct C_ee8010_2;
struct C_ee8010 {
    void f_ee8010();
    char _0[0x250];
    C_ee8010_1* m250;
    char _258[0x10];
    C_ee8010_2* m268;
};
struct C_ee8010_1 {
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
struct C_ee8010_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ee8010::f_ee8010() {
    m268->v4(0);
    m250->v4(1);
    m250->v24(1.0f);
}
}

namespace at_eec430 {
struct C_eec430;
struct C_eec430_1;
struct C_eec430_2;
struct C_eec430 {
    void f_eec430();
    char _0[0x250];
    C_eec430_1* m250;
    char _258[0x10];
    C_eec430_2* m268;
};
struct C_eec430_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eec430_2 {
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
void C_eec430::f_eec430() {
    m250->v4(0);
    m268->v4(1);
    m268->v24(1.0f);
}
}

namespace at_eec490 {
struct C_eec490;
struct C_eec490_1;
struct C_eec490 {
    void f_eec490();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_eec490_1* m20;
};
struct C_eec490_1 {
    void sub_0ec7d10();
};
extern char data_1c2ab00;
void C_eec490::f_eec490() {
    m0 = &data_1c2ab00;
    m20->sub_0ec7d10();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_eec4e0 {
struct C_eec4e0;
struct C_eec4e0_1;
struct C_eec4e0 {
    void f_eec4e0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_eec4e0_1* m20;
};
struct C_eec4e0_1 {
    void sub_0ec7d10();
};
extern char data_1c2ab00;
void C_eec4e0::f_eec4e0() {
    m0 = &data_1c2ab00;
    m20->sub_0ec7d10();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_eecab0 {
struct C_eecab0;
struct C_eecab0_1;
struct C_eecab0_2;
struct C_eecab0_3;
struct C_eecab0_4;
struct C_eecab0 {
    void f_eecab0();
    char _0[0x280];
    C_eecab0_1* m280;
    char _288[0x10];
    C_eecab0_2* m298;
    char _2a0[0x10];
    C_eecab0_3* m2b0;
    char _2b8[0x10];
    C_eecab0_4* m2c8;
};
struct C_eecab0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eecab0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eecab0_3 {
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
struct C_eecab0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_eecab0::f_eecab0() {
    m280->v4(0);
    m298->v4(0);
    m2b0->v4(1);
    m2c8->v4(0);
    m2b0->v24(1.0f);
}
}

}
// family 0x0ee23f0 _ZN3per9at_ee23f08C_ee23f08f_ee23f0Ev
// family 0x0ee2fb0 _ZN3per9at_ee2fb08C_ee2fb08f_ee2fb0Ev
// family 0x0ee3aa0 _ZN3per9at_ee3aa08C_ee3aa08f_ee3aa0Ev
// family 0x0ee41d0 _ZN3per9at_ee41d08C_ee41d08f_ee41d0EPvPNS0_10C_ee41d0_2E
// family 0x0ee4660 _ZN3per9at_ee46608C_ee46608f_ee4660Ev
// family 0x0ee4820 _ZN3per9at_ee48208C_ee48208f_ee4820Ev
// family 0x0ee4880 _ZN3per9at_ee48808C_ee48808f_ee4880Ev
// family 0x0ee48e0 _ZN3per9at_ee48e08C_ee48e08f_ee48e0Ev
// family 0x0ee4940 _ZN3per9at_ee49408C_ee49408f_ee4940Ev
// family 0x0ee49a0 _ZN3per9at_ee49a08C_ee49a08f_ee49a0Ev
// family 0x0ee49f0 _ZN3per9at_ee49f08C_ee49f08f_ee49f0Ev
// family 0x0ee4a40 _ZN3per9at_ee4a408C_ee4a408f_ee4a40Ev
// family 0x0ee4a80 _ZN3per9at_ee4a808C_ee4a808f_ee4a80Ev
// family 0x0ee8010 _ZN3per9at_ee80108C_ee80108f_ee8010Ev
// family 0x0eec430 _ZN3per9at_eec4308C_eec4308f_eec430Ev
// family 0x0eec490 _ZN3per9at_eec4908C_eec4908f_eec490Ev
// family 0x0eec4e0 _ZN3per9at_eec4e08C_eec4e08f_eec4e0Ev
// family 0x0eecab0 _ZN3per9at_eecab08C_eecab08f_eecab0Ev
