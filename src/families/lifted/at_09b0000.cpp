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
namespace at_9b0d00 {
struct C_9b0d00;
struct C_9b0d00_2;
struct C_9b0d00_1;
struct C_9b0d00 {
    void f_9b0d00();
    C_9b0d00_1* m0;
    void* m8;
    unsigned char m10;
};
struct C_9b0d00_2 {
    void sub_09ad820(unsigned);
};
struct C_9b0d00_1 {
    char _0[0x1140];
    C_9b0d00_2 m1140;
};
void C_9b0d00::f_9b0d00() {
    C_9b0d00_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m0->m1140.sub_09ad820(m10);
}
}

namespace at_9b0f00 {
struct C_9b0f00;
struct C_9b0f00_1;
struct C_9b0f00_4;
struct C_9b0f00_2;
struct C_9b0f00_3;
struct C_9b0f00 {
    void f_9b0f00(void* x1, C_9b0f00_3* x2);
    char _0[0x8];
    C_9b0f00_2* m8;
    Owner* m10;
};
struct C_9b0f00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9b0f00_4 {
    void sub_09ad820(unsigned);
};
struct C_9b0f00_2 {
    char _0[0x1140];
    C_9b0f00_4 m1140;
    char _1141[0x413];
    unsigned char m1554;
};
struct C_9b0f00_3 {
    unsigned char m0;
};
void C_9b0f00::f_9b0f00(void* x1, C_9b0f00_3* x2) {
    Owner* x0_1 = m10;
    if (x0_1) {
        unsigned x20_1 = x2->m0;
        C_9b0f00_1* x0_2 = (C_9b0f00_1*)x0_1->lock();
        if (x0_2) {
            C_9b0f00_2* x8_1 = m8;
            if (x8_1) {
                if (x8_1->m1554 != 0) {
                    x20_1 = 2;
                    x8_1->m1554 = 0;
                }
                x8_1->m1140.sub_09ad820(x20_1);
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_9b2710 {
struct C_9b2710;
struct C_9b2710_1;
struct C_9b2710 {
    Two f_9b2710(void* x1, void* x2);
    C_9b2710_1* m0;
    Owner* m8;
};
struct C_9b2710_1 {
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
    virtual Two v39(void*, void*);
};
Two C_9b2710::f_9b2710(void* x1, void* x2) {
    Owner* x0_1;
    Owner* x0_2;
    C_9b2710_1* x0_3;
    Two x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        new ((void*)&x20_2) Two(x0_3->v39(x1, x2));
        cw.on = false;
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_9b2960 {
struct Own;
struct C_9b2960;
struct C_9b2960_1;
struct C_9b2960_2;
struct C_9b2960_3;
struct C_9b2960 {
    void f_9b2960(unsigned p1, void* x2, void* x3);
    void* m0;
};
struct C_9b2960_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_9b2960_2 {
    char _0[0x1040];
    C_9b2960_3* m1040;
};
struct C_9b2960_3 {
    void sub_0131230(void*, void*, void*);
};
void C_9b2960::f_9b2960(unsigned p1, void* x2, void* x3) {
    unsigned short frc_; C_9b2960_1& frc = *(C_9b2960_1*)&frc_;
    frc.m0 = p1;
    std::shared_ptr<Item<Own, 0>> x23_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    C_9b2960_2* x23_1 = (C_9b2960_2*)x23_1_s.get();
    if (isAlive<Own, 0>(x23_1_s)) {
        x23_1->m1040->sub_0131230(&frc, x2, x3);
    }
}
}

namespace at_9b4c60 {
struct C_9b4c60;
struct C_9b4c60_1;
struct C_9b4c60 {
    void f_9b4c60(C_9b4c60_1* x1);
    char _0[0x1130];
    void* m1130;
    Owner* m1138;
};
struct C_9b4c60_1 {
    void* m0;
};
void C_9b4c60::f_9b4c60(C_9b4c60_1* x1) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_5;
    Owner* x19_1;
    void* x8_1;
    x0_1 = m1138;
    if (x0_1) {
        goto L9b4cfc;
    }
n1:;
    x19_1 = nullptr;
L9b4c84:;
    x8_1 = nullptr;
L9b4c88:;
    if (x1->m0 != x8_1) {
        goto L9b4ca4;
    }
n2:;
    x0_2 = m1138;
    m1130 = nullptr;
    m1138 = nullptr;
    if (x0_2) {
        goto L9b4cb8;
    }
L9b4ca4:;
    if (x19_1) {
        goto L9b4cc0;
    }
L9b4ca8:;
    return;
L9b4cb8:;
    x0_2->__release_weak();
    if (!x19_1) {
        goto L9b4ca8;
    }
L9b4cc0:;
    x19_1->__release_shared();
    goto L9b4ca8;
L9b4cfc:;
    x0_5 = x0_1->lock();
    x19_1 = x0_5;
    if (!x0_5) {
        goto L9b4c84;
    }
n7:;
    x8_1 = m1130;
    goto L9b4c88;
}
}

namespace at_9b54b0 {
struct C_9b54b0 {
    void* sub_001bdb0(void*);
    void* f_9b54b0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    void* m2c8;
    void* m2d0;
    void* m2d8;
    void* m2e0;
    unsigned char m2e8;
    char _2e9[0x7];
    void* m2f0;
    unsigned m2f8;
    unsigned char m2fc;
    char _2fd[0x23];
    void* m320;
    char _328[0x8];
    void* m330;
    char _338[0x120];
    void* m458;
    unsigned char m460;
    char _461[0x7];
    void* m468;
    void* m470;
    void* m478;
    void* m480;
    void* m488;
    void* m490;
};
extern char data_1be2e80;
extern char data_1be2fb8;
extern char data_1be2fe8;
void* C_9b54b0::f_9b54b0(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1be2e80;
    m2f8 = 0;
    m2fc = 0;
    m2e8 = 0;
    m2e0 = nullptr;
    m2d8 = nullptr;
    m2d0 = nullptr;
    m2c8 = nullptr;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    *(unsigned short*)((char*)this + 765) = 65535;
    m2f0 = &data_1be2fb8;
    m458 = &data_1be2fe8;
    unsigned x8_9 = ma4 | 2049;
    m320 = nullptr;
    m330 = nullptr;
    m460 = 0;
    m490 = nullptr;
    m488 = nullptr;
    m480 = nullptr;
    m478 = nullptr;
    m470 = nullptr;
    m468 = nullptr;
    ma4 = x8_9;
    return x0_1;
}
}

namespace at_9b5e40 {
struct C_9b5e40;
struct C_9b5e40_1;
struct C_9b5e40_2;
struct C_9b5e40 {
    void f_9b5e40();
    char _0[0x2d8];
    void* m2d8;
    C_9b5e40_2* m2e0;
};
struct C_9b5e40_1 {
    void sub_09b6f10(void*);
    void* m0;
    C_9b5e40_2* m8;
};
struct C_9b5e40_2 {
    void sub_004f560();
};
void sub_004f560(void*);
void C_9b5e40::f_9b5e40() {
    C_9b5e40_1 fr0;
    fr0.sub_09b6f10(this);
    void* x8_1 = fr0.m0;
    C_9b5e40_2* x9_1 = fr0.m8;
    C_9b5e40_2* x0_2 = m2e0;
    m2d8 = x8_1;
    m2e0 = x9_1;
    x0_2->sub_004f560();
    sub_004f560(nullptr);
}
}

namespace at_9b5e90 {
struct C_9b5e90;
struct C_9b5e90_1;
struct C_9b5e90_2;
struct C_9b5e90 {
    void sub_001de40();
    void f_9b5e90();
    char _0[0x2a8];
    void* m2a8;
    C_9b5e90_2* m2b0;
    char _2b8[0x10];
    void* m2c8;
    Owner* m2d0;
    void* m2d8;
    C_9b5e90_1* m2e0;
};
struct C_9b5e90_1 {
    void sub_004f560();
};
struct C_9b5e90_2 {
    void sub_09b6eb0();
};
void sub_004f560(void*);
void sub_09b6eb0(void*);
LOCAL void C_9b5e90::f_9b5e90() {
    m2d8 = nullptr;
    C_9b5e90_1* x0_1 = m2e0;
    m2e0 = nullptr;
    x0_1->sub_004f560();
    sub_004f560(nullptr);
    Owner* x20_1 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_9b5e90_2* x0_3 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    x0_3->sub_09b6eb0();
    sub_09b6eb0(nullptr);
    sub_001de40();
}
}

namespace at_9b6f10 {
struct C_9b6f10;
struct C_9b6f10_1;
struct C_9b6f10_2;
struct C_9b6f10_3;
struct C_9b6f10_4;
struct C_9b6f10 {
    void sub_09b7010(void*);
    void f_9b6f10(C_9b6f10_3* x1);
    C_9b6f10_2* m0;
    C_9b6f10_1* m8;
};
struct C_9b6f10_1 {
    void sub_004f560();
};
struct C_9b6f10_2 {
    char _0[0x43];
    unsigned char m43;
};
struct C_9b6f10_3 {
    C_9b6f10_4* sub_0022780(unsigned long);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_9b6f10_4 {
    void* m0;
};
void C_9b6f10::f_9b6f10(C_9b6f10_3* x1) {
    unsigned long x21_1;
    C_9b6f10_1* x22_1;
    bool x23_1;
    C_9b6f10_2* x8_2;
    if (x1->m108 != x1->m100) {
        goto L9b6f4c;
    }
L9b6f34:;
    m0 = nullptr;
    m8 = nullptr;
L9b6f38:;
    return;
L9b6f4c:;
    x21_1 = 0;
L9b6f54:;
    sub_09b7010(x1->sub_0022780(x21_1)->m0);
    x8_2 = m0;
    x22_1 = m8;
    if (!x22_1) {
        goto L9b6f88;
    }
n2:;
    ((Owner*)x22_1)->__add_shared();
L9b6f88:;
    x23_1 = x8_2 && (x8_2->m43 & 64) == 0;
    if (x22_1) {
        goto L9b6fe4;
    }
L9b6fb4:;
    if (x23_1) {
        goto L9b6f38;
    }
L9b6fb8:;
    m8->sub_004f560();
    x21_1 = x21_1 + 1;
    if (x21_1 < (unsigned long)((long)(x1->m108 - x1->m100) >> 3)) {
        goto L9b6f54;
    }
    goto L9b6f34;
L9b6fe4:;
    ((Owner*)x22_1)->__release_shared();
    goto L9b6fb4;
}
}

namespace at_9b7140 {
struct C_9b7140;
struct C_9b7140_1;
struct C_9b7140_2;
struct C_9b7140 {
    void f_9b7140();
    char _0[0x2a8];
    void* m2a8;
};
struct C_9b7140_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9b7140_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e7031;
void C_9b7140::f_9b7140() {
    C_9b7140_1 fr10;
    C_9b7140_2 fr0;
    void* x0_1 = m2a8;
    fr0.m0 = &data_16e7031;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9b7930 {
struct C_9b7930_4;
struct C_9b7930;
struct C_9b7930_1;
struct C_9b7930_2;
struct C_9b7930_3;
struct C_9b7930_4 {
    void sub_09b6c20(unsigned);
};
struct C_9b7930 {
    void f_9b7930();
    char _0[0x2a8];
    C_9b7930_1* m2a8;
    char _2b0[0x40];
    C_9b7930_4 m2f0;
};
struct C_9b7930_1 {
    char _0[0x2e0];
    C_9b7930_2* m2e0;
    C_9b7930_3* m2e8;
};
struct C_9b7930_2 {
    char _0[0x288];
    unsigned char m288;
};
struct C_9b7930_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_9b7930::f_9b7930() {
    C_9b7930_1* x9_1 = m2a8;
    C_9b7930_2* x8_1 = x9_1->m2e0;
    C_9b7930_3* x19_1 = x9_1->m2e8;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    if (x8_1->m288 != 0) {
        m2f0.sub_09b6c20(4);
    }
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_9b79c0 {
struct C_9b79c0;
struct C_9b79c0_1;
struct C_9b79c0_2;
struct C_9b79c0 {
    void f_9b79c0();
    char _0[0x2a8];
    void* m2a8;
};
struct C_9b79c0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9b79c0_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16d5b01;
void C_9b79c0::f_9b79c0() {
    C_9b79c0_1 fr10;
    C_9b79c0_2 fr0;
    void* x0_1 = m2a8;
    fr0.m0 = &data_16d5b01;
    fr0.m8 = 7;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9b7a50 {
struct C_9b7a50_3;
struct C_9b7a50;
struct C_9b7a50_1;
struct C_9b7a50_2;
struct C_9b7a50_3 {
    void sub_09b6c20(unsigned);
};
struct C_9b7a50 {
    void f_9b7a50();
    char _0[0x2a8];
    C_9b7a50_2* m2a8;
    char _2b0[0x40];
    C_9b7a50_3 m2f0;
};
struct C_9b7a50_1 {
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
struct C_9b7a50_2 {
    char _0[0xe8];
    C_9b7a50_1* me8;
    Owner* mf0;
};
void C_9b7a50::f_9b7a50() {
    C_9b7a50_1* x0_1;
    bool x0_2;
    Owner* x19_1;
    C_9b7a50_2* x8_1;
    x8_1 = m2a8;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (x19_1) {
        x19_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x0_2) {
        m2f0.sub_09b6c20(5);
        return;
    }
}
}

namespace at_9b7b40 {
struct C_9b7b40;
struct C_9b7b40_1;
struct C_9b7b40_2;
struct C_9b7b40 {
    void f_9b7b40();
    char _0[0x2a8];
    void* m2a8;
};
struct C_9b7b40_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9b7b40_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16ea2e1;
void C_9b7b40::f_9b7b40() {
    C_9b7b40_1 fr10;
    C_9b7b40_2 fr0;
    void* x0_1 = m2a8;
    fr0.m0 = &data_16ea2e1;
    fr0.m8 = 10;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9b8940 {
struct C_9b8940;
struct C_9b8940_1;
struct C_9b8940_2;
struct C_9b8940 {
    void sub_0943e90(void*, void*, void*);
    void f_9b8940(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_9b8940_1 {
    void* m0;
    unsigned long m8;
};
struct C_9b8940_2 {
    void* m0;
    void* m8;
};
extern char data_16e6cac;
extern char data_1be30d0;
void C_9b8940::f_9b8940(void* x1) {
    C_9b8940_1 fr10;
    C_9b8940_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e6cac;
    fr10.m8 = 16;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be30d0;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_9b8c10 {
struct C_9b8c10 {
    void sub_0946ae0();
    void f_9b8c10();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
};
void C_9b8c10::f_9b8c10() {
    Owner* x20_1 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_9b99c0 {
struct C_9b99c0_0;
struct C_9b99c0_1;
struct C_9b99c0_2;
struct C_9b99c0_3;
struct C_9b99c0_4;
struct C_9b99c0_5;
struct C_9b99c0_0 {
    unsigned char m0;
};
struct C_9b99c0_1 {
    unsigned char m0;
};
struct C_9b99c0_2 {
    unsigned char m0;
};
struct C_9b99c0_3 {
    void* m0;
};
struct C_9b99c0_4 {
    void* m0;
};
struct C_9b99c0_5 {
    C_9b99c0_2* m0;
    void* m8;
};
void sub_09b9a90(void*, void*);
void sub_09b9b10(void*, void*);
extern C_9b99c0_0 data_16d5af1;
extern char data_16d5b00;
extern C_9b99c0_1 data_16d8e50;
extern char data_16d8e66;
unsigned f_9b99c0(C_9b99c0_4* x0, void* x1, C_9b99c0_5* x2) {
    unsigned x0_2;
    void* x10_1;
    void* x11_1;
    C_9b99c0_0* x11_3;
    C_9b99c0_1* x11_5;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    C_9b99c0_2* x9_1;
    C_9b99c0_3 fr8;
    x9_1 = x2->m0;
    if (!x9_1) {
        goto L9b9a10;
    }
n1:;
    x11_1 = x2->m8;
    x10_1 = x0->m0;
    if ((unsigned long)x11_1 != 15) {
        goto L9b9a38;
    }
n2:;
    x11_3 = &data_16d5af1;
L9b99f8:;
    if (x11_3 >= (__typeof__(x11_3))&data_16d5b00) {
        goto L9b9a18;
    }
n3:;
    x13_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x14_1 = x11_3->m0;
    x11_3 = x11_3 + 1;
    if (x13_1 == x14_1) {
        goto L9b99f8;
    }
L9b9a10:;
    x0_2 = 0;
    goto L9b9a2c;
L9b9a18:;
    fr8.m0 = x10_1;
    sub_09b9a90(x1, &fr8);
L9b9a28:;
    x0_2 = 1;
L9b9a2c:;
    return x0_2;
L9b9a38:;
    if ((unsigned long)x11_1 != 22) {
        goto L9b9a10;
    }
n5:;
    x11_5 = &data_16d8e50;
L9b9a50:;
    if (x11_5 >= (__typeof__(x11_5))&data_16d8e66) {
        goto L9b9a70;
    }
n6:;
    x13_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x0_2 = 0;
    x14_2 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_2) {
        goto L9b9a50;
    }
    goto L9b9a2c;
L9b9a70:;
    fr8.m0 = x10_1;
    sub_09b9b10(x1, &fr8);
    goto L9b9a28;
}
}

namespace at_9b9a90 {
struct C_9b9a90_0;
struct C_9b9a90_1;
struct C_9b9a90_2;
struct C_9b9a90_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    char _10[0x10];
    C_9b9a90_1* m20;
    char _28[0x8];
};
struct C_9b9a90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9b9a90_2 {
    void* m0;
};
extern char data_1be3548;
void* f_9b9a90(void* x0, C_9b9a90_2* x1) {
    C_9b9a90_0 fr0;
    void* x8_1 = x1->m0;
    fr0.m0 = &data_1be3548;
    fr0.m20 = (C_9b9a90_1*)&fr0;
    fr0.m8 = x8_1;
    fr0.sub_011b350(x0);
    C_9b9a90_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0;
}
}

namespace at_9b9b10 {
struct C_9b9b10_0;
struct C_9b9b10_1;
struct C_9b9b10_2;
struct C_9b9b10_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    char _10[0x10];
    C_9b9b10_1* m20;
    char _28[0x8];
};
struct C_9b9b10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9b9b10_2 {
    void* m0;
};
extern char data_1be3500;
void* f_9b9b10(void* x0, C_9b9b10_2* x1) {
    C_9b9b10_0 fr0;
    void* x8_1 = x1->m0;
    fr0.m0 = &data_1be3500;
    fr0.m20 = (C_9b9b10_1*)&fr0;
    fr0.m8 = x8_1;
    fr0.sub_011b350(x0);
    C_9b9b10_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0;
}
}

namespace at_9b9c30 {
struct C_9b9c30_0;
struct C_9b9c30_1;
struct C_9b9c30_2;
struct C_9b9c30_0 {
    void sub_09b9c80(void*);
    C_9b9c30_1* m0;
    C_9b9c30_2* m8;
};
struct C_9b9c30_1 {
    unsigned sub_09b9d90();
};
struct C_9b9c30_2 {
    void sub_09b5280();
};
unsigned f_9b9c30(void* x0) {
    C_9b9c30_0 fr0;
    fr0.sub_09b9c80(x0);
    unsigned x19_1 = fr0.m0->sub_09b9d90() & 1;
    fr0.m8->sub_09b5280();
    return x19_1;
}
}

namespace at_9b9d90 {
struct C_9b9d90;
struct C_9b9d90_1;
struct C_9b9d90 {
    unsigned f_9b9d90();
    char _0[0x2d8];
    C_9b9d90_1* m2d8;
    void* m2e0;
};
struct C_9b9d90_1 {
    unsigned sub_0059580();
};
unsigned C_9b9d90::f_9b9d90() {
    unsigned x0_5;
    C_9b9d90_1* x8_1 = m2d8;
    void* x20_1 = m2e0;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x0_5 = 0;
    } else {
        x0_5 = (int)m2d8->sub_0059580() > 0;
    }
    return x0_5;
}
}

namespace at_9b9ef0 {
struct C_9b9ef0_0;
struct C_9b9ef0_1;
struct C_9b9ef0_2;
struct C_9b9ef0_0 {
    void sub_09b9c80(void*);
    C_9b9ef0_1* m0;
    C_9b9ef0_2* m8;
};
struct C_9b9ef0_1 {
    unsigned sub_09b9f40();
};
struct C_9b9ef0_2 {
    void sub_09b5280();
};
unsigned f_9b9ef0(void* x0) {
    C_9b9ef0_0 fr0;
    fr0.sub_09b9c80(x0);
    unsigned x19_1 = (int)fr0.m0->sub_09b9f40() > 0;
    fr0.m8->sub_09b5280();
    return (unsigned long)x19_1;
}
}

namespace at_9b9f40 {
struct C_9b9f40;
struct C_9b9f40_1;
struct C_9b9f40 {
    unsigned f_9b9f40();
    char _0[0x2d8];
    C_9b9f40_1* m2d8;
    void* m2e0;
};
struct C_9b9f40_1 {
    char _0[0x458];
    unsigned long m458;
    unsigned long m460;
    char _468[0x8];
    unsigned long m470;
    unsigned long m478;
    char _480[0x8];
    unsigned long m488;
    unsigned long m490;
};
unsigned C_9b9f40::f_9b9f40() {
    unsigned x0_3;
    C_9b9f40_1* x8_1 = m2d8;
    void* x20_1 = m2e0;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x0_3 = 0;
    } else {
        C_9b9f40_1* x8_4 = m2d8;
        x0_3 = (unsigned)(x8_4->m460 - x8_4->m458 >> 3) * 0xaaaaaaab + (unsigned)(x8_4->m490 - x8_4->m488 >> 4) - (unsigned)(x8_4->m478 - x8_4->m470 >> 4);
    }
    return x0_3;
}
}

namespace at_9ba6c0 {
struct C_9ba6c0;
struct C_9ba6c0_1;
struct C_9ba6c0 {
    void f_9ba6c0();
    char _0[0x2d8];
    C_9ba6c0_1* m2d8;
    void* m2e0;
};
struct C_9ba6c0_1 {
    void sub_0059840();
};
void C_9ba6c0::f_9ba6c0() {
    C_9ba6c0_1* x8_1 = m2d8;
    void* x20_1 = m2e0;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m2d8->sub_0059840();
}
}

namespace at_9ba9f0 {
struct C_9ba9f0_0;
struct C_9ba9f0_1;
struct C_9ba9f0_0 {
    void sub_09b9c80(void*);
    char _0[0x8];
    C_9ba9f0_1* m8;
};
struct C_9ba9f0_1 {
    void sub_09b5280() noexcept;
};
void sub_09baa40();
void f_9ba9f0(void* x0) {
    C_9ba9f0_0 fr0;
    fr0.sub_09b9c80(x0);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_09b5280();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_09baa40();
    c3.on = false;
    }
    fr0.m8->sub_09b5280();
}
}

namespace at_9bb180 {
struct C_9bb180_0;
struct C_9bb180_1;
struct C_9bb180_2;
struct C_9bb180_0 {
    void sub_09bb1c0(void*);
    C_9bb180_1* m0;
    C_9bb180_2* m8;
};
struct C_9bb180_1 {
    void sub_0ae39c0();
};
struct C_9bb180_2 {
    void sub_09bb2c0();
};
void f_9bb180(void* x0) {
    C_9bb180_0 fr0;
    fr0.sub_09bb1c0(x0);
    C_9bb180_1* x0_2 = fr0.m0;
    if (x0_2) {
        x0_2->sub_0ae39c0();
    }
    fr0.m8->sub_09bb2c0();
}
}

namespace at_9bb980 {
struct C_9bb980_3;
struct C_9bb980;
struct C_9bb980_1;
struct C_9bb980_2;
struct C_9bb980_4;
struct C_9bb980_3 {
    void sub_09b6c20(unsigned);
};
struct C_9bb980 {
    void f_9bb980();
    char _0[0x2e8];
    unsigned char m2e8;
    char _2e9[0x7];
    C_9bb980_3 m2f0;
};
struct C_9bb980_1 {
    void sub_0011b70(void*);
    C_9bb980_4* m0;
    Owner* m8;
};
struct C_9bb980_2 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_9bb980_4 {
    char _0[0x650];
    unsigned char m650;
};
void sub_0007370();
void sub_001bcf0();
void sub_09baa40();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_9bb980::f_9bb980() {
    Owner* x19_2;
    C_9bb980_1 fr10;
    if (m2e8 != 0) {
        fr10.sub_0011b70(((C_9bb980_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
        fr10.m0->m650 = 0;
        if (m2e8 != 2) {
            {
            auto c11_ = [&]() INLINE {
                Owner* x20_2e = fr10.m8;
                if (x20_2e) {
                    x20_2e->__release_shared();
                }
            };
            Guard<decltype(c11_)> c11{c11_, true};
            sub_09baa40();
            c11.on = false;
            }
        }
        m2e8 = 0;
        m2f0.sub_09b6c20(0);
        x19_2 = fr10.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_9bbe70 {
struct C_9bbe70_0;
struct C_9bbe70_1;
struct C_9bbe70_2;
struct C_9bbe70_0 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_9bbe70_1 {
    void sub_0ecc6e0();
};
struct C_9bbe70_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_9bbe70_1 data_1c971c0;
extern C_9bbe70_2 data_1cab1d8;
void f_9bbe70() {
    Owner* x19_1;
    C_9bbe70_0 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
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
    }
    fr0.sub_0ed9c00(&data_1c971c0, 20);
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9bccb0 {
struct C_9bccb0;
struct C_9bccb0_2;
struct C_9bccb0_1;
struct C_9bccb0 {
    void sub_001da50();
    void f_9bccb0();
    C_9bccb0_1* m0;
    char _8[0x2a0];
    void* m2a8;
    char _2b0[0x8];
    Owner* m2b8;
};
struct C_9bccb0_2 {
};
struct C_9bccb0_1 {
    char _0[0x188];
    C_9bccb0_2 m188;
};
extern C_9bccb0_1 data_1be37c0;
void C_9bccb0::f_9bccb0() {
    Owner* x20_1 = m2b8;
    m0 = &data_1be37c0;
    m2a8 = &data_1be37c0.m188;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001da50();
}
}

namespace at_9bcd20 {
struct C_9bcd20;
struct C_9bcd20_2;
struct C_9bcd20_1;
struct C_9bcd20 {
    void sub_001da50();
    void f_9bcd20();
    C_9bcd20_1* m0;
    char _8[0x2a0];
    void* m2a8;
    char _2b0[0x8];
    Owner* m2b8;
};
struct C_9bcd20_2 {
};
struct C_9bcd20_1 {
    char _0[0x188];
    C_9bcd20_2 m188;
};
extern C_9bcd20_1 data_1be37c0;
void C_9bcd20::f_9bcd20() {
    Owner* x20_1 = m2b8;
    m0 = &data_1be37c0;
    m2a8 = &data_1be37c0.m188;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001da50();
    ::operator delete(this);
}
}

namespace at_9bd230 {
struct C_9bd230 {
    void sub_001de40();
    void f_9bd230();
    char _0[0x2b0];
    void* m2b0;
    Owner* m2b8;
};
void C_9bd230::f_9bd230() {
    Owner* x20_1 = m2b8;
    m2b0 = nullptr;
    m2b8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001de40();
}
}

namespace at_9bdd20 {
struct C_9bdd20;
struct C_9bdd20_1;
struct C_9bdd20_2;
struct C_9bdd20_3;
struct C_9bdd20_5;
struct C_9bdd20_4;
struct C_9bdd20 {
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
    virtual unsigned v44();
    void f_9bdd20();
    char _8[0x78];
    C_9bdd20_1* m80;
};
struct C_9bdd20_1 {
    void sub_0fb68e0(void*);
};
struct C_9bdd20_2 {
    char _0[0x4b8];
    C_9bdd20_3* m4b8;
    Owner* m4c0;
};
struct C_9bdd20_3 {
    char _0[0x80];
    C_9bdd20_4* m80;
};
struct C_9bdd20_5 {
};
struct C_9bdd20_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9bdd20_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern char data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_9bdd20::f_9bdd20() {
    C_9bdd20_1* x0_3;
    void* x1_1;
    C_9bdd20_2* x20_1;
    Owner* x20_2;
    C_9bdd20_3* x21_2;
    C_9bdd20_4* x21_3;
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (v44() >> 0 & 1) {
        x20_1 = (C_9bdd20_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x21_2 = x20_1->m4b8;
        x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x21_2) {
            cw.on = true;
            v43();
            cw.on = false;
            x21_3 = x21_2->m80;
            if (x21_3) {
                if (x21_3->me0 != 0) {
                    [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
                }
                x1_1 = &x21_3->mb0;
            } else {
                x1_1 = &data_1cc6e10;
            }
            x0_3 = m80;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0fb68e0(x1_1);
                cw.on = false;
            }
            cw.on = true;
            v42();
            cw.on = false;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
}
}

namespace at_9bdee0 {
struct C_9bdee0;
struct C_9bdee0_1;
struct C_9bdee0 {
    void f_9bdee0();
    void* m0;
    char _8[0x8];
    Owner* m10;
};
struct C_9bdee0_1 {
    void sub_001da50();
    void* m0;
};
extern char data_1be37c0;
void C_9bdee0::f_9bdee0() {
    C_9bdee0_1* x19_1 = (C_9bdee0_1*)((char*)this - 680);
    x19_1->m0 = &data_1be37c0;
    Owner* x20_1 = m10;
    m0 = ((char*)&data_1be37c0 + 392);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_001da50();
}
}

namespace at_9bdf50 {
struct C_9bdf50;
struct C_9bdf50_1;
struct C_9bdf50 {
    void f_9bdf50();
    void* m0;
    char _8[0x8];
    Owner* m10;
};
struct C_9bdf50_1 {
    void sub_001da50();
    void* m0;
};
extern char data_1be37c0;
void C_9bdf50::f_9bdf50() {
    C_9bdf50_1* x19_1 = (C_9bdf50_1*)((char*)this - 680);
    x19_1->m0 = &data_1be37c0;
    Owner* x20_1 = m10;
    m0 = ((char*)&data_1be37c0 + 392);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_001da50();
    ::operator delete(x19_1);
}
}

namespace at_9bf920 {
struct C_9bf920_4;
struct C_9bf920;
struct C_9bf920_1;
struct C_9bf920_2;
struct C_9bf920_3;
struct C_9bf920_4 {
    void sub_0862e50(void*);
};
struct C_9bf920 {
    void f_9bf920(void* x1, C_9bf920_3* x2);
    char _0[0x18];
    C_9bf920_4 m18;
};
struct C_9bf920_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_9bf920_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_9bf920_1* m20;
    char _28[0x8];
};
struct C_9bf920_3 {
    void* m0;
    void* m8;
};
extern char data_1be3a48;
void C_9bf920::f_9bf920(void* x1, C_9bf920_3* x2) {
    C_9bf920_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_9bf920_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1be3a48;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_9bf920_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_9bf920_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    m18.sub_0862e50(&fr0);
    c4.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_9bfb50 {
struct C_9bfb50_0;
struct C_9bfb50_1;
struct C_9bfb50_0 {
    char _0[0x2c3];
    unsigned char m2c3;
};
struct C_9bfb50_1 {
    C_9bfb50_0* m0;
    Owner* m8;
};
void sub_0864bf0(void*);
LOCAL void f_9bfb50(C_9bfb50_1* x0) {
    Owner* x19_1;
    C_9bfb50_0* x20_2;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m2c3 = 0;
    }
    sub_0864bf0(x19_1);
}
}

}
// family 0x09b0d00 _ZN3per9at_9b0d008C_9b0d008f_9b0d00Ev
// family 0x09b0f00 _ZN3per9at_9b0f008C_9b0f008f_9b0f00EPvPNS0_10C_9b0f00_3E
// family 0x09b2710 _ZN3per9at_9b27108C_9b27108f_9b2710EPvS2_
// family 0x09b2960 _ZN3per9at_9b29608C_9b29608f_9b2960EjPvS2_
// family 0x09b4c60 _ZN3per9at_9b4c608C_9b4c608f_9b4c60EPNS0_10C_9b4c60_1E
// family 0x09b54b0 _ZN3per9at_9b54b08C_9b54b08f_9b54b0EPv
// family 0x09b5e40 _ZN3per9at_9b5e408C_9b5e408f_9b5e40Ev
// family 0x09b5e90 _ZN3per9at_9b5e908C_9b5e908f_9b5e90Ev
// family 0x09b6f10 _ZN3per9at_9b6f108C_9b6f108f_9b6f10EPNS0_10C_9b6f10_3E
// family 0x09b7140 _ZN3per9at_9b71408C_9b71408f_9b7140Ev
// family 0x09b7930 _ZN3per9at_9b79308C_9b79308f_9b7930Ev
// family 0x09b79c0 _ZN3per9at_9b79c08C_9b79c08f_9b79c0Ev
// family 0x09b7a50 _ZN3per9at_9b7a508C_9b7a508f_9b7a50Ev
// family 0x09b7b40 _ZN3per9at_9b7b408C_9b7b408f_9b7b40Ev
// family 0x09b8940 _ZN3per9at_9b89408C_9b89408f_9b8940EPv
// family 0x09b8c10 _ZN3per9at_9b8c108C_9b8c108f_9b8c10Ev
// family 0x09b99c0 _ZN3per9at_9b99c08f_9b99c0EPNS0_10C_9b99c0_4EPvPNS0_10C_9b99c0_5E
// family 0x09b9a90 _ZN3per9at_9b9a908f_9b9a90EPvPNS0_10C_9b9a90_2E
// family 0x09b9b10 _ZN3per9at_9b9b108f_9b9b10EPvPNS0_10C_9b9b10_2E
// family 0x09b9c30 _ZN3per9at_9b9c308f_9b9c30EPv
// family 0x09b9d90 _ZN3per9at_9b9d908C_9b9d908f_9b9d90Ev
// family 0x09b9ef0 _ZN3per9at_9b9ef08f_9b9ef0EPv
// family 0x09b9f40 _ZN3per9at_9b9f408C_9b9f408f_9b9f40Ev
// family 0x09ba6c0 _ZN3per9at_9ba6c08C_9ba6c08f_9ba6c0Ev
// family 0x09ba9f0 _ZN3per9at_9ba9f08f_9ba9f0EPv
// family 0x09bb180 _ZN3per9at_9bb1808f_9bb180EPv
// family 0x09bb980 _ZN3per9at_9bb9808C_9bb9808f_9bb980Ev
// family 0x09bbe70 _ZN3per9at_9bbe708f_9bbe70Ev
// family 0x09bccb0 _ZN3per9at_9bccb08C_9bccb08f_9bccb0Ev
// family 0x09bcd20 _ZN3per9at_9bcd208C_9bcd208f_9bcd20Ev
// family 0x09bd230 _ZN3per9at_9bd2308C_9bd2308f_9bd230Ev
// family 0x09bdd20 _ZN3per9at_9bdd208C_9bdd208f_9bdd20Ev
// family 0x09bdee0 _ZN3per9at_9bdee08C_9bdee08f_9bdee0Ev
// family 0x09bdf50 _ZN3per9at_9bdf508C_9bdf508f_9bdf50Ev
// family 0x09bf920 _ZN3per9at_9bf9208C_9bf9208f_9bf920EPvPNS0_10C_9bf920_3E
// family 0x09bfb50 _ZN3per9at_9bfb508f_9bfb50EPNS0_10C_9bfb50_1E
