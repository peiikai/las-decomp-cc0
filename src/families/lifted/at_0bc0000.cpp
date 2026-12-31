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
#include "actor/holds.h"

namespace per {
namespace at_bc1d80 {
struct C_bc1d80 {
    void sub_001de40();
    void f_bc1d80();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
};
void C_bc1d80::f_bc1d80() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_bc2fa0 {
struct C_bc2fa0;
struct C_bc2fa0_1;
struct C_bc2fa0_2;
struct C_bc2fa0_3;
struct C_bc2fa0 {
    unsigned long f_bc2fa0(C_bc2fa0_2* x1);
    char _0[0x250];
    C_bc2fa0_3* m250;
    char _258[0x70];
    void* m2c8;
    Owner* m2d0;
};
struct C_bc2fa0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_bc2fa0_2 {
    void* m0;
    Owner* m8;
};
struct C_bc2fa0_3 {
    unsigned long sub_0023490(void*);
};
unsigned long C_bc2fa0::f_bc2fa0(C_bc2fa0_2* x1) {
    Owner* x0_1;
    C_bc2fa0_1* x0_2;
    Owner* x0_6;
    void* x22_1;
    Owner* x8_4;
    void* x9_2;
    x0_1 = m2d0;
    if (!x0_1) {
        goto Lbc3020;
    }
n1:;
    x0_2 = (C_bc2fa0_1*)x0_1->lock();
    if (!x0_2) {
        goto Lbc3020;
    }
n2:;
    x22_1 = m2c8;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lbc3004;
    }
n3:;
    if (!x22_1) {
        goto Lbc3020;
    }
Lbc2fec:;
    return m250->sub_0023490(nullptr);
Lbc3004:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x22_1) {
        goto Lbc2fec;
    }
Lbc3020:;
    x9_2 = x1->m0;
    x8_4 = x1->m8;
    if (!x8_4) {
        goto Lbc303c;
    }
n6:;
    x8_4->__add_weak();
Lbc303c:;
    x0_6 = m2d0;
    m2c8 = x9_2;
    m2d0 = x8_4;
    if (!x0_6) {
        goto Lbc3050;
    }
n7:;
    x0_6->__release_weak();
Lbc3050:;
    return 1;
}
}

namespace at_bc3460 {
struct C_bc3460;
struct C_bc3460_5;
struct C_bc3460_1;
struct C_bc3460_2;
struct C_bc3460_3;
struct C_bc3460_4;
struct C_bc3460 {
    void f_bc3460();
    char _0[0x250];
    C_bc3460_4* m250;
    char _258[0x70];
    C_bc3460_3* m2c8;
    Owner* m2d0;
};
struct C_bc3460_5 {
};
struct C_bc3460_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void sub_0bc3630() noexcept;
    C_bc3460_5 m8;
};
struct C_bc3460_2 {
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
struct C_bc3460_3 {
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
    virtual bool v13(void*);
    char _8[0x3b];
    unsigned char m43;
    char _44[0x4c4];
    C_bc3460_2* m508;
};
struct C_bc3460_4 {
    void sub_0022df0(unsigned);
    unsigned sub_0023490(unsigned);
};
void sub_0bb9620();
void* lib___atomic_fetch_add(void*) __asm__("__atomic_fetch_add");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1cb9310;
LOCAL void C_bc3460::f_bc3460() {
    Owner* x0_3;
    C_bc3460_1* x0_4;
    bool x0_6;
    C_bc3460_2* x0_7;
    bool x0_8;
    C_bc3460_1* x20_1;
    C_bc3460_3* x21_1;
    bool x22_2;
    void* x8_3;
    if (!(m250->sub_0023490(1) >> 0 & 1)) {
        x0_3 = m2d0;
        if (x0_3) {
            x0_4 = (C_bc3460_1*)x0_3->lock();
            if (x0_4) {
                x21_1 = m2c8;
                sub_0bb9620();
                if (x21_1) {
                    {
                    auto c11_ = [&]() INLINE {
                        ((Owner*)x0_4)->__release_shared();
                    };
                    Guard<decltype(c11_)> c11{c11_, true};
                    x0_6 = x21_1->v13(&data_1cb9310);
                    c11.on = false;
                    }
                    if (x0_6) {
                        x8_3 = &x0_4->m8;
                        __atomic_fetch_add((unsigned long*)x8_3, 1, __ATOMIC_RELAXED);
                        x20_1 = x0_4;
                    } else {
Lbc34dc:;
                        x20_1 = nullptr;
                        x21_1 = nullptr;
                        x8_3 = &x0_4->m8;
                    }
                } else {
                    goto Lbc34dc;
                }
                if (!__atomic_fetch_sub((unsigned long*)x8_3, 1, __ATOMIC_ACQ_REL)) {
                    x0_4->v2();
                    ((Owner*)x0_4)->__release_weak();
                }
                if (x20_1) {
                    ((Owner*)x20_1)->__add_shared();
                }
                if (x21_1) {
                    x22_2 = (x21_1->m43 & 64) == 0;
                    if (x20_1) {
Lbc3528:;
                        if (__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
Lbc3540:;
                            if (x22_2 != 0) {
                                x0_7 = x21_1->m508;
                                {
                                auto c12_ = [&]() INLINE {
                                    x20_1->sub_0bc3630();
                                };
                                Guard<decltype(c12_)> c12{c12_, true};
                                x0_8 = x0_7->v23(0);
                                c12.on = false;
                                }
                                if (x0_8) {
                                    m250->sub_0022df0(1);
                                }
                            }
                        } else {
                            x20_1->v2();
                            ((Owner*)x20_1)->__release_weak();
                            if (x22_2 >> 0 & 1) {
                                goto Lbc3540;
                            }
                        }
                    } else {
                        goto Lbc3540;
                    }
                } else {
                    if (x20_1) {
                        x22_2 = 0;
                        goto Lbc3528;
                    }
                }
            } else {
Lbc35cc:;
                sub_0bb9620();
                x20_1 = nullptr;
            }
        } else {
            goto Lbc35cc;
        }
        x20_1->sub_0bc3630();
    }
}
}

namespace at_bc3840 {
struct C_bc3840;
struct C_bc3840_1;
struct C_bc3840_2;
struct C_bc3840 {
    void f_bc3840(void* x1);
    C_bc3840_1* m0;
    Owner* m8;
};
struct C_bc3840_1 {
    void sub_0bc38b0(void*);
};
struct C_bc3840_2 {
    void sub_0bc04a0() noexcept;
};
LOCAL void C_bc3840::f_bc3840(void* x1) {
    Owner* x0_1;
    C_bc3840_1* x0_3;
    C_bc3840_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_bc3840_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_0bc04a0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0bc38b0(x1);
        cw.on = false;
    }
    x19_1->sub_0bc04a0();
}
}

namespace at_bc46a0 {
struct C_bc46a0 {
    void* sub_001bdb0(void*);
    void* f_bc46a0(void* x1);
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
    char _2f8[0x60];
    void* m358;
    unsigned char m360;
    char _361[0x7];
    void* m368;
    void* m370;
    char _378[0x8];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    unsigned m3b8;
};
extern char data_1b53ce8;
extern char data_1c04618;
extern char data_1c04750;
void* C_bc46a0::f_bc46a0(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1c04618;
    m2b0 = &data_1c04750;
    m358 = &data_1b53ce8;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m360 = 0;
    m368 = nullptr;
    m370 = nullptr;
    m380 = nullptr;
    m388 = nullptr;
    m390 = nullptr;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = nullptr;
    m3b8 = 0;
    ma4 = x8_7 | 4097;
    return x0_1;
}
}

namespace at_bc4f30 {
struct C_bc4f30_3;
struct C_bc4f30_2;
struct C_bc4f30;
struct C_bc4f30_1;
struct C_bc4f30_3 {
    void sub_0bc4f70(unsigned);
};
struct C_bc4f30_2 {
};
struct C_bc4f30 {
    void f_bc4f30();
    char _0[0x80];
    C_bc4f30_1* m80;
    char _88[0x1d8];
    C_bc4f30_2 m260;
    char _261[0x4f];
    C_bc4f30_3 m2b0;
};
struct C_bc4f30_1 {
    void sub_0fb68e0(void*);
};
void C_bc4f30::f_bc4f30() {
    C_bc4f30_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m2b0.sub_0bc4f70(0);
}
}

namespace at_bc5ec0 {
struct C_bc5ec0;
struct C_bc5ec0_1;
struct C_bc5ec0_2;
struct C_bc5ec0 {
    void sub_0943e90(void*, void*, void*);
    void f_bc5ec0(void* x1);
    void* m0;
};
struct C_bc5ec0_1 {
    void* m0;
    unsigned long m8;
};
struct C_bc5ec0_2 {
    void* m0;
    void* m8;
};
extern char data_16d2756;
extern char data_1c04848;
void C_bc5ec0::f_bc5ec0(void* x1) {
    C_bc5ec0_1 fr10;
    C_bc5ec0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d2756;
    fr10.m8 = 11;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c04848;
}
}

namespace at_bc7140 {
struct C_bc7140;
struct C_bc7140_2;
struct C_bc7140_1;
struct C_bc7140 {
    void f_bc7140();
    char _0[0x8];
    C_bc7140_1* m8;
};
struct C_bc7140_2 {
    void sub_0bc4f70(unsigned);
};
struct C_bc7140_1 {
    char _0[0x2b0];
    C_bc7140_2 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
void C_bc7140::f_bc7140() {
    C_bc7140_1* x8_1 = m8;
    if (x8_1->m2bd == 1) {
        return;
    }
    x8_1->m2b0.sub_0bc4f70(1);
}
}

namespace at_bc84a0 {
struct C_bc84a0;
struct C_bc84a0_1;
struct C_bc84a0_2;
struct C_bc84a0_3;
struct C_bc84a0_4;
struct C_bc84a0 {
    void f_bc84a0(unsigned p1);
    C_bc84a0_1* m0;
    Owner* m8;
};
struct C_bc84a0_1 {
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
struct C_bc84a0_2 {
    void sub_0829df0(unsigned);
    C_bc84a0_1* m0;
    Owner* m8;
};
struct C_bc84a0_3 {
    unsigned char m0;
};
struct C_bc84a0_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b51300;
extern C_bc84a0_3 data_1cab3a0;
extern C_bc84a0_4 data_1cab3a8;
void C_bc84a0::f_bc84a0(unsigned p1) {
    Owner* x19_2;
    C_bc84a0_1* x21_1;
    C_bc84a0_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3a0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3a0) != 0) {
        goto n5;
    }
Lbc84d0:;
    if (!x21_1) {
        goto Lbc8544;
    }
Lbc84d4:;
    if (!(x21_1->v13(&data_1cab3a8) >> 0 & 1)) {
        goto Lbc8544;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto Lbc854c;
    }
n4:;
    x19_2->__add_shared();
    goto Lbc854c;
n5:;
    data_1cab3a8.m0 = &data_1b51300;
    __cxa_guard_release(&data_1cab3a0);
    if (x21_1) {
        goto Lbc84d4;
    }
Lbc8544:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Lbc854c:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829df0(p1);
    c4.on = false;
    }
    if (x19_2) {
        goto Lbc8588;
    }
Lbc8574:;
    return;
Lbc8588:;
    x19_2->__release_shared();
    goto Lbc8574;
}
}

namespace at_bca950 {
struct C_bca950;
struct C_bca950_1;
struct C_bca950_2;
struct C_bca950_3;
struct C_bca950 {
    void sub_001de40() noexcept;
    void f_bca950() noexcept;
    char _0[0x4b0];
    unsigned m4b0;
};
struct C_bca950_1 {
    char _0[0x4b8];
    C_bca950_2* m4b8;
    Owner* m4c0;
};
struct C_bca950_2 {
    char _0[0x1d88];
    C_bca950_3* m1d88;
};
struct C_bca950_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_bca950::f_bca950() noexcept {
    if (m4b0 != 0) {
        C_bca950_1* x20_1 = (C_bca950_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_bca950_2* x21_2 = x20_1->m4b8;
        Owner* x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        HOLDS((unsigned long)x20_2);
        if (x22_1) {
            C_bca950_3* x0_1 = x21_2->m1d88;
            unsigned x1_1 = m4b0;
            x0_1->v5(x1_1);
        }
        m4b0 = 0;
    }
    sub_001de40();
}
}

namespace at_bcad40 {
struct C_bcad40 {
    void f_bcad40();
    char _0[0x4d8];
    unsigned char m4d8;
};
void C_bcad40::f_bcad40() {
    if (m4d8 == 1) {
        m4d8 = 2;
    }
}
}

namespace at_bcba80 {
struct C_bcba80_2;
struct C_bcba80;
struct C_bcba80_1;
struct C_bcba80_2 {
    V4 sub_091d300();
};
struct C_bcba80 {
    void f_bcba80();
    char _0[0x4a0];
    C_bcba80_2 m4a0;
    char _4a1[0xb];
    unsigned char m4ac;
    unsigned char m4ad;
};
struct C_bcba80_1 {
    void sub_002c060(unsigned);
    V4 m0;
};
void C_bcba80::f_bcba80() {
    C_bcba80_1 fr0;
    fr0.m0 = m4a0.sub_091d300();
    fr0.sub_002c060(m4ac);
    m4ad = 0;
}
}

namespace at_bcbfc0 {
struct C_bcbfc0;
struct C_bcbfc0_1;
struct C_bcbfc0_2;
struct C_bcbfc0 {
    void f_bcbfc0();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x20c];
    C_bcbfc0_2* m2b8;
    Owner* m2c0;
    char _2c8[0x65];
    unsigned char m32d;
    char _32e[0x1aa];
    unsigned char m4d8;
};
struct C_bcbfc0_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_bcbfc0_2 {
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
void C_bcbfc0::f_bcbfc0() {
    C_bcbfc0_1 fr0;
    if (m32d == 0) {
        m4d8 = 1;
        C_bcbfc0_2* x0_1 = m2b8;
        Owner* x19_1 = m2c0;
        if (x19_1) {
            x19_1->__add_shared();
        }
        if (x0_1) {
            unsigned long x8_2 = ma8;
            fr0.m0 = 0x8180344c;
            fr0.m4 = (unsigned)x8_2;
            fr0.m8 = nullptr;
            x0_1->v18(&fr0);
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_bcc310 {
struct C_bcc310_5;
struct C_bcc310;
struct C_bcc310_1;
struct C_bcc310_2;
struct C_bcc310_3;
struct C_bcc310_4;
struct C_bcc310_5 {
    void sub_0bcc470() noexcept;
};
struct C_bcc310 {
    void sub_0bcc4c0() noexcept;
    void sub_0bcc7c0() noexcept;
    void sub_0bccf40() noexcept;
    void sub_0bcd370() noexcept;
    V4 sub_0bcd710() noexcept;
    void f_bcc310() noexcept;
    char _0[0x80];
    C_bcc310_3* m80;
    char _88[0x298];
    C_bcc310_5 m320;
    char _321[0x143];
    short m464;
    short m466;
    char _468[0x4];
    short m46c;
    short m46e;
    char _470[0x10];
    void* m480;
    void* m488;
    char _490[0x30];
    V4 m4c0;
    char _4d0[0x4];
    unsigned m4d4;
    unsigned char m4d8;
};
struct C_bcc310_1 {
    V4 m0;
};
struct C_bcc310_2 {
    char _0[0x20];
    float m20;
    float m24;
    float m28;
    unsigned char m2c;
};
struct C_bcc310_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bcc310_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_bcc310_4 {
    char _0[0x100];
    C_bcc310_2* m100;
};
void sub_0fb63e0();
extern __attribute__((aligned(8))) C_bcc310_4 data_1cc1080;
extern C_bcc310_1 data_1cc6e10;
void C_bcc310::f_bcc310() noexcept {
    C_bcc310_1* x8_8;
    C_bcc310_1* x9_4;
    m320.sub_0bcc470();
    unsigned x8_1 = (unsigned)m464;
    if ((int)x8_1 < (int)m466) {
        m464 = x8_1 + 1;
    }
    sub_0bcc4c0();
    if (m4d8 != 0) {
        sub_0bccf40();
    } else {
        sub_0bcc7c0();
    }
    sub_0bcd370();
    sub_0bcd710();
    C_bcc310_2* x8_3 = data_1cc1080.m100;
    if (x8_3->m2c != 0) {
        C_bcc310_3* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
                x8_3 = data_1cc1080.m100;
            }
            x9_4 = &x20_1->mb0;
        } else {
            x9_4 = &data_1cc6e10;
        }
        x8_3->m20 = vGet(x9_4->m0, 0);
        data_1cc1080.m100->m24 = vGet(x9_4->m0, 1);
        data_1cc1080.m100->m28 = vGet(x9_4->m0, 2);
        data_1cc1080.m100->m2c = 1;
    }
    C_bcc310_3* x20_2 = m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            ((V4 (*)(unsigned long))sub_0fb63e0)((unsigned long)x20_2);
        }
        x8_8 = &x20_2->mb0;
    } else {
        x8_8 = &data_1cc6e10;
    }
    m488 = *(void**)((char*)x8_8 + 8);
    m480 = *(void**)x8_8;
    m4c0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    unsigned x8_10 = (unsigned)m46c;
    unsigned x9_7 = (unsigned)m46e;
    if ((int)x8_10 < (int)x9_7) {
        x8_10 = x8_10 + 1;
        m46c = x8_10;
    }
    if ((int)(short)x8_10 >= (int)x9_7) {
        m4d4 = 0;
    }
}
}

namespace at_bcd710 {
struct C_bcd710;
struct C_bcd710_1;
struct C_bcd710_2;
struct C_bcd710 {
    void sub_0bcba80() noexcept;
    void f_bcd710() noexcept;
    char _0[0x80];
    C_bcd710_2* m80;
    char _88[0x2a5];
    unsigned char m32d;
    char _32e[0x172];
    unsigned m4a0;
    unsigned m4a4;
    unsigned m4a8;
    unsigned char m4ac;
    unsigned char m4ad;
};
struct C_bcd710_1 {
    unsigned sub_002bf00() noexcept;
    void sub_002c060(unsigned) noexcept;
    Pair sub_091d1d0() noexcept;
};
struct C_bcd710_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bcd710_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern C_bcd710_1 data_1cc6e10;
void C_bcd710::f_bcd710() noexcept {
    C_bcd710_1* x0_1;
    C_bcd710_1* x0_4;
    C_bcd710_1* x0_6;
    if (m32d == 0) {
        C_bcd710_2* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x0_1 = &x20_1->mb0;
        } else {
            x0_1 = &data_1cc6e10;
        }
        Pair pr1 = x0_1->sub_091d1d0();
        unsigned long x21_1 = pairA(pr1);
        unsigned long x20_2 = pairB(pr1);
        if ((unsigned)x21_1 != m4a0 || (unsigned)(x21_1 >> 32) != m4a4 || (unsigned)x20_2 != m4a8) {
            sub_0bcba80();
            *(unsigned long*)((char*)this + 1184) = x21_1;
            C_bcd710_2* x21_2 = m80;
            m4a8 = (unsigned)x20_2;
            if (x21_2) {
                if (x21_2->me0 != 0) {
                    x21_2->sub_0fb63e0();
                }
                x0_4 = &x21_2->mb0;
            } else {
                x0_4 = &data_1cc6e10;
            }
            unsigned x0_5 = x0_4->sub_002bf00();
            C_bcd710_2* x20_3 = m80;
            m4ac = x0_5;
            if (x20_3) {
                if (x20_3->me0 != 0) {
                    x20_3->sub_0fb63e0();
                }
                x0_6 = &x20_3->mb0;
            } else {
                x0_6 = &data_1cc6e10;
            }
            x0_6->sub_002c060(2);
            m4ad = 1;
        }
    }
}
}

namespace at_bcde00 {
struct C_bcde00;
struct C_bcde00_1;
struct C_bcde00 {
    void f_bcde00();
    char _0[0x2b8];
    C_bcde00_1* m2b8;
    char _2c0[0x1b0];
    unsigned long m470;
    char _478[0x36];
    unsigned char m4ae;
};
struct C_bcde00_1 {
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
    void sub_10bd500(unsigned);
};
void C_bcde00::f_bcde00() {
    m2b8->sub_10bd500(0);
    m2b8->v21(1);
    m470 = 0x25800003ada740eul;
    m4ae = 0;
}
}

namespace at_bce360 {
struct C_bce360;
struct C_bce360_1;
struct C_bce360 {
    void f_bce360();
    char _0[0x2b8];
    C_bce360_1* m2b8;
};
struct C_bce360_1 {
    void sub_10bd500(unsigned);
};
void C_bce360::f_bce360() {
    m2b8->sub_10bd500(1);
}
}

namespace at_bce3c0 {
struct C_bce3c0;
struct C_bce3c0_1;
struct C_bce3c0_2;
struct C_bce3c0_3;
struct C_bce3c0_4;
struct C_bce3c0 {
    void sub_0bcba80() noexcept;
    void f_bce3c0() noexcept;
    char _0[0x2c8];
    C_bce3c0_2* m2c8;
    char _2d0[0x18];
    C_bce3c0_1* m2e8;
    char _2f0[0x170];
    unsigned long m460;
};
struct C_bce3c0_1 {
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
struct C_bce3c0_2 {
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
struct C_bce3c0_3 {
    char _0[0x100];
    C_bce3c0_4* m100;
};
struct C_bce3c0_4 {
    char _0[0x20];
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned char m2c;
};
extern __attribute__((aligned(8))) C_bce3c0_3 data_1cc1080;
void C_bce3c0::f_bce3c0() noexcept {
    C_bce3c0_1* x0_1;
    C_bce3c0_2* x0_2;
    bool x8_1;
    x0_1 = m2e8;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    x0_2 = m2c8;
    x0_2->v21(0);
    data_1cc1080.m100->m28 = 0;
    data_1cc1080.m100->m24 = 0;
    data_1cc1080.m100->m20 = 0;
    data_1cc1080.m100->m2c = 0;
    sub_0bcba80();
    m460 = 0xa00003dcccccdul;
}
}

namespace at_bcf6c0 {
struct C_bcf6c0_5;
struct C_bcf6c0;
struct C_bcf6c0_1;
struct C_bcf6c0_2;
struct C_bcf6c0_3;
struct C_bcf6c0_4;
struct C_bcf6c0_5 {
    void sub_0bcbac0(unsigned);
};
struct C_bcf6c0 {
    void sub_0bce6a0();
    void f_bcf6c0();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x20c];
    C_bcf6c0_3* m2b8;
    Owner* m2c0;
    C_bcf6c0_2* m2c8;
    char _2d0[0x18];
    C_bcf6c0_4* m2e8;
    char _2f0[0x30];
    C_bcf6c0_5 m320;
};
struct C_bcf6c0_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_bcf6c0_2 {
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
struct C_bcf6c0_3 {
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
struct C_bcf6c0_4 {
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
void C_bcf6c0::f_bcf6c0() {
    C_bcf6c0_1 fr0;
    C_bcf6c0_2* x0_1 = m2c8;
    x0_1->v21(0);
    C_bcf6c0_3* x0_2 = m2b8;
    Owner* x20_1 = m2c0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x0_2) {
        unsigned x8_4 = ma8;
        fr0.m0 = 0x81803ccc;
        fr0.m4 = x8_4;
        fr0.m8 = nullptr;
        x0_2->v18(&fr0);
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_bcf6c0_4* x0_3 = m2e8;
    bool x8_8 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 | 1;
    if (x8_8 != isActive((const void*)x0_3)) {
        [&]() INLINE noexcept { x0_3->v10(); }();
    }
    sub_0bce6a0();
    m320.sub_0bcbac0(0);
}
}

namespace at_bcf9c0 {
struct C_bcf9c0_5;
struct C_bcf9c0;
struct C_bcf9c0_1;
struct C_bcf9c0_2;
struct C_bcf9c0_3;
struct C_bcf9c0_4;
struct C_bcf9c0_6;
struct C_bcf9c0_5 {
    void sub_0bcbac0(unsigned) noexcept;
};
struct C_bcf9c0 {
    void sub_0bcba80() noexcept;
    void f_bcf9c0() noexcept;
    char _0[0x80];
    C_bcf9c0_2* m80;
    char _88[0x28];
    void* mb0;
    char _b8[0x200];
    C_bcf9c0_3* m2b8;
    char _2c0[0x60];
    C_bcf9c0_5 m320;
    char _321[0x1b7];
    unsigned char m4d8;
};
struct C_bcf9c0_1 {
    V4 m0;
};
struct C_bcf9c0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bcf9c0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_bcf9c0_3 {
    void sub_10bc920();
    char _0[0x40];
    unsigned m40;
};
struct C_bcf9c0_4 {
    char _0[0x100];
    C_bcf9c0_6* m100;
};
struct C_bcf9c0_6 {
    char _0[0x20];
    float m20;
    float m24;
    float m28;
    unsigned char m2c;
};
extern __attribute__((aligned(8))) C_bcf9c0_4 data_1cc1080;
extern C_bcf9c0_1 data_1cc6e10;
void C_bcf9c0::f_bcf9c0() noexcept {
    C_bcf9c0_1* x8_2;
    C_bcf9c0_2* x20_1 = m80;
    mb0 = nullptr;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    data_1cc1080.m100->m20 = vGet(x8_2->m0, 0);
    data_1cc1080.m100->m24 = vGet(x8_2->m0, 1);
    data_1cc1080.m100->m28 = vGet(x8_2->m0, 2);
    data_1cc1080.m100->m2c = 1;
    sub_0bcba80();
    C_bcf9c0_3* x0_2 = m2b8;
    m4d8 = 0;
    if ((x0_2->m40 & 1073741847) == 23) {
        x0_2->sub_10bc920();
    }
    m320.sub_0bcbac0(2);
}
}

namespace at_bcfbd0 {
struct C_bcfbd0_2;
struct C_bcfbd0;
struct C_bcfbd0_1;
struct C_bcfbd0_2 {
    void sub_0bcbac0(unsigned);
};
struct C_bcfbd0 {
    void f_bcfbd0();
    char _0[0x2b8];
    C_bcfbd0_1* m2b8;
    char _2c0[0x60];
    C_bcfbd0_2 m320;
};
struct C_bcfbd0_1 {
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
    void sub_10bd500(unsigned);
};
void C_bcfbd0::f_bcfbd0() {
    m2b8->v21(0);
    m2b8->sub_10bd500(1);
    m320.sub_0bcbac0(1);
}
}

}
// family 0x0bc1d80 _ZN3per9at_bc1d808C_bc1d808f_bc1d80Ev
// family 0x0bc2fa0 _ZN3per9at_bc2fa08C_bc2fa08f_bc2fa0EPNS0_10C_bc2fa0_2E
// family 0x0bc3460 _ZN3per9at_bc34608C_bc34608f_bc3460Ev
// family 0x0bc3840 _ZN3per9at_bc38408C_bc38408f_bc3840EPv
// family 0x0bc46a0 _ZN3per9at_bc46a08C_bc46a08f_bc46a0EPv
// family 0x0bc4f30 _ZN3per9at_bc4f308C_bc4f308f_bc4f30Ev
// family 0x0bc5ec0 _ZN3per9at_bc5ec08C_bc5ec08f_bc5ec0EPv
// family 0x0bc7140 _ZN3per9at_bc71408C_bc71408f_bc7140Ev
// family 0x0bc84a0 _ZN3per9at_bc84a08C_bc84a08f_bc84a0Ej
// family 0x0bca950 _ZN3per9at_bca9508C_bca9508f_bca950Ev
// family 0x0bcad40 _ZN3per9at_bcad408C_bcad408f_bcad40Ev
// family 0x0bcba80 _ZN3per9at_bcba808C_bcba808f_bcba80Ev
// family 0x0bcbfc0 _ZN3per9at_bcbfc08C_bcbfc08f_bcbfc0Ev
// family 0x0bcc310 _ZN3per9at_bcc3108C_bcc3108f_bcc310Ev
// family 0x0bcd710 _ZN3per9at_bcd7108C_bcd7108f_bcd710Ev
// family 0x0bcde00 _ZN3per9at_bcde008C_bcde008f_bcde00Ev
// family 0x0bce360 _ZN3per9at_bce3608C_bce3608f_bce360Ev
// family 0x0bce3c0 _ZN3per9at_bce3c08C_bce3c08f_bce3c0Ev
// family 0x0bcf6c0 _ZN3per9at_bcf6c08C_bcf6c08f_bcf6c0Ev
// family 0x0bcf9c0 _ZN3per9at_bcf9c08C_bcf9c08f_bcf9c0Ev
// family 0x0bcfbd0 _ZN3per9at_bcfbd08C_bcfbd08f_bcfbd0Ev
