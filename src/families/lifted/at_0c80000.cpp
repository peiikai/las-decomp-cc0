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
#include "actor/length.h"

namespace per {
namespace at_c80700 {
struct C_c80700 {
    void sub_0946ae0();
    void f_c80700();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
    char _300[0x38];
    void* m338;
    Owner* m340;
};
void C_c80700::f_c80700() {
    Owner* x20_1 = m340;
    m338 = nullptr;
    m340 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_c81ea0 {
struct C_c81ea0;
struct C_c81ea0_1;
struct C_c81ea0_2;
struct C_c81ea0 {
    void sub_0957d80();
    void f_c81ea0();
};
struct C_c81ea0_1 {
    void sub_0c81f70(void*);
    C_c81ea0_2* m0;
    Owner* m8;
};
struct C_c81ea0_2 {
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
};
void C_c81ea0::f_c81ea0() {
    Owner* x19_2;
    C_c81ea0_1 fr0;
    sub_0957d80();
    fr0.sub_0c81f70(this);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.m0->v38();
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c84d80 {
struct C_c84d80_0;
struct C_c84d80_1;
struct C_c84d80_2;
struct C_c84d80_3;
struct C_c84d80_4;
struct C_c84d80_5;
struct C_c84d80_6;
struct C_c84d80_7;
struct C_c84d80_8;
struct C_c84d80_9;
struct C_c84d80_10;
struct C_c84d80_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c84d80_1 {
    bool sub_10cd8e0(void*, void*, void*, void*, float);
};
struct C_c84d80_2 {
    C_c84d80_1* m0;
};
struct C_c84d80_3 {
    V4 m0;
};
struct C_c84d80_4 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_c84d80_5 {
    V4 m0;
};
struct C_c84d80_6 {
    V4 m0;
};
struct C_c84d80_7 {
    unsigned char m0;
};
struct C_c84d80_8 {
    unsigned m0;
};
struct C_c84d80_9 {
    void* m0;
};
struct C_c84d80_10 {
    Owner* m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_c84d80_7 data_1cb9ab0;
extern C_c84d80_8 data_1cb9ab8;
extern __attribute__((aligned(8))) C_c84d80_9 data_1ccf6b0;
extern __attribute__((aligned(8))) C_c84d80_10 data_1ccf6b8;
extern C_c84d80_2 data_1ccf6c8;
bool f_c84d80(void* x0, C_c84d80_5* x1, C_c84d80_6* x2) {
    V4 q1_2;
    Owner* x0_1;
    C_c84d80_0* x0_2;
    C_c84d80_1* x0_3;
    bool x0_4;
    C_c84d80_2* x23_1;
    void* x8_3;
    C_c84d80_3 fr10;
    C_c84d80_4 fr0;
    x0_1 = data_1ccf6b8.m0;
    if (x0_1) {
        x0_2 = (C_c84d80_0*)x0_1->lock();
        if (x0_2) {
            x8_3 = data_1ccf6b0.m0;
            x23_1 = (C_c84d80_2*)(!x8_3 ? (char*)&data_1ccf6c8 : (char*)((char*)x8_3 + 56));
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                if (x23_1->m0) {
Lc84df8:;
                    if (!((unsigned long)__atomic_load_n(&data_1cb9ab0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb9ab0) != 0) {
                        data_1cb9ab8.m0 = 0x810200c2;
                        __cxa_guard_release(&data_1cb9ab0);
                    }
                    x0_3 = x23_1->m0;
                    fr0.m0 = data_1cb9ab8.m0;
                    fr0.m4 = 0;
                    fr0.m8 = 0;
                    fr0.mc = 0;
                    q1_2 = vSub(x2->m0, x1->m0);
                    fr10.m0 = vUnit(q1_2);
                    if (vGet(vDot(q1_2, q1_2), 0) != 0.0f) {
                        x0_4 = x0_3->sub_10cd8e0(x0, x1, &fr10, &fr0, vGet(vSqrt(vDots(q1_2, q1_2)), 0));
                    } else {
Lc84ed0:;
                        x0_4 = 0;
                    }
                } else {
                    goto Lc84ed0;
                }
            } else {
                x0_2->v2();
                ((Owner*)x0_2)->__release_weak();
                if (!x23_1->m0) {
                    goto Lc84ed0;
                }
                goto Lc84df8;
            }
        } else {
Lc84ed8:;
            x23_1 = &data_1ccf6c8;
            if (!x23_1->m0) {
                goto Lc84ed0;
            }
            goto Lc84df8;
        }
    } else {
        goto Lc84ed8;
    }
    return x0_4;
}
}

namespace at_c859f0 {
struct C_c859f0;
struct C_c859f0_1;
struct C_c859f0_2;
struct C_c859f0_3;
struct C_c859f0_4;
struct C_c859f0 {
    void f_c859f0(C_c859f0_3* x1, C_c859f0_4* x2);
    void* m0;
    Owner* m8;
};
struct C_c859f0_1 {
    void sub_0c7e5f0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_c859f0_2 {
    char _0[0x8];
    void* m8;
};
struct C_c859f0_3 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x3f8];
    void* m410;
    C_c859f0_2* m418;
};
struct C_c859f0_4 {
    void* m0;
    C_c859f0_2* m8;
};
void C_c859f0::f_c859f0(C_c859f0_3* x1, C_c859f0_4* x2) {
    C_c859f0_1 fr0;
    C_c859f0_2* x0_1 = x1->m418;
    if (!x0_1 || (unsigned long)x0_1->m8 == 0xfffffffffffffffful) {
        void* x9_1 = x2->m0;
        C_c859f0_2* x8_2 = x2->m8;
        if (x8_2) {
            ((Owner*)x8_2)->__add_weak();
            x0_1 = x1->m418;
        }
        x1->m410 = x9_1;
        x1->m418 = x8_2;
        if (x0_1) {
            ((Owner*)x0_1)->__release_weak();
        }
        fr0.sub_0c7e5f0(x1->m8, x1->m10);
        Owner* x20_2 = fr0.m8;
        m0 = fr0.m0;
        m8 = x20_2;
        if (x20_2) {
            x20_2->__add_weak();
            x20_2->__release_shared();
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

namespace at_c86320 {
struct C_c86320 {
    void sub_0c7d270();
    void f_c86320();
    char _0[0x468];
    void* m468;
    Owner* m470;
};
void C_c86320::f_c86320() {
    Owner* x20_1 = m470;
    m468 = nullptr;
    m470 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0c7d270();
}
}

namespace at_c88080 {
struct Own;
struct C_c88080;
struct C_c88080_2;
struct C_c88080_1;
struct C_c88080 {
    void f_c88080();
    char _0[0x468];
    C_c88080_1* m468;
    Owner* m470;
};
struct C_c88080_2 {
    void sub_0368b30(unsigned);
};
struct C_c88080_1 {
    char _0[0xff0];
    C_c88080_2 mff0;
};
void C_c88080::f_c88080() {
    C_c88080_1* x8_1 = m468;
    Owner* x20_1 = m470;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        m468->mff0.sub_0368b30(3);
        m468 = nullptr;
        Owner* x20_2 = m470;
        m470 = nullptr;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
}
}

namespace at_c895d0 {
struct C_c895d0_0;
struct C_c895d0_1;
struct C_c895d0_2;
struct C_c895d0_3;
struct C_c895d0_0 {
    void* m0;
    unsigned long m8;
};
struct C_c895d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c895d0_2 {
    char _0[0x58];
    void* m58;
};
struct C_c895d0_3 {
    char _0[0x305];
    unsigned char m305;
    char _306[0x12];
    C_c895d0_2* m318;
};
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
extern char data_16c0f14;
extern char data_16dc7b9;
void f_c895d0(C_c895d0_3* x0) {
    C_c895d0_0 fr10;
    C_c895d0_1 fr0;
    x0->m305 = 1;
    C_c895d0_2* x19_1 = x0->m318;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    void* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        sub_10d4ee0(x0_1, &fr10, &fr0);
        void* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        sub_10d4410(x0_2, &fr10, &fr0);
    }
}
}

namespace at_c89f50 {
struct C_c89f50_2;
struct C_c89f50;
struct C_c89f50_1;
struct C_c89f50_3;
struct C_c89f50_2 {
    unsigned long sub_0c89f80(unsigned, void*);
};
struct C_c89f50 {
    unsigned long f_c89f50(C_c89f50_1* x1);
    char _0[0x8];
    C_c89f50_2 m8;
};
struct C_c89f50_1 {
    char _0[0x40];
    C_c89f50_3* m40;
    void* m48;
};
struct C_c89f50_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned long C_c89f50::f_c89f50(C_c89f50_1* x1) {
    return m8.sub_0c89f80(x1->m40->md, x1->m48) & 65535;
}
}

namespace at_c8de70 {
struct C_c8de70_2;
struct C_c8de70;
struct C_c8de70_1;
struct C_c8de70_2 {
    void sub_0c8def0();
};
struct C_c8de70 {
    void f_c8de70();
    char _0[0x2b0];
    C_c8de70_2 m2b0;
    char _2b1[0x200];
    unsigned char m4b1;
    char _4b2[0x22];
    float m4d4;
    unsigned char m4d8;
    char _4d9[0x3];
    float m4dc;
    unsigned char m4e0;
};
struct C_c8de70_1 {
    float m0;
};
extern C_c8de70_1 data_1cc6e88;
void C_c8de70::f_c8de70() {
    m2b0.sub_0c8def0();
    if (m4d8 != 0) {
        float s0_2 = m4d4 - data_1cc6e88.m0;
        m4d4 = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
    if (m4e0 != 0) {
        float s0_5 = m4dc - data_1cc6e88.m0;
        m4dc = (s0_5 < 0.0f ? 0.0f : s0_5);
    }
    m4b1 = 0;
}
}

namespace at_c8e460 {
struct C_c8e460_2;
struct C_c8e460;
struct C_c8e460_1;
struct C_c8e460_3;
struct C_c8e460_2 {
    void sub_0c8d8f0(unsigned);
};
struct C_c8e460 {
    void sub_0c8f8d0(void*);
    void sub_0c8f9c0();
    void f_c8e460();
    char _0[0x2b0];
    C_c8e460_2 m2b0;
    char _2b1[0x14f];
    C_c8e460_3* m400;
    char _408[0x7c];
    float m484;
};
struct C_c8e460_1 {
    void* m0;
    unsigned long m8;
};
struct C_c8e460_3 {
    char _0[0x288];
    unsigned char m288;
};
extern char data_16d27e5;
void C_c8e460::f_c8e460() {
    C_c8e460_1 fr0;
    sub_0c8f9c0();
    if (!(m484 >= 0.0f) && m400->m288 != 0) {
        fr0.m0 = &data_16d27e5;
        fr0.m8 = 5;
        sub_0c8f8d0(&fr0);
        m2b0.sub_0c8d8f0(1);
    }
}
}

namespace at_c8e700 {
struct C_c8e700;
struct C_c8e700_1;
struct C_c8e700_2;
struct C_c8e700_3;
struct C_c8e700 {
    void sub_0c8f8d0(void*);
    void f_c8e700();
    char _0[0x410];
    C_c8e700_2* m410;
    char _418[0x8];
    C_c8e700_3* m420;
};
struct C_c8e700_1 {
    void* m0;
    unsigned long m8;
};
struct C_c8e700_2 {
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
struct C_c8e700_3 {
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
extern char data_16dc7a6;
void C_c8e700::f_c8e700() {
    C_c8e700_1 fr0;
    m410->v21(0);
    m420->v21(0);
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    sub_0c8f8d0(&fr0);
}
}

namespace at_c8e810 {
struct C_c8e810;
struct C_c8e810_1;
struct C_c8e810_2;
struct C_c8e810 {
    void f_c8e810();
    char _0[0x430];
    void* m430;
    Owner* m438;
};
struct C_c8e810_1 {
    void sub_0a668b0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_c8e810_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c9ec9;
void C_c8e810::f_c8e810() {
    C_c8e810_1 fr10;
    C_c8e810_2 fr0;
    fr0.m0 = &data_16c9ec9;
    fr0.m8 = 26;
    fr10.sub_0a668b0(this, &fr0);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m438;
    m430 = x8_4;
    m438 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c8ea40 {
struct C_c8ea40;
struct C_c8ea40_1;
struct C_c8ea40_2;
struct C_c8ea40_3;
struct C_c8ea40 {
    void f_c8ea40(void* x1, void* x2);
    C_c8ea40_2* m0;
    Owner* m8;
};
struct C_c8ea40_1 {
    void sub_06d68b0() noexcept;
};
struct C_c8ea40_2 {
    char _0[0x430];
    C_c8ea40_3* m430;
};
struct C_c8ea40_3 {
    void sub_0131560(void*, void*);
};
LOCAL void C_c8ea40::f_c8ea40(void* x1, void* x2) {
    Owner* x0_1;
    C_c8ea40_1* x19_1;
    C_c8ea40_2* x8_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_c8ea40_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_06d68b0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        cw.on = true;
        x8_1->m430->sub_0131560(x1, x2);
        cw.on = false;
    }
    x19_1->sub_06d68b0();
}
}

namespace at_c8ebc0 {
struct C_c8ebc0;
struct C_c8ebc0_1;
struct C_c8ebc0_2;
struct C_c8ebc0_3;
struct C_c8ebc0 {
    unsigned long f_c8ebc0(void* x1, C_c8ebc0_2* x2);
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_c8ebc0_1 {
    void sub_06d68b0();
};
struct C_c8ebc0_2 {
    char _0[0x20];
    C_c8ebc0_3* m20;
    void* m28;
};
struct C_c8ebc0_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned long sub_00b3d40(unsigned, void*);
unsigned long C_c8ebc0::f_c8ebc0(void* x1, C_c8ebc0_2* x2) {
    Owner* x0_1;
    C_c8ebc0_1* x0_2;
    unsigned long x0_4;
    C_c8ebc0_1* x19_1;
    unsigned long x20_2;
    unsigned long x21_2;
    x0_1 = m10;
    if (!x0_1) {
        goto Lc8ec0c;
    }
n1:;
    x0_2 = (C_c8ebc0_1*)x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2 || !m8) {
        goto Lc8ec10;
    }
n3:;
    x0_4 = sub_00b3d40(x2->m20->md, x2->m28);
    x20_2 = x0_4 & 65280;
    x21_2 = x0_4 & 255;
    goto Lc8ec18;
Lc8ec0c:;
    x19_1 = nullptr;
Lc8ec10:;
    x20_2 = 0;
    x21_2 = 3;
Lc8ec18:;
    x19_1->sub_06d68b0();
    return x21_2 | x20_2;
}
}

namespace at_c8efb0 {
struct C_c8efb0_0;
struct C_c8efb0_1;
struct C_c8efb0_2;
struct C_c8efb0_0 {
    char _0[0x430];
    C_c8efb0_2* m430;
};
struct C_c8efb0_1 {
    C_c8efb0_0* m0;
    Owner* m8;
};
struct C_c8efb0_2 {
    char _0[0xdb];
    unsigned char mdb;
};
void sub_06d68b0(void*);
unsigned f_c8efb0(C_c8efb0_1* x0) {
    Owner* x19_1;
    C_c8efb0_0* x20_2;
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
        x20_3 = x20_2->m430->mdb == 0;
    }
    sub_06d68b0(x19_1);
    return x20_3;
}
}

namespace at_c8f330 {
struct C_c8f330 {
    void f_c8f330(V4 q0);
    char _0[0x2bd];
    unsigned char m2bd;
    char _2be[0x1b2];
    V4 m470;
    char _480[0x40];
    V4 m4c0;
    unsigned m4d0;
};
void C_c8f330::f_c8f330(V4 q0) {
    if (m2bd == 1) {
        V4 q1_1 = m470;
        V4 q2_3 = vDot(q1_1, q0);
        if (!(vGet(q2_3, 0) >= 0.0f)) {
            m4c0 = vUnit(vAdd(m4c0, vUnit(vMix(vSub(q1_1, vMul(q0, vDup(vOne(vGet(q2_3, 0) + vGet(q2_3, 0)), 0))), vOne(0.0f), 0, 4, 2, 3))));
            m4d0 = m4d0 + 1;
        }
    }
}
}

namespace at_c8f570 {
struct C_c8f570;
struct C_c8f570_1;
struct C_c8f570_2;
struct C_c8f570_3;
struct C_c8f570 {
    void f_c8f570(C_c8f570_3* x1, unsigned p2);
    C_c8f570_1* m0;
    Owner* m8;
};
struct C_c8f570_1 {
    void sub_0c8f5f0(void*, unsigned);
};
struct C_c8f570_2 {
    void sub_06d68b0() noexcept;
};
struct C_c8f570_3 {
    char _0[0x48];
    void* m48;
};
LOCAL void C_c8f570::f_c8f570(C_c8f570_3* x1, unsigned p2) {
    Owner* x0_1;
    C_c8f570_1* x0_3;
    C_c8f570_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_c8f570_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_06d68b0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0c8f5f0(x1->m48, p2 & 1);
        cw.on = false;
    }
    x19_1->sub_06d68b0();
}
}

namespace at_c8f8d0 {
struct C_c8f8d0;
struct C_c8f8d0_1;
struct C_c8f8d0_2;
struct C_c8f8d0_3;
struct C_c8f8d0 {
    void f_c8f8d0(void* x1);
    char _0[0x440];
    C_c8f8d0_2* m440;
    void* m448;
};
struct C_c8f8d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c8f8d0_2 {
    char _0[0x58];
    C_c8f8d0_3* m58;
};
struct C_c8f8d0_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_c8f8d0::f_c8f8d0(void* x1) {
    C_c8f8d0_1 fr0;
    C_c8f8d0_2* x8_1 = m440;
    void* x21_1 = m448;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        C_c8f8d0_2* x20_2 = m440;
        C_c8f8d0_3* x0_1 = x20_2->m58;
        if (x0_1) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x1);
            C_c8f8d0_3* x0_2 = x20_2->m58;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_2->sub_10d4410(&fr0, x1);
        }
    }
}
}

}
// family 0x0c80700 _ZN3per9at_c807008C_c807008f_c80700Ev
// family 0x0c81ea0 _ZN3per9at_c81ea08C_c81ea08f_c81ea0Ev
// family 0x0c84d80 _ZN3per9at_c84d808f_c84d80EPvPNS0_10C_c84d80_5EPNS0_10C_c84d80_6E
// family 0x0c859f0 _ZN3per9at_c859f08C_c859f08f_c859f0EPNS0_10C_c859f0_3EPNS0_10C_c859f0_4E
// family 0x0c86320 _ZN3per9at_c863208C_c863208f_c86320Ev
// family 0x0c88080 _ZN3per9at_c880808C_c880808f_c88080Ev
// family 0x0c895d0 _ZN3per9at_c895d08f_c895d0EPNS0_10C_c895d0_3E
// family 0x0c89f50 _ZN3per9at_c89f508C_c89f508f_c89f50EPNS0_10C_c89f50_1E
// family 0x0c8de70 _ZN3per9at_c8de708C_c8de708f_c8de70Ev
// family 0x0c8e460 _ZN3per9at_c8e4608C_c8e4608f_c8e460Ev
// family 0x0c8e700 _ZN3per9at_c8e7008C_c8e7008f_c8e700Ev
// family 0x0c8e810 _ZN3per9at_c8e8108C_c8e8108f_c8e810Ev
// family 0x0c8ea40 _ZN3per9at_c8ea408C_c8ea408f_c8ea40EPvS2_
// family 0x0c8ebc0 _ZN3per9at_c8ebc08C_c8ebc08f_c8ebc0EPvPNS0_10C_c8ebc0_2E
// family 0x0c8efb0 _ZN3per9at_c8efb08f_c8efb0EPNS0_10C_c8efb0_1E
// family 0x0c8f330 _ZN3per9at_c8f3308C_c8f3308f_c8f330EDv4_f
// family 0x0c8f570 _ZN3per9at_c8f5708C_c8f5708f_c8f570EPNS0_10C_c8f570_3Ej
// family 0x0c8f8d0 _ZN3per9at_c8f8d08C_c8f8d08f_c8f8d0EPv
