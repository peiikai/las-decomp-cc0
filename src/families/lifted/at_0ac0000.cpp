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
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_ac0bd0 {
struct C_ac0bd0_5;
struct C_ac0bd0;
struct C_ac0bd0_1;
struct C_ac0bd0_2;
struct C_ac0bd0_3;
struct C_ac0bd0_4;
struct C_ac0bd0_5 {
    void sub_0ac1040(unsigned) noexcept;
};
struct C_ac0bd0 {
    void sub_0ac0df0(unsigned) noexcept;
    void sub_0ac0f80(unsigned) noexcept;
    void f_ac0bd0() noexcept;
    char _0[0x250];
    C_ac0bd0_4* m250;
    char _258[0x58];
    C_ac0bd0_5 m2b0;
    char _2b1[0x1cf];
    C_ac0bd0_1* m480;
    char _488[0x1e];
    unsigned char m4a6;
};
struct C_ac0bd0_1 {
    void sub_0ac0da0() noexcept;
    char _0[0xd8];
    C_ac0bd0_2* md8;
    Owner* me0;
    char _e8[0x10];
    C_ac0bd0_3* mf8;
    Owner* m100;
};
struct C_ac0bd0_2 {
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
struct C_ac0bd0_3 {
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
struct C_ac0bd0_4 {
    void sub_0022fd0(unsigned) noexcept;
    char _0[0x7a];
    unsigned char m7a;
};
void C_ac0bd0::f_ac0bd0() noexcept {
    m480->sub_0ac0da0();
    sub_0ac0df0((m4a6 == 0 ? 0 : 3));
    C_ac0bd0_1* x8_3 = m480;
    C_ac0bd0_2* x0_3 = x8_3->md8;
    Owner* x20_1 = x8_3->me0;
    if (x20_1) {
        x20_1->__add_shared();
        bool x8_6 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 & 0xfffffffe;
        if (x8_6 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
        x20_1->__release_shared();
    } else {
        bool x8_28 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 & 0xfffffffe;
        if (x8_28 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
    }
    C_ac0bd0_1* x8_9 = m480;
    C_ac0bd0_3* x0_4 = x8_9->mf8;
    Owner* x20_2 = x8_9->m100;
    if (x20_2) {
        x20_2->__add_shared();
        bool x8_12 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 & 0xfffffffe;
        if (x8_12 != isActive((const void*)x0_4)) {
            x0_4->v10();
        }
        x20_2->__release_shared();
    } else {
        bool x8_20 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 & 0xfffffffe;
        if (x8_20 != isActive((const void*)x0_4)) {
            x0_4->v10();
        }
    }
    sub_0ac0f80(0);
    C_ac0bd0_4* x0_6 = m250;
    if (x0_6 && x0_6->m7a != 4) {
        x0_6->sub_0022fd0(2);
    }
    m2b0.sub_0ac1040(0);
}
}

namespace at_ac1520 {
struct C_ac1520_0;
struct C_ac1520_1;
struct C_ac1520_0 {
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
    virtual void v38(void*);
};
struct C_ac1520_1 {
    C_ac1520_0* m0;
    Owner* m8;
};
void sub_016bf80(void*) noexcept;
LOCAL void f_ac1520(C_ac1520_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_ac1520_0* x21_2;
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
        sub_016bf80(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        x21_2->v38(x1);
        cw.on = false;
    }
    sub_016bf80(x19_1);
}
}

namespace at_ac1720 {
struct C_ac1720_0;
struct C_ac1720_1;
struct C_ac1720_2;
struct C_ac1720_0 {
    void* m0;
    Owner* m8;
};
struct C_ac1720_1 {
    char _0[0x40];
    C_ac1720_2* m40;
    void* m48;
};
struct C_ac1720_2 {
    char _0[0xd];
    unsigned char md;
};
Two sub_00b3d40(unsigned, void*);
void sub_016bf80(void*);
Two f_ac1720(C_ac1720_0* x0, C_ac1720_1* x1) {
    Owner* x19_1;
    Two x21_3;
    void* x9_1;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        x21_3.b = 0; x21_3.a = 3;
    } else {
        new ((void*)&x21_3) Two(sub_00b3d40(x1->m40->md, x1->m48));
    }
    sub_016bf80(x19_1);
    return x21_3;
}
}

namespace at_ac1db0 {
struct C_ac1db0 {
    unsigned sub_0ac3940(unsigned);
    void sub_0ac47d0(unsigned);
    void f_ac1db0();
};
void C_ac1db0::f_ac1db0() {
    if (sub_0ac3940(1) >> 0 & 1) {
        sub_0ac47d0(0);
        return;
    }
}
}

namespace at_ac1df0 {
struct C_ac1df0;
struct C_ac1df0_1;
struct C_ac1df0_2;
struct C_ac1df0_3;
struct C_ac1df0 {
    void sub_0ac4790();
    void f_ac1df0();
    char _0[0x480];
    C_ac1df0_2* m480;
    char _488[0x8];
    C_ac1df0_3* m490;
    char _498[0x8];
    unsigned char m4a0;
};
struct C_ac1df0_1 {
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
};
struct C_ac1df0_2 {
    char _0[0xd8];
    C_ac1df0_1* md8;
    Owner* me0;
};
struct C_ac1df0_3 {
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
void C_ac1df0::f_ac1df0() {
    C_ac1df0_1* x0_1;
    Owner* x19_1;
    C_ac1df0_2* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m480;
    x0_1 = x8_1->md8;
    x19_1 = x8_1->me0;
    if (x19_1) {
        x19_1->__add_shared();
    }
    cw.on = true;
    x0_1->v42();
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (m4a0 == 6 || m490->v23(0) >> 0 & 1) {
        sub_0ac4790();
        return;
    }
}
}

namespace at_ac1ff0 {
struct C_ac1ff0 {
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
    void f_ac1ff0() noexcept;
    char _8[0x38];
    unsigned m40;
};
void C_ac1ff0::f_ac1ff0() noexcept {
    bool x8_1 = isActive((const void*)this);
    m40 = m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)this)) {
        v10();
    }
}
}

namespace at_ac2cf0 {
struct C_ac2cf0 {
    void sub_0ac2dd0(unsigned long);
    void f_ac2cf0(void* x1, void* x2);
};
void sub_0ac2d50(unsigned, void*, void*);
void C_ac2cf0::f_ac2cf0(void* x1, void* x2) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0ac2d50((unsigned)x0_2, x1, x2);
    cw.on = false;
    sub_0ac2dd0(x0_2);
}
}

namespace at_ac3330 {
struct C_ac3330;
struct C_ac3330_1;
struct C_ac3330_2;
struct C_ac3330_3;
struct C_ac3330 {
    void sub_0957d80();
    void f_ac3330();
};
struct C_ac3330_1 {
    void sub_0ac3390(void*);
    C_ac3330_2* m0;
    C_ac3330_3* m8;
};
struct C_ac3330_2 {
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
};
struct C_ac3330_3 {
    void sub_016bf80() noexcept;
};
void C_ac3330::f_ac3330() {
    C_ac3330_1 fr0;
    sub_0957d80();
    fr0.sub_0ac3390(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_016bf80();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.m0->v37();
    c3.on = false;
    }
    fr0.m8->sub_016bf80();
}
}

namespace at_ac3540 {
struct C_ac3540;
struct C_ac3540_1;
struct C_ac3540_2;
struct C_ac3540_3;
struct C_ac3540_4;
struct C_ac3540_5;
struct C_ac3540_6;
struct C_ac3540 {
    unsigned f_ac3540(C_ac3540_5* x1, C_ac3540_6* x2);
    void* m0;
};
struct C_ac3540_1 {
    unsigned char m0;
};
struct C_ac3540_2 {
    unsigned char m0;
};
struct C_ac3540_3 {
    unsigned char m0;
};
struct C_ac3540_4 {
    void* m0;
};
struct C_ac3540_5 {
    void sub_0ac3610(void*);
    void sub_0ac3690(void*);
};
struct C_ac3540_6 {
    C_ac3540_3* m0;
    void* m8;
};
extern C_ac3540_2 data_16ceaba;
extern char data_16ceac3;
extern C_ac3540_1 data_16d7447;
extern char data_16d744f;
unsigned C_ac3540::f_ac3540(C_ac3540_5* x1, C_ac3540_6* x2) {
    unsigned x0_2;
    void* x10_1;
    void* x11_1;
    C_ac3540_1* x11_3;
    C_ac3540_2* x11_5;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    C_ac3540_3* x9_1;
    C_ac3540_4 fr8;
    x9_1 = x2->m0;
    if (!x9_1) {
        goto Lac3590;
    }
n1:;
    x11_1 = x2->m8;
    x10_1 = m0;
    if ((unsigned long)x11_1 != 8) {
        goto Lac35b8;
    }
n2:;
    x11_3 = &data_16d7447;
Lac3578:;
    if (x11_3 >= (__typeof__(x11_3))&data_16d744f) {
        goto Lac3598;
    }
n3:;
    x13_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x14_1 = x11_3->m0;
    x11_3 = x11_3 + 1;
    if (x13_1 == x14_1) {
        goto Lac3578;
    }
Lac3590:;
    x0_2 = 0;
    goto Lac35ac;
Lac3598:;
    fr8.m0 = x10_1;
    x1->sub_0ac3610(&fr8);
Lac35a8:;
    x0_2 = 1;
Lac35ac:;
    return x0_2;
Lac35b8:;
    if ((unsigned long)x11_1 != 9) {
        goto Lac3590;
    }
n5:;
    x11_5 = &data_16ceaba;
Lac35d0:;
    if (x11_5 >= (__typeof__(x11_5))&data_16ceac3) {
        goto Lac35f0;
    }
n6:;
    x13_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x0_2 = 0;
    x14_2 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_2) {
        goto Lac35d0;
    }
    goto Lac35ac;
Lac35f0:;
    fr8.m0 = x10_1;
    x1->sub_0ac3690(&fr8);
    goto Lac35a8;
}
}

namespace at_ac3940 {
struct C_ac3940;
struct C_ac3940_1;
struct C_ac3940 {
    unsigned f_ac3940(unsigned p1);
    char _0[0x250];
    C_ac3940_1* m250;
    char _258[0x24c];
    unsigned char m4a4;
    char _4a5[0x2];
    unsigned char m4a7;
};
struct C_ac3940_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
unsigned C_ac3940::f_ac3940(unsigned p1) {
    if (m4a4 != 0) {
        return 0;
    }
    C_ac3940_1* x8_2 = m250;
    if (!x8_2 || x8_2->m78 == 4) {
        return m4a7 == 0 & p1;
    }
    return x8_2->sub_0023490(nullptr);
}
}

namespace at_ac3a00 {
struct C_ac3a00_2;
struct C_ac3a00;
struct C_ac3a00_1;
struct C_ac3a00_2 {
};
struct C_ac3a00 {
    void f_ac3a00();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_ac3a00_1* m28;
    void* m30;
    unsigned long m38;
    C_ac3a00_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_ac3a00_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bf7358;
void C_ac3a00::f_ac3a00() {
    m0 = &data_1bf7358;
    m10 = &data_1b59698;
    m68 = ((char*)&data_1bf7358 + 88);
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

namespace at_ac3c00 {
struct C_ac3c00;
struct C_ac3c00_3;
struct C_ac3c00_1;
struct C_ac3c00_2;
struct C_ac3c00 {
    void f_ac3c00();
    C_ac3c00_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_ac3c00_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_ac3c00_3 {
};
struct C_ac3c00_1 {
    char _0[0x58];
    C_ac3c00_3 m58;
};
struct C_ac3c00_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_ac3c00_1 data_1bf7358;
void C_ac3c00::f_ac3c00() {
    m68 = &data_1bf7358.m58;
    m0 = &data_1bf7358;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_ac43b0 {
struct C_ac43b0 {
    void sub_0ac2dd0(unsigned long);
    void f_ac43b0(void* x1);
};
void sub_0ac2d50(unsigned, void*, void*);
extern char data_16cb731;
void C_ac43b0::f_ac43b0(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0ac2d50((unsigned)x0_2, x1, &data_16cb731);
    cw.on = false;
    sub_0ac2dd0(x0_2);
}
}

namespace at_ac4730 {
struct C_ac4730 {
    void sub_0ac2dd0(unsigned long);
    void f_ac4730(void* x1);
};
void sub_0ac2d50(unsigned, void*, void*);
extern char data_16bd8aa;
void C_ac4730::f_ac4730(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0ac2d50((unsigned)x0_2, x1, &data_16bd8aa);
    cw.on = false;
    sub_0ac2dd0(x0_2);
}
}

namespace at_ac4790 {
struct C_ac4790_1;
struct C_ac4790;
struct C_ac4790_2;
struct C_ac4790_1 {
    void sub_0ac1040(unsigned);
};
struct C_ac4790 {
    void sub_0ac0f80(unsigned);
    void f_ac4790();
    char _0[0x2b0];
    C_ac4790_1 m2b0;
    char _2b1[0x1cf];
    C_ac4790_2* m480;
};
struct C_ac4790_2 {
    void sub_0ac0da0();
};
void C_ac4790::f_ac4790() {
    m480->sub_0ac0da0();
    sub_0ac0f80(0);
    m2b0.sub_0ac1040(4);
}
}

namespace at_ac8030 {
struct C_ac8030_0;
struct C_ac8030_1;
struct C_ac8030_0 {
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
    virtual void v19(void*, unsigned);
};
struct C_ac8030_1 {
    C_ac8030_1() {}
    C_ac8030_1(const C_ac8030_1&);
    C_ac8030_0* m0;
    Owner* m8;
};
void sub_094b0c0();
void lib_placed_sub_094b0c0(void*, void*, void*, unsigned, void*) __asm__("placed:sub_094b0c0");
extern char data_16c66e8;
extern char data_16e5048;
C_ac8030_1 f_ac8030(void* x0, void* x1, unsigned long x2, void* x3) {
    Owner* x20_1;
    Owner* x20_2;
    C_ac8030_0* x21_2;
    C_ac8030_0* x8_1;
    C_ac8030_1 result;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned long, unsigned, unsigned long))sub_094b0c0)((unsigned long)x0, (unsigned long)x1, (unsigned)x2, (unsigned long)x3));
    x8_1 = result.m0;
    x20_1 = result.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return result;
    }
    x21_2 = result.m0;
    x20_2 = result.m8;
    if (x20_2) {
        x20_2->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
        Owner* x19_2e = result.m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x21_2->v19(&data_16c66e8, 1);
    cw.on = false;
    cw.on = true;
    x21_2->v19(&data_16e5048, 0);
    cw.on = false;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return result;
}
}

namespace at_ac83e0 {
struct C_ac83e0;
struct C_ac83e0_1;
struct C_ac83e0_2;
struct C_ac83e0_3;
struct C_ac83e0_4;
struct C_ac83e0_5;
struct C_ac83e0 {
    unsigned f_ac83e0(C_ac83e0_4* x1, C_ac83e0_5* x2);
    void* m0;
};
struct C_ac83e0_1 {
    unsigned char m0;
};
struct C_ac83e0_2 {
    unsigned char m0;
};
struct C_ac83e0_3 {
    void* m0;
};
struct C_ac83e0_4 {
    void sub_0ac8510(void*);
    void sub_0ac8590(void*);
    void sub_0ac8610(void*);
};
struct C_ac83e0_5 {
    C_ac83e0_1* m0;
    void* m8;
};
extern C_ac83e0_2 data_16d73da;
extern char data_16d73ed;
unsigned C_ac83e0::f_ac83e0(C_ac83e0_4* x1, C_ac83e0_5* x2) {
    unsigned x0_3;
    C_ac83e0_1* x10_1;
    void* x11_1;
    C_ac83e0_2* x11_10;
    unsigned x13_1;
    unsigned x14_1;
    void* x9_1;
    C_ac83e0_3 fr8;
    x10_1 = x2->m0;
    if (x10_1) {
        x11_1 = x2->m8;
        x9_1 = m0;
        if ((unsigned long)x11_1 == 4) {
            if (x10_1->m0 != 79 || x10_1[1].m0 != 112 || x10_1[2].m0 != 101 || x10_1[3].m0 != 110) {
Lac84e0:;
                x0_3 = 0;
            } else {
                fr8.m0 = x9_1;
                x1->sub_0ac8610(&fr8);
Lac8448:;
                x0_3 = 1;
            }
        } else {
            if ((unsigned long)x11_1 == 5) {
                if (x10_1->m0 != 67 || x10_1[1].m0 != 108 || x10_1[2].m0 != 111 || x10_1[3].m0 != 115 || x10_1[4].m0 != 101) {
                    goto Lac84e0;
                }
                fr8.m0 = x9_1;
                x1->sub_0ac8590(&fr8);
                goto Lac8448;
            }
            if ((unsigned long)x11_1 == 19) {
                x11_10 = &data_16d73da;
                do {
                    if (x11_10 < (__typeof__(x11_10))&data_16d73ed) {
                        x13_1 = x10_1->m0;
                        x10_1 = x10_1 + 1;
                        x0_3 = 0;
                        x14_1 = x11_10->m0;
                        x11_10 = x11_10 + 1;
                        if (x13_1 == x14_1) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return x0_3;
                } while (1);
                fr8.m0 = x9_1;
                x1->sub_0ac8510(&fr8);
                goto Lac8448;
            }
            goto Lac84e0;
        }
    } else {
        goto Lac84e0;
    }
    return x0_3;
}
}

namespace at_ac8750 {
struct C_ac8750;
struct C_ac8750_1;
struct C_ac8750 {
    void f_ac8750();
    char _0[0xd8];
    C_ac8750_1* md8;
    Owner* me0;
};
struct C_ac8750_1 {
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
    virtual void v19(void*, unsigned);
};
extern char data_16c66e8;
extern char data_16e5048;
void C_ac8750::f_ac8750() {
    Owner* x19_2;
    Owner* x20_1;
    C_ac8750_1* x20_2;
    C_ac8750_1* x8_1;
    x8_1 = md8;
    x20_1 = me0;
    auto cw_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x20_2 = md8;
        x19_2 = me0;
        if (x19_2) {
            x19_2->__add_shared();
        }
        cw.on = true;
        x20_2->v19(&data_16c66e8, 0);
        cw.on = false;
        cw.on = true;
        x20_2->v19(&data_16e5048, 1);
        cw.on = false;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_ac8980 {
struct C_ac8980;
struct C_ac8980_1;
struct C_ac8980 {
    void f_ac8980();
    char _0[0xd8];
    C_ac8980_1* md8;
    Owner* me0;
};
struct C_ac8980_1 {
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
    virtual void v19(void*, unsigned);
};
extern char data_16c66e8;
extern char data_16e5048;
void C_ac8980::f_ac8980() {
    Owner* x19_2;
    Owner* x20_1;
    C_ac8980_1* x20_2;
    C_ac8980_1* x8_1;
    x8_1 = md8;
    x20_1 = me0;
    auto cw_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x20_2 = md8;
        x19_2 = me0;
        if (x19_2) {
            x19_2->__add_shared();
        }
        cw.on = true;
        x20_2->v19(&data_16c66e8, 1);
        cw.on = false;
        cw.on = true;
        x20_2->v19(&data_16e5048, 0);
        cw.on = false;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_ac8bb0 {
struct C_ac8bb0_0;
struct C_ac8bb0_1;
struct C_ac8bb0_2;
struct C_ac8bb0_3;
struct C_ac8bb0_6;
struct C_ac8bb0_4;
struct C_ac8bb0_5;
struct C_ac8bb0_0 {
    void* m0;
};
struct C_ac8bb0_1 {
    void sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_ac8bb0_2 {
    void* m0;
};
struct C_ac8bb0_3 {
    void* m0;
    unsigned long m8;
};
struct C_ac8bb0_6 {
};
struct C_ac8bb0_4 {
    char _0[0x2e0];
    C_ac8bb0_6 m2e0;
    char _2e1[0x1f];
    unsigned long m300;
};
struct C_ac8bb0_5 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_ac8bb0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16dc700;
extern char data_16e564e;
extern char data_1b50070;
void f_ac8bb0(C_ac8bb0_4* x0, C_ac8bb0_5* x1) {
    C_ac8bb0_0* x0_4;
    unsigned long x2_2;
    unsigned long x8_3;
    C_ac8bb0_1 fr20;
    C_ac8bb0_2 fr18;
    C_ac8bb0_3 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16dc700;
    fr8.m8 = 8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_109fc50(&fr18, &fr8);
    cw.on = false;
    x2_2 = fr20.m8;
    if (x2_2 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        {
        auto c8_ = [&]() INLINE {
            lib___cxa_free_exception(x0_4);
        };
        Guard<decltype(c8_)> c8{c8_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        c8.on = false;
        }
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0->m300 = x2_2;
    if (x2_2 != 0) {
        (unsigned long)__builtin_memcpy(&x0->m2e0, fr20.m0, x2_2);
        x8_3 = x0->m300;
    } else {
        x8_3 = 0;
    }
    *(unsigned char*)((char*)((char*)x0 + x8_3) + 736) = 0;
}
}

namespace at_acade0 {
struct C_acade0;
struct C_acade0_1;
struct C_acade0_2;
struct C_acade0 {
    void sub_0acbc60();
    void sub_0acc340(void*);
    void f_acade0();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_acade0_1 {
    void sub_0acb850(void*, void*);
    char _0[0x8];
    C_acade0_2* m8;
};
struct C_acade0_2 {
    void sub_0ac9340();
};
void C_acade0::f_acade0() {
    C_acade0_1 fr0;
    fr0.sub_0acb850(m8, m10);
    sub_0acc340(&fr0);
    fr0.m8->sub_0ac9340();
    sub_0acbc60();
}
}

namespace at_acb050 {
struct C_acb050_3;
struct C_acb050;
struct C_acb050_1;
struct C_acb050_2;
struct C_acb050_3 {
    void sub_0acb5d0(unsigned);
};
struct C_acb050 {
    void sub_0acb130(unsigned);
    void sub_0acb4c0();
    void f_acb050();
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x3];
    unsigned mc4;
    unsigned char mc8;
    char _c9[0x187];
    C_acb050_1* m250;
    char _258[0x4c];
    unsigned char m2a4;
    unsigned char m2a5;
    char _2a6[0xa];
    C_acb050_3 m2b0;
    char _2b1[0x147];
    C_acb050_2* m3f8;
};
struct C_acb050_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
struct C_acb050_2 {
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
void C_acb050::f_acb050() {
    if (mc0 == 3) {
        m2a4 = mbc;
    }
    if (mc8 == 3) {
        m2a5 = mc4;
    }
    if (m2a4 == 2 && m2a5 == 0) {
        m2a4 = 1;
    }
    C_acb050_1* x0_1 = m250;
    if (!x0_1 || x0_1->m78 == 4 || !(x0_1->sub_0023490(nullptr) >> 0 & 1)) {
        C_acb050_2* x0_4 = m3f8;
        x0_4->v21(1);
        sub_0acb130(0);
    } else {
        C_acb050_2* x0_3 = m3f8;
        m2a4 = 0;
        x0_3->v21(0);
        sub_0acb130(1);
    }
    sub_0acb4c0();
    m2b0.sub_0acb5d0(0);
}
}

namespace at_acbc10 {
struct C_acbc10_0;
struct C_acbc10_2;
struct C_acbc10_1;
struct C_acbc10_0 {
    void* m0;
};
struct C_acbc10_2 {
    void sub_0acbe70();
};
struct C_acbc10_1 {
    void sub_0acbc60();
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_acbc10_2 m2b0;
};
void f_acbc10(C_acbc10_0* __restrict x0, C_acbc10_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->sub_0acbc60();
        x1->m2b0.sub_0acbe70();
    }
    x0->m0 = nullptr;
}
}

namespace at_acc340 {
struct C_acc340_6;
struct C_acc340;
struct C_acc340_1;
struct C_acc340_2;
struct C_acc340_3;
struct C_acc340_4;
struct C_acc340_5;
struct C_acc340_6 {
    void sub_0acc190(void*);
    C_acc340_1* m0;
};
struct C_acc340 {
    void sub_0acc420(void*) noexcept;
    void f_acc340(C_acc340_5* x1) noexcept;
    char _0[0x3b0];
    C_acc340_6 m3b0;
    C_acc340_1* m3b8;
    unsigned long m3c0;
};
struct C_acc340_1 {
    void* m0;
};
struct C_acc340_2 {
    void sub_0ac9340() noexcept;
};
struct C_acc340_3 {
    void* m0;
};
struct C_acc340_4 {
    void* m0;
    C_acc340_2* m8;
};
struct C_acc340_5 {
    void* m0;
    C_acc340_2* m8;
};
void C_acc340::f_acc340(C_acc340_5* x1) noexcept {
    C_acc340_1* x10_1;
    C_acc340_1* x10_2;
    void* x11_2;
    C_acc340_2* x20_2;
    C_acc340_1* x8_1;
    void* x9_1;
    C_acc340_3 fr18;
    C_acc340_4 fr8;
    x10_1 = m3b0.m0;
    x8_1 = m3b8;
    x9_1 = x1->m0;
    if (x10_1 == x8_1 || x10_1->m0 == x9_1) {
        goto Lacc394;
    }
n2:;
    x10_2 = x10_1 + 1;
Lacc37c:;
    if (x8_1 == x10_2) {
        goto Lacc39c;
    }
n3:;
    x11_2 = x10_2->m0;
    x10_2 = x10_2 + 1;
    if (x11_2 != x9_1) {
        goto Lacc37c;
    }
n4:;
    x10_1 = x10_2 - 1;
Lacc394:;
    if (x10_1 != x8_1) {
        goto Lacc400;
    }
Lacc39c:;
    fr18.m0 = x9_1;
    if (x8_1 >= *(__typeof__(x8_1)*)&m3c0) {
        goto Lacc3c0;
    }
n6:;
    x8_1->m0 = x9_1;
    m3b8 = m3b8 + 1;
    goto Lacc3cc;
Lacc3c0:;
    m3b0.sub_0acc190(&fr18);
Lacc3cc:;
    x20_2 = x1->m8;
    fr8.m0 = x1->m0;
    fr8.m8 = x20_2;
    if (!x20_2) {
        goto Lacc3ec;
    }
n7:;
    ((Owner*)x20_2)->__add_shared();
Lacc3ec:;
    sub_0acc420(&fr8);
    x20_2->sub_0ac9340();
Lacc400:;
}
}

namespace at_acc420 {
struct Own;
struct C_acc420;
struct C_acc420_1;
struct C_acc420_2;
struct C_acc420_3;
struct C_acc420_4;
struct C_acc420_5;
struct C_acc420_6;
struct C_acc420 {
    void sub_0acc340(void*) noexcept;
    void f_acc420(C_acc420_5* x1) noexcept;
};
struct C_acc420_1 {
    void sub_0ac9340() noexcept;
};
struct C_acc420_2 {
    void sub_0acc560(void*);
    void* m0;
    C_acc420_1* m8;
};
struct C_acc420_3 {
    void* m0;
    C_acc420_1* m8;
};
struct C_acc420_4 {
    C_acc420_6* sub_0022780(unsigned long);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_acc420_5 {
    C_acc420_4* m0;
};
struct C_acc420_6 {
    void* m0;
};
void C_acc420::f_acc420(C_acc420_5* x1) noexcept {
    C_acc420_1* x22_2;
    unsigned long x8_7;
    C_acc420_2 fr10;
    C_acc420_3 fr0;
    C_acc420_4* x0_1 = x1->m0;
    unsigned long t2 = x0_1->m100;
    if (x0_1->m108 != t2) {
        unsigned long x21_1 = 0;
        do {
            fr10.sub_0acc560(x0_1->sub_0022780(x21_1)->m0);
            void* x8_2 = fr10.m0;
            C_acc420_1* x22_1 = fr10.m8;
            if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x22_1))) {
                x22_2 = fr10.m8;
            } else {
                void* x8_801 = fr10.m0;
                x22_2 = fr10.m8;
                fr0.m0 = x8_801;
                fr0.m8 = x22_2;
                if (x22_2) {
                    ((Owner*)x22_2)->__add_shared();
                }
                sub_0acc340(&fr0);
                x22_2->sub_0ac9340();
            }
            x22_2->sub_0ac9340();
            x0_1 = x1->m0;
            x8_7 = x0_1->m100;
            x21_1 = x21_1 + 1;
        } while ((long)(x0_1->m108 - x8_7) >> 3 > x21_1);
    }
}
}

namespace at_acc760 {
struct C_acc760;
struct C_acc760_1;
struct C_acc760_2;
struct C_acc760_3;
struct C_acc760_4;
struct C_acc760_5;
struct C_acc760 {
    void sub_0acb130(unsigned);
    void f_acc760();
    char _0[0x250];
    C_acc760_1* m250;
    char _258[0x158];
    C_acc760_3* m3b0;
    C_acc760_3* m3b8;
    char _3c0[0x38];
    C_acc760_4* m3f8;
};
struct C_acc760_1 {
    void sub_0022df0(void*);
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
struct C_acc760_2 {
    void sub_0acb130(unsigned);
    char _0[0x2a4];
    unsigned char m2a4;
    char _2a5[0x18];
    unsigned char m2bd;
    char _2be[0x13a];
    C_acc760_5* m3f8;
};
struct C_acc760_3 {
    C_acc760_2* m0;
};
struct C_acc760_4 {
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
struct C_acc760_5 {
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
void C_acc760::f_acc760() {
    C_acc760_1* x0_1;
    C_acc760_2* x10_1;
    C_acc760_2* x20_1;
    C_acc760_3* x21_1;
    C_acc760_3* x22_1;
    C_acc760_3* x8_2;
    C_acc760_3* x9_1;
    x0_1 = m250;
    if (x0_1 && x0_1->m78 != 4 && !(x0_1->sub_0023490(nullptr) >> 0 & 1)) {
        goto Lacc7a4;
    }
Lacc794:;
    return;
Lacc7a4:;
    x8_2 = m3b0;
    x9_1 = m3b8;
    if (x8_2 == x9_1) {
        goto Lacc7d4;
    }
Lacc7b4:;
    x10_1 = x8_2->m0;
    if (x10_1->m2bd != 0 || x10_1->m2a4 != 0) {
        goto Lacc794;
    }
n6:;
    x8_2 = x8_2 + 1;
    if (x9_1 != x8_2) {
        goto Lacc7b4;
    }
Lacc7d4:;
    m3f8->v21(0);
    sub_0acb130(1);
    x21_1 = m3b0;
    x22_1 = m3b8;
    if (x21_1 == x22_1) {
        goto Lacc830;
    }
Lacc804:;
    x20_1 = x21_1->m0;
    x21_1 = x21_1 + 1;
    x20_1->m3f8->v21(0);
    x20_1->sub_0acb130(1);
    if (x22_1 != x21_1) {
        goto Lacc804;
    }
Lacc830:;
    m250->sub_0022df0(nullptr);
}
}

namespace at_acc940 {
struct C_acc940_2;
struct C_acc940;
struct C_acc940_1;
struct C_acc940_2 {
    void sub_0acb5d0(unsigned);
};
struct C_acc940 {
    void sub_0acb4c0();
    void f_acc940();
    char _0[0x2a4];
    unsigned char m2a4;
    unsigned char m2a5;
    char _2a6[0xa];
    C_acc940_2 m2b0;
    char _2b1[0x127];
    C_acc940_1* m3d8;
};
struct C_acc940_1 {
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
    virtual bool v23(unsigned);
};
void C_acc940::f_acc940() {
    unsigned x8_6;
    C_acc940_1* x0_1 = m3d8;
    if (x0_1->v23(0)) {
        unsigned x8_3 = m2a4;
        if (x8_3 != 2) {
            if (x8_3 == 1) {
                x8_6 = (m2a5 == 0 ? 0 : 2);
            } else {
                x8_6 = 1;
            }
        } else {
            x8_6 = 0;
        }
        m2a4 = x8_6;
        sub_0acb4c0();
        m2b0.sub_0acb5d0(0);
        return;
    }
}
}

namespace at_accb50 {
struct C_accb50_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_0ac9340(void*) noexcept;
void sub_0accc30(void*, void*);
LOCAL void f_accb50(C_accb50_0* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x21_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_0ac9340(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0accc30(x21_2, x2);
        cw.on = false;
    }
    sub_0ac9340(x19_1);
}
}

namespace at_acef50 {
struct C_acef50_4;
struct C_acef50_3;
struct C_acef50;
struct C_acef50_1;
struct C_acef50_2;
struct C_acef50_4 {
    void sub_0acefc0(unsigned);
};
struct C_acef50_3 {
};
struct C_acef50 {
    void f_acef50();
    char _0[0x80];
    C_acef50_1* m80;
    char _88[0x1c8];
    C_acef50_2* m250;
    char _258[0x8];
    C_acef50_3 m260;
    char _261[0x4f];
    C_acef50_4 m2b0;
    char _2b1[0x197];
    void* m448;
    Owner* m450;
    unsigned char m458;
};
struct C_acef50_1 {
    void sub_0fb68e0(void*);
};
struct C_acef50_2 {
    void sub_0022fd0(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_acef50::f_acef50() {
    C_acef50_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    Owner* x0_2 = m450;
    m448 = nullptr;
    m450 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    C_acef50_2* x0_3 = m250;
    m458 = 0;
    if (x0_3 && x0_3->m78 != 4) {
        x0_3->sub_0022fd0(nullptr);
    }
    m2b0.sub_0acefc0(0);
}
}

namespace at_acf670 {
struct C_acf670 {
    void sub_0ad1770(unsigned);
    void f_acf670();
    char _0[0x448];
    void* m448;
    Owner* m450;
    unsigned char m458;
};
void C_acf670::f_acf670() {
    m448 = nullptr;
    Owner* x0_1 = m450;
    m450 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m458 = 0;
    sub_0ad1770(0);
}
}

namespace at_acf6d0 {
struct C_acf6d0_1;
struct C_acf6d0;
struct C_acf6d0_1 {
    void sub_0acefc0(unsigned);
};
struct C_acf6d0 {
    unsigned sub_0ad17f0();
    void f_acf6d0();
    char _0[0x2b0];
    C_acf6d0_1 m2b0;
};
void C_acf6d0::f_acf6d0() {
    if (sub_0ad17f0() >> 0 & 1) {
        return;
    }
    m2b0.sub_0acefc0(0);
}
}

namespace at_acf710 {
struct C_acf710;
struct C_acf710_1;
struct C_acf710 {
    void sub_0ad1770(unsigned);
    void f_acf710();
    char _0[0x250];
    C_acf710_1* m250;
};
struct C_acf710_1 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_acf710::f_acf710() {
    C_acf710_1* x0_1 = m250;
    if (x0_1 && x0_1->m78 != 4) {
        x0_1->sub_0022df0(nullptr);
    }
    sub_0ad1770(1);
}
}

namespace at_acf750 {
struct C_acf750_2;
struct C_acf750;
struct C_acf750_1;
struct C_acf750_2 {
    void sub_0acefc0(unsigned);
};
struct C_acf750 {
    unsigned sub_0ad17f0();
    void f_acf750();
    char _0[0x250];
    C_acf750_1* m250;
    char _258[0x58];
    C_acf750_2 m2b0;
};
struct C_acf750_1 {
    void sub_0022fd0(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_acf750::f_acf750() {
    if (sub_0ad17f0() >> 0 & 1) {
        return;
    }
    C_acf750_1* x0_2 = m250;
    if (x0_2 && x0_2->m78 != 4) {
        x0_2->sub_0022fd0(nullptr);
    }
    m2b0.sub_0acefc0(0);
}
}

namespace at_acfdc0 {
struct C_acfdc0_0 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
bool f_acfdc0(void* x0) {
    C_acfdc0_0 fr0;
    fr0.sub_003ed00(x0);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x19_1 = isAlive((const void*)x8_1);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_1;
}
}

}
// family 0x0ac0bd0 _ZN3per9at_ac0bd08C_ac0bd08f_ac0bd0Ev
// family 0x0ac1520 _ZN3per9at_ac15208f_ac1520EPNS0_10C_ac1520_1EPv
// family 0x0ac1720 _ZN3per9at_ac17208f_ac1720EPNS0_10C_ac1720_0EPNS0_10C_ac1720_1E
// family 0x0ac1db0 _ZN3per9at_ac1db08C_ac1db08f_ac1db0Ev
// family 0x0ac1df0 _ZN3per9at_ac1df08C_ac1df08f_ac1df0Ev
// family 0x0ac1ff0 _ZN3per9at_ac1ff08C_ac1ff08f_ac1ff0Ev
// family 0x0ac2cf0 _ZN3per9at_ac2cf08C_ac2cf08f_ac2cf0EPvS2_
// family 0x0ac3330 _ZN3per9at_ac33308C_ac33308f_ac3330Ev
// family 0x0ac3540 _ZN3per9at_ac35408C_ac35408f_ac3540EPNS0_10C_ac3540_5EPNS0_10C_ac3540_6E
// family 0x0ac3940 _ZN3per9at_ac39408C_ac39408f_ac3940Ej
// family 0x0ac3a00 _ZN3per9at_ac3a008C_ac3a008f_ac3a00Ev
// family 0x0ac3c00 _ZN3per9at_ac3c008C_ac3c008f_ac3c00Ev
// family 0x0ac43b0 _ZN3per9at_ac43b08C_ac43b08f_ac43b0EPv
// family 0x0ac4730 _ZN3per9at_ac47308C_ac47308f_ac4730EPv
// family 0x0ac4790 _ZN3per9at_ac47908C_ac47908f_ac4790Ev
// family 0x0ac8030 _ZN3per9at_ac80308f_ac8030EPvS1_mS1_
// family 0x0ac83e0 _ZN3per9at_ac83e08C_ac83e08f_ac83e0EPNS0_10C_ac83e0_4EPNS0_10C_ac83e0_5E
// family 0x0ac8750 _ZN3per9at_ac87508C_ac87508f_ac8750Ev
// family 0x0ac8980 _ZN3per9at_ac89808C_ac89808f_ac8980Ev
// family 0x0ac8bb0 _ZN3per9at_ac8bb08f_ac8bb0EPNS0_10C_ac8bb0_4EPNS0_10C_ac8bb0_5E
// family 0x0acade0 _ZN3per9at_acade08C_acade08f_acade0Ev
// family 0x0acb050 _ZN3per9at_acb0508C_acb0508f_acb050Ev
// family 0x0acbc10 _ZN3per9at_acbc108f_acbc10EPNS0_10C_acbc10_0EPNS0_10C_acbc10_1E
// family 0x0acc340 _ZN3per9at_acc3408C_acc3408f_acc340EPNS0_10C_acc340_5E
// family 0x0acc420 _ZN3per9at_acc4208C_acc4208f_acc420EPNS0_10C_acc420_5E
// family 0x0acc760 _ZN3per9at_acc7608C_acc7608f_acc760Ev
// family 0x0acc940 _ZN3per9at_acc9408C_acc9408f_acc940Ev
// family 0x0accb50 _ZN3per9at_accb508f_accb50EPNS0_10C_accb50_0EPvS3_
// family 0x0acef50 _ZN3per9at_acef508C_acef508f_acef50Ev
// family 0x0acf670 _ZN3per9at_acf6708C_acf6708f_acf670Ev
// family 0x0acf6d0 _ZN3per9at_acf6d08C_acf6d08f_acf6d0Ev
// family 0x0acf710 _ZN3per9at_acf7108C_acf7108f_acf710Ev
// family 0x0acf750 _ZN3per9at_acf7508C_acf7508f_acf750Ev
// family 0x0acfdc0 _ZN3per9at_acfdc08f_acfdc0EPv
