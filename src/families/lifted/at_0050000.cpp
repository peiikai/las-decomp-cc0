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
namespace at_51c50 {
struct C_51c50;
struct C_51c50_1;
struct C_51c50_2;
struct C_51c50 {
    void sub_0052e60(void*, void*);
    void f_51c50(void* x1);
};
struct C_51c50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_51c50_2 {
    void* m0;
    char _8[0x18];
    C_51c50_1* m20;
    char _28[0x8];
};
extern char data_1b53018;
void C_51c50::f_51c50(void* x1) {
    C_51c50_1* x0_1p;
    C_51c50_2 fr0;
    fr0.m0 = &data_1b53018;
    fr0.m20 = (C_51c50_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_51c50_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0052e60(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_530e0 {
struct C_530e0;
struct C_530e0_2;
struct C_530e0_1;
struct C_530e0_3;
struct C_530e0 {
    void* f_530e0(C_530e0_3* x1);
    char _0[0x20];
    C_530e0_1* m20;
};
struct C_530e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual C_530e0_2* v3(void*);
};
struct C_530e0_1 {
    void* m0;
    char _8[0x8];
    C_530e0_2 m10;
    char _18[0x18];
    C_530e0_2* m30;
};
struct C_530e0_3 {
    char _0[0x20];
    C_530e0_2* m20;
};
extern char data_1b53060;
void* C_530e0::f_530e0(C_530e0_3* x1) {
    m20 = nullptr;
    C_530e0_1* x0_2 = (C_530e0_1*)::operator new(64);
    x0_2->m0 = &data_1b53060;
    C_530e0_2* x1_2 = &x0_2->m10;
    C_530e0_2* x0_3 = x1->m20;
    if (x0_3) {
        if ((void*)x1 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            [&]() INLINE noexcept { x0_3 = x0_3->v3(x1_2); }();
        } else {
            x0_2->m30 = x0_3;
            x1->m20 = nullptr;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    m20 = x0_2;
    return x0_3;
}
}

namespace at_533b0 {
struct C_533b0;
struct C_533b0_1;
struct C_533b0_2;
struct C_533b0_3;
struct C_533b0_4;
struct C_533b0_5;
struct C_533b0_6;
struct C_533b0_7;
struct C_533b0 {
    bool f_533b0(C_533b0_5* x1);
    char _0[0x20];
    C_533b0_2* m20;
};
struct C_533b0_1 {
    void* m0;
};
struct C_533b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*);
};
struct C_533b0_3 {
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
struct C_533b0_4 {
    C_533b0_3* m0;
    Owner* m8;
};
struct C_533b0_5 {
    C_533b0_3* m0;
    Owner* m8;
};
struct C_533b0_6 {
    unsigned char m0;
};
struct C_533b0_7 {
    void* m0;
};
C_533b0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
extern char data_1b51300;
extern C_533b0_6 data_1cab3a0;
extern __attribute__((aligned(8))) C_533b0_7 data_1cab3a8;
bool C_533b0::f_533b0(C_533b0_5* x1) {
    C_533b0_1* x0_14;
    C_533b0_2* x0_3;
    bool x0_4;
    bool x19_2;
    Owner* x20_2;
    C_533b0_3* x21_1;
    Owner* x8_6;
    C_533b0_4 fr0;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3a0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3a0) != 0) {
        data_1cab3a8.m0 = &data_1b51300;
        __cxa_guard_release(&data_1cab3a0);
    }
    if (!x21_1 || !(x21_1->v13(&data_1cab3a8) >> 0 & 1)) {
        x19_2 = 0;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        return x19_2;
    }
    x8_6 = x1->m8;
    fr0.m0 = x21_1;
    fr0.m8 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_3 = m20;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->v6(&fr0);
        cw.on = false;
        x20_2 = fr0.m8;
        x19_2 = x0_4;
        if (x20_2) {
            x20_2->__release_shared();
        }
        return x19_2;
    }
    x0_14 = lib___cxa_allocate_exception(8);
    x0_14->m0 = &data_1b50240;
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_14, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    cw.on = false;
}
}

namespace at_53e90 {
struct C_53e90;
struct C_53e90_1;
struct C_53e90_2;
struct C_53e90 {
    void f_53e90(C_53e90_2* x1);
    char _0[0x20];
    C_53e90_1* m20;
};
struct C_53e90_1 {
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
};
struct C_53e90_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
extern char data_1b53198;
void C_53e90::f_53e90(C_53e90_2* x1) {
    m20 = nullptr;
    C_53e90_1* x0_2 = (C_53e90_1*)::operator new(80);
    x0_2->m0 = &data_1b53198;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x0_2->m20 = x1->m18;
    x0_2->m28 = x1->m20;
    x1->m18 = nullptr;
    x1->m20 = nullptr;
    x0_2->m30 = x1->m28;
    x0_2->m38 = x1->m30;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x0_2->m40 = x1->m38;
    x0_2->m48 = x1->m40;
    x1->m38 = nullptr;
    x1->m40 = nullptr;
    m20 = x0_2;
}
}

namespace at_543a0 {
struct C_543a0_0;
struct C_543a0_1;
struct C_543a0_0 {
    char _0[0x4b8];
    C_543a0_1* m4b8;
    Owner* m4c0;
};
struct C_543a0_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_543a0() {
    C_543a0_0* x19_1 = (C_543a0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_543a0_1* x8_1 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x8_1->m1b8c = x8_1->m1b8c & 0xffffffef;
        x19_2->__release_shared();
    } else {
        x8_1->m1b8c = x8_1->m1b8c & 0xffffffef;
    }
}
}

namespace at_544a0 {
struct C_544a0_0;
struct C_544a0_1;
struct C_544a0_0 {
    char _0[0x4b8];
    C_544a0_1* m4b8;
    Owner* m4c0;
};
struct C_544a0_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
    char _1b90[0x319];
    unsigned char m1ea9;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_544a0() {
    C_544a0_0* x19_1 = (C_544a0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_544a0_1* x8_1 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x8_1->m1ea9 = 3;
        x8_1->m1b8c = x8_1->m1b8c | 16;
        x19_2->__release_shared();
    } else {
        x8_1->m1ea9 = 3;
        x8_1->m1b8c = x8_1->m1b8c | 16;
    }
}
}

namespace at_545c0 {
struct C_545c0_3;
struct C_545c0;
struct C_545c0_1;
struct C_545c0_2;
struct C_545c0_3 {
    void sub_0052a30(unsigned);
};
struct C_545c0 {
    void f_545c0();
    char _0[0x2b0];
    C_545c0_3 m2b0;
    char _2b1[0x16f];
    C_545c0_2* m420;
    Owner* m428;
};
struct C_545c0_1 {
    void sub_00546c0();
};
struct C_545c0_2 {
    char _0[0x2bd];
    unsigned char m2bd;
};
LOCAL void C_545c0::f_545c0() {
    Owner* x0_1;
    C_545c0_1* x0_2;
    C_545c0_1* x20_1;
    C_545c0_2* x8_1;
    x0_1 = m428;
    if (!x0_1) {
        goto L545f8;
    }
n1:;
    x0_2 = (C_545c0_1*)x0_1->lock();
    x20_1 = x0_2;
    if (!x0_2) {
        goto L545fc;
    }
n2:;
    x8_1 = m420;
    if (x8_1 && x8_1->m2bd != 0) {
        goto L54608;
    }
    goto L545fc;
L545f8:;
    x20_1 = nullptr;
L545fc:;
    m2b0.sub_0052a30(3);
L54608:;
    x20_1->sub_00546c0();
}
}

namespace at_54630 {
struct C_54630_5;
struct C_54630;
struct C_54630_1;
struct C_54630_2;
struct C_54630_3;
struct C_54630_4;
struct C_54630_5 {
    void sub_0052a30(unsigned);
};
struct C_54630 {
    void f_54630();
    char _0[0x2b0];
    C_54630_5 m2b0;
    char _2b1[0x17f];
    C_54630_2* m430;
    Owner* m438;
    char _440[0x60];
    float m4a0;
};
struct C_54630_1 {
    void sub_00523c0();
};
struct C_54630_2 {
    char _0[0x2b8];
    unsigned char m2b8;
};
struct C_54630_3 {
    float m0;
};
struct C_54630_4 {
    float m0;
};
extern C_54630_3 data_16af9b4;
extern C_54630_4 data_1cc6e88;
LOCAL void C_54630::f_54630() {
    float s0_2;
    float t2;
    Owner* x0_1;
    C_54630_1* x0_2;
    C_54630_1* x20_1;
    C_54630_2* x8_3;
    s0_2 = data_1cc6e88.m0 + m4a0;
    t2 = data_16af9b4.m0;
    m4a0 = s0_2;
    if (s0_2 < t2) {
        goto L546bc;
    }
n1:;
    x0_1 = m438;
    if (!x0_1) {
        goto L5469c;
    }
n2:;
    x0_2 = (C_54630_1*)x0_1->lock();
    x20_1 = x0_2;
    if (!x0_2) {
        goto L546a0;
    }
n3:;
    x8_3 = m430;
    if (x8_3 && x8_3->m2b8 != 0 && m4a0 < 4.0f) {
        goto L546ac;
    }
    goto L546a0;
L5469c:;
    x20_1 = nullptr;
L546a0:;
    m2b0.sub_0052a30(1);
L546ac:;
    x20_1->sub_00523c0();
L546bc:;
}
}

namespace at_557b0 {
struct C_557b0;
struct C_557b0_1;
struct C_557b0_2;
struct C_557b0 {
    void f_557b0();
    C_557b0_1* m0;
    C_557b0_1* m8;
};
struct C_557b0_1 {
    char _0[0x8];
    C_557b0_2* m8;
    char _10[0x8];
};
struct C_557b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_557b0::f_557b0() {
    C_557b0_1* x21_1 = m0;
    if (!x21_1) {
        return;
    }
    C_557b0_1* x22_1 = m8;
    if (x22_1 != x21_1) {
        do {
            C_557b0_2* x20_1 = x22_1[-1].m8;
            x22_1 = x22_1 - 1;
            if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                if (x22_1 == x21_1) {
                    break;
                }
                continue;
            }
            x20_1->v2();
            ((Owner*)x20_1)->__release_weak();
            if (x22_1 == x21_1) {
                break;
            }
        } while (1);
    }
    C_557b0_1* x0_3 = m0;
    m8 = x21_1;
    ::operator delete(x0_3);
}
}

namespace at_57600 {
struct C_57600 {
    void f_57600();
    void* m0;
    void* m8;
    void* m10;
};
void C_57600::f_57600() {
    void* x21_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x21_1) {
            break;
        }
        m10 = ((char*)x8_1 - 24);
        Owner* x20_1 = *(Owner**)((char*)x8_1 - 16);
        if (!x20_1) {
            continue;
        }
        x20_1->__release_shared();
    } while (1);
    void* x0_1 = m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_57c30 {
struct C_57c30_4;
struct C_57c30;
struct C_57c30_1;
struct C_57c30_2;
struct C_57c30_3;
struct C_57c30_5;
struct C_57c30_4 {
};
struct C_57c30 {
    void f_57c30();
    C_57c30_2* m0;
    void* m8;
    Owner* m10;
    C_57c30_4 m18;
    char _19[0x1f];
    C_57c30_5* m38;
};
struct C_57c30_1 {
    void sub_004f560() noexcept;
};
struct C_57c30_2 {
    void sub_0057f80();
    char _0[0x410];
    void* m410;
    Owner* m418;
};
struct C_57c30_3 {
    void sub_0057d50(void*);
    void* m0;
    Owner* m8;
};
struct C_57c30_5 {
    char _0[0x58];
    unsigned char m58;
};
void C_57c30::f_57c30() {
    Owner* x0_1;
    C_57c30_1* x0_2;
    C_57c30_1* x19_1;
    C_57c30_2* x21_1;
    Owner* x22_1;
    Owner* x22_2;
    void* x8_2;
    Owner* x9_1;
    C_57c30_3 fr0;
    x0_1 = m10;
    if (x0_1) {
        x21_1 = m0;
        x0_2 = (C_57c30_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2 && m8) {
            {
            auto c10_ = [&]() INLINE {
                x19_1->sub_004f560();
            };
            Guard<decltype(c10_)> c10{c10_, true};
            fr0.sub_0057d50(&m18);
            c10.on = false;
            }
            x8_2 = fr0.m0;
            x9_1 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            x22_1 = x21_1->m418;
            x21_1->m410 = x8_2;
            x21_1->m418 = x9_1;
            if (x22_1) {
                x22_1->__release_shared();
            }
            x22_2 = fr0.m8;
            if (x22_2) {
                x22_2->__release_shared();
            }
            {
            auto c11_ = [&]() INLINE {
                x19_1->sub_004f560();
            };
            Guard<decltype(c11_)> c11{c11_, true};
            x21_1->sub_0057f80();
            c11.on = false;
            }
            m38->m58 = 1;
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_004f560();
}
}

namespace at_58fa0 {
struct C_58fa0;
struct C_58fa0_1;
struct C_58fa0 {
    void f_58fa0();
    C_58fa0_1* m0;
    C_58fa0_1* m8;
};
struct C_58fa0_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
void C_58fa0::f_58fa0() {
    C_58fa0_1* x20_1 = m0;
    if (x20_1) {
        C_58fa0_1* x8_1 = m8;
        while (x8_1 != x20_1) {
            x8_1 = x8_1 - 1;
            Owner* x0_1 = x8_1->m8;
            if (x0_1) {
                x0_1->__release_weak();
            }
        }
        C_58fa0_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_590b0 {
struct C_590b0_6;
struct C_590b0;
struct C_590b0_1;
struct C_590b0_2;
struct C_590b0_3;
struct C_590b0_4;
struct C_590b0_5;
struct C_590b0_7;
struct C_590b0_6 {
    void sub_0052a30(unsigned);
};
struct C_590b0 {
    void f_590b0();
    char _0[0x2b0];
    C_590b0_6 m2b0;
    char _2b1[0x16f];
    C_590b0_1* m420;
    Owner* m428;
};
struct C_590b0_1 {
    void sub_0adee60();
};
struct C_590b0_2 {
    char _0[0x5d8];
    C_590b0_7* m5d8;
};
struct C_590b0_3 {
    void sub_00546c0() noexcept;
};
struct C_590b0_4 {
    C_590b0_2* m0;
};
struct C_590b0_5 {
    void* m0;
};
struct C_590b0_7 {
    void sub_0df46a0(unsigned);
};
void sub_0007370(unsigned);
void sub_001bcf0();
extern C_590b0_4 data_1c97188;
extern C_590b0_5 data_1c97190;
LOCAL void C_590b0::f_590b0() {
    Owner* x0_1;
    C_590b0_1* x0_3;
    C_590b0_2* x0_8;
    C_590b0_2* x0_9;
    C_590b0_3* x19_1;
    C_590b0_2* x20_2;
    x0_1 = m428;
    if (x0_1) {
        x19_1 = (C_590b0_3*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m420;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_00546c0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0adee60();
        cw.on = false;
    }
    cw.on = true;
    m2b0.sub_0052a30(2);
    cw.on = false;
    x20_2 = data_1c97188.m0;
    if (!x20_2) {
        cw.on = true;
        x0_8 = (C_590b0_2*)::operator new(1728);
        cw.on = false;
        x20_2 = x0_8;
        {
        auto c14_ = [&]() INLINE {
            ::operator delete(x20_2);
            x19_1->sub_00546c0();
        };
        Guard<decltype(c14_)> c14{c14_, true};
        sub_0007370((unsigned)(unsigned long)x0_8);
        c14.on = false;
        }
        x0_9 = data_1c97188.m0;
        data_1c97188.m0 = x20_2;
        if (x0_9) {
            ((void (*)(unsigned long))data_1c97190.m0)((unsigned long)x0_9);
            x20_2 = data_1c97188.m0;
        }
        data_1c97190.m0 = (void*)sub_001bcf0;
    }
    cw.on = true;
    x20_2->m5d8->sub_0df46a0(0);
    cw.on = false;
    cw.on = true;
    x19_1->sub_00546c0();
    cw.on = false;
}
}

namespace at_59460 {
struct C_59460;
struct C_59460_1;
struct C_59460_2;
struct C_59460_3;
struct C_59460_4;
struct C_59460_5;
struct C_59460 {
    unsigned f_59460(C_59460_3* x1);
    C_59460_2* m0;
};
struct C_59460_1 {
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
struct C_59460_2 {
    C_59460_1* m0;
    Owner* m8;
};
struct C_59460_3 {
    C_59460_1* m0;
    Owner* m8;
};
struct C_59460_4 {
    unsigned char m0;
};
struct C_59460_5 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b518a8;
extern C_59460_4 data_1cab608;
extern C_59460_5 data_1cab610;
unsigned C_59460::f_59460(C_59460_3* x1) {
    C_59460_1* x20_1;
    Owner* x20_2;
    Owner* x8_6;
    C_59460_2* x9_1;
    x20_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab608.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab608) != 0) {
        goto n7;
    }
L5948c:;
    if (!x20_1) {
        goto L5956c;
    }
L59490:;
    if (x20_1->v13(&data_1cab610) >> 0 & 1) {
        goto L5951c;
    }
n3:;
    x8_6 = nullptr;
    x20_1 = nullptr;
L594b4:;
    x9_1 = m0;
    x9_1->m0 = x20_1;
    x20_2 = x9_1->m8;
    x9_1->m8 = x8_6;
    if (x20_2) {
        goto n5;
    }
L594c8:;
    return (unsigned long)(m0->m0 == nullptr);
n5:;
    x20_2->__release_shared();
    goto L594c8;
L5951c:;
    x8_6 = x1->m8;
    if (!x8_6) {
        goto L594b4;
    }
n6:;
    x8_6->__add_shared();
    goto L594b4;
n7:;
    data_1cab610.m0 = &data_1b518a8;
    __cxa_guard_release(&data_1cab608);
    if (x20_1) {
        goto L59490;
    }
L5956c:;
    x8_6 = nullptr;
    goto L594b4;
}
}

namespace at_59c70 {
struct C_59c70;
struct C_59c70_1;
struct C_59c70 {
    void f_59c70();
    char _0[0x6d0];
    C_59c70_1* m6d0;
    C_59c70_1* m6d8;
};
struct C_59c70_1 {
    char _0[0x8];
    Owner* m8;
};
void C_59c70::f_59c70() {
    C_59c70_1* x21_1;
    C_59c70_1* x20_1 = m6d0;
    C_59c70_1* x8_1 = m6d8;
    if (x8_1 != x20_1) {
        do {
            Owner* x0_1 = x8_1[-1].m8;
            x21_1 = x8_1 - 1;
            if (x0_1) {
                x0_1->__release_weak();
            }
            x8_1 = x21_1;
        } while (x20_1 != x21_1);
    }
    m6d8 = x20_1;
}
}

namespace at_5a350 {
struct C_5a350;
struct C_5a350_2;
struct C_5a350_1;
struct C_5a350 {
    void f_5a350(void* x1);
    void* m0;
    C_5a350_1* m8;
};
struct C_5a350_2 {
    void sub_00664f0(void*);
    void* m0;
};
struct C_5a350_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_5a350_2 m20;
    void* m28;
    C_5a350_1* m30;
    char _38[0x348];
    void* m380;
    void* m388;
    unsigned char m390;
    char _391[0x7];
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b53298;
extern char data_1b532d0;
void C_5a350::f_5a350(void* x1) {
    C_5a350_1* x0_2;
    C_5a350_1* x0_4;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_5a350_1*)::operator new(960);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1b53298;
    cw.on = true;
    x0_2->m20.sub_00664f0(x1);
    cw.on = false;
    x0_4 = x0_2->m30;
    x0_2->m380 = nullptr;
    x0_2->m388 = nullptr;
    x0_2->m20.m0 = &data_1b532d0;
    x0_2->m390 = 0;
    x0_2->m398 = nullptr;
    x0_2->m3a0 = nullptr;
    x0_2->m3a8 = nullptr;
    x0_2->m3b0 = nullptr;
    m0 = &x0_2->m20;
    m8 = x0_2;
    if (x0_4) {
        goto L5a44c;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
L5a3fc:;
    ((Owner*)x0_2)->__release_shared();
L5a410:;
    return;
L5a44c:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto L5a410;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto L5a3fc;
}
}

namespace at_5a4a0 {
struct C_5a4a0;
struct C_5a4a0_1;
struct C_5a4a0_2;
struct C_5a4a0 {
    void sub_001da50();
    void f_5a4a0();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_5a4a0_1* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_5a4a0_2* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x2f];
    Owner* m368;
    char _370[0x10];
    Owner* m380;
    char _388[0x8];
    Owner* m390;
};
struct C_5a4a0_1 {
    void sub_005cd50();
};
struct C_5a4a0_2 {
    void sub_005cd50();
};
extern char data_1b532d0;
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
extern char data_1b53f50;
void C_5a4a0::f_5a4a0() {
    Owner* x20_1 = m390;
    m0 = &data_1b532d0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m380;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m368;
    m0 = &data_1b53f50;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
}
}

namespace at_5af00 {
struct C_5af00 {
    void sub_00667c0();
    void f_5af00();
    char _0[0x378];
    void* m378;
    Owner* m380;
    void* m388;
    Owner* m390;
};
void C_5af00::f_5af00() {
    Owner* x20_1 = m380;
    m378 = nullptr;
    m380 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m390;
    m388 = nullptr;
    m390 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_00667c0();
}
}

namespace at_5b8e0 {
struct C_5b8e0;
struct C_5b8e0_1;
struct C_5b8e0_2;
struct C_5b8e0_3;
struct C_5b8e0 {
    void f_5b8e0();
    char _0[0x250];
    C_5b8e0_1* m250;
    char _258[0x118];
    unsigned char m370;
    char _371[0x7];
    C_5b8e0_2* m378;
    char _380[0x8];
    C_5b8e0_3* m388;
};
struct C_5b8e0_1 {
    unsigned sub_0023490(unsigned);
};
struct C_5b8e0_2 {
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
struct C_5b8e0_3 {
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
void C_5b8e0::f_5b8e0() {
    if (m250->sub_0023490(1) >> 0 & 1) {
        unsigned x8_1 = m370;
        if (x8_1 != 0) {
            if (x8_1 != 2) {
                if (x8_1 == 1) {
                    m378->v21(0);
                    m388->v21(1);
                }
            } else {
                m378->v21(1);
                m388->v21(0);
            }
            m370 = 0;
        }
    }
}
}

namespace at_5c670 {
struct C_5c670;
struct C_5c670_1;
struct C_5c670 {
    void f_5c670();
    char _0[0x8];
    C_5c670_1* m8;
};
struct C_5c670_1 {
    char _0[0x370];
    unsigned char m370;
};
void C_5c670::f_5c670() {
    m8->m370 = 2;
}
}

namespace at_5c710 {
struct C_5c710;
struct C_5c710_1;
struct C_5c710 {
    void f_5c710();
    char _0[0x8];
    C_5c710_1* m8;
};
struct C_5c710_1 {
    char _0[0x370];
    unsigned char m370;
};
void C_5c710::f_5c710() {
    m8->m370 = 1;
}
}

namespace at_5ce50 {
struct C_5ce50;
struct C_5ce50_1;
struct C_5ce50 {
    void f_5ce50();
    void* m0;
    char _8[0x18];
    C_5ce50_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_5ce50_1 {
    void sub_005cd50();
};
extern char data_1b53550;
void C_5ce50::f_5ce50() {
    m0 = &data_1b53550;
    m38.~recursive_mutex();
    m20->sub_005cd50();
    ::operator delete(this);
}
}

namespace at_5d720 {
struct C_5d720;
struct C_5d720_1;
struct C_5d720_2;
struct C_5d720 {
    void f_5d720();
    C_5d720_1* m0;
    C_5d720_1* m8;
};
struct C_5d720_1 {
    char _0[0x20];
    C_5d720_2* m20;
    char _28[0x8];
};
struct C_5d720_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_5d720::f_5d720() {
    C_5d720_1* x20_1 = m0;
    if (x20_1) {
        C_5d720_1* x21_1 = m8;
        C_5d720_1* x0_2 = x20_1;
        if (x21_1 != x20_1) {
            do {
                C_5d720_2* x0_1 = x21_1[-1].m20;
                x21_1 = x21_1 - 1;
                if ((void*)x21_1 == (void*)x0_1) {
                    x0_1->v4();
                } else {
                    if (x0_1) {
                        x0_1->v5();
                    }
                }
            } while ((unsigned long)x21_1 != (unsigned long)x20_1);
            x0_2 = m0;
        }
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_5e230 {
struct C_5e230 {
    void* sub_001bdb0(void*);
    void* f_5e230(void* x1);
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
    char _2d8[0x8];
    void* m2e0;
    unsigned m2e8;
    unsigned char m2ec;
    char _2ed[0x23];
    void* m310;
    char _318[0x8];
    void* m320;
    char _328[0x90];
    void* m3b8;
    unsigned char m3c0;
    char _3c1[0x7];
    void* m3c8;
    void* m3d0;
    void* m3d8;
    unsigned long m3e0;
    unsigned char m3e8;
    char _3e9[0x7];
    void* m3f0;
    void* m3f8;
    unsigned char m400;
};
extern char data_1b53630;
extern char data_1b537a0;
extern char data_1b537d0;
void* C_5e230::f_5e230(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1b53630;
    m2e8 = 0;
    m2ec = 0;
    m2d0 = nullptr;
    m2c8 = nullptr;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    *(unsigned short*)((char*)this + 749) = 65535;
    m2e0 = &data_1b537a0;
    m3b8 = &data_1b537d0;
    m3e0 = 0xffff0000bf800000ul;
    m310 = nullptr;
    m320 = nullptr;
    m3c0 = 0;
    m3d8 = nullptr;
    m3d0 = nullptr;
    unsigned x8_11 = ma4 | 129;
    m3c8 = nullptr;
    m3e8 = 0;
    m400 = 0;
    m3f8 = nullptr;
    m3f0 = nullptr;
    ma4 = x8_11;
    return x0_1;
}
}

namespace at_5f060 {
struct C_5f060 {
    void sub_001de40();
    void f_5f060();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
};
void C_5f060::f_5f060() {
    Owner* x20_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001de40();
}
}

namespace at_5f8d0 {
struct C_5f8d0_2;
struct C_5f8d0;
struct C_5f8d0_1;
struct C_5f8d0_2 {
    void sub_005fb20(unsigned);
};
struct C_5f8d0 {
    void f_5f8d0();
    char _0[0x250];
    C_5f8d0_1* m250;
    char _258[0x88];
    C_5f8d0_2 m2e0;
    char _2e1[0x11f];
    unsigned char m400;
};
struct C_5f8d0_1 {
    unsigned sub_0023490(void*);
};
void C_5f8d0::f_5f8d0() {
    m400 = m250->sub_0023490(nullptr) & 1;
    m2e0.sub_005fb20(0);
}
}

namespace at_5f910 {
struct C_5f910 {
    unsigned long f_5f910();
    char _0[0xa0];
    unsigned short ma0;
};
unsigned long C_5f910::f_5f910() {
    return (unsigned long)(ma0 == 502);
}
}

namespace at_5fa10 {
struct C_5fa10_2;
struct C_5fa10;
struct C_5fa10_1;
struct C_5fa10_2 {
    void sub_005fb20(unsigned);
};
struct C_5fa10 {
    void f_5fa10();
    char _0[0x250];
    C_5fa10_1* m250;
    char _258[0x88];
    C_5fa10_2 m2e0;
    char _2e1[0x11f];
    unsigned char m400;
};
struct C_5fa10_1 {
    unsigned sub_0023490(void*);
};
void C_5fa10::f_5fa10() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        return;
    }
    m400 = 0;
    m2e0.sub_005fb20(0);
}
}

namespace at_5fa70 {
struct C_5fa70_1;
struct C_5fa70;
struct C_5fa70_1 {
    void sub_005fb20(unsigned);
};
struct C_5fa70 {
    void f_5fa70();
    char _0[0x2e0];
    C_5fa70_1 m2e0;
    char _2e1[0x10f];
    void* m3f0;
    Owner* m3f8;
};
void C_5fa70::f_5fa70() {
    Owner* x0_2;
    void* x8_901;
    Owner* x0_1 = m3f8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_901 = nullptr;
    } else {
        x8_901 = m3f0;
    }
    bool x21_1 = isAlive((const void*)x8_901);
    if (x0_2) {
        x0_2->__release_shared();
    }
    if (!x21_1) {
        m2e0.sub_005fb20(1);
        return;
    }
}
}

}
// family 0x0051c50 _ZN3per8at_51c507C_51c507f_51c50EPv
// family 0x00530e0 _ZN3per8at_530e07C_530e07f_530e0EPNS0_9C_530e0_3E
// family 0x00533b0 _ZN3per8at_533b07C_533b07f_533b0EPNS0_9C_533b0_5E
// family 0x0053e90 _ZN3per8at_53e907C_53e907f_53e90EPNS0_9C_53e90_2E
// family 0x00543a0 _ZN3per8at_543a07f_543a0Ev
// family 0x00544a0 _ZN3per8at_544a07f_544a0Ev
// family 0x00545c0 _ZN3per8at_545c07C_545c07f_545c0Ev
// family 0x0054630 _ZN3per8at_546307C_546307f_54630Ev
// family 0x00557b0 _ZN3per8at_557b07C_557b07f_557b0Ev
// family 0x0057600 _ZN3per8at_576007C_576007f_57600Ev
// family 0x0057c30 _ZN3per8at_57c307C_57c307f_57c30Ev
// family 0x0058fa0 _ZN3per8at_58fa07C_58fa07f_58fa0Ev
// family 0x00590b0 _ZN3per8at_590b07C_590b07f_590b0Ev
// family 0x0059460 _ZN3per8at_594607C_594607f_59460EPNS0_9C_59460_3E
// family 0x0059c70 _ZN3per8at_59c707C_59c707f_59c70Ev
// family 0x005a350 _ZN3per8at_5a3507C_5a3507f_5a350EPv
// family 0x005a4a0 _ZN3per8at_5a4a07C_5a4a07f_5a4a0Ev
// family 0x005af00 _ZN3per8at_5af007C_5af007f_5af00Ev
// family 0x005b8e0 _ZN3per8at_5b8e07C_5b8e07f_5b8e0Ev
// family 0x005c670 _ZN3per8at_5c6707C_5c6707f_5c670Ev
// family 0x005c710 _ZN3per8at_5c7107C_5c7107f_5c710Ev
// family 0x005ce50 _ZN3per8at_5ce507C_5ce507f_5ce50Ev
// family 0x005d720 _ZN3per8at_5d7207C_5d7207f_5d720Ev
// family 0x005e230 _ZN3per8at_5e2307C_5e2307f_5e230EPv
// family 0x005f060 _ZN3per8at_5f0607C_5f0607f_5f060Ev
// family 0x005f8d0 _ZN3per8at_5f8d07C_5f8d07f_5f8d0Ev
// family 0x005f910 _ZN3per8at_5f9107C_5f9107f_5f910Ev
// family 0x005fa10 _ZN3per8at_5fa107C_5fa107f_5fa10Ev
// family 0x005fa70 _ZN3per8at_5fa707C_5fa707f_5fa70Ev
