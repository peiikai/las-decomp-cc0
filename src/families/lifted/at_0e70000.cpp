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

namespace per {
namespace at_e704a0 {
struct C_e704a0_2;
struct C_e704a0;
struct C_e704a0_3;
struct C_e704a0_1;
struct C_e704a0_2 {
};
struct C_e704a0 {
    void* f_e704a0();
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
    C_e704a0_2 m60;
};
struct C_e704a0_3 {
    void sub_0e6fd00(void*);
};
struct C_e704a0_1 {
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
    C_e704a0_3 m60;
};
extern char data_1c27ad0;
void* C_e704a0::f_e704a0() {
    C_e704a0_1* x0_2;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = x0_2->m18;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_e704a0_1*)::operator new(144);
    x0_2->m0 = &data_1c27ad0;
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
    x0_2->m60.sub_0e6fd00(&m60);
    cw.on = false;
    return x0_2;
}
}

namespace at_e705a0 {
struct C_e705a0_2;
struct C_e705a0;
struct C_e705a0_3;
struct C_e705a0_1;
struct C_e705a0_2 {
};
struct C_e705a0 {
    void f_e705a0(C_e705a0_1* x1);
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
    C_e705a0_2 m60;
};
struct C_e705a0_3 {
    void sub_0e6fd00(void*);
};
struct C_e705a0_1 {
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
    C_e705a0_3 m60;
};
extern char data_1c27ad0;
LOCAL void C_e705a0::f_e705a0(C_e705a0_1* x1) {
    Owner* x8_4;
    x1->m0 = &data_1c27ad0;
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
    x1->m60.sub_0e6fd00(&m60);
    cw.on = false;
}
}

namespace at_e70710 {
struct C_e70710_2;
struct C_e70710;
struct C_e70710_1;
struct C_e70710_2 {
};
struct C_e70710 {
    void f_e70710();
    char _0[0x18];
    Owner* m18;
    char _20[0x40];
    C_e70710_2 m60;
    char _61[0x1f];
    C_e70710_1* m80;
};
struct C_e70710_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_e70710::f_e70710() {
    void* x8_1 = &m60;
    C_e70710_1* x0_1p = m80;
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

namespace at_e781a0 {
struct C_e781a0_1;
struct C_e781a0;
struct C_e781a0_1 {
    void sub_0e78570();
};
struct C_e781a0 {
    void sub_0e785c0();
    void sub_0e78810();
    void f_e781a0();
    char _0[0xf0];
    C_e781a0_1 mf0;
};
void C_e781a0::f_e781a0() {
    mf0.sub_0e78570();
    sub_0e785c0();
    sub_0e78810();
}
}

namespace at_e781d0 {
struct C_e781d0_5;
struct C_e781d0;
struct C_e781d0_1;
struct C_e781d0_2;
struct C_e781d0_3;
struct C_e781d0_4;
struct C_e781d0_5 {
    void sub_0e783b0(unsigned);
};
struct C_e781d0 {
    void f_e781d0();
    char _0[0xf0];
    C_e781d0_5 mf0;
    char _f1[0x2c2f];
    unsigned char m2d20;
};
struct C_e781d0_1 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_e781d0_2 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_e781d0_3 {
    void sub_0ecc6e0();
};
struct C_e781d0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_e781d0_3 data_1c971c0;
extern C_e781d0_4 data_1cab1d8;
void C_e781d0::f_e781d0() {
    Owner* x19_2;
    Owner* x20_1;
    C_e781d0_1 fr10;
    C_e781d0_2 fr0;
    mf0.sub_0e783b0(1);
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
    fr10.sub_0ed9c00(&data_1c971c0, 28);
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m2d20 != 0) {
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
        fr0.sub_0ed9c00(&data_1c971c0, 27);
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_e78390 {
struct C_e78390_1;
struct C_e78390;
struct C_e78390_1 {
    void sub_0e783b0(unsigned);
};
struct C_e78390 {
    void f_e78390();
    char _0[0xf0];
    C_e78390_1 mf0;
};
void C_e78390::f_e78390() {
    mf0.sub_0e783b0(15);
}
}

namespace at_e783a0 {
struct C_e783a0 {
    unsigned long f_e783a0();
    char _0[0xfd];
    unsigned char mfd;
};
unsigned long C_e783a0::f_e783a0() {
    return (unsigned long)(mfd == 0);
}
}

namespace at_e79270 {
struct C_e79270_44;
struct C_e79270;
struct C_e79270_1;
struct C_e79270_2;
struct C_e79270_3;
struct C_e79270_4;
struct C_e79270_5;
struct C_e79270_6;
struct C_e79270_7;
struct C_e79270_8;
struct C_e79270_9;
struct C_e79270_10;
struct C_e79270_11;
struct C_e79270_12;
struct C_e79270_13;
struct C_e79270_14;
struct C_e79270_15;
struct C_e79270_16;
struct C_e79270_17;
struct C_e79270_18;
struct C_e79270_19;
struct C_e79270_20;
struct C_e79270_21;
struct C_e79270_22;
struct C_e79270_23;
struct C_e79270_24;
struct C_e79270_25;
struct C_e79270_26;
struct C_e79270_27;
struct C_e79270_28;
struct C_e79270_29;
struct C_e79270_30;
struct C_e79270_31;
struct C_e79270_32;
struct C_e79270_33;
struct C_e79270_34;
struct C_e79270_35;
struct C_e79270_36;
struct C_e79270_37;
struct C_e79270_38;
struct C_e79270_39;
struct C_e79270_40;
struct C_e79270_41;
struct C_e79270_42;
struct C_e79270_43;
struct C_e79270_45;
struct C_e79270_46;
struct C_e79270_47;
struct C_e79270_48;
struct C_e79270_49;
struct C_e79270_50;
struct C_e79270_51;
struct C_e79270_52;
struct C_e79270_53;
struct C_e79270_54;
struct C_e79270_55;
struct C_e79270_56;
struct C_e79270_57;
struct C_e79270_58;
struct C_e79270_59;
struct C_e79270_60;
struct C_e79270_61;
struct C_e79270_62;
struct C_e79270_63;
struct C_e79270_64;
struct C_e79270_65;
struct C_e79270_44 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_65* v9(float, float);
};
struct C_e79270 {
    void f_e79270();
    char _0[0x1268];
    C_e79270_42* m1268;
    C_e79270_42* m1270;
    char _1278[0x8];
    C_e79270_2* m1280;
    char _1288[0x8];
    C_e79270_4* m1290;
    char _1298[0x8];
    C_e79270_6* m12a0;
    char _12a8[0x8];
    C_e79270_8* m12b0;
    char _12b8[0x8];
    C_e79270_10* m12c0;
    char _12c8[0x8];
    C_e79270_12* m12d0;
    char _12d8[0x8];
    C_e79270_14* m12e0;
    char _12e8[0x8];
    C_e79270_16* m12f0;
    char _12f8[0x8];
    C_e79270_18* m1300;
    char _1308[0x8];
    C_e79270_20* m1310;
    char _1318[0x8];
    C_e79270_22* m1320;
    char _1328[0x8];
    C_e79270_24* m1330;
    char _1338[0x8];
    C_e79270_26* m1340;
    char _1348[0x8];
    C_e79270_28* m1350;
    char _1358[0x8];
    C_e79270_30* m1360;
    char _1368[0x8];
    C_e79270_32* m1370;
    char _1378[0x8];
    C_e79270_34* m1380;
    char _1388[0x8];
    C_e79270_36* m1390;
    char _1398[0x8];
    C_e79270_38* m13a0;
    char _13a8[0x8];
    C_e79270_40* m13b0;
    char _13b8[0x16e0];
    C_e79270_44 m2a98;
    char _2aa0[0x238];
    float m2cd8;
    char _2cdc[0x8];
    float m2ce4;
};
struct C_e79270_1 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_45* v9();
};
struct C_e79270_3 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_46* v9();
};
struct C_e79270_5 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_47* v9();
};
struct C_e79270_7 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_48* v9();
};
struct C_e79270_9 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_49* v9();
};
struct C_e79270_11 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_12 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_50* v9();
};
struct C_e79270_13 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_14 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_51* v9();
};
struct C_e79270_15 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_16 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_52* v9();
};
struct C_e79270_17 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_18 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_53* v9();
};
struct C_e79270_19 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_54* v9();
};
struct C_e79270_21 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_22 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_55* v9();
};
struct C_e79270_23 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_24 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_56* v9();
};
struct C_e79270_25 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_26 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_57* v9();
};
struct C_e79270_27 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_58* v9();
};
struct C_e79270_29 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_59* v9();
};
struct C_e79270_31 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_32 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_60* v9();
};
struct C_e79270_33 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_34 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_61* v9();
};
struct C_e79270_35 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_36 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_62* v9();
};
struct C_e79270_37 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_38 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_63* v9();
};
struct C_e79270_39 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79270_64* v9();
};
struct C_e79270_41 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_e79270_42 {
    C_e79270_43* m0;
    char _8[0x8];
};
struct C_e79270_43 {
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
    virtual void v17(float);
};
struct C_e79270_45 {
    char _0[0x18];
    C_e79270_3* m18;
};
struct C_e79270_46 {
    char _0[0x18];
    C_e79270_5* m18;
};
struct C_e79270_47 {
    char _0[0x18];
    C_e79270_7* m18;
};
struct C_e79270_48 {
    char _0[0x18];
    C_e79270_9* m18;
};
struct C_e79270_49 {
    char _0[0x18];
    C_e79270_11* m18;
};
struct C_e79270_50 {
    char _0[0x18];
    C_e79270_13* m18;
};
struct C_e79270_51 {
    char _0[0x18];
    C_e79270_15* m18;
};
struct C_e79270_52 {
    char _0[0x18];
    C_e79270_17* m18;
};
struct C_e79270_53 {
    char _0[0x18];
    C_e79270_19* m18;
};
struct C_e79270_54 {
    char _0[0x18];
    C_e79270_21* m18;
};
struct C_e79270_55 {
    char _0[0x18];
    C_e79270_23* m18;
};
struct C_e79270_56 {
    char _0[0x18];
    C_e79270_25* m18;
};
struct C_e79270_57 {
    char _0[0x18];
    C_e79270_27* m18;
};
struct C_e79270_58 {
    char _0[0x18];
    C_e79270_29* m18;
};
struct C_e79270_59 {
    char _0[0x18];
    C_e79270_31* m18;
};
struct C_e79270_60 {
    char _0[0x18];
    C_e79270_33* m18;
};
struct C_e79270_61 {
    char _0[0x18];
    C_e79270_35* m18;
};
struct C_e79270_62 {
    char _0[0x18];
    C_e79270_37* m18;
};
struct C_e79270_63 {
    char _0[0x18];
    C_e79270_39* m18;
};
struct C_e79270_64 {
    char _0[0x18];
    C_e79270_41* m18;
};
struct C_e79270_65 {
    char _0[0x18];
    C_e79270_1* m18;
};
void C_e79270::f_e79270() {
    float s0_1 = m2cd8;
    float s8_1 = 1.0f / s0_1;
    C_e79270_1* x8_4 = itself(m2a98).v9(s0_1, 1.0f)->m18;
    unsigned x9_2 = x8_4->m58 | 16;
    x8_4->m48 = s8_1;
    x8_4->m4c = s8_1;
    x8_4->m58 = x9_2;
    C_e79270_2* x0_3 = m1280;
    if (x0_3) {
        C_e79270_3* x8_7 = x0_3->v9()->m18;
        unsigned x9_4 = x8_7->m58 | 16;
        x8_7->m48 = s8_1;
        x8_7->m4c = s8_1;
        x8_7->m58 = x9_4;
    }
    C_e79270_4* x0_5 = m1290;
    if (x0_5) {
        C_e79270_5* x8_10 = x0_5->v9()->m18;
        unsigned x9_6 = x8_10->m58 | 16;
        x8_10->m48 = s8_1;
        x8_10->m4c = s8_1;
        x8_10->m58 = x9_6;
    }
    C_e79270_6* x0_7 = m12a0;
    if (x0_7) {
        C_e79270_7* x8_13 = x0_7->v9()->m18;
        unsigned x9_8 = x8_13->m58 | 16;
        x8_13->m48 = s8_1;
        x8_13->m4c = s8_1;
        x8_13->m58 = x9_8;
    }
    C_e79270_8* x0_9 = m12b0;
    if (x0_9) {
        C_e79270_9* x8_16 = x0_9->v9()->m18;
        unsigned x9_10 = x8_16->m58 | 16;
        x8_16->m48 = s8_1;
        x8_16->m4c = s8_1;
        x8_16->m58 = x9_10;
    }
    C_e79270_10* x0_11 = m12c0;
    if (x0_11) {
        C_e79270_11* x8_19 = x0_11->v9()->m18;
        unsigned x9_12 = x8_19->m58 | 16;
        x8_19->m48 = s8_1;
        x8_19->m4c = s8_1;
        x8_19->m58 = x9_12;
    }
    C_e79270_12* x0_13 = m12d0;
    if (x0_13) {
        C_e79270_13* x8_22 = x0_13->v9()->m18;
        unsigned x9_14 = x8_22->m58 | 16;
        x8_22->m48 = s8_1;
        x8_22->m4c = s8_1;
        x8_22->m58 = x9_14;
    }
    C_e79270_14* x0_15 = m12e0;
    if (x0_15) {
        C_e79270_15* x8_25 = x0_15->v9()->m18;
        unsigned x9_16 = x8_25->m58 | 16;
        x8_25->m48 = s8_1;
        x8_25->m4c = s8_1;
        x8_25->m58 = x9_16;
    }
    C_e79270_16* x0_17 = m12f0;
    if (x0_17) {
        C_e79270_17* x8_28 = x0_17->v9()->m18;
        unsigned x9_18 = x8_28->m58 | 16;
        x8_28->m48 = s8_1;
        x8_28->m4c = s8_1;
        x8_28->m58 = x9_18;
    }
    C_e79270_18* x0_19 = m1300;
    if (x0_19) {
        C_e79270_19* x8_31 = x0_19->v9()->m18;
        unsigned x9_20 = x8_31->m58 | 16;
        x8_31->m48 = s8_1;
        x8_31->m4c = s8_1;
        x8_31->m58 = x9_20;
    }
    C_e79270_20* x0_21 = m1310;
    if (x0_21) {
        C_e79270_21* x8_34 = x0_21->v9()->m18;
        unsigned x9_22 = x8_34->m58 | 16;
        x8_34->m48 = s8_1;
        x8_34->m4c = s8_1;
        x8_34->m58 = x9_22;
    }
    C_e79270_22* x0_23 = m1320;
    if (x0_23) {
        C_e79270_23* x8_37 = x0_23->v9()->m18;
        unsigned x9_24 = x8_37->m58 | 16;
        x8_37->m48 = s8_1;
        x8_37->m4c = s8_1;
        x8_37->m58 = x9_24;
    }
    C_e79270_24* x0_25 = m1330;
    if (x0_25) {
        C_e79270_25* x8_40 = x0_25->v9()->m18;
        unsigned x9_26 = x8_40->m58 | 16;
        x8_40->m48 = s8_1;
        x8_40->m4c = s8_1;
        x8_40->m58 = x9_26;
    }
    C_e79270_26* x0_27 = m1340;
    if (x0_27) {
        C_e79270_27* x8_43 = x0_27->v9()->m18;
        unsigned x9_28 = x8_43->m58 | 16;
        x8_43->m48 = s8_1;
        x8_43->m4c = s8_1;
        x8_43->m58 = x9_28;
    }
    C_e79270_28* x0_29 = m1350;
    if (x0_29) {
        C_e79270_29* x8_46 = x0_29->v9()->m18;
        unsigned x9_30 = x8_46->m58 | 16;
        x8_46->m48 = s8_1;
        x8_46->m4c = s8_1;
        x8_46->m58 = x9_30;
    }
    C_e79270_30* x0_31 = m1360;
    if (x0_31) {
        C_e79270_31* x8_49 = x0_31->v9()->m18;
        unsigned x9_32 = x8_49->m58 | 16;
        x8_49->m48 = s8_1;
        x8_49->m4c = s8_1;
        x8_49->m58 = x9_32;
    }
    C_e79270_32* x0_33 = m1370;
    if (x0_33) {
        C_e79270_33* x8_52 = x0_33->v9()->m18;
        unsigned x9_34 = x8_52->m58 | 16;
        x8_52->m48 = s8_1;
        x8_52->m4c = s8_1;
        x8_52->m58 = x9_34;
    }
    C_e79270_34* x0_35 = m1380;
    if (x0_35) {
        C_e79270_35* x8_55 = x0_35->v9()->m18;
        unsigned x9_36 = x8_55->m58 | 16;
        x8_55->m48 = s8_1;
        x8_55->m4c = s8_1;
        x8_55->m58 = x9_36;
    }
    C_e79270_36* x0_37 = m1390;
    if (x0_37) {
        C_e79270_37* x8_58 = x0_37->v9()->m18;
        unsigned x9_38 = x8_58->m58 | 16;
        x8_58->m48 = s8_1;
        x8_58->m4c = s8_1;
        x8_58->m58 = x9_38;
    }
    C_e79270_38* x0_39 = m13a0;
    if (x0_39) {
        C_e79270_39* x8_61 = x0_39->v9()->m18;
        unsigned x9_40 = x8_61->m58 | 16;
        x8_61->m48 = s8_1;
        x8_61->m4c = s8_1;
        x8_61->m58 = x9_40;
    }
    C_e79270_40* x0_41 = m13b0;
    if (x0_41) {
        C_e79270_41* x8_64 = x0_41->v9()->m18;
        unsigned x9_42 = x8_64->m58 | 16;
        x8_64->m48 = s8_1;
        x8_64->m4c = s8_1;
        x8_64->m58 = x9_42;
    }
    C_e79270_42* x20_1 = m1268;
    C_e79270_42* x21_1 = m1270;
    if (x20_1 != x21_1) {
        do {
            C_e79270_43* x0_43 = x20_1->m0;
            if (x0_43) {
                x0_43->v17(m2ce4);
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
    }
}
}

namespace at_e79a80 {
struct C_e79a80_2;
struct C_e79a80;
struct C_e79a80_1;
struct C_e79a80_3;
struct C_e79a80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e79a80_3* v9();
    void sub_0f39380();
};
struct C_e79a80 {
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
    void f_e79a80();
    char _8[0x2b70];
    C_e79a80_2 m2b78;
    char _2b80[0x148];
    unsigned char m2cc8;
};
struct C_e79a80_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e79a80_3 {
    char _0[0x18];
    C_e79a80_1* m18;
};
void C_e79a80::f_e79a80() {
    v13();
    if (m2cc8 != 8) {
        return;
    }
    C_e79a80_1* x8_8 = itself(m2b78).v9()->m18;
    x8_8->m58 = x8_8->m58 | 1;
    m2b78.sub_0f39380();
}
}

namespace at_e7ae20 {
struct C_e7ae20_1;
struct C_e7ae20;
struct C_e7ae20_1 {
    void sub_0e783b0(unsigned);
};
struct C_e7ae20 {
    void f_e7ae20();
    char _0[0xf0];
    C_e7ae20_1 mf0;
    char _f1[0x12cf];
    void* m13c0;
    char _13c8[0x190c];
    unsigned char m2cd4;
};
void C_e7ae20::f_e7ae20() {
    if (m13c0) {
        m2cd4 = 0;
        mf0.sub_0e783b0(4);
        return;
    }
}
}

namespace at_e7ca30 {
struct C_e7ca30_1;
struct C_e7ca30;
struct C_e7ca30_1 {
    void sub_0e783b0(unsigned);
};
struct C_e7ca30 {
    void f_e7ca30();
    char _0[0xf0];
    C_e7ca30_1 mf0;
    char _f1[0x12cf];
    void* m13c0;
    char _13c8[0x190c];
    unsigned char m2cd4;
};
void C_e7ca30::f_e7ca30() {
    if (m13c0) {
        m2cd4 = 0;
        mf0.sub_0e783b0(8);
        return;
    }
}
}

namespace at_e7ca50 {
struct C_e7ca50_1;
struct C_e7ca50;
struct C_e7ca50_1 {
    void sub_0f481c0(unsigned);
};
struct C_e7ca50 {
    void sub_0e7ae40();
    void f_e7ca50();
    char _0[0x1b30];
    C_e7ca50_1 m1b30;
};
void C_e7ca50::f_e7ca50() {
    sub_0e7ae40();
    m1b30.sub_0f481c0(1);
}
}

namespace at_e7e8d0 {
struct C_e7e8d0_4;
struct C_e7e8d0;
struct C_e7e8d0_1;
struct C_e7e8d0_2;
struct C_e7e8d0_3;
struct C_e7e8d0_4 {
    void sub_0e783b0(unsigned);
};
struct C_e7e8d0 {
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
    void f_e7e8d0();
    char _8[0xe8];
    C_e7e8d0_4 mf0;
    char _f1[0x407];
    C_e7e8d0_1* m4f8;
    Owner* m500;
};
struct C_e7e8d0_1 {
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
    virtual unsigned v22();
};
struct C_e7e8d0_2 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_e7e8d0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_e7e8d0_2 data_1c971c0;
extern C_e7e8d0_3 data_1cab1d8;
void C_e7e8d0::f_e7e8d0() {
    C_e7e8d0_1* x0_2;
    Owner* x20_1;
    if (v20() >> 0 & 1) {
        x0_2 = m4f8;
        if (!x0_2 || x0_2->v22() >> 0 & 1) {
            if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
                auto cw_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab1d8);
                };
                Guard<decltype(cw_)> cw{cw_, false};
                cw.on = true;
                data_1c971c0.sub_0ecc6e0();
                cw.on = false;
                sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
                __cxa_guard_release(&data_1cab1d8);
            }
            data_1c971c0.sub_0eda1b0(15);
            m4f8 = nullptr;
            x20_1 = m500;
            m500 = nullptr;
            if (x20_1) {
                x20_1->__release_shared();
            }
            mf0.sub_0e783b0(0);
            return;
        }
        return;
    }
}
}

namespace at_e7f460 {
struct C_e7f460_3;
struct C_e7f460;
struct C_e7f460_1;
struct C_e7f460_2;
struct C_e7f460_3 {
    void sub_0e783b0(unsigned);
};
struct C_e7f460 {
    void f_e7f460();
    char _0[0xf0];
    C_e7f460_3 mf0;
    char _f1[0x407];
    C_e7f460_1* m4f8;
};
struct C_e7f460_1 {
    char _0[0x598];
    C_e7f460_2* m598;
};
struct C_e7f460_2 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e7f460::f_e7f460() {
    C_e7f460_1* x8_1 = m4f8;
    if (x8_1) {
        C_e7f460_2* x0_1 = x8_1->m598;
        if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
            mf0.sub_0e783b0(13);
            return;
        }
        return;
    }
}
}

namespace at_e7f4c0 {
struct C_e7f4c0_4;
struct C_e7f4c0;
struct C_e7f4c0_1;
struct C_e7f4c0_2;
struct C_e7f4c0_3;
struct C_e7f4c0_4 {
    void sub_0e783b0(unsigned);
};
struct C_e7f4c0 {
    void f_e7f4c0();
    char _0[0xf0];
    C_e7f4c0_4 mf0;
};
struct C_e7f4c0_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_e7f4c0_2 {
    void sub_009d3b0();
};
struct C_e7f4c0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
unsigned sub_0e85a10();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16d29d7;
extern char data_1b50000;
extern C_e7f4c0_2 data_1ca1d70;
extern C_e7f4c0_3 data_1cab240;
void C_e7f4c0::f_e7f4c0() {
    C_e7f4c0_1 fr0;
    if (sub_0e85a10() >> 0 & 1) {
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
        fr0.m0 = &data_16d29d7;
        fr0.m8 = 20;
        fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
        mf0.sub_0e783b0(14);
    }
}
}

}
// family 0x0e704a0 _ZN3per9at_e704a08C_e704a08f_e704a0Ev
// family 0x0e705a0 _ZN3per9at_e705a08C_e705a08f_e705a0EPNS0_10C_e705a0_1E
// family 0x0e70710 _ZN3per9at_e707108C_e707108f_e70710Ev
// family 0x0e781a0 _ZN3per9at_e781a08C_e781a08f_e781a0Ev
// family 0x0e781d0 _ZN3per9at_e781d08C_e781d08f_e781d0Ev
// family 0x0e78390 _ZN3per9at_e783908C_e783908f_e78390Ev
// family 0x0e783a0 _ZN3per9at_e783a08C_e783a08f_e783a0Ev
// family 0x0e79270 _ZN3per9at_e792708C_e792708f_e79270Ev
// family 0x0e79a80 _ZN3per9at_e79a808C_e79a808f_e79a80Ev
// family 0x0e7ae20 _ZN3per9at_e7ae208C_e7ae208f_e7ae20Ev
// family 0x0e7ca30 _ZN3per9at_e7ca308C_e7ca308f_e7ca30Ev
// family 0x0e7ca50 _ZN3per9at_e7ca508C_e7ca508f_e7ca50Ev
// family 0x0e7e8d0 _ZN3per9at_e7e8d08C_e7e8d08f_e7e8d0Ev
// family 0x0e7f460 _ZN3per9at_e7f4608C_e7f4608f_e7f460Ev
// family 0x0e7f4c0 _ZN3per9at_e7f4c08C_e7f4c08f_e7f4c0Ev
