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
namespace at_961570 {
struct C_961570;
struct C_961570_1;
struct C_961570_2;
struct C_961570_3;
struct C_961570 {
    void f_961570();
    C_961570_2* m0;
    Owner* m8;
};
struct C_961570_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_961570_2 {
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
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    char _8[0x3b];
    unsigned char m43;
    char _44[0x4];
    C_961570_3* m48;
    Owner* m50;
};
struct C_961570_3 {
    char _0[0x43];
    unsigned char m43;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_961570::f_961570() {
    Owner* x0_1;
    C_961570_1* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    C_961570_2* x20_2;
    bool x23_1;
    C_961570_3* x8_4;
    auto cw_ = [&]() INLINE {
        if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto L96165c;
    }
n1:;
    x0_2 = (C_961570_1*)x0_1->lock();
    if (!x0_2) {
        goto L96165c;
    }
n2:;
    x20_2 = m0;
    ((Owner*)x0_2)->__add_shared();
    if (!x20_2) {
        goto L961670;
    }
n3:;
    if (x20_2->m43 >> 6 & 1) {
        goto L96161c;
    }
n4:;
    x0_3 = x20_2->m50;
    if (!x0_3) {
        goto lock1z;
    }
n5:;
    x0_4 = x0_3->lock();
    goto lock1y;
lock1z:;
    x0_4 = nullptr;
lock1y:;
    if (!x0_4) {
        goto lock1o;
    }
lock1g:;
    x8_4 = x20_2->m48;
    goto n6;
lock1o:;
    x8_4 = nullptr;
n6:;
    if (!x8_4) {
        goto L961678;
    }
n7:;
    x23_1 = (x8_4->m43 & 64) == 0;
L9615e8:;
    if (!x0_4) {
        goto L961620;
    }
lock2r:;
    x0_4->__release_shared();
    goto L961620;
L96161c:;
    x23_1 = 0;
L961620:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L961680;
    }
n9:;
    if (x23_1 == 0) {
        goto L961648;
    }
L961638:;
    cw.on = true;
    x20_2->v101();
    cw.on = false;
L961648:;
    ((Owner*)x0_2)->__release_shared();
L96165c:;
    return;
L961670:;
    x23_1 = 0;
    goto L961620;
L961678:;
    x23_1 = 0;
    goto L9615e8;
L961680:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (!(x23_1 >> 0 & 1)) {
        goto L961648;
    }
    goto L961638;
    x23_1 = 0;
    goto L961620;
    x23_1 = 0;
    goto L961620;
}
}

namespace at_9624d0 {
struct C_9624d0_0;
struct C_9624d0_1;
struct C_9624d0_2;
struct C_9624d0_3;
struct C_9624d0_4;
struct C_9624d0_5;
struct C_9624d0_0 {
    C_9624d0_0() {}
    C_9624d0_0(const C_9624d0_0&);
    C_9624d0_2* m0;
    void* m8;
};
struct C_9624d0_1 {
    void sub_0962540(void*, void*, void*, unsigned, float);
    C_9624d0_2* m0;
    void* m8;
};
struct C_9624d0_2 {
    void* m0;
};
struct C_9624d0_3 {
    void* m0;
};
struct C_9624d0_4 {
    unsigned char m0;
};
struct C_9624d0_5 {
    float m0;
};
C_9624d0_0 f_9624d0(void* x0, void* x1, C_9624d0_3* x2, C_9624d0_4* x3, C_9624d0_5* x4) {
    C_9624d0_0 result;
    C_9624d0_1 fr0;
    void* x8_1 = x2->m0;
    float s0_1 = x4->m0;
    unsigned x4_1 = x3->m0;
    fr0.sub_0962540(((char*)x0 + 8), x1, x8_1, x4_1, s0_1);
    C_9624d0_2* x8_2 = fr0.m0;
    if (x8_2) {
        x8_2 = (C_9624d0_2*)((char*)x8_2 + *(unsigned long*)((char*)x8_2->m0 - 72));
    }
    void* x9_4 = fr0.m8;
    result.m0 = x8_2;
    result.m8 = x9_4;
    return result;
}
}

namespace at_962620 {
struct C_962620;
struct C_962620_1;
struct C_962620_2;
struct C_962620_3;
struct C_962620_4;
struct C_962620 {
    void f_962620(void* x1, C_962620_4* x2, void* x3, void* x4, unsigned p5);
    C_962620_1* m0;
    Owner* m8;
};
struct C_962620_1 {
    void* m0;
};
struct C_962620_2 {
    C_962620_1* m0;
    Owner* m8;
};
struct C_962620_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_962620_4 {
    void sub_0fcffd0(void*, unsigned, void*);
};
void lib_placedv_32(void*, void*, void*, void*, unsigned, void*, unsigned) __asm__("placedv:32");
void C_962620::f_962620(void* x1, C_962620_4* x2, void* x3, void* x4, unsigned p5) {
    Owner* x20_1;
    C_962620_1* x8_3;
    C_962620_2 fr20;
    C_962620_3 fr0;
    put<32, unsigned long, unsigned long, unsigned, unsigned long, unsigned>(this, x1, (unsigned long)x3, (unsigned long)x4, p5, (unsigned long)x4, p5);
    x8_3 = m0;
    if (x8_3) {
        x8_3 = (C_962620_1*)((char*)x8_3 + *(unsigned long*)((char*)x8_3->m0 - 64));
    }
    x20_1 = m8;
    fr20.m0 = x8_3;
    fr20.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x2->sub_0fcffd0(&fr20, 0, &fr0);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
}
}

namespace at_9629c0 {
struct C_9629c0_0;
struct C_9629c0_1;
struct C_9629c0_2;
struct C_9629c0_3;
struct C_9629c0_4;
struct C_9629c0_0 {
    C_9629c0_0() {}
    C_9629c0_0(const C_9629c0_0&);
    C_9629c0_2* m0;
    void* m8;
};
struct C_9629c0_1 {
    void sub_0962a20(void*, void*, unsigned, float);
    C_9629c0_2* m0;
    void* m8;
};
struct C_9629c0_2 {
    void* m0;
};
struct C_9629c0_3 {
    unsigned char m0;
};
struct C_9629c0_4 {
    float m0;
};
C_9629c0_0 f_9629c0(void* x0, void* x1, C_9629c0_3* x2, C_9629c0_4* x3) {
    C_9629c0_0 result;
    C_9629c0_1 fr0;
    float s0_1 = x3->m0;
    unsigned x3_1 = x2->m0;
    fr0.sub_0962a20(((char*)x0 + 8), x1, x3_1, s0_1);
    C_9629c0_2* x8_1 = fr0.m0;
    if (x8_1) {
        x8_1 = (C_9629c0_2*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 72));
    }
    void* x9_4 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_4;
    return result;
}
}

namespace at_962af0 {
struct C_962af0;
struct C_962af0_1;
struct C_962af0_2;
struct C_962af0_3;
struct C_962af0_4;
struct C_962af0 {
    void f_962af0(void* x1, C_962af0_4* x2, void* x3, unsigned p4);
    C_962af0_1* m0;
    Owner* m8;
};
struct C_962af0_1 {
    void* m0;
};
struct C_962af0_2 {
    C_962af0_1* m0;
    Owner* m8;
};
struct C_962af0_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_962af0_4 {
    void sub_0fcffd0(void*, unsigned, void*);
};
void lib_placedv_31(void*, void*, void*, unsigned, void*, unsigned) __asm__("placedv:31");
void C_962af0::f_962af0(void* x1, C_962af0_4* x2, void* x3, unsigned p4) {
    Owner* x20_1;
    C_962af0_1* x8_3;
    C_962af0_2 fr20;
    C_962af0_3 fr0;
    put<31, unsigned long, unsigned, unsigned long, unsigned>(this, x1, (unsigned long)x3, p4, (unsigned long)x3, p4);
    x8_3 = m0;
    if (x8_3) {
        x8_3 = (C_962af0_1*)((char*)x8_3 + *(unsigned long*)((char*)x8_3->m0 - 64));
    }
    x20_1 = m8;
    fr20.m0 = x8_3;
    fr20.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x2->sub_0fcffd0(&fr20, 0, &fr0);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
}
}

namespace at_962e90 {
struct C_962e90_4;
struct C_962e90;
struct C_962e90_1;
struct C_962e90_2;
struct C_962e90_3;
struct C_962e90_4 {
    void sub_0962eb0(void*, unsigned, float, float);
};
struct C_962e90 {
    void f_962e90(void* x1, C_962e90_1* x2, C_962e90_2* x3, C_962e90_3* x4);
    char _0[0x8];
    C_962e90_4 m8;
};
struct C_962e90_1 {
    float m0;
};
struct C_962e90_2 {
    unsigned char m0;
};
struct C_962e90_3 {
    float m0;
};
void C_962e90::f_962e90(void* x1, C_962e90_1* x2, C_962e90_2* x3, C_962e90_3* x4) {
    float s0_1 = x2->m0;
    float s1_1 = x4->m0;
    m8.sub_0962eb0(x1, x3->m0, s0_1, s1_1);
}
}

namespace at_966da0 {
struct C_966da0;
struct C_966da0_1;
struct C_966da0 {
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
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112(unsigned, unsigned);
    void f_966da0();
    char _8[0x38];
    unsigned m40;
    char _44[0x23c];
    C_966da0_1* m280;
};
struct C_966da0_1 {
    char _0[0xa0];
    unsigned ma0;
};
void C_966da0::f_966da0() {
    unsigned x1_2;
    if (!(m40 >> 31 & 1)) {
        C_966da0_1* x8_2 = m280;
        if (x8_2) {
            x1_2 = x8_2->ma0;
        } else {
            x1_2 = 0;
        }
        v112(x1_2, 0);
        return;
    }
    v112(0, 1);
}
}

namespace at_968a90 {
struct C_968a90_1;
struct C_968a90;
struct C_968a90_1 {
    void sub_0969720();
};
struct C_968a90 {
    void f_968a90();
    void* m0;
    C_968a90_1 m8;
};
extern char data_1bdd5d8;
void C_968a90::f_968a90() {
    m0 = &data_1bdd5d8;
    m8.sub_0969720();
}
}

namespace at_968ad0 {
struct C_968ad0;
struct C_968ad0_1;
struct C_968ad0 {
    void f_968ad0();
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    void* m68;
    Owner* m70;
};
struct C_968ad0_1 {
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    void* m68;
    Owner* m70;
};
extern char data_1bdd5d8;
void C_968ad0::f_968ad0() {
    C_968ad0_1* x0_2 = (C_968ad0_1*)::operator new(120);
    x0_2->m0 = &data_1bdd5d8;
    x0_2->m8 = m8;
    Owner* x8_4 = m10;
    x0_2->m10 = x8_4;
    if (x8_4) {
        x8_4->__add_weak();
    }
    x0_2->m18 = m18;
    Owner* x8_7 = m20;
    x0_2->m20 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    x0_2->m28 = m28;
    Owner* x8_9 = m30;
    x0_2->m30 = x8_9;
    if (x8_9) {
        x8_9->__add_shared();
    }
    x0_2->m38 = m38;
    Owner* x8_12 = m40;
    x0_2->m40 = x8_12;
    if (x8_12) {
        x8_12->__add_shared();
    }
    x0_2->m48 = m48;
    Owner* x8_14 = m50;
    x0_2->m50 = x8_14;
    if (x8_14) {
        x8_14->__add_shared();
    }
    x0_2->m58 = m58;
    Owner* x8_17 = m60;
    x0_2->m60 = x8_17;
    if (x8_17) {
        x8_17->__add_shared();
    }
    x0_2->m68 = m68;
    Owner* x8_19 = m70;
    x0_2->m70 = x8_19;
    if (x8_19) {
        x8_19->__add_shared();
    }
}
}

namespace at_968c30 {
struct C_968c30;
struct C_968c30_1;
struct C_968c30 {
    void f_968c30(C_968c30_1* x1);
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    void* m68;
    Owner* m70;
};
struct C_968c30_1 {
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    void* m68;
    Owner* m70;
};
extern char data_1bdd5d8;
void C_968c30::f_968c30(C_968c30_1* x1) {
    x1->m0 = &data_1bdd5d8;
    x1->m8 = m8;
    Owner* x8_4 = m10;
    x1->m10 = x8_4;
    if (x8_4) {
        x8_4->__add_weak();
    }
    x1->m18 = m18;
    Owner* x8_7 = m20;
    x1->m20 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    x1->m28 = m28;
    Owner* x8_9 = m30;
    x1->m30 = x8_9;
    if (x8_9) {
        x8_9->__add_shared();
    }
    x1->m38 = m38;
    Owner* x8_12 = m40;
    x1->m40 = x8_12;
    if (x8_12) {
        x8_12->__add_shared();
    }
    x1->m48 = m48;
    Owner* x8_14 = m50;
    x1->m50 = x8_14;
    if (x8_14) {
        x8_14->__add_shared();
    }
    x1->m58 = m58;
    Owner* x8_17 = m60;
    x1->m60 = x8_17;
    if (x8_17) {
        x8_17->__add_shared();
    }
    x1->m68 = m68;
    Owner* x8_19 = m70;
    x1->m70 = x8_19;
    if (x8_19) {
        x8_19->__add_shared();
    }
}
}

namespace at_9696b0 {
struct C_9696b0;
struct C_9696b0_1;
struct C_9696b0_3;
struct C_9696b0_2;
struct C_9696b0 {
    void f_9696b0();
    char _0[0x8];
    C_9696b0_1* m8;
};
struct C_9696b0_1 {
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
    virtual unsigned v17();
    char _8[0x3b];
    unsigned char m43;
    char _44[0x194];
    C_9696b0_2* m1d8;
    char _1e0[0xc9];
    unsigned char m2a9;
};
struct C_9696b0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_9696b0_2 {
    char _0[0x8];
    C_9696b0_3 m8;
};
void C_9696b0::f_9696b0() {
    C_9696b0_1* x19_1 = m8;
    if (!(x19_1->m43 >> 6 & 1) && !(x19_1->v17() >> 0 & 1)) {
        x19_1->m2a9 = 1;
    }
    C_9696b0_2* x0_3 = x19_1->m1d8;
    if (!x0_3) {
        return;
    }
    itself(x0_3->m8).v6();
}
}

namespace at_96a0e0 {
struct C_96a0e0;
struct C_96a0e0_1;
struct C_96a0e0 {
    void f_96a0e0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_96a0e0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_96a0e0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1bdd668;
void C_96a0e0::f_96a0e0() {
    m0 = &data_1bdd668;
    m18 = &data_1b5b5d0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_96a170 {
struct C_96a170;
struct C_96a170_1;
struct C_96a170 {
    void f_96a170();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_96a170_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_96a170_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bdd5a8;
void C_96a170::f_96a170() {
    m0 = &data_1bdd5a8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_96a1d0 {
struct C_96a1d0;
struct C_96a1d0_1;
struct C_96a1d0 {
    void f_96a1d0();
    void* m0;
    void* m8;
    char _10[0x18];
    C_96a1d0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_96a1d0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1bdd5a8;
void C_96a1d0::f_96a1d0() {
    m0 = &data_1bdd5a8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_96a2b0 {
struct C_96a2b0;
struct C_96a2b0_1;
struct C_96a2b0 {
    void f_96a2b0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_96a2b0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_96a2b0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bdd570;
extern char data_1bdd5a8;
void C_96a2b0::f_96a2b0() {
    m0 = &data_1bdd570;
    m18 = &data_1bdd5a8;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_96ba40 {
struct C_96ba40;
struct C_96ba40_1;
struct C_96ba40 {
    void f_96ba40();
    char _0[0x8];
    C_96ba40_1* m8;
};
struct C_96ba40_1 {
    char _0[0x58];
    unsigned char m58;
};
void C_96ba40::f_96ba40() {
    m8->m58 = 1;
}
}

namespace at_96bdd0 {
struct C_96bdd0;
struct C_96bdd0_1;
struct C_96bdd0_2;
struct C_96bdd0 {
    void sub_0943e90(void*, void*, void*);
    void f_96bdd0(void* x1);
    void* m0;
};
struct C_96bdd0_1 {
    void* m0;
    unsigned long m8;
};
struct C_96bdd0_2 {
    void* m0;
    void* m8;
};
extern char data_16c2903;
extern char data_1bdd998;
void C_96bdd0::f_96bdd0(void* x1) {
    C_96bdd0_1 fr10;
    C_96bdd0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c2903;
    fr10.m8 = 13;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bdd998;
}
}

namespace at_96c480 {
struct C_96c480_0;
struct C_96c480_1;
struct C_96c480_2;
struct C_96c480_0 {
    C_96c480_2* m0;
};
struct C_96c480_1 {
    void* m0;
};
struct C_96c480_2 {
    void sub_096c490(void*);
};
void f_96c480(void* x0, C_96c480_0* x1, C_96c480_1* x2) {
    x1->m0->sub_096c490(x2->m0);
}
}

namespace at_96c490 {
struct C_96c490_0;
struct C_96c490_1;
struct C_96c490_2;
struct C_96c490_3;
struct C_96c490_0 {
    unsigned char m0;
};
struct C_96c490_1 {
    unsigned char m0;
};
struct C_96c490_2 {
    unsigned char m0;
};
struct C_96c490_3 {
    C_96c490_2* m0;
    void* m8;
};
void sub_096c530(unsigned);
void sub_096c5a0(unsigned);
extern C_96c490_1 data_16d0a44;
extern char data_16d0a50;
extern C_96c490_0 data_16d2577;
extern char data_16d2591;
unsigned f_96c490(unsigned long x0, C_96c490_3* x1) {
    C_96c490_0* x10_4;
    unsigned x11_1;
    unsigned x12_1;
    unsigned x12_2;
    unsigned x13_1;
    void* x8_1;
    C_96c490_1* x8_3;
    unsigned x8_4;
    C_96c490_2* x9_1;
    x9_1 = x1->m0;
    if (!x9_1) {
        goto L96c4d4;
    }
n1:;
    x8_1 = x1->m8;
    if ((unsigned long)x8_1 != 12) {
        goto L96c4f0;
    }
n2:;
    x8_3 = &data_16d0a44;
L96c4bc:;
    if (x8_3 >= (__typeof__(x8_3))&data_16d0a50) {
        goto L96c4dc;
    }
n3:;
    x11_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x12_1 = x8_3->m0;
    x8_3 = x8_3 + 1;
    if (x11_1 == x12_1) {
        goto L96c4bc;
    }
L96c4d4:;
    x8_4 = 0;
    goto L96c4e4;
L96c4dc:;
    sub_096c530((unsigned)x0);
L96c4e0:;
    x8_4 = 1;
L96c4e4:;
    return x8_4;
L96c4f0:;
    if ((unsigned long)x8_1 != 26) {
        goto L96c4d4;
    }
n5:;
    x10_4 = &data_16d2577;
L96c508:;
    if (x10_4 >= (__typeof__(x10_4))&data_16d2591) {
        goto L96c528;
    }
n6:;
    x12_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x8_4 = 0;
    x13_1 = x10_4->m0;
    x10_4 = x10_4 + 1;
    if (x12_2 == x13_1) {
        goto L96c508;
    }
    goto L96c4e4;
L96c528:;
    sub_096c5a0((unsigned)x0);
    goto L96c4e0;
}
}

namespace at_96c680 {
struct C_96c680_0;
struct C_96c680_1;
struct C_96c680_0 {
    C_96c680_1* m0;
};
struct C_96c680_1 {
    unsigned m0;
};
extern C_96c680_0 data_1cc1360;
unsigned f_96c680() {
    return data_1cc1360.m0->m0 & 1;
}
}

namespace at_96c8d0 {
struct C_96c8d0_0;
struct C_96c8d0_1;
struct C_96c8d0_2;
struct C_96c8d0_3;
struct C_96c8d0_0 {
    unsigned char m0;
};
struct C_96c8d0_1 {
    unsigned char m0;
};
struct C_96c8d0_2 {
    unsigned char m0;
};
struct C_96c8d0_3 {
    C_96c8d0_2* m0;
    void* m8;
};
void sub_096c970(unsigned);
void sub_096c9e0(unsigned);
extern C_96c8d0_0 data_16ccf8c;
extern char data_16ccf97;
extern C_96c8d0_1 data_16dfcd4;
extern char data_16dfce1;
unsigned f_96c8d0(unsigned long x0, C_96c8d0_3* x1) {
    C_96c8d0_0* x10_4;
    unsigned x11_1;
    unsigned x12_1;
    unsigned x12_2;
    unsigned x13_1;
    void* x8_1;
    C_96c8d0_1* x8_3;
    unsigned x8_4;
    C_96c8d0_2* x9_1;
    x9_1 = x1->m0;
    if (!x9_1) {
        goto L96c914;
    }
n1:;
    x8_1 = x1->m8;
    if ((unsigned long)x8_1 != 13) {
        goto L96c930;
    }
n2:;
    x8_3 = &data_16dfcd4;
L96c8fc:;
    if (x8_3 >= (__typeof__(x8_3))&data_16dfce1) {
        goto L96c91c;
    }
n3:;
    x11_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x12_1 = x8_3->m0;
    x8_3 = x8_3 + 1;
    if (x11_1 == x12_1) {
        goto L96c8fc;
    }
L96c914:;
    x8_4 = 0;
    goto L96c924;
L96c91c:;
    sub_096c970((unsigned)x0);
L96c920:;
    x8_4 = 1;
L96c924:;
    return x8_4;
L96c930:;
    if ((unsigned long)x8_1 != 11) {
        goto L96c914;
    }
n5:;
    x10_4 = &data_16ccf8c;
L96c948:;
    if (x10_4 >= (__typeof__(x10_4))&data_16ccf97) {
        goto L96c968;
    }
n6:;
    x12_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x8_4 = 0;
    x13_1 = x10_4->m0;
    x10_4 = x10_4 + 1;
    if (x12_2 == x13_1) {
        goto L96c948;
    }
    goto L96c924;
L96c968:;
    sub_096c9e0((unsigned)x0);
    goto L96c920;
}
}

namespace at_96c970 {
struct C_96c970_0;
struct C_96c970_1;
struct C_96c970_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_96c970_1* m20;
    char _28[0x8];
};
struct C_96c970_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bddea0;
void* f_96c970(void* x0) {
    C_96c970_0 fr0;
    fr0.m0 = &data_1bddea0;
    fr0.m20 = (C_96c970_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_96c970_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    return x0;
}
}

namespace at_96c9e0 {
struct C_96c9e0_0;
struct C_96c9e0_1;
struct C_96c9e0_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_96c9e0_1* m20;
    char _28[0x8];
};
struct C_96c9e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bdde58;
void* f_96c9e0(void* x0) {
    C_96c9e0_0 fr0;
    fr0.m0 = &data_1bdde58;
    fr0.m20 = (C_96c9e0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_96c9e0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    return x0;
}
}

namespace at_96ccb0 {
struct C_96ccb0_0;
struct C_96ccb0_1;
struct C_96ccb0_2;
struct C_96ccb0_0 {
    void sub_0011b70(void*) noexcept;
    C_96ccb0_2* m0;
    Owner* m8;
};
struct C_96ccb0_1 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_96ccb0_2 {
    char _0[0x648];
    unsigned m648;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_96ccb0() {
    C_96ccb0_0 fr0;
    fr0.sub_0011b70(((C_96ccb0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    C_96ccb0_2* x8_2 = fr0.m0;
    if (x8_2) {
        x8_2->m648 = 0;
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

}
// family 0x0961570 _ZN3per9at_9615708C_9615708f_961570Ev
// family 0x09624d0 _ZN3per9at_9624d08f_9624d0EPvS1_PNS0_10C_9624d0_3EPNS0_10C_9624d0_4EPNS0_10C_9624d0_5E
// family 0x0962620 _ZN3per9at_9626208C_9626208f_962620EPvPNS0_10C_962620_4ES2_S2_j
// family 0x09629c0 _ZN3per9at_9629c08f_9629c0EPvS1_PNS0_10C_9629c0_3EPNS0_10C_9629c0_4E
// family 0x0962af0 _ZN3per9at_962af08C_962af08f_962af0EPvPNS0_10C_962af0_4ES2_j
// family 0x0962e90 _ZN3per9at_962e908C_962e908f_962e90EPvPNS0_10C_962e90_1EPNS0_10C_962e90_2EPNS0_10C_962e90_3E
// family 0x0966da0 _ZN3per9at_966da08C_966da08f_966da0Ev
// family 0x0968a90 _ZN3per9at_968a908C_968a908f_968a90Ev
// family 0x0968ad0 _ZN3per9at_968ad08C_968ad08f_968ad0Ev
// family 0x0968c30 _ZN3per9at_968c308C_968c308f_968c30EPNS0_10C_968c30_1E
// family 0x09696b0 _ZN3per9at_9696b08C_9696b08f_9696b0Ev
// family 0x096a0e0 _ZN3per9at_96a0e08C_96a0e08f_96a0e0Ev
// family 0x096a170 _ZN3per9at_96a1708C_96a1708f_96a170Ev
// family 0x096a1d0 _ZN3per9at_96a1d08C_96a1d08f_96a1d0Ev
// family 0x096a2b0 _ZN3per9at_96a2b08C_96a2b08f_96a2b0Ev
// family 0x096ba40 _ZN3per9at_96ba408C_96ba408f_96ba40Ev
// family 0x096bdd0 _ZN3per9at_96bdd08C_96bdd08f_96bdd0EPv
// family 0x096c480 _ZN3per9at_96c4808f_96c480EPvPNS0_10C_96c480_0EPNS0_10C_96c480_1E
// family 0x096c490 _ZN3per9at_96c4908f_96c490EmPNS0_10C_96c490_3E
// family 0x096c680 _ZN3per9at_96c6808f_96c680Ev
// family 0x096c8d0 _ZN3per9at_96c8d08f_96c8d0EmPNS0_10C_96c8d0_3E
// family 0x096c970 _ZN3per9at_96c9708f_96c970EPv
// family 0x096c9e0 _ZN3per9at_96c9e08f_96c9e0EPv
// family 0x096ccb0 _ZN3per9at_96ccb08f_96ccb0Ev
