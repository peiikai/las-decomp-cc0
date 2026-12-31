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
namespace at_b106e0 {
struct C_b106e0 {
    void sub_001de40();
    void f_b106e0();
    char _0[0x3e0];
    void* m3e0;
    Owner* m3e8;
    void* m3f0;
    Owner* m3f8;
    void* m400;
    Owner* m408;
};
void C_b106e0::f_b106e0() {
    Owner* x20_1 = m408;
    m400 = nullptr;
    m408 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3f8;
    m3f0 = nullptr;
    m3f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m3e8;
    m3e0 = nullptr;
    m3e8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001de40();
}
}

namespace at_b115d0 {
struct C_b115d0;
struct C_b115d0_1;
struct C_b115d0 {
    void sub_0b13650();
    void f_b115d0();
    char _0[0x3f0];
    C_b115d0_1* m3f0;
    char _3f8[0x18];
    unsigned char m410;
};
struct C_b115d0_1 {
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
void C_b115d0::f_b115d0() {
    if (m410 == 3 || m3f0->v23(0) >> 0 & 1) {
        sub_0b13650();
        return;
    }
}
}

namespace at_b127f0 {
struct C_b127f0;
struct C_b127f0_1;
struct C_b127f0_2;
struct C_b127f0_3;
struct C_b127f0_4;
struct C_b127f0 {
    unsigned sub_09563d0(void*, void*, void*);
    unsigned f_b127f0(void* x1, void* x2, void* x3);
    char _0[0x280];
    C_b127f0_1* m280;
    void* m288;
};
struct C_b127f0_1 {
    void sub_0b13950(void*);
    void sub_0b13be0(void*);
};
struct C_b127f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_b127f0_3 {
    void sub_0b134f0(void*);
    C_b127f0_4* m0;
    C_b127f0_2* m8;
};
struct C_b127f0_4 {
    char _0[0xa0];
    unsigned short ma0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_b127f0::f_b127f0(void* x1, void* x2, void* x3) {
    C_b127f0_1* x0_2;
    C_b127f0_1* x0_9;
    void* x1_2;
    void* x1_5;
    C_b127f0_2* x23_1;
    C_b127f0_2* x23_2;
    unsigned x24_1;
    unsigned x24_2;
    C_b127f0_3 fr0;
    fr0.sub_0b134f0(this);
    x23_1 = fr0.m8;
    x24_1 = fr0.m0->ma0;
    if (x23_1 && !__atomic_fetch_sub((unsigned long*)((char*)x23_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lb1288c;
    }
Lb12848:;
    if (x24_1 != 223) {
        goto Lb128ac;
    }
Lb12850:;
    x0_2 = m280;
    x1_2 = m288;
    x0_2->sub_0b13950(x1_2);
Lb1285c:;
    return (unsigned long)(sub_09563d0(x1, x2, x3) & 1);
Lb1288c:;
    x23_1->v2();
    ((Owner*)x23_1)->__release_weak();
    if (x24_1 == 223) {
        goto Lb12850;
    }
Lb128ac:;
    fr0.sub_0b134f0(this);
    x23_2 = fr0.m8;
    x24_2 = fr0.m0->ma0;
    if (x23_2 && !__atomic_fetch_sub((unsigned long*)((char*)x23_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lb128f4;
    }
Lb128dc:;
    if (x24_2 != 227) {
        goto Lb1285c;
    }
Lb128e4:;
    x0_9 = m280;
    x1_5 = m288;
    x0_9->sub_0b13be0(x1_5);
    goto Lb1285c;
Lb128f4:;
    x23_2->v2();
    ((Owner*)x23_2)->__release_weak();
    if (x24_2 != 227) {
        goto Lb1285c;
    }
    goto Lb128e4;
}
}

namespace at_b13650 {
struct C_b13650_5;
struct C_b13650;
struct C_b13650_1;
struct C_b13650_6;
struct C_b13650_2;
struct C_b13650_3;
struct C_b13650_4;
struct C_b13650_5 {
    void sub_0b11440(unsigned);
};
struct C_b13650 {
    void sub_0b137c0(unsigned);
    void f_b13650();
    char _0[0x250];
    C_b13650_4* m250;
    char _258[0x58];
    C_b13650_5 m2b0;
    char _2b1[0x12f];
    C_b13650_1* m3e0;
};
struct C_b13650_1 {
    char _0[0x118];
    C_b13650_3* m118;
    Owner* m120;
    char _128[0x1b8];
    C_b13650_2* m2e0;
    Owner* m2e8;
};
struct C_b13650_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b13650_2 {
    char _0[0x8];
    C_b13650_6 m8;
};
struct C_b13650_3 {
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
struct C_b13650_4 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_b13650::f_b13650() {
    C_b13650_1* x21_1 = m3e0;
    C_b13650_2* x0_1 = x21_1->m2e0;
    if (x0_1) {
        itself(x0_1->m8).v6();
    }
    x21_1->m2e0 = nullptr;
    Owner* x20_1 = x21_1->m2e8;
    x21_1->m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_b13650_1* x9_1 = m3e0;
    C_b13650_3* x0_2 = x9_1->m118;
    Owner* x20_2 = x9_1->m120;
    if (!x20_2) {
        bool x9_2 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 & 0xfffffffe;
        if (x9_2 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
    } else {
        x20_2->__add_shared();
        bool x9_6 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 & 0xfffffffe;
        if (x9_6 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
        x20_2->__release_shared();
    }
    C_b13650_4* x0_3 = m250;
    if (x0_3 && x0_3->m78 != 4) {
        x0_3->sub_0022df0(nullptr);
    }
    sub_0b137c0(2);
    m2b0.sub_0b11440(2);
}
}

namespace at_b159d0 {
struct C_b159d0_2;
struct C_b159d0;
struct C_b159d0_1;
struct C_b159d0_2 {
};
struct C_b159d0 {
    void f_b159d0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_b159d0_1* m28;
    void* m30;
    unsigned long m38;
    C_b159d0_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_b159d0_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bfbdc0;
void C_b159d0::f_b159d0() {
    m0 = &data_1bfbdc0;
    m68 = ((char*)&data_1bfbdc0 + 88);
    m10 = &data_1b59698;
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

namespace at_b15bd0 {
struct C_b15bd0;
struct C_b15bd0_3;
struct C_b15bd0_1;
struct C_b15bd0_2;
struct C_b15bd0 {
    void f_b15bd0();
    C_b15bd0_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_b15bd0_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_b15bd0_3 {
};
struct C_b15bd0_1 {
    char _0[0x58];
    C_b15bd0_3 m58;
};
struct C_b15bd0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_b15bd0_1 data_1bfbdc0;
void C_b15bd0::f_b15bd0() {
    m68 = &data_1bfbdc0.m58;
    m0 = &data_1bfbdc0;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_b19550 {
struct C_b19550;
struct C_b19550_2;
struct C_b19550_1;
struct C_b19550 {
    void sub_0946ae0() noexcept;
    void f_b19550() noexcept;
    char _0[0x2e0];
    C_b19550_1* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
    void* m300;
    Owner* m308;
    void* m310;
    Owner* m318;
};
struct C_b19550_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b19550_1 {
    char _0[0x8];
    C_b19550_2 m8;
};
void C_b19550::f_b19550() noexcept {
    C_b19550_1* x0_1 = m2e0;
    if (x0_1) {
        itself(x0_1->m8).v6();
    }
    m2e0 = nullptr;
    Owner* x20_1 = m2e8;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m2f0 = nullptr;
    Owner* x20_2 = m2f8;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m300 = nullptr;
    Owner* x20_3 = m308;
    m308 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m310 = nullptr;
    Owner* x20_4 = m318;
    m318 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_b1b450 {
struct C_b1b450_5;
struct C_b1b450;
struct C_b1b450_1;
struct C_b1b450_2;
struct C_b1b450_6;
struct C_b1b450_3;
struct C_b1b450_4;
struct C_b1b450_5 {
    void sub_0b18ae0(unsigned);
};
struct C_b1b450 {
    void sub_0b1b540(unsigned);
    void f_b1b450();
    char _0[0x250];
    C_b1b450_4* m250;
    char _258[0x58];
    C_b1b450_5 m2b0;
    char _2b1[0x12f];
    C_b1b450_2* m3e0;
};
struct C_b1b450_1 {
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
struct C_b1b450_2 {
    char _0[0x2e0];
    C_b1b450_3* m2e0;
    Owner* m2e8;
    C_b1b450_1* m2f0;
};
struct C_b1b450_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b1b450_3 {
    char _0[0x8];
    C_b1b450_6 m8;
};
struct C_b1b450_4 {
    void sub_0022df0(void*);
};
void C_b1b450::f_b1b450() {
    C_b1b450_1* x0_1 = m3e0->m2f0;
    if (x0_1) {
        bool x8_2 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_2 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
    }
    sub_0b1b540(2);
    m250->sub_0022df0(nullptr);
    m2b0.sub_0b18ae0(2);
    C_b1b450_2* x20_1 = m3e0;
    C_b1b450_3* x0_5 = x20_1->m2e0;
    if (x0_5) {
        itself(x0_5->m8).v6();
    }
    x20_1->m2e0 = nullptr;
    Owner* x19_2 = x20_1->m2e8;
    x20_1->m2e8 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b1c130 {
struct C_b1c130_2;
struct C_b1c130;
struct C_b1c130_1;
struct C_b1c130_2 {
};
struct C_b1c130 {
    void f_b1c130();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_b1c130_1* m28;
    void* m30;
    unsigned long m38;
    C_b1c130_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_b1c130_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bfc540;
void C_b1c130::f_b1c130() {
    m0 = &data_1bfc540;
    m10 = &data_1b59698;
    m68 = ((char*)&data_1bfc540 + 88);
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

namespace at_b1c330 {
struct C_b1c330;
struct C_b1c330_3;
struct C_b1c330_1;
struct C_b1c330_2;
struct C_b1c330 {
    void f_b1c330();
    C_b1c330_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_b1c330_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_b1c330_3 {
};
struct C_b1c330_1 {
    char _0[0x58];
    C_b1c330_3 m58;
};
struct C_b1c330_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_b1c330_1 data_1bfc540;
void C_b1c330::f_b1c330() {
    m68 = &data_1bfc540.m58;
    m0 = &data_1bfc540;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_b1e060 {
struct C_b1e060;
struct C_b1e060_1;
struct C_b1e060_2;
struct C_b1e060_3;
struct C_b1e060_4;
struct C_b1e060 {
    void sub_001de40() noexcept;
    void f_b1e060() noexcept;
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x3ac];
    C_b1e060_2* m458;
    unsigned m460;
};
struct C_b1e060_1 {
    void sub_10e98c0(unsigned) noexcept;
};
struct C_b1e060_2 {
    char _0[0x8];
    C_b1e060_1* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_b1e060_3 {
    void sub_009d3b0();
};
struct C_b1e060_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*) noexcept;
void sub_0099020(unsigned);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_b1e060_3 data_1ca1d70;
extern C_b1e060_4 data_1cab240;
void C_b1e060::f_b1e060() noexcept {
    C_b1e060_1* x0_1;
    C_b1e060_2* x8_1;
    x8_1 = m458;
    if (x8_1 && m460 == x8_1->m130) {
        x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_0099020(ma8);
    sub_001de40();
}
}

namespace at_b1e370 {
struct C_b1e370;
struct C_b1e370_1;
struct C_b1e370 {
    void sub_0b1e7f0(unsigned);
    void f_b1e370();
    char _0[0x250];
    C_b1e370_1* m250;
    char _258[0x95];
    unsigned char m2ed;
};
struct C_b1e370_1 {
    unsigned sub_0023490(unsigned);
};
void C_b1e370::f_b1e370() {
    if (m2ed == 2) {
        sub_0b1e7f0(m250->sub_0023490(1) & 1);
        return;
    }
}
}

namespace at_b1ed30 {
struct C_b1ed30_1;
struct C_b1ed30;
struct C_b1ed30_1 {
    void sub_0b1ed70();
};
struct C_b1ed30 {
    void sub_0b1edc0();
    void f_b1ed30();
    char _0[0x2e0];
    C_b1ed30_1 m2e0;
    char _2e1[0x15a];
    unsigned char m43b;
};
void C_b1ed30::f_b1ed30() {
    m2e0.sub_0b1ed70();
    if (m43b != 0) {
        return;
    }
    sub_0b1edc0();
}
}

namespace at_b1f860 {
struct C_b1f860_2;
struct C_b1f860;
struct C_b1f860_1;
struct C_b1f860_2 {
    void sub_0b1e630(unsigned);
};
struct C_b1f860 {
    unsigned sub_0b1e450();
    unsigned sub_0b1e570();
    void f_b1f860();
    char _0[0x250];
    C_b1f860_1* m250;
    char _258[0x88];
    C_b1f860_2 m2e0;
};
struct C_b1f860_1 {
    unsigned sub_0023490(void*);
};
void C_b1f860::f_b1f860() {
    if (sub_0b1e450() >> 0 & 1) {
        if (!(sub_0b1e570() >> 0 & 1)) {
            return;
        }
        m2e0.sub_0b1e630(2);
        return;
    }
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        m2e0.sub_0b1e630(2);
        return;
    }
}
}

namespace at_b1f8c0 {
struct C_b1f8c0;
struct C_b1f8c0_1;
struct C_b1f8c0_2;
struct C_b1f8c0_3;
struct C_b1f8c0_4;
struct C_b1f8c0 {
    void sub_0b1e7f0(unsigned);
    void f_b1f8c0();
    char _0[0x420];
    C_b1f8c0_3* m420;
    char _428[0x12];
    unsigned char m43a;
};
struct C_b1f8c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b1f8c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b1f8c0_3 {
    char _0[0x58];
    C_b1f8c0_4* m58;
};
struct C_b1f8c0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16cb78c;
extern char data_16dc7b9;
void C_b1f8c0::f_b1f8c0() {
    C_b1f8c0_1 fr10;
    C_b1f8c0_2 fr0;
    sub_0b1e7f0(0);
    C_b1f8c0_3* x20_1 = m420;
    fr0.m0 = &data_16cb78c;
    fr0.m8 = 8;
    C_b1f8c0_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b1f8c0_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m43a = 2;
}
}

namespace at_b1f950 {
struct C_b1f950_1;
struct C_b1f950;
struct C_b1f950_1 {
    void sub_0b1e630(unsigned);
};
struct C_b1f950 {
    void f_b1f950();
    char _0[0x2e0];
    C_b1f950_1 m2e0;
};
void C_b1f950::f_b1f950() {
    m2e0.sub_0b1e630(0);
}
}

namespace at_b1fb80 {
struct C_b1fb80_6;
struct C_b1fb80;
struct C_b1fb80_1;
struct C_b1fb80_2;
struct C_b1fb80_3;
struct C_b1fb80_4;
struct C_b1fb80_5;
struct C_b1fb80_6 {
    void sub_0b1e630(unsigned) noexcept;
};
struct C_b1fb80 {
    unsigned sub_0b1e450() noexcept;
    unsigned sub_0b1e570() noexcept;
    void f_b1fb80();
    char _0[0xb0];
    unsigned mb0;
    char _b4[0x19c];
    C_b1fb80_5* m250;
    char _258[0x88];
    C_b1fb80_6 m2e0;
    char _2e1[0x153];
    short m434;
    short m436;
    char _438[0x3];
    unsigned char m43b;
    char _43c[0x1c];
    C_b1fb80_3* m458;
    unsigned m460;
};
struct C_b1fb80_1 {
    void sub_10ea990(unsigned, float) noexcept;
};
struct C_b1fb80_2 {
    char _0[0x4b8];
    C_b1fb80_4* m4b8;
    Owner* m4c0;
};
struct C_b1fb80_3 {
    char _0[0x8];
    C_b1fb80_1* m8;
    char _10[0x120];
    unsigned m130;
};
struct C_b1fb80_4 {
    char _0[0xb0];
    unsigned mb0;
};
struct C_b1fb80_5 {
    unsigned sub_0023490(unsigned) noexcept;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_b1fb80::f_b1fb80() {
    unsigned t4;
    C_b1fb80_1* x0_7;
    C_b1fb80_2* x20_1;
    Owner* x20_2;
    C_b1fb80_3* x8_2;
    C_b1fb80_4* x8_5;
    unsigned x8_8;
    if (!(m250->sub_0023490(1) >> 0 & 1)) {
        goto Lb1fbbc;
    }
n1:;
    if (sub_0b1e450() >> 0 & 1 && !(sub_0b1e570() >> 0 & 1)) {
        goto Lb1fc70;
    }
    goto tail4;
Lb1fbbc:;
    if (m43b == 0) {
        goto Lb1fc60;
    }
    goto tail4;
n6:;
    x20_1 = (C_b1fb80_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_5 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (!x20_2) {
        goto Lb1fc08;
    }
n8:;
    x20_2->__add_shared();
Lb1fc08:;
    if (!x8_5) {
        goto Lb1fc38;
    }
n9:;
    x0_7 = m458->m8;
    if (!x0_7) {
        goto Lb1fc38;
    }
n10:;
    t4 = mb0;
    x0_7->sub_10ea990(0, (x8_5->mb0 == t4 ? 1.0f : 0.0f));
Lb1fc38:;
    if (x20_2) {
        goto Lb1fc9c;
    }
Lb1fc54:;
    return;
Lb1fc60:;
    x8_8 = (unsigned)m434;
    if ((int)x8_8 < (int)m436) {
        goto Lb1fc88;
    }
Lb1fc70:;
    m2e0.sub_0b1e630(1);
    goto tail4;
Lb1fc88:;
    m434 = x8_8 + 1;
tail4:;
    x8_2 = m458;
    if (x8_2 && m460 == x8_2->m130) {
        goto n6;
    }
    goto Lb1fc54;
Lb1fc9c:;
    x20_2->__release_shared();
    goto Lb1fc54;
}
}

namespace at_b1fd20 {
struct C_b1fd20_11;
struct C_b1fd20;
struct C_b1fd20_1;
struct C_b1fd20_2;
struct C_b1fd20_3;
struct C_b1fd20_12;
struct C_b1fd20_4;
struct C_b1fd20_5;
struct C_b1fd20_6;
struct C_b1fd20_7;
struct C_b1fd20_8;
struct C_b1fd20_9;
struct C_b1fd20_10;
struct C_b1fd20_11 {
};
struct C_b1fd20 {
    void f_b1fd20();
    char _0[0x80];
    C_b1fd20_4* m80;
    char _88[0x20];
    unsigned ma8;
    char _ac[0x4];
    unsigned mb0;
    char _b4[0x19c];
    C_b1fd20_10* m250;
    char _258[0x70];
    C_b1fd20_1* m2c8;
    char _2d0[0x150];
    C_b1fd20_5* m420;
    char _428[0x8];
    float m430;
    unsigned short m434;
    unsigned short m436;
    short m438;
    unsigned char m43a;
    char _43b[0xd];
    C_b1fd20_2* m448;
    char _450[0x8];
    C_b1fd20_11 m458;
};
struct C_b1fd20_1 {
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
struct C_b1fd20_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_b1fd20_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_b1fd20_12 {
};
struct C_b1fd20_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b1fd20_12 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_b1fd20_5 {
    char _0[0x58];
    C_b1fd20_3* m58;
};
struct C_b1fd20_6 {
    void sub_0098e20(void*, unsigned, unsigned);
    void* m0;
    unsigned long m8;
};
struct C_b1fd20_7 {
    void* m0;
    unsigned long m8;
};
struct C_b1fd20_8 {
    void sub_009d3b0();
};
struct C_b1fd20_9 {
    unsigned char m0;
};
struct C_b1fd20_10 {
    bool sub_0023490(unsigned);
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16bd945;
extern char data_16c4add;
extern char data_16dc7b9;
extern char data_1b50000;
extern C_b1fd20_8 data_1ca1d70;
extern C_b1fd20_9 data_1cab240;
extern char data_1cc6e10;
void C_b1fd20::f_b1fd20() {
    float s0_2;
    C_b1fd20_1* x0_3;
    C_b1fd20_2* x0_5;
    C_b1fd20_3* x0_6;
    C_b1fd20_3* x0_7;
    void* x1_3;
    bool x20_1;
    C_b1fd20_4* x20_2;
    C_b1fd20_5* x20_3;
    unsigned x8_10;
    unsigned x8_11;
    C_b1fd20_6 fr10;
    C_b1fd20_7 fr0;
    x20_1 = m250->sub_0023490(1);
    x0_3 = m2c8;
    x0_3->v21(0);
    if (x20_1) {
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
        fr10.m0 = &data_16c4add;
        fr10.m8 = 12;
        x20_2 = m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
            }
            x1_3 = &x20_2->mb0;
        } else {
            x1_3 = &data_1cc6e10;
        }
        fr10.sub_0098e20(x1_3, ma8, mb0);
    } else {
        x8_10 = (unsigned)m438;
        x8_11 = ((int)x8_10 > 0 ? x8_10 : 480);
        m436 = x8_11;
        if ((x8_11 & 65535) != 0) {
            s0_2 = 1.0f / (float)(int)(short)x8_11;
        } else {
            s0_2 = 0.0f;
        }
        m430 = s0_2;
        m434 = 0;
        x0_5 = m448;
        fr10.m0 = &data_16c4add;
        fr10.m8 = 12;
        x0_5->sub_00aa9e0(&fr10, &m458, 1.0f, 1.0f);
    }
    x20_3 = m420;
    fr0.m0 = &data_16bd945;
    fr0.m8 = 8;
    x0_6 = x20_3->m58;
    if (x0_6) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_6->sub_10d4ee0(&fr10, &fr0);
        x0_7 = x20_3->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_7->sub_10d4410(&fr10, &fr0);
    }
    m43a = 1;
}
}

}
// family 0x0b106e0 _ZN3per9at_b106e08C_b106e08f_b106e0Ev
// family 0x0b115d0 _ZN3per9at_b115d08C_b115d08f_b115d0Ev
// family 0x0b127f0 _ZN3per9at_b127f08C_b127f08f_b127f0EPvS2_S2_
// family 0x0b13650 _ZN3per9at_b136508C_b136508f_b13650Ev
// family 0x0b159d0 _ZN3per9at_b159d08C_b159d08f_b159d0Ev
// family 0x0b15bd0 _ZN3per9at_b15bd08C_b15bd08f_b15bd0Ev
// family 0x0b19550 _ZN3per9at_b195508C_b195508f_b19550Ev
// family 0x0b1b450 _ZN3per9at_b1b4508C_b1b4508f_b1b450Ev
// family 0x0b1c130 _ZN3per9at_b1c1308C_b1c1308f_b1c130Ev
// family 0x0b1c330 _ZN3per9at_b1c3308C_b1c3308f_b1c330Ev
// family 0x0b1e060 _ZN3per9at_b1e0608C_b1e0608f_b1e060Ev
// family 0x0b1e370 _ZN3per9at_b1e3708C_b1e3708f_b1e370Ev
// family 0x0b1ed30 _ZN3per9at_b1ed308C_b1ed308f_b1ed30Ev
// family 0x0b1f860 _ZN3per9at_b1f8608C_b1f8608f_b1f860Ev
// family 0x0b1f8c0 _ZN3per9at_b1f8c08C_b1f8c08f_b1f8c0Ev
// family 0x0b1f950 _ZN3per9at_b1f9508C_b1f9508f_b1f950Ev
// family 0x0b1fb80 _ZN3per9at_b1fb808C_b1fb808f_b1fb80Ev
// family 0x0b1fd20 _ZN3per9at_b1fd208C_b1fd208f_b1fd20Ev
