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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; };
}}

namespace per {
namespace at_8c40c0 {
struct C_8c40c0;
struct C_8c40c0_1;
struct C_8c40c0 {
    void sub_0946ae0() noexcept;
    void f_8c40c0() noexcept;
    char _0[0x318];
    void* m318;
    C_8c40c0_1* m320;
    void* m328;
    unsigned m330;
    char _334[0x4];
    std::__1::recursive_mutex m338;
};
struct C_8c40c0_1 {
    void sub_00d7b40() noexcept;
};
void C_8c40c0::f_8c40c0() noexcept {
    sub_0946ae0();
    m338.lock();
    __atomic_store_n(&m330, 0, __ATOMIC_RELEASE);
    m320->sub_00d7b40();
    m328 = nullptr;
    m318 = &m320;
    m320 = nullptr;
    m338.unlock();
}
}

namespace at_8c5010 {
struct C_8c5010;
struct C_8c5010_1;
struct C_8c5010_2;
struct C_8c5010_3;
struct C_8c5010_4;
struct C_8c5010 {
    void sub_0954610(void*);
    void f_8c5010();
};
struct C_8c5010_1 {
    char _0[0xc4];
    unsigned mc4;
    unsigned char mc8;
};
struct C_8c5010_2 {
    char _0[0xc4];
    unsigned mc4;
    unsigned char mc8;
    char _c9[0x3];
    float mcc;
    unsigned char md0;
    char _d1[0x3];
    float md4;
    unsigned char md8;
    char _d9[0x3];
    float mdc;
    unsigned char me0;
};
struct C_8c5010_3 {
    void sub_08c7cf0(void*);
    C_8c5010_1* m0;
    Owner* m8;
};
struct C_8c5010_4 {
    V4 sub_08c7cf0(void*);
    C_8c5010_2* m0;
    Owner* m8;
};
void C_8c5010::f_8c5010() {
    V4 q0_4;
    Owner* x19_2;
    Owner* x20_1;
    bool x21_1;
    C_8c5010_1* x8_1;
    C_8c5010_2* x8_6;
    C_8c5010_3 fr10;
    C_8c5010_4 fr0;
    fr10.sub_08c7cf0(this);
    x8_1 = fr10.m0;
    x21_1 = x8_1->mc8 == 3 && x8_1->mc4 == 54786;
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        fr0.sub_08c7cf0(this);
        x8_6 = fr0.m0;
        if (x8_6->mc8 != 3 || x8_6->mc4 != 54786 || (x8_6->md0 | 1) != 3 || (x8_6->md8 | 1) != 3 || (x8_6->me0 | 1) != 3) {
            q0_4 = *(V4*)&nn::util::Vector3f::ConstantZero;
        } else {
            q0_4 = vPut(vPut(vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x8_6->mcc), 1, x8_6->md4), 2, x8_6->mdc);
        }
        *(V4*)&fr10 = q0_4;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_0954610(&fr10);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_8c51d0 {
struct C_8c51d0;
struct C_8c51d0_1;
struct C_8c51d0_2;
struct C_8c51d0_3;
struct C_8c51d0 {
    unsigned sub_0957400(void*);
    unsigned f_8c51d0(void* x1);
    char _0[0xd8];
    C_8c51d0_1* md8;
    Owner* me0;
};
struct C_8c51d0_1 {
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
    virtual void v16(unsigned);
};
struct C_8c51d0_2 {
    void sub_08c7cf0(void*);
    C_8c51d0_3* m0;
    Owner* m8;
};
struct C_8c51d0_3 {
    char _0[0x308];
    float m308;
};
unsigned C_8c51d0::f_8c51d0(void* x1) {
    float s8_1;
    unsigned x0_4;
    C_8c51d0_1* x0_5;
    Owner* x19_2;
    Owner* x21_1;
    C_8c51d0_2 fr0;
    fr0.sub_08c7cf0(this);
    x21_1 = fr0.m8;
    s8_1 = fr0.m0->m308;
    if (x21_1) {
        x21_1->__release_shared();
    }
    if (s8_1 > 0.0f || !(sub_0957400(x1) >> 0 & 1)) {
        x0_4 = 0;
    } else {
        x0_5 = md8;
        x19_2 = me0;
        if (x19_2) {
            x19_2->__add_shared();
        }
        {
        auto c6_ = [&]() INLINE {
            if (x19_2) {
                x19_2->__release_shared();
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        x0_5->v16(0);
        c6.on = false;
        }
        if (x19_2) {
            x19_2->__release_shared();
        }
        x0_4 = 1;
    }
    return x0_4;
}
}

namespace at_8c5330 {
struct C_8c5330;
struct C_8c5330_1;
struct C_8c5330_2;
struct C_8c5330_3;
struct C_8c5330 {
    void f_8c5330();
    char _0[0x2e4];
    unsigned char m2e4;
};
struct C_8c5330_1 {
    void sub_08c7cf0(void*);
    C_8c5330_3* m0;
    Owner* m8;
};
struct C_8c5330_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_8c5330_3 {
    char _0[0x30c];
    float m30c;
};
void lib_placedv_116(void*, void*) __asm__("placedv:116");
void C_8c5330::f_8c5330() {
    Owner* x19_2;
    Owner* x19_3;
    C_8c5330_1 fr10;
    C_8c5330_2 fr0;
    if (m2e4 == 0) {
        fr10.sub_08c7cf0(this);
        m2e4 = 1;
        if (fr10.m0->m30c >= 0.10000000149011612f) {
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_1e = fr10.m8;
                if (x20_1e) {
                    x20_1e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            put<116>(&fr0, this);
            c4.on = false;
            }
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
        x19_3 = fr10.m8;
        if (x19_3) {
            x19_3->__release_shared();
        }
    }
}
}

namespace at_8c5530 {
struct C_8c5530 {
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
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132(unsigned);
    void sub_0957d80();
    void f_8c5530();
};
void C_8c5530::f_8c5530() {
    sub_0957d80();
    v132(0);
}
}

namespace at_8c56c0 {
struct C_8c56c0_0;
struct C_8c56c0_1;
struct C_8c56c0_2;
struct C_8c56c0_3;
struct C_8c56c0_0 {
    char _0[0x28];
    C_8c56c0_1* m28;
    unsigned m30;
};
struct C_8c56c0_1 {
    char _0[0x2d8];
    Owner* m2d8;
    C_8c56c0_0* m2e0;
};
struct C_8c56c0_2 {
    C_8c56c0_2() {}
    C_8c56c0_2(const C_8c56c0_2&);
    void* m0;
    void* m8;
};
struct C_8c56c0_3 {
    void sub_08c7cf0(void*);
    C_8c56c0_1* m0;
    Owner* m8;
};
void lib_placedv_35(void*, void*, void*, unsigned) __asm__("placedv:35");
C_8c56c0_2 f_8c56c0(void* x0) {
    Owner* x19_1;
    Owner* x22_1;
    C_8c56c0_0* x23_1;
    C_8c56c0_1* x8_1;
    Owner* x8_3;
    C_8c56c0_1* x9_3;
    C_8c56c0_2 result;
    C_8c56c0_3 fr0;
    fr0.sub_08c7cf0(x0);
    x8_1 = fr0.m0;
    x19_1 = x8_1->m2d8;
    if (x19_1) {
        x19_1->__add_shared();
    }
    x23_1 = x8_1->m2e0;
    x22_1 = fr0.m8;
    if (x22_1) {
        x22_1->__release_shared();
    }
    x9_3 = x23_1->m28;
    x8_3 = (Owner*)x23_1->m30;
    fr0.m0 = x9_3;
    if (!x9_3) {
        x8_3 = nullptr;
    }
    fr0.m8 = x8_3;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x8_3) {
        result.m0 = nullptr;
        result.m8 = nullptr;
    } else {
        cw.on = true;
        put<35, unsigned long, unsigned>(&result, x0, (unsigned long)&fr0, 1);
        cw.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    return result;
}
}

namespace at_8c7480 {
float f_8c7480() {
    return 7.0f;
}
}

namespace at_8c7690 {
struct C_8c7690_0 {
    float m0;
};
extern C_8c7690_0 data_16af848;
float f_8c7690() {
    return data_16af848.m0;
}
}

namespace at_8c76a0 {
struct C_8c76a0_1;
struct C_8c76a0;
struct C_8c76a0_2;
struct C_8c76a0_3;
struct C_8c76a0_4;
struct C_8c76a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_8c76a0 {
    void f_8c76a0(unsigned p1, unsigned p2, unsigned p3);
    char _0[0x300];
    C_8c76a0_1 m300;
};
struct C_8c76a0_2 {
    char _0[0xa2];
    unsigned short ma2;
};
struct C_8c76a0_3 {
    C_8c76a0_2* m0;
    Owner* m8;
};
struct C_8c76a0_4 {
    void sub_08c7cf0(void*);
    C_8c76a0_2* m0;
    Owner* m8;
};
void sub_08d08e0(unsigned, unsigned, unsigned);
void C_8c76a0::f_8c76a0(unsigned p1, unsigned p2, unsigned p3) {
    C_8c76a0_1* x0_3;
    Owner* x19_2;
    Owner* x19_3;
    C_8c76a0_2* x23_1;
    Owner* x8_3;
    C_8c76a0_3 fr10;
    C_8c76a0_4 fr0;
    fr0.sub_08c7cf0(this);
    x23_1 = fr0.m0;
    if (x23_1) {
        x23_1->ma2 = x23_1->ma2 | 4;
    }
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    sub_08d08e0(p1, p2, p3);
    x8_3 = fr0.m8;
    x0_3 = &m300;
    fr10.m0 = x23_1;
    fr10.m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
    {
    auto c12_ = [&]() INLINE {
        Owner* x20_2e = fr10.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x0_3->v6(&fr10);
    c12.on = false;
    }
    c01.on = false;
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr0.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_8c7ef0 {
struct C_8c7ef0;
struct C_8c7ef0_1;
struct C_8c7ef0_2;
struct C_8c7ef0_3;
struct C_8c7ef0 {
    void f_8c7ef0(C_8c7ef0_2* x1);
    char _0[0x8];
    C_8c7ef0_1* m8;
};
struct C_8c7ef0_1 {
    C_8c7ef0_3* m0;
};
struct C_8c7ef0_2 {
    unsigned char m0;
};
struct C_8c7ef0_3 {
    char _0[0x3d8];
    void* m3d8;
};
void C_8c7ef0::f_8c7ef0(C_8c7ef0_2* x1) {
    C_8c7ef0_1* x0_1 = m8;
    void* x2_1 = x0_1->m0->m3d8;
    ((void (*)(unsigned long, unsigned))x2_1)((unsigned long)x0_1, x1->m0);
}
}

namespace at_8c7fb0 {
struct C_8c7fb0;
struct C_8c7fb0_1;
struct C_8c7fb0_2;
struct C_8c7fb0 {
    void f_8c7fb0(C_8c7fb0_1* x1, void* x2);
    char _0[0x8];
    C_8c7fb0_2* m8;
};
struct C_8c7fb0_1 {
    float m0;
};
struct C_8c7fb0_2 {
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
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122(void*, void*, float);
};
void C_8c7fb0::f_8c7fb0(C_8c7fb0_1* x1, void* x2) {
    m8->v122(x2, x2, x1->m0);
}
}

namespace at_8c8070 {
struct C_8c8070_3;
struct C_8c8070;
struct C_8c8070_4;
struct C_8c8070_1;
struct C_8c8070_2;
struct C_8c8070_3 {
};
struct C_8c8070 {
    void* f_8c8070();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8c8070_3 m20;
    char _21[0x1f];
    C_8c8070_2* m40;
};
struct C_8c8070_4 {
};
struct C_8c8070_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8c8070_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_8c8070_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
extern char data_1bca218;
void* C_8c8070::f_8c8070() {
    C_8c8070_1* x0_2;
    C_8c8070_2* x0_3;
    void* x0_5;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_8c8070_1*)::operator new(80);
    x0_2->m0 = &data_1bca218;
    x0_2->m10 = m10;
    x0_3 = m40;
    if (x0_3) {
        if ((void*)&m20 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_5 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_5;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    return x0_2;
}
}

namespace at_8c8110 {
struct C_8c8110_3;
struct C_8c8110;
struct C_8c8110_1;
struct C_8c8110_4;
struct C_8c8110_2;
struct C_8c8110_3 {
};
struct C_8c8110 {
    void f_8c8110(C_8c8110_2* x1);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8c8110_3 m20;
    char _21[0x1f];
    C_8c8110_1* m40;
};
struct C_8c8110_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_8c8110_4 {
};
struct C_8c8110_2 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8c8110_4 m20;
    char _21[0x1f];
    void* m40;
};
extern char data_1bca218;
void C_8c8110::f_8c8110(C_8c8110_2* x1) {
    x1->m0 = &data_1bca218;
    x1->m10 = m10;
    C_8c8110_1* x8_4 = m40;
    if (x8_4) {
        if ((void*)&m20 == (void*)x8_4) {
            x1->m40 = &x1->m20;
            m40->v3(&x1->m20);
            return;
        }
        x1->m40 = x8_4->v2();
        return;
    }
    x1->m40 = nullptr;
}
}

namespace at_8c8210 {
struct C_8c8210;
struct C_8c8210_1;
struct C_8c8210_2;
struct C_8c8210_3;
struct C_8c8210_4;
struct C_8c8210_5;
struct C_8c8210_6;
struct C_8c8210_7;
struct C_8c8210_8;
struct C_8c8210_9;
struct C_8c8210_10;
struct C_8c8210_11;
struct C_8c8210 {
    unsigned f_8c8210(C_8c8210_9* x1, C_8c8210_10* x2);
    char _0[0x10];
    C_8c8210_2* m10;
    char _18[0x28];
    C_8c8210_1* m40;
};
struct C_8c8210_1 {
    C_8c8210_11* m0;
};
struct C_8c8210_2 {
    void sub_08c8360(void*);
    void sub_08c83d0(void*);
    void sub_08c8440(void*);
};
struct C_8c8210_3 {
    unsigned char m0;
};
struct C_8c8210_4 {
    C_8c8210_3* m0;
    void* m8;
};
struct C_8c8210_5 {
    unsigned char m0;
};
struct C_8c8210_6 {
    unsigned char m0;
};
struct C_8c8210_7 {
    unsigned char m0;
};
struct C_8c8210_8 {
    C_8c8210_2* m0;
};
struct C_8c8210_9 {
    C_8c8210_2* m0;
};
struct C_8c8210_10 {
    C_8c8210_4* m0;
};
struct C_8c8210_11 {
    char _0[0x30];
    void* m30;
};
extern C_8c8210_6 data_16c9992;
extern char data_16c99a6;
extern C_8c8210_7 data_16d2203;
extern char data_16d221a;
extern C_8c8210_5 data_16d70c5;
extern char data_16d70dd;
unsigned C_8c8210::f_8c8210(C_8c8210_9* x1, C_8c8210_10* x2) {
    C_8c8210_1* x0_1;
    unsigned x0_3;
    unsigned x11_1;
    unsigned x11_2;
    unsigned x11_3;
    unsigned x12_1;
    unsigned x12_2;
    unsigned x12_3;
    C_8c8210_2* x19_1;
    C_8c8210_2* x21_1;
    C_8c8210_3* x8_1;
    C_8c8210_4* x9_1;
    void* x9_2;
    C_8c8210_5* x9_4;
    C_8c8210_6* x9_6;
    C_8c8210_7* x9_8;
    C_8c8210_8 frh;
    x19_1 = x1->m0;
    x21_1 = m10;
    x0_1 = m40;
    if (x0_1) {
        goto L8c82a0;
    }
L8c8234:;
    x9_1 = x2->m0;
    x8_1 = x9_1->m0;
    if (!x8_1) {
        goto L8c8274;
    }
n2:;
    x9_2 = x9_1->m8;
    if ((unsigned long)x9_2 != 24) {
        goto L8c82c0;
    }
n3:;
    x9_4 = &data_16d70c5;
L8c825c:;
    if (x9_4 >= (__typeof__(x9_4))&data_16d70dd) {
        goto L8c827c;
    }
n4:;
    x11_1 = x8_1->m0;
    x8_1 = x8_1 + 1;
    x12_1 = x9_4->m0;
    x9_4 = x9_4 + 1;
    if (x11_1 == x12_1) {
        goto L8c825c;
    }
L8c8274:;
    x0_3 = 0;
    goto L8c8290;
L8c827c:;
    frh.m0 = x21_1;
    x19_1->sub_08c8360(&frh);
L8c828c:;
    x0_3 = 1;
L8c8290:;
    return x0_3;
L8c82a0:;
    frh.m0 = x19_1;
    if (!(((unsigned (*)(unsigned, unsigned long, unsigned long))x0_1->m0->m30)((unsigned)(unsigned long)x0_1, (unsigned long)&frh, (unsigned long)x2) >> 0 & 1)) {
        goto L8c8234;
    }
    goto L8c828c;
L8c82c0:;
    if ((unsigned long)x9_2 != 20) {
        goto L8c830c;
    }
n7:;
    x9_6 = &data_16c9992;
L8c82d8:;
    if (x9_6 >= (__typeof__(x9_6))&data_16c99a6) {
        goto L8c82f8;
    }
n8:;
    x11_2 = x8_1->m0;
    x8_1 = x8_1 + 1;
    x0_3 = 0;
    x12_2 = x9_6->m0;
    x9_6 = x9_6 + 1;
    if (x11_2 == x12_2) {
        goto L8c82d8;
    }
    goto L8c8290;
L8c82f8:;
    frh.m0 = x21_1;
    x19_1->sub_08c83d0(&frh);
    goto L8c828c;
L8c830c:;
    if ((unsigned long)x9_2 != 23) {
        goto L8c8274;
    }
n10:;
    x9_8 = &data_16d2203;
L8c8324:;
    if (x9_8 >= (__typeof__(x9_8))&data_16d221a) {
        goto L8c8344;
    }
n11:;
    x11_3 = x8_1->m0;
    x8_1 = x8_1 + 1;
    x0_3 = 0;
    x12_3 = x9_8->m0;
    x9_8 = x9_8 + 1;
    if (x11_3 == x12_3) {
        goto L8c8324;
    }
    goto L8c8290;
L8c8344:;
    frh.m0 = x21_1;
    x19_1->sub_08c8440(&frh);
    goto L8c828c;
}
}

namespace at_8c8540 {
struct C_8c8540;
struct C_8c8540_1;
struct C_8c8540_2;
struct C_8c8540 {
    C_8c8540_1 f_8c8540();
    char _0[0x8];
    void* m8;
};
struct C_8c8540_1 {
    C_8c8540_1() {}
    C_8c8540_1(const C_8c8540_1&);
    void* m0;
    void* m8;
};
struct C_8c8540_2 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_116(void*, void*) __asm__("placedv:116");
C_8c8540_1 C_8c8540::f_8c8540() {
    C_8c8540_1 result;
    C_8c8540_2 fr0;
    put<116>(&fr0, m8);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_8c8650 {
struct C_8c8650;
struct C_8c8650_1;
struct C_8c8650_2;
struct C_8c8650 {
    C_8c8650_1 f_8c8650();
    char _0[0x8];
    void* m8;
};
struct C_8c8650_1 {
    C_8c8650_1() {}
    C_8c8650_1(const C_8c8650_1&);
    void* m0;
    void* m8;
};
struct C_8c8650_2 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_115(void*, void*) __asm__("placedv:115");
C_8c8650_1 C_8c8650::f_8c8650() {
    C_8c8650_1 result;
    C_8c8650_2 fr0;
    put<115>(&fr0, m8);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_8c8760 {
struct C_8c8760;
struct C_8c8760_1;
struct C_8c8760_2;
struct C_8c8760 {
    C_8c8760_1 f_8c8760();
    char _0[0x8];
    void* m8;
};
struct C_8c8760_1 {
    C_8c8760_1() {}
    C_8c8760_1(const C_8c8760_1&);
    void* m0;
    void* m8;
};
struct C_8c8760_2 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_114(void*, void*) __asm__("placedv:114");
C_8c8760_1 C_8c8760::f_8c8760() {
    C_8c8760_1 result;
    C_8c8760_2 fr0;
    put<114>(&fr0, m8);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_8c8a70 {
struct C_8c8a70;
struct C_8c8a70_1;
struct C_8c8a70_2;
struct C_8c8a70_3;
struct C_8c8a70_4;
struct C_8c8a70 {
    void f_8c8a70(C_8c8a70_2* x1);
    C_8c8a70_1* m0;
    Owner* m8;
};
struct C_8c8a70_1 {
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
};
struct C_8c8a70_2 {
    char _0[0x48];
    C_8c8a70_1* m48;
    Owner* m50;
};
struct C_8c8a70_3 {
    unsigned char m0;
};
struct C_8c8a70_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b518a8;
extern C_8c8a70_3 data_1cb28b0;
extern __attribute__((aligned(8))) C_8c8a70_4 data_1cb28b8;
void C_8c8a70::f_8c8a70(C_8c8a70_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    bool x0_4;
    Owner* x19_1;
    C_8c8a70_1* x21_2;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x1->m50;
    if (x0_1) {
        x0_2 = x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            x21_2 = x1->m48;
        } else {
            x21_2 = nullptr;
        }
    } else {
        x19_1 = nullptr;
        x21_2 = nullptr;
    }
    if ((unsigned long)__atomic_load_n(&data_1cb28b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cb28b0) == 0) {
        if (x21_2) {
L8c8ab4:;
            cw.on = true;
            x0_4 = x21_2->v13(&data_1cb28b8);
            cw.on = false;
            if (!x0_4) {
L8c8ad0:;
                m0 = nullptr;
                m8 = nullptr;
                if (x19_1) {
L8c8adc:;
                    x19_1->__release_shared();
                }
            } else {
                m0 = x21_2;
                m8 = x19_1;
                if (x19_1) {
                    x19_1->__add_shared();
                    goto L8c8adc;
                }
            }
        } else {
            goto L8c8ad0;
        }
    } else {
        data_1cb28b8.m0 = &data_1b518a8;
        __cxa_guard_release(&data_1cb28b0);
        if (!x21_2) {
            goto L8c8ad0;
        }
        goto L8c8ab4;
    }
}
}

namespace at_8ca460 {
struct C_8ca460_0;
struct C_8ca460_1;
struct C_8ca460_2;
struct C_8ca460_3;
struct C_8ca460_0 {
    C_8ca460_2* m0;
};
struct C_8ca460_1 {
    C_8ca460_3* m0;
};
struct C_8ca460_2 {
    char _0[0x20];
    unsigned long m20;
};
struct C_8ca460_3 {
    char _0[0xb0];
    void* mb0;
};
unsigned sub_08c4510(unsigned);
extern C_8ca460_0 data_1cc1360;
extern C_8ca460_1 data_1cc1368;
unsigned f_8ca460(unsigned p0) {
    if (!(sub_08c4510(p0) >> 0 & 1)) {
        return 0;
    }
    void* x8_3 = data_1cc1368.m0->mb0;
    if (x8_3) {
        return data_1cc1360.m0->m20 >= (unsigned long)((char*)x8_3 + 900000000);
    }
    return 1;
}
}

namespace at_8cbeb0 {
struct C_8cbeb0;
struct C_8cbeb0_1;
struct C_8cbeb0_2;
struct C_8cbeb0 {
    void sub_08cbf40(void*);
    void f_8cbeb0(void* x1);
};
struct C_8cbeb0_1 {
    void* m0;
    char _8[0x350];
    unsigned short m358;
};
struct C_8cbeb0_2 {
    void* m0;
    unsigned long m8;
};
void sub_08c3f10(unsigned, void*, void*);
extern char data_16b697f;
extern char data_1bcabf0;
void C_8cbeb0::f_8cbeb0(void* x1) {
    C_8cbeb0_1* x0_2;
    C_8cbeb0_2 fr0;
    x0_2 = (C_8cbeb0_1*)::operator new(864);
    fr0.m0 = &data_16b697f;
    fr0.m8 = 12;
    {
    auto c3_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_08c3f10((unsigned)(unsigned long)x0_2, x1, &fr0);
    c3.on = false;
    }
    x0_2->m0 = &data_1bcabf0;
    x0_2->m358 = 0;
    sub_08cbf40(x0_2);
}
}

namespace at_8cc140 {
struct C_8cc140_0 {
    unsigned long sub_088b270();
};
void sub_08cf020();
extern char data_1cb2ab0;
unsigned long f_8cc140(void* x0, C_8cc140_0* x1) {
    sub_08cf020();
    if ((void*)x1 != (void*)&data_1cb2ab0) {
        return x1->sub_088b270();
    }
    return 1;
}
}

namespace at_8cc280 {
struct C_8cc280_0;
struct C_8cc280_1;
struct C_8cc280_2;
struct C_8cc280_3;
struct C_8cc280_4;
struct C_8cc280_0 {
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
    char _44[0x20c];
    C_8cc280_3* m250;
};
struct C_8cc280_1 {
    void sub_08cd3f0(void*);
    C_8cc280_0* m0;
    C_8cc280_4* m8;
};
struct C_8cc280_2 {
    void sub_08c7cf0(void*);
    char _0[0x8];
    Owner* m8;
};
struct C_8cc280_3 {
    unsigned sub_0023490(void*);
};
struct C_8cc280_4 {
    void sub_08cb120();
};
void f_8cc280(void* x0) {
    Owner* x19_1;
    C_8cc280_0* x19_2;
    bool x8_2;
    C_8cc280_1 fr10;
    C_8cc280_2 fr0;
    fr0.sub_08c7cf0(x0);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr10.sub_08cd3f0(&fr0);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    x19_2 = fr10.m0;
    if (x19_2->m250->sub_0023490(nullptr) >> 0 & 1) {
        x8_2 = isActive((const void*)x19_2);
        x19_2->m40 = x19_2->m40 | 1;
        if (x8_2 != isActive((const void*)x19_2)) {
            [&]() INLINE noexcept { x19_2->v10(); }();
        }
    }
    fr10.m8->sub_08cb120();
}
}

namespace at_8cde20 {
struct C_8cde20;
struct C_8cde20_4;
struct C_8cde20_1;
struct C_8cde20_2;
struct C_8cde20_5;
struct C_8cde20_3;
struct C_8cde20 {
    void f_8cde20(C_8cde20_3* x1);
    char _0[0x20];
    C_8cde20_1* m20;
};
struct C_8cde20_4 {
};
struct C_8cde20_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8cde20_4 m20;
    char _21[0x1f];
    C_8cde20_2* m40;
};
struct C_8cde20_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_8cde20_5 {
};
struct C_8cde20_3 {
    void* m0;
    char _8[0x8];
    C_8cde20_5 m10;
    char _11[0x1f];
    C_8cde20_2* m30;
};
extern char data_1bcb098;
void C_8cde20::f_8cde20(C_8cde20_3* x1) {
    m20 = nullptr;
    C_8cde20_1* x0_2 = (C_8cde20_1*)::operator new(80);
    x0_2->m0 = &data_1bcb098;
    x0_2->m10 = x1->m0;
    C_8cde20_2* x0_3 = x1->m30;
    if (!x0_3) {
        x0_2->m40 = nullptr;
    } else {
        if ((void*)&x1->m10 != (void*)x0_3) {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        } else {
            x0_2->m40 = (C_8cde20_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_8cdf50 {
struct C_8cdf50_3;
struct C_8cdf50;
struct C_8cdf50_4;
struct C_8cdf50_1;
struct C_8cdf50_2;
struct C_8cdf50_3 {
};
struct C_8cdf50 {
    void* f_8cdf50();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8cdf50_3 m20;
    char _21[0x1f];
    C_8cdf50_2* m40;
};
struct C_8cdf50_4 {
};
struct C_8cdf50_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8cdf50_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_8cdf50_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
extern char data_1bcb098;
void* C_8cdf50::f_8cdf50() {
    C_8cdf50_1* x0_2;
    C_8cdf50_2* x0_3;
    void* x0_5;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_8cdf50_1*)::operator new(80);
    x0_2->m0 = &data_1bcb098;
    x0_2->m10 = m10;
    x0_3 = m40;
    if (x0_3) {
        if ((void*)&m20 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_5 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_5;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    return x0_2;
}
}

namespace at_8cdff0 {
struct C_8cdff0_3;
struct C_8cdff0;
struct C_8cdff0_1;
struct C_8cdff0_4;
struct C_8cdff0_2;
struct C_8cdff0_3 {
};
struct C_8cdff0 {
    void f_8cdff0(C_8cdff0_2* x1);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8cdff0_3 m20;
    char _21[0x1f];
    C_8cdff0_1* m40;
};
struct C_8cdff0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_8cdff0_4 {
};
struct C_8cdff0_2 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8cdff0_4 m20;
    char _21[0x1f];
    void* m40;
};
extern char data_1bcb098;
void C_8cdff0::f_8cdff0(C_8cdff0_2* x1) {
    x1->m0 = &data_1bcb098;
    x1->m10 = m10;
    C_8cdff0_1* x8_4 = m40;
    if (x8_4) {
        if ((void*)&m20 == (void*)x8_4) {
            x1->m40 = &x1->m20;
            m40->v3(&x1->m20);
            return;
        }
        x1->m40 = x8_4->v2();
        return;
    }
    x1->m40 = nullptr;
}
}

namespace at_8cea50 {
struct C_8cea50;
struct C_8cea50_1;
struct C_8cea50_2;
struct C_8cea50_3;
struct C_8cea50 {
    void f_8cea50(C_8cea50_2* x1);
    C_8cea50_3* m0;
};
struct C_8cea50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_8cea50_2 {
    void* m0;
    C_8cea50_1* m8;
};
struct C_8cea50_3 {
    char _0[0x358];
    unsigned char m358;
};
void C_8cea50::f_8cea50(C_8cea50_2* x1) {
    C_8cea50_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    m0->m358 = 0;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_8ceb60 {
struct C_8ceb60;
struct C_8ceb60_1;
struct C_8ceb60_2;
struct C_8ceb60_3;
struct C_8ceb60 {
    void f_8ceb60(C_8ceb60_3* x1);
    C_8ceb60_2* m0;
};
struct C_8ceb60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_8ceb60_2 {
    void sub_08ce2f0();
    char _0[0x358];
    unsigned char m358;
    unsigned char m359;
};
struct C_8ceb60_3 {
    void* m0;
    C_8ceb60_1* m8;
};
void C_8ceb60::f_8ceb60(C_8ceb60_3* x1) {
    C_8ceb60_1* x19_1;
    C_8ceb60_2* x20_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x20_1 = m0;
    x20_1->m358 = 1;
    if (x20_1->m359 != 0) {
        cw.on = true;
        x20_1->sub_08ce2f0();
        cw.on = false;
        x20_1->m359 = 0;
    }
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

}
// family 0x08c40c0 _ZN3per9at_8c40c08C_8c40c08f_8c40c0Ev
// family 0x08c5010 _ZN3per9at_8c50108C_8c50108f_8c5010Ev
// family 0x08c51d0 _ZN3per9at_8c51d08C_8c51d08f_8c51d0EPv
// family 0x08c5330 _ZN3per9at_8c53308C_8c53308f_8c5330Ev
// family 0x08c5530 _ZN3per9at_8c55308C_8c55308f_8c5530Ev
// family 0x08c56c0 _ZN3per9at_8c56c08f_8c56c0EPv
// family 0x08c7480 _ZN3per9at_8c74808f_8c7480Ev
// family 0x08c7690 _ZN3per9at_8c76908f_8c7690Ev
// family 0x08c76a0 _ZN3per9at_8c76a08C_8c76a08f_8c76a0Ejjj
// family 0x08c7ef0 _ZN3per9at_8c7ef08C_8c7ef08f_8c7ef0EPNS0_10C_8c7ef0_2E
// family 0x08c7fb0 _ZN3per9at_8c7fb08C_8c7fb08f_8c7fb0EPNS0_10C_8c7fb0_1EPv
// family 0x08c8070 _ZN3per9at_8c80708C_8c80708f_8c8070Ev
// family 0x08c8110 _ZN3per9at_8c81108C_8c81108f_8c8110EPNS0_10C_8c8110_2E
// family 0x08c8210 _ZN3per9at_8c82108C_8c82108f_8c8210EPNS0_10C_8c8210_9EPNS0_11C_8c8210_10E
// family 0x08c8540 _ZN3per9at_8c85408C_8c85408f_8c8540Ev
// family 0x08c8650 _ZN3per9at_8c86508C_8c86508f_8c8650Ev
// family 0x08c8760 _ZN3per9at_8c87608C_8c87608f_8c8760Ev
// family 0x08c8a70 _ZN3per9at_8c8a708C_8c8a708f_8c8a70EPNS0_10C_8c8a70_2E
// family 0x08ca460 _ZN3per9at_8ca4608f_8ca460Ej
// family 0x08cbeb0 _ZN3per9at_8cbeb08C_8cbeb08f_8cbeb0EPv
// family 0x08cc140 _ZN3per9at_8cc1408f_8cc140EPvPNS0_10C_8cc140_0E
// family 0x08cc280 _ZN3per9at_8cc2808f_8cc280EPv
// family 0x08cde20 _ZN3per9at_8cde208C_8cde208f_8cde20EPNS0_10C_8cde20_3E
// family 0x08cdf50 _ZN3per9at_8cdf508C_8cdf508f_8cdf50Ev
// family 0x08cdff0 _ZN3per9at_8cdff08C_8cdff08f_8cdff0EPNS0_10C_8cdff0_2E
// family 0x08cea50 _ZN3per9at_8cea508C_8cea508f_8cea50EPNS0_10C_8cea50_2E
// family 0x08ceb60 _ZN3per9at_8ceb608C_8ceb608f_8ceb60EPNS0_10C_8ceb60_3E
