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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_bb0030 {
struct C_bb0030_2;
struct C_bb0030_0;
struct C_bb0030_3;
struct C_bb0030_1;
struct C_bb0030_2 {
};
struct C_bb0030_0 {
    char _0[0x10];
    C_bb0030_2 m10;
};
struct C_bb0030_3 {
    void sub_0bafe60(void*);
};
struct C_bb0030_1 {
    void* m0;
    char _8[0x8];
    C_bb0030_3 m10;
};
extern char data_1c03ae8;
void f_bb0030(C_bb0030_0* x0, C_bb0030_1* x1) {
    x1->m0 = &data_1c03ae8;
    x1->m10.sub_0bafe60(&x0->m10);
}
}

namespace at_bb1300 {
struct C_bb1300_2;
struct C_bb1300;
struct C_bb1300_1;
struct C_bb1300_2 {
};
struct C_bb1300 {
    void sub_001da50();
    void f_bb1300();
    void* m0;
    char _8[0x2a8];
    void* m2b0;
    char _2b8[0x8];
    C_bb1300_2 m2c0;
    char _2c1[0x1f];
    C_bb1300_1* m2e0;
    char _2e8[0xd0];
    Owner* m3b8;
    char _3c0[0x8];
    Owner* m3c8;
    char _3d0[0x8];
    Owner* m3d8;
    char _3e0[0x8];
    Owner* m3e8;
    char _3f0[0x8];
    Owner* m3f8;
    char _400[0x8];
    Owner* m408;
    char _410[0x8];
    Owner* m418;
    char _420[0x8];
    Owner* m428;
    char _430[0x8];
    Owner* m438;
    char _440[0x8];
    Owner* m448;
    char _450[0x8];
    Owner* m458;
    char _460[0x8];
    Owner* m468;
};
struct C_bb1300_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c03b68;
void C_bb1300::f_bb1300() {
    Owner* x20_1 = m468;
    m0 = &data_1c03b68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m458;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m448;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m438;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m428;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m418;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m408;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m3f8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m3e8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m3d8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m3c8;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m3b8;
    if (x20_12) {
        x20_12->__release_shared();
    }
    C_bb1300_1* x0_1p = m2e0;
    m2b0 = &data_1b52ef0;
    if ((void*)&m2c0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    sub_001da50();
}
}

namespace at_bb2dd0 {
struct C_bb2dd0_3;
struct C_bb2dd0_2;
struct C_bb2dd0;
struct C_bb2dd0_1;
struct C_bb2dd0_4;
struct C_bb2dd0_5;
struct C_bb2dd0_6;
struct C_bb2dd0_7;
struct C_bb2dd0_3 {
    void sub_0bb2e50(unsigned);
};
struct C_bb2dd0_2 {
};
struct C_bb2dd0 {
    void f_bb2dd0();
    char _0[0x80];
    C_bb2dd0_1* m80;
    char _88[0x1d8];
    C_bb2dd0_2 m260;
    char _261[0x4f];
    C_bb2dd0_3 m2b0;
    char _2b1[0x13f];
    C_bb2dd0_4* m3f0;
    char _3f8[0x18];
    C_bb2dd0_5* m410;
    char _418[0x8];
    C_bb2dd0_6* m420;
    char _428[0x8];
    C_bb2dd0_7* m430;
};
struct C_bb2dd0_1 {
    void sub_0fb68e0(void*);
};
struct C_bb2dd0_4 {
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
};
struct C_bb2dd0_5 {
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
struct C_bb2dd0_6 {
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
struct C_bb2dd0_7 {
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
void C_bb2dd0::f_bb2dd0() {
    C_bb2dd0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m410->v21(1);
    m420->v21(0);
    m430->v21(1);
    m2b0.sub_0bb2e50(0);
    m3f0->v35();
}
}

namespace at_bb3500 {
struct C_bb3500;
struct C_bb3500_1;
struct C_bb3500_2;
struct C_bb3500_3;
struct C_bb3500 {
    void sub_0bb5a90(unsigned);
    void sub_0bb5c20(unsigned);
    void f_bb3500();
    char _0[0x410];
    C_bb3500_1* m410;
    char _418[0x8];
    C_bb3500_2* m420;
    char _428[0x8];
    C_bb3500_3* m430;
};
struct C_bb3500_1 {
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
struct C_bb3500_2 {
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
struct C_bb3500_3 {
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
void C_bb3500::f_bb3500() {
    sub_0bb5a90(0);
    m410->v21(1);
    m420->v21(0);
    m430->v21(1);
    sub_0bb5c20(1);
}
}

namespace at_bb3580 {
struct C_bb3580;
struct C_bb3580_1;
struct C_bb3580_2;
struct C_bb3580_3;
struct C_bb3580 {
    void sub_0bb5a90(unsigned);
    void f_bb3580();
    char _0[0x410];
    C_bb3580_1* m410;
    char _418[0x8];
    C_bb3580_2* m420;
    char _428[0x8];
    C_bb3580_3* m430;
};
struct C_bb3580_1 {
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
struct C_bb3580_2 {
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
struct C_bb3580_3 {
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
void C_bb3580::f_bb3580() {
    sub_0bb5a90(1);
    m410->v21(1);
    m420->v21(0);
    m430->v21(0);
}
}

namespace at_bb35e0 {
struct C_bb35e0_1;
struct C_bb35e0;
struct C_bb35e0_2;
struct C_bb35e0_3;
struct C_bb35e0_1 {
    void sub_0bb2e50(unsigned);
};
struct C_bb35e0 {
    void f_bb35e0();
    char _0[0x2b0];
    C_bb35e0_1 m2b0;
    char _2b1[0x12f];
    C_bb35e0_2* m3e0;
    char _3e8[0x8];
    C_bb35e0_3* m3f0;
    char _3f8[0x78];
    unsigned char m470;
};
struct C_bb35e0_2 {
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
struct C_bb35e0_3 {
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
void C_bb35e0::f_bb35e0() {
    m3e0->v42();
    if (m470 == 3 || m3f0->v23(0) >> 0 & 1) {
        m2b0.sub_0bb2e50(2);
        return;
    }
}
}

namespace at_bb3650 {
struct C_bb3650;
struct C_bb3650_1;
struct C_bb3650_2;
struct C_bb3650_3;
struct C_bb3650 {
    void sub_0bb5a90(unsigned);
    void sub_0bb5c20(unsigned);
    void f_bb3650();
    char _0[0x410];
    C_bb3650_1* m410;
    char _418[0x8];
    C_bb3650_2* m420;
    char _428[0x8];
    C_bb3650_3* m430;
};
struct C_bb3650_1 {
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
struct C_bb3650_2 {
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
struct C_bb3650_3 {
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
void C_bb3650::f_bb3650() {
    sub_0bb5a90(2);
    m410->v21(0);
    m420->v21(1);
    m430->v21(0);
    sub_0bb5c20(0);
}
}

namespace at_bb3e70 {
struct C_bb3e70;
struct C_bb3e70_1;
struct C_bb3e70_2;
struct C_bb3e70 {
    void f_bb3e70();
    char _0[0x440];
    void* m440;
    Owner* m448;
};
struct C_bb3e70_1 {
    void sub_0a668b0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_bb3e70_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16cb820;
void C_bb3e70::f_bb3e70() {
    C_bb3e70_1 fr10;
    C_bb3e70_2 fr0;
    fr0.m0 = &data_16cb820;
    fr0.m8 = 22;
    fr10.sub_0a668b0(this, &fr0);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m448;
    m440 = x8_4;
    m448 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_bb40d0 {
struct C_bb40d0_2;
struct C_bb40d0_0;
struct C_bb40d0_1;
struct C_bb40d0_2 {
};
struct C_bb40d0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    C_bb40d0_2 m8;
};
struct C_bb40d0_1 {
    void* m0;
    Owner* m8;
};
void sub_0bb0ee0(void*);
void* lib___atomic_fetch_add(void*) __asm__("__atomic_fetch_add");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned f_bb40d0(C_bb40d0_1* x0) {
    Owner* x0_1;
    C_bb40d0_0* x0_2;
    bool x20_2;
    C_bb40d0_0* x19_1;
    void* x8_1;
    void* x9_1;
    x0_1 = x0->m8;
    if (x0_1) {
        x0_2 = (C_bb40d0_0*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            x9_1 = x0->m0;
            x8_1 = &x19_1->m8;
            __atomic_fetch_add((unsigned long*)x8_1, 1, __ATOMIC_RELAXED);
            x20_2 = isAlive((const void*)x9_1);
            if (!__atomic_fetch_sub((unsigned long*)x8_1, 1, __ATOMIC_ACQ_REL)) {
                x19_1->v2();
                ((Owner*)x19_1)->__release_weak();
            }
        } else {
Lbb4150:;
            x20_2 = 0;
        }
    } else {
        x19_1 = nullptr;
        goto Lbb4150;
    }
    sub_0bb0ee0(x19_1);
    return x20_2;
}
}

namespace at_bb49d0 {
struct C_bb49d0_0;
struct C_bb49d0_1;
struct C_bb49d0_2;
struct C_bb49d0_3;
struct C_bb49d0_0 {
    char _0[0xe0];
    unsigned char me0;
};
struct C_bb49d0_1 {
    void* m0;
    Owner* m8;
};
struct C_bb49d0_2 {
    C_bb49d0_3* m0;
};
struct C_bb49d0_3 {
    char _0[0x80];
    C_bb49d0_0* m80;
};
void sub_0bb0ee0(void*);
void sub_0fb63e0(void*);
LOCAL void f_bb49d0(C_bb49d0_1* x0, C_bb49d0_2* x1) {
    Owner* x19_1;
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
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        C_bb49d0_0* x0_3 = x1->m0->m80;
        if (x0_3 && x0_3->me0 != 0) {
            [&]() INLINE noexcept { sub_0fb63e0(x0_3); }();
        }
    }
    sub_0bb0ee0(x19_1);
}
}

namespace at_bb5080 {
struct C_bb5080;
struct C_bb5080_1;
struct C_bb5080 {
    void f_bb5080();
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_bb5080_1 {
    void sub_0bb0ee0() noexcept;
};
void sub_0bb50e0();
LOCAL void C_bb5080::f_bb5080() {
    Owner* x0_1;
    C_bb5080_1* x0_2;
    C_bb5080_1* x19_1;
    x0_1 = m10;
    auto cw_ = [&]() INLINE {
        x19_1->sub_0bb0ee0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        x0_2 = (C_bb5080_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2 && m8) {
            cw.on = true;
            sub_0bb50e0();
            cw.on = false;
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_0bb0ee0();
}
}

namespace at_bb5450 {
struct C_bb5450;
struct C_bb5450_1;
struct C_bb5450_2;
struct C_bb5450_3;
struct C_bb5450 {
    void f_bb5450(void* x1, void* x2);
    C_bb5450_2* m0;
    Owner* m8;
};
struct C_bb5450_1 {
    void sub_0bb0ee0() noexcept;
};
struct C_bb5450_2 {
    char _0[0x440];
    C_bb5450_3* m440;
};
struct C_bb5450_3 {
    void sub_0131560(void*, void*);
};
LOCAL void C_bb5450::f_bb5450(void* x1, void* x2) {
    Owner* x0_1;
    C_bb5450_1* x19_1;
    C_bb5450_2* x8_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_bb5450_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_0bb0ee0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        cw.on = true;
        x8_1->m440->sub_0131560(x1, x2);
        cw.on = false;
    }
    x19_1->sub_0bb0ee0();
}
}

namespace at_bb55f0 {
struct C_bb55f0;
struct C_bb55f0_1;
struct C_bb55f0_2;
struct C_bb55f0 {
    unsigned long f_bb55f0(void* x1);
    C_bb55f0_1* m0;
    Owner* m8;
};
struct C_bb55f0_1 {
    unsigned long sub_0bb5680(void*);
};
struct C_bb55f0_2 {
    void sub_0bb0ee0() noexcept;
};
unsigned long C_bb55f0::f_bb55f0(void* x1) {
    Owner* x0_1;
    C_bb55f0_1* x0_3;
    unsigned long x0_4;
    C_bb55f0_2* x19_1;
    unsigned long x21_2;
    unsigned long x20_2;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_bb55f0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x19_1->sub_0bb0ee0();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->sub_0bb5680(x1);
        cw.on = false;
        x20_2 = x0_4 & 65280;
        x21_2 = x0_4 & 255;
    } else {
        x20_2 = 0;
        x21_2 = 3;
    }
    x19_1->sub_0bb0ee0();
    return x20_2 | x21_2;
}
}

namespace at_bb6970 {
struct C_bb6970_6;
struct C_bb6970_5;
struct C_bb6970_4;
struct C_bb6970;
struct C_bb6970_1;
struct C_bb6970_2;
struct C_bb6970_3;
struct C_bb6970_6 {
};
struct C_bb6970_5 {
};
struct C_bb6970_4 {
};
struct C_bb6970 {
    void sub_001da50();
    void f_bb6970();
    void* m0;
    char _8[0x2a8];
    void* m2b0;
    char _2b8[0x8];
    C_bb6970_4 m2c0;
    char _2c1[0x1f];
    C_bb6970_3* m2e0;
    char _2e8[0x188];
    void* m470;
    char _478[0x28];
    C_bb6970_5 m4a0;
    char _4a1[0x1f];
    C_bb6970_2* m4c0;
    char _4c8[0x28];
    Owner* m4f0;
    char _4f8[0x8];
    Owner* m500;
    char _508[0x8];
    Owner* m510;
    char _518[0x8];
    Owner* m520;
    char _528[0x8];
    Owner* m530;
    char _538[0x8];
    Owner* m540;
    char _548[0x8];
    Owner* m550;
    char _558[0x8];
    Owner* m560;
    char _568[0x8];
    Owner* m570;
    char _578[0x38];
    void* m5b0;
    char _5b8[0x48];
    C_bb6970_6 m600;
    char _601[0x1f];
    C_bb6970_1* m620;
};
struct C_bb6970_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_bb6970_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_bb6970_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b94ab0;
extern char data_1bb36b0;
extern char data_1c04020;
void C_bb6970::f_bb6970() {
    m0 = &data_1c04020;
    m5b0 = &data_1bb36b0;
    void* x8_5 = &m600;
    C_bb6970_1* x0_1p = m620;
    if ((void*)x8_5 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    Owner* x20_1 = m570;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m560;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m550;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m540;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m530;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m520;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m510;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m500;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m4f0;
    if (x20_9) {
        x20_9->__release_shared();
    }
    C_bb6970_2* x0_2p = m4c0;
    m470 = &data_1b94ab0;
    if ((void*)&m4a0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    C_bb6970_3* x0_3p = m2e0;
    m2b0 = &data_1b52ef0;
    if ((void*)&m2c0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    sub_001da50();
}
}

namespace at_bb7fa0 {
struct C_bb7fa0 {
    void sub_001de40();
    void f_bb7fa0();
    char _0[0x4f8];
    void* m4f8;
    Owner* m500;
    char _508[0x40];
    void* m548;
    Owner* m550;
    void* m558;
    Owner* m560;
    void* m568;
    Owner* m570;
};
void C_bb7fa0::f_bb7fa0() {
    Owner* x20_1 = m570;
    m568 = nullptr;
    m570 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m550;
    m548 = nullptr;
    m550 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m560;
    m558 = nullptr;
    m560 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m500;
    m4f8 = nullptr;
    m500 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_001de40();
}
}

namespace at_bb8fc0 {
struct C_bb8fc0 {
    virtual V4 v0(float, float, float, float);
    void f_bb8fc0();
    char _8[0x28];
    float m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m44;
    char _48[0x38];
    V4 m80;
};
void C_bb8fc0::f_bb8fc0() {
    float s0_2;
    float s0_1 = m30;
    float s1_1 = m38;
    if (!(s0_1 >= s1_1)) {
        s0_1 = s0_1 + m40;
        m30 = s0_1;
    }
    float s2_2 = s1_1 - m34;
    float s2_3 = (s2_2 > 0.0f ? s2_2 : -s2_2);
    if (!(s2_3 < 1.1920928955078125e-07f)) {
        if (s0_1 >= s1_1) {
            s0_2 = 1.0f;
        } else {
            s1_1 = m3c;
            s0_2 = s0_1 * s1_1;
        }
    } else {
        s0_2 = 0.0f;
    }
    m44 = s0_2;
    m80 = v0(s0_2, s1_1, s2_3, 1.1920928955078125e-07f);
}
}

namespace at_bbb370 {
struct C_bbb370;
struct C_bbb370_1;
struct C_bbb370_2;
struct C_bbb370_3;
struct C_bbb370 {
    void f_bbb370();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x43c];
    C_bbb370_1* m4e8;
    Owner* m4f0;
};
struct C_bbb370_1 {
    C_bbb370_3* m0;
};
struct C_bbb370_2 {
    void sub_0bbb450(unsigned);
    C_bbb370_1* m0;
    Owner* m8;
};
struct C_bbb370_3 {
    char _0[0xa8];
    void* ma8;
};
void C_bbb370::f_bbb370() {
    C_bbb370_1* x0_1;
    Owner* x19_1;
    void* x8_2;
    C_bbb370_1* x8_3;
    C_bbb370_2 fr0;
    x0_1 = m4e8;
    x8_2 = x0_1->m0->ma8;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 1);
    x8_3 = m4e8;
    x19_1 = m4f0;
    fr0.m0 = x8_3;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    fr0.sub_0bbb450(ma8);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_bbb450 {
struct C_bbb450;
struct C_bbb450_1;
struct C_bbb450_2;
struct C_bbb450_3;
struct C_bbb450_4;
struct C_bbb450 {
    void f_bbb450(unsigned p1);
    C_bbb450_1* m0;
    Owner* m8;
};
struct C_bbb450_1 {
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
    virtual unsigned v13(void*);
};
struct C_bbb450_2 {
    void sub_0829e50(void*, unsigned);
    C_bbb450_1* m0;
    Owner* m8;
};
struct C_bbb450_3 {
    unsigned char m0;
};
struct C_bbb450_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ff3c4;
extern char data_1b511c8;
extern C_bbb450_3 data_1cab3b0;
extern C_bbb450_4 data_1cab3b8;
void C_bbb450::f_bbb450(unsigned p1) {
    Owner* x19_2;
    C_bbb450_1* x21_1;
    C_bbb450_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
Lbbb480:;
    if (!x21_1) {
        goto Lbbb4f4;
    }
Lbbb484:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto Lbbb4f4;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto Lbbb4fc;
    }
n4:;
    x19_2->__add_shared();
    goto Lbbb4fc;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto Lbbb484;
    }
Lbbb4f4:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Lbbb4fc:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(&data_16ff3c4, p1);
    c4.on = false;
    }
    if (x19_2) {
        goto Lbbb540;
    }
Lbbb52c:;
    return;
Lbbb540:;
    x19_2->__release_shared();
    goto Lbbb52c;
}
}

namespace at_bbb5a0 {
struct C_bbb5a0;
struct C_bbb5a0_1;
struct C_bbb5a0_5;
struct C_bbb5a0_2;
struct C_bbb5a0_3;
struct C_bbb5a0_4;
struct C_bbb5a0 {
    void f_bbb5a0(C_bbb5a0_3* x1, void* x2, unsigned p3) noexcept;
    char _0[0x80];
    C_bbb5a0_2* m80;
    char _88[0x5de];
    unsigned char m666;
};
struct C_bbb5a0_1 {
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
struct C_bbb5a0_5 {
};
struct C_bbb5a0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bbb5a0_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_bbb5a0_3 {
    void sub_0bbc570(void*, void*, void*, unsigned, unsigned) noexcept;
};
struct C_bbb5a0_4 {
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
extern C_bbb5a0_4 data_17020f4;
extern char data_1cc6e10;
void C_bbb5a0::f_bbb5a0(C_bbb5a0_3* x1, void* x2, unsigned p3) noexcept {
    void* x2_1;
    C_bbb5a0_1 fr0;
    void* x10_1 = data_17020f4.m18;
    fr0.m10 = data_17020f4.m10;
    fr0.m18 = x10_1;
    void* x10_2 = data_17020f4.m8;
    fr0.m0 = data_17020f4.m0;
    fr0.m8 = x10_2;
    void* x10_3 = data_17020f4.m38;
    fr0.m30 = data_17020f4.m30;
    fr0.m38 = x10_3;
    void* x10_4 = data_17020f4.m28;
    fr0.m20 = data_17020f4.m20;
    fr0.m28 = x10_4;
    void* x10_5 = data_17020f4.m58;
    fr0.m50 = data_17020f4.m50;
    fr0.m58 = x10_5;
    void* x8_3 = data_17020f4.m48;
    fr0.m40 = data_17020f4.m40;
    fr0.m48 = x8_3;
    C_bbb5a0_2* x23_1 = m80;
    if (x23_1) {
        if (x23_1->me0 != 0) {
            x23_1->sub_0fb63e0();
        }
        x2_1 = &x23_1->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    x1->sub_0bbc570(&fr0, x2_1, x2, m666, p3 & 1);
}
}

namespace at_bbbf70 {
struct C_bbbf70;
struct C_bbbf70_1;
struct C_bbbf70_2;
struct C_bbbf70_3;
struct C_bbbf70_4;
struct C_bbbf70_5;
struct C_bbbf70 {
    bool f_bbbf70(void* x1, C_bbbf70_4* x2, C_bbbf70_5* x3);
    C_bbbf70_1* m0;
    unsigned char m8;
};
struct C_bbbf70_1 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_bbbf70_2 {
    void* m0;
    void* m8;
};
struct C_bbbf70_3 {
    V4 m0;
};
struct C_bbbf70_4 {
    V4 m0;
};
struct C_bbbf70_5 {
    V4 m0;
};
unsigned sub_0bbbc80(unsigned, void*, void*, void*, unsigned, V4);
bool C_bbbf70::f_bbbf70(void* x1, C_bbbf70_4* x2, C_bbbf70_5* x3) {
    V4 q0_12;
    V4 q0_16;
    V4 q0_3;
    V4 q0_8;
    V4 q1_1;
    V4 q1_2;
    V4 q1_3;
    V4 q1_4;
    bool x0_8;
    C_bbbf70_1* x23_1;
    unsigned x4_1;
    unsigned x4_2;
    unsigned x4_3;
    unsigned x4_4;
    void* x8_3;
    C_bbbf70_2 fr10;
    C_bbbf70_3 fr0;
    x23_1 = m0;
    x8_3 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    fr10.m0 = *(void**)&nn::util::Vector3f::ConstantZero;
    fr10.m8 = x8_3;
    q1_1 = vMake(0.375f, 0.0f, 0.375f, 0.0f);
    fr0.m0 = vAdd(x2->m0, q1_1);
    q0_3 = x3->m0;
    x4_1 = m8;
    if (sub_0bbbc80(x23_1->ma8, &fr10, x1, &fr0, x4_1, vAdd(q0_3, q1_1)) >> 0 & 1) {
        q1_2 = vMake(0.375f, 0.0f, -0.375f, 0.0f);
        fr0.m0 = vAdd(x2->m0, q1_2);
        q0_8 = vAdd(x3->m0, q1_2);
        x4_2 = m8;
        if (sub_0bbbc80(x23_1->ma8, &fr10, x1, &fr0, x4_2, q0_8) >> 0 & 1) {
            q1_3 = vMake(-0.375f, 0.0f, -0.375f, 0.0f);
            fr0.m0 = vAdd(x2->m0, q1_3);
            q0_12 = vAdd(x3->m0, q1_3);
            x4_3 = m8;
            if (sub_0bbbc80(x23_1->ma8, &fr10, x1, &fr0, x4_3, q0_12) >> 0 & 1) {
                q1_4 = vMake(-0.375f, 0.0f, 0.375f, 0.0f);
                fr0.m0 = vAdd(x2->m0, q1_4);
                q0_16 = vAdd(x3->m0, q1_4);
                x4_4 = m8;
                x0_8 = ((bool (*)(unsigned, unsigned long, unsigned long, unsigned long, unsigned, V4))sub_0bbbc80)(x23_1->ma8, (unsigned long)&fr10, (unsigned long)x1, (unsigned long)&fr0, x4_4, q0_16);
            } else {
Lbbc08c:;
                x0_8 = 0;
            }
        } else {
            goto Lbbc08c;
        }
    } else {
        goto Lbbc08c;
    }
    return x0_8;
}
}

namespace at_bbdd30 {
struct C_bbdd30;
struct C_bbdd30_1;
struct C_bbdd30_5;
struct C_bbdd30_2;
struct C_bbdd30_3;
struct C_bbdd30_4;
struct C_bbdd30 {
    void f_bbdd30(C_bbdd30_3* x1, void* x2) noexcept;
    char _0[0x80];
    C_bbdd30_2* m80;
    char _88[0x5de];
    unsigned char m666;
};
struct C_bbdd30_1 {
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
struct C_bbdd30_5 {
};
struct C_bbdd30_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bbdd30_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_bbdd30_3 {
    void sub_0bbc570(void*, void*, void*, unsigned, unsigned) noexcept;
};
struct C_bbdd30_4 {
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
extern C_bbdd30_4 data_17020f4;
extern char data_1cc6e10;
void C_bbdd30::f_bbdd30(C_bbdd30_3* x1, void* x2) noexcept {
    void* x2_1;
    C_bbdd30_1 fr0;
    void* x10_1 = data_17020f4.m18;
    fr0.m10 = data_17020f4.m10;
    fr0.m18 = x10_1;
    void* x10_2 = data_17020f4.m8;
    fr0.m0 = data_17020f4.m0;
    fr0.m8 = x10_2;
    void* x10_3 = data_17020f4.m38;
    fr0.m30 = data_17020f4.m30;
    fr0.m38 = x10_3;
    void* x10_4 = data_17020f4.m28;
    fr0.m20 = data_17020f4.m20;
    fr0.m28 = x10_4;
    void* x10_5 = data_17020f4.m58;
    fr0.m50 = data_17020f4.m50;
    fr0.m58 = x10_5;
    void* x8_3 = data_17020f4.m48;
    fr0.m40 = data_17020f4.m40;
    fr0.m48 = x8_3;
    C_bbdd30_2* x22_1 = m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            x22_1->sub_0fb63e0();
        }
        x2_1 = &x22_1->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    x1->sub_0bbc570(&fr0, x2_1, x2, m666, 1);
}
}

namespace at_bbe6a0 {
struct C_bbe6a0;
struct C_bbe6a0_1;
struct C_bbe6a0_2;
struct C_bbe6a0_6;
struct C_bbe6a0_3;
struct C_bbe6a0_4;
struct C_bbe6a0_5;
struct C_bbe6a0 {
    void f_bbe6a0(C_bbe6a0_5* x1);
    C_bbe6a0_3* m0;
};
struct C_bbe6a0_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_bbe6a0_2 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_bbe6a0_6 {
    void sub_0bb87f0(unsigned);
};
struct C_bbe6a0_3 {
    char _0[0x2b0];
    C_bbe6a0_6 m2b0;
    char _2b1[0x237];
    C_bbe6a0_4* m4e8;
    Owner* m4f0;
};
struct C_bbe6a0_4 {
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
    virtual void v18(void*);
};
struct C_bbe6a0_5 {
    C_bbe6a0_2* m0;
    Owner* m8;
};
void C_bbe6a0::f_bbe6a0(C_bbe6a0_5* x1) {
    C_bbe6a0_1 fr0;
    C_bbe6a0_2* x8_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_bbe6a0_3* x21_1 = m0;
    C_bbe6a0_4* x0_1 = x21_1->m4e8;
    Owner* x20_1 = x21_1->m4f0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x0_1) {
        unsigned long x8_2 = x8_1->ma8;
        fr0.m0 = 0x818634d3;
        fr0.m4 = (unsigned)x8_2;
        fr0.m8 = nullptr;
        x0_1->v18(&fr0);
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x21_1->m2b0.sub_0bb87f0(2);
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_bbe840 {
struct C_bbe840;
struct C_bbe840_1;
struct C_bbe840_2;
struct C_bbe840_4;
struct C_bbe840_3;
struct C_bbe840 {
    void f_bbe840(C_bbe840_2* x1);
    C_bbe840_3* m0;
};
struct C_bbe840_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_bbe840_2 {
    void* m0;
    C_bbe840_1* m8;
};
struct C_bbe840_4 {
    void sub_0bb87f0(unsigned);
};
struct C_bbe840_3 {
    char _0[0x2b0];
    C_bbe840_4 m2b0;
};
void C_bbe840::f_bbe840(C_bbe840_2* x1) {
    C_bbe840_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    m0->m2b0.sub_0bb87f0(5);
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_bbea60 {
struct C_bbea60;
struct C_bbea60_1;
struct C_bbea60_2;
struct C_bbea60_4;
struct C_bbea60_3;
struct C_bbea60 {
    void f_bbea60(C_bbea60_2* x1);
    C_bbea60_3* m0;
};
struct C_bbea60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_bbea60_2 {
    void* m0;
    C_bbea60_1* m8;
};
struct C_bbea60_4 {
    void sub_0bb87f0(unsigned);
};
struct C_bbea60_3 {
    char _0[0x2b0];
    C_bbea60_4 m2b0;
};
void C_bbea60::f_bbea60(C_bbea60_2* x1) {
    C_bbea60_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    m0->m2b0.sub_0bb87f0(1);
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_bbf030 {
struct C_bbf030;
struct C_bbf030_3;
struct C_bbf030_1;
struct C_bbf030_2;
struct C_bbf030 {
    void sub_0bbb370();
    void sub_0bbe4e0(unsigned);
    void sub_0bbf250(void*);
    void f_bbf030(C_bbf030_1* x1, unsigned p2);
    char _0[0x2bd];
    unsigned char m2bd;
    char _2be[0x1a2];
    unsigned char m460;
    char _461[0x123];
    float m584;
    char _588[0xdc];
    unsigned char m664;
};
struct C_bbf030_3 {
};
struct C_bbf030_1 {
    C_bbf030_2* m0;
    char _8[0x8];
    C_bbf030_3 m10;
    char _11[0x37];
    void* m48;
};
struct C_bbf030_2 {
    unsigned sub_0bbf140(void*, unsigned);
};
void sub_0bbf140();
void C_bbf030::f_bbf030(C_bbf030_1* x1, unsigned p2) {
    unsigned long x2;
    bool x21_1;
    unsigned x8_6;
    x2 = p2;
    if (m460 == 255) {
        goto Lbbf05c;
    }
Lbbf04c:;
    return;
Lbbf05c:;
    switch (m2bd) {
    case 2: goto n4;
    case 3: case 4: case 5: goto n2;
    default: goto Lbbf04c;
    }
n2:;
    if (!(x1->m0->sub_0bbf140(x1->m48, (unsigned)x2 & 1) >> 0 & 1)) {
        goto Lbbf0f0;
    }
n3:;
    sub_0bbb370();
    sub_0bbe4e0(0);
    m664 = 2;
    m460 = 0;
    goto Lbbf04c;
n4:;
    x21_1 = ((bool (*)(unsigned long, unsigned long, unsigned))sub_0bbf140)((unsigned long)x1->m0, (unsigned long)x1->m48, (unsigned)x2 & 1);
    sub_0bbb370();
    sub_0bbe4e0(0);
    m664 = 2;
    if (!x21_1) {
        goto Lbbf128;
    }
n5:;
    m460 = 0;
    goto Lbbf04c;
Lbbf0f0:;
    if (m584 > 0.0f) {
        goto Lbbf04c;
    }
n6:;
    sub_0bbf250(&x1->m10);
    sub_0bbe4e0(0);
    m664 = 2;
    x8_6 = 4;
Lbbf120:;
    m460 = x8_6;
    goto Lbbf04c;
Lbbf128:;
    sub_0bbf250(&x1->m10);
    x8_6 = 3;
    goto Lbbf120;
}
}

}
// family 0x0bb0030 _ZN3per9at_bb00308f_bb0030EPNS0_10C_bb0030_0EPNS0_10C_bb0030_1E
// family 0x0bb1300 _ZN3per9at_bb13008C_bb13008f_bb1300Ev
// family 0x0bb2dd0 _ZN3per9at_bb2dd08C_bb2dd08f_bb2dd0Ev
// family 0x0bb3500 _ZN3per9at_bb35008C_bb35008f_bb3500Ev
// family 0x0bb3580 _ZN3per9at_bb35808C_bb35808f_bb3580Ev
// family 0x0bb35e0 _ZN3per9at_bb35e08C_bb35e08f_bb35e0Ev
// family 0x0bb3650 _ZN3per9at_bb36508C_bb36508f_bb3650Ev
// family 0x0bb3e70 _ZN3per9at_bb3e708C_bb3e708f_bb3e70Ev
// family 0x0bb40d0 _ZN3per9at_bb40d08f_bb40d0EPNS0_10C_bb40d0_1E
// family 0x0bb49d0 _ZN3per9at_bb49d08f_bb49d0EPNS0_10C_bb49d0_1EPNS0_10C_bb49d0_2E
// family 0x0bb5080 _ZN3per9at_bb50808C_bb50808f_bb5080Ev
// family 0x0bb5450 _ZN3per9at_bb54508C_bb54508f_bb5450EPvS2_
// family 0x0bb55f0 _ZN3per9at_bb55f08C_bb55f08f_bb55f0EPv
// family 0x0bb6970 _ZN3per9at_bb69708C_bb69708f_bb6970Ev
// family 0x0bb7fa0 _ZN3per9at_bb7fa08C_bb7fa08f_bb7fa0Ev
// family 0x0bb8fc0 _ZN3per9at_bb8fc08C_bb8fc08f_bb8fc0Ev
// family 0x0bbb370 _ZN3per9at_bbb3708C_bbb3708f_bbb370Ev
// family 0x0bbb450 _ZN3per9at_bbb4508C_bbb4508f_bbb450Ej
// family 0x0bbb5a0 _ZN3per9at_bbb5a08C_bbb5a08f_bbb5a0EPNS0_10C_bbb5a0_3EPvj
// family 0x0bbbf70 _ZN3per9at_bbbf708C_bbbf708f_bbbf70EPvPNS0_10C_bbbf70_4EPNS0_10C_bbbf70_5E
// family 0x0bbdd30 _ZN3per9at_bbdd308C_bbdd308f_bbdd30EPNS0_10C_bbdd30_3EPv
// family 0x0bbe6a0 _ZN3per9at_bbe6a08C_bbe6a08f_bbe6a0EPNS0_10C_bbe6a0_5E
// family 0x0bbe840 _ZN3per9at_bbe8408C_bbe8408f_bbe840EPNS0_10C_bbe840_2E
// family 0x0bbea60 _ZN3per9at_bbea608C_bbea608f_bbea60EPNS0_10C_bbea60_2E
// family 0x0bbf030 _ZN3per9at_bbf0308C_bbf0308f_bbf030EPNS0_10C_bbf030_1Ej
