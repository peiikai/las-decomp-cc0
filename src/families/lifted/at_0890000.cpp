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
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_890950 {
struct C_890950;
struct C_890950_1;
struct C_890950 {
    void sub_0946ae0() noexcept;
    void f_890950() noexcept;
    char _0[0x318];
    void* m318;
    C_890950_1* m320;
    void* m328;
    unsigned m330;
    char _334[0x4];
    std::__1::recursive_mutex m338;
    char _339[0x1f];
    void* m358;
    Owner* m360;
};
struct C_890950_1 {
    void sub_00d7b40() noexcept;
};
void C_890950::f_890950() noexcept {
    Owner* x20_1 = m360;
    m358 = nullptr;
    m360 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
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

namespace at_891090 {
struct C_891090 {
    void sub_0893de0(unsigned);
    void sub_08c5330(void*, unsigned);
    void f_891090(void* x1, unsigned p2);
    char _0[0x382];
    unsigned char m382;
};
void C_891090::f_891090(void* x1, unsigned p2) {
    void* undef;
    sub_08c5330(undef, p2 & 1);
    if (m382 == 0) {
        return;
    }
    sub_0893de0(0);
}
}

namespace at_8914f0 {
struct C_8914f0;
struct C_8914f0_1;
struct C_8914f0_2;
struct C_8914f0_3;
struct C_8914f0_4;
struct C_8914f0 {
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
    void f_8914f0();
    char _8[0xd0];
    C_8914f0_1* md8;
    Owner* me0;
    char _e8[0x270];
    C_8914f0_2* m358;
    Owner* m360;
    C_8914f0_2* m368;
    Owner* m370;
    char _378[0xa];
    unsigned char m382;
    unsigned char m383;
};
struct C_8914f0_1 {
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
    virtual void v28(unsigned);
    virtual void v29();
    virtual void v30();
    virtual void v31(unsigned);
};
struct C_8914f0_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0xa4];
    unsigned char me8;
};
struct C_8914f0_3 {
    C_8914f0_2* m0;
    Owner* m8;
};
struct C_8914f0_4 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_133(void*, void*, void*) __asm__("placedv:133");
void lib_placedv_134(void*, void*, void*) __asm__("placedv:134");
extern char data_16c9987;
extern char data_16dfa2a;
void C_8914f0::f_8914f0() {
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    C_8914f0_1* x21_1;
    bool x22_1;
    Owner* x22_2;
    unsigned x23_1;
    C_8914f0_2* x8_14;
    C_8914f0_2* x8_21;
    C_8914f0_2* x8_8;
    Owner* x9_2;
    Owner* x9_4;
    C_8914f0_3 fr10;
    C_8914f0_4 fr0;
    sub_0957d80();
    v132(0);
    fr0.m0 = &data_16dfa2a;
    fr0.m8 = 14;
    put<133, unsigned long>(&fr10, this, (unsigned long)&fr0);
    x8_8 = fr10.m0;
    x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    m358 = x8_8;
    x20_1 = m360;
    m360 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr0.m0 = &data_16c9987;
    fr0.m8 = 10;
    put<134, unsigned long>(&fr10, this, (unsigned long)&fr0);
    x8_14 = fr10.m0;
    x9_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    m368 = x8_14;
    x20_3 = m370;
    m370 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr10.m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x21_1 = md8;
    x20_5 = me0;
    if (x20_5) {
        x20_5->__add_shared();
        x20_5->__add_shared();
    }
    x22_1 = isAlive((const void*)x21_1);
    if (x20_5) {
        x20_5->__release_shared();
    }
    if (x22_1) {
        {
        auto c01_ = [&]() INLINE {
            if (x20_5) {
                x20_5->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        if (m382 != 0) {
            x21_1->v31(1);
        }
        x8_21 = m368;
        x22_2 = m370;
        if (x22_2) {
            x22_2->__add_shared();
        }
        if (!x8_21 || (unsigned long)x8_21->m43 >> 6 & 1) {
            if (x22_2) {
                x22_2->__release_shared();
            }
        } else {
            x23_1 = m383;
            if (x22_2) {
                x22_2->__release_shared();
            }
            if (x23_1 != 0) {
                x21_1->v28(0);
                m368->me8 = 1;
            }
        }
        c01.on = false;
        }
    }
    if (x20_5) {
        x20_5->__release_shared();
    }
}
}

namespace at_892320 {
struct C_892320_0;
struct C_892320_1;
struct C_892320_2;
struct C_892320_0 {
    void sub_0fb6e00(void*);
};
struct C_892320_1 {
    void sub_08c7cf0(void*);
    C_892320_2* m0;
    Owner* m8;
};
struct C_892320_2 {
    char _0[0x80];
    C_892320_0* m80;
};
void f_892320(void* x0, void* x1) {
    C_892320_0* x0_2;
    Owner* x19_2;
    C_892320_1 fr0;
    fr0.sub_08c7cf0(x0);
    x0_2 = fr0.m0->m80;
    if (x0_2) {
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_2->sub_0fb6e00(x1);
        c4.on = false;
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_892400 {
struct C_892400;
struct C_892400_1;
struct C_892400 {
    void f_892400();
    char _0[0x381];
    unsigned char m381;
};
struct C_892400_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_49(void*, void*) __asm__("placedv:49");
void C_892400::f_892400() {
    C_892400_1 fr0;
    put<49>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m381 = 0;
}
}

namespace at_892740 {
struct C_892740_0;
struct C_892740_1;
struct C_892740_0 {
    bool sub_08927f0();
};
struct C_892740_1 {
    void* m0;
    Owner* m8;
};
bool f_892740(C_892740_0* p0, C_892740_1* x1) {
    bool x0_1;
    Owner* x19_1;
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_1 = p0->sub_08927f0();
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x0_1;
}
}

namespace at_892a70 {
struct C_892a70;
struct C_892a70_1;
struct C_892a70_2;
struct C_892a70 {
    void sub_0892b10();
    void f_892a70(C_892a70_2* x1);
};
struct C_892a70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_892a70_2 {
    void* m0;
    C_892a70_1* m8;
};
void C_892a70::f_892a70(C_892a70_2* x1) {
    C_892a70_1* x19_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    cw.on = true;
    sub_0892b10();
    cw.on = false;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_893de0 {
struct C_893de0;
struct C_893de0_1;
struct C_893de0 {
    void f_893de0(unsigned p1);
    char _0[0xd8];
    C_893de0_1* md8;
    Owner* me0;
    char _e8[0x29a];
    unsigned char m382;
};
struct C_893de0_1 {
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
    virtual void v31(unsigned);
};
void C_893de0::f_893de0(unsigned p1) {
    Owner* x19_1;
    C_893de0_1* x22_1;
    bool x23_1;
    x22_1 = md8;
    x19_1 = me0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x23_1 = isAlive((const void*)x22_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x23_1 && m382 != 0) {
        cw.on = true;
        x22_1->v31(p1 & 1);
        cw.on = false;
    }
    m382 = p1 & 1;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_894180 {
struct C_894180;
struct C_894180_1;
struct C_894180_2;
struct C_894180 {
    C_894180_1 f_894180();
    char _0[0x8];
    C_894180_2* m8;
};
struct C_894180_1 {
    C_894180_1() {}
    C_894180_1(const C_894180_1&);
    void* m0;
};
struct C_894180_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_894180_1 C_894180::f_894180() {
    C_894180_1 result;
    C_894180_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v120();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_8944d0 {
struct C_8944d0;
struct C_8944d0_1;
struct C_8944d0_2;
struct C_8944d0 {
    C_8944d0_1 f_8944d0();
    char _0[0x8];
    C_8944d0_2* m8;
};
struct C_8944d0_1 {
    C_8944d0_1() {}
    C_8944d0_1(const C_8944d0_1&);
    void* m0;
};
struct C_8944d0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_8944d0_1 C_8944d0::f_8944d0() {
    C_8944d0_1 result;
    C_8944d0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v43();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_894d00 {
struct C_894d00;
struct C_894d00_5;
struct C_894d00_1;
struct C_894d00_2;
struct C_894d00_3;
struct C_894d00_4;
struct C_894d00 {
    void sub_0894dc0(void*, void*, unsigned, unsigned);
    void f_894d00(void* x1, C_894d00_2* x2, void* x3, C_894d00_3* x4, C_894d00_4* x5);
};
struct C_894d00_5 {
    void sub_0031100(void*);
};
struct C_894d00_1 {
    void sub_00319f0() noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
    char _28[0x8];
    C_894d00_5 m30;
    char _31[0x1bf];
};
struct C_894d00_2 {
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
};
struct C_894d00_3 {
    unsigned char m0;
};
struct C_894d00_4 {
    unsigned m0;
};
void C_894d00::f_894d00(void* x1, C_894d00_2* x2, void* x3, C_894d00_3* x4, C_894d00_4* x5) {
    unsigned x4_1;
    void* x8_1;
    void* x8_2;
    unsigned x8_3;
    void* x8_4;
    Owner* x8_5;
    C_894d00_1 fr0;
    x8_1 = x2->m0;
    fr0.m0 = x8_1;
    x8_2 = x2->m8;
    fr0.m8 = x8_2;
    x8_3 = x2->m10;
    fr0.m10 = x8_3;
    x8_4 = x2->m18;
    fr0.m18 = x8_4;
    x8_5 = x2->m20;
    fr0.m20 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    fr0.m30.sub_0031100(x1);
    x4_1 = x5->m0;
    {
    auto c5_ = [&]() INLINE {
        fr0.sub_00319f0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0894dc0(&fr0, x3, x4->m0, x4_1);
    c5.on = false;
    }
    fr0.sub_00319f0();
}
}

namespace at_897440 {
struct C_897440;
struct C_897440_1;
struct C_897440_2;
struct C_897440_3;
struct C_897440 {
    void f_897440(unsigned p1);
    char _0[0x2f0];
    void* m2f0;
    Owner* m2f8;
};
struct C_897440_1 {
    void sub_0893de0(unsigned);
};
struct C_897440_2 {
    void sub_08941d0(void*);
    C_897440_1* m0;
    Owner* m8;
};
struct C_897440_3 {
    void* m0;
    Owner* m8;
};
void C_897440::f_897440(unsigned p1) {
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    C_897440_1* x8_4;
    void* x8_801;
    C_897440_2 fr10;
    C_897440_3 fr0;
    x8_801 = m2f0;
    x20_1 = m2f8;
    fr0.m0 = x8_801;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c11_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr10.sub_08941d0(&fr0);
    c11.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_4 = fr10.m0;
    x20_2 = fr10.m8;
    if (isAlive(Copy((const void*)x8_4, (Owner*)x20_2))) {
        {
        auto c12_ = [&]() INLINE {
            Owner* x20_1e = fr10.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c12_)> c12{c12_, true};
        fr10.m0->sub_0893de0(p1 & 1);
        c12.on = false;
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8977c0 {
struct C_8977c0;
struct C_8977c0_1;
struct C_8977c0_2;
struct C_8977c0_3;
struct C_8977c0 {
    void f_8977c0(float s0);
    char _0[0x2f0];
    void* m2f0;
    Owner* m2f8;
};
struct C_8977c0_1 {
    char _0[0x37c];
    float m37c;
};
struct C_8977c0_2 {
    void sub_08941d0(void*);
    C_8977c0_1* m0;
    Owner* m8;
};
struct C_8977c0_3 {
    void* m0;
    Owner* m8;
};
void C_8977c0::f_8977c0(float s0) {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    C_8977c0_1* x8_4;
    void* x8_801;
    C_8977c0_2 fr10;
    C_8977c0_3 fr0;
    x8_801 = m2f0;
    x19_1 = m2f8;
    fr0.m0 = x8_801;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr10.sub_08941d0(&fr0);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    x8_4 = fr10.m0;
    x19_2 = fr10.m8;
    if (isAlive(Copy((const void*)x8_4, (Owner*)x19_2))) {
        fr10.m0->m37c = s0;
    }
    x19_3 = fr10.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_897960 {
struct C_897960;
struct C_897960_1;
struct C_897960 {
    void f_897960();
    C_897960_1* m0;
};
struct C_897960_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
void C_897960::f_897960() {
    C_897960_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_897a20 {
struct C_897a20_0;
struct C_897a20_1;
struct C_897a20_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_897a20_1 {
    C_897a20_0* m0;
};
extern C_897a20_1 data_1cb2990;
void f_897a20() {
    C_897a20_0* x19_1 = data_1cb2990.m0;
    data_1cb2990.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_898420 {
struct C_898420;
struct C_898420_2;
struct C_898420_1;
struct C_898420 {
    void f_898420();
    char _0[0x8];
    C_898420_1* m8;
};
struct C_898420_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_898420_1 {
    char _0[0x40];
    unsigned long m40;
    C_898420_2 m48;
};
void C_898420::f_898420() {
    C_898420_1* x8_1 = m8;
    unsigned long x9_2 = x8_1->m40 - 1;
    x8_1->m40 = x9_2;
    if (x9_2 != 0) {
        return;
    }
    itself(m8->m48).v6();
}
}

namespace at_8996e0 {
struct C_8996e0_0 {
    C_8996e0_0* m0;
    char _8[0x10];
    Owner* m18;
};
void f_8996e0(C_8996e0_0* x0) {
    if (x0) {
        C_8996e0_0* x19_1 = x0;
        do {
            C_8996e0_0* x20_1 = x19_1;
            x19_1 = x19_1->m0;
            Owner* x21_1 = x20_1->m18;
            if (x21_1) {
                x21_1->__release_shared();
            }
            ::operator delete(x20_1);
        } while (x19_1);
    }
}
}

namespace at_8999f0 {
struct C_8999f0_1;
struct C_8999f0;
struct C_8999f0_2;
struct C_8999f0_1 {
    void sub_08996a0();
};
struct C_8999f0 {
    void f_8999f0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    C_8999f0_1 m18;
    char _19[0x2f];
    void* m48;
    void* m50;
    void* m58;
    char _60[0x8];
    C_8999f0_2* m68;
    char _70[0x10];
    std::__1::recursive_mutex m80;
};
struct C_8999f0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc6898;
void C_8999f0::f_8999f0() {
    m0 = &data_1bc6898;
    m48 = &data_1b59608;
    m80.~recursive_mutex();
    m68->sub_00b0b60();
    m48 = &data_1b59650;
    m50 = &data_1b59698;
    m58 = nullptr;
    m18.sub_08996a0();
    Owner* x0_4 = m10;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_899b60 {
struct C_899b60;
struct C_899b60_1;
struct C_899b60 {
    void f_899b60();
    char _0[0x10];
    void* m10;
    C_899b60_1* m18;
};
struct C_899b60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_899b60::f_899b60() {
    C_899b60_1* x19_1 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_899bc0 {
struct C_899bc0;
struct C_899bc0_1;
struct C_899bc0_2;
struct C_899bc0_3;
struct C_899bc0_4;
struct C_899bc0 {
    void f_899bc0(C_899bc0_4* x1, unsigned char p2);
    void* m0;
    Owner* m8;
    C_899bc0_3* m10;
};
struct C_899bc0_1 {
    char _0[0x60];
    void* m60;
    Owner* m68;
    C_899bc0_2* m70;
};
struct C_899bc0_2 {
    char _0[0x20];
    unsigned long m20;
    unsigned m28;
};
struct C_899bc0_3 {
    char _0[0x10];
    unsigned m10;
};
struct C_899bc0_4 {
    C_899bc0_1* m0;
};
void C_899bc0::f_899bc0(C_899bc0_4* x1, unsigned char p2) {
    void* x10_1;
    Owner* x21_1;
    Owner* x21_2;
    unsigned long x22_1;
    unsigned long x23_1;
    C_899bc0_1* x8_1;
    C_899bc0_2* x9_1;
    C_899bc0_3* x9_3;
    x8_1 = x1->m0;
    x9_1 = x8_1->m70;
    x22_1 = x9_1->m28;
    if ((unsigned)x22_1 != 0) {
        x23_1 = 0;
        do {
            x9_3 = (C_899bc0_3*)((char*)x9_1->m20 + x23_1 * 152);
            if (x9_3) {
                x10_1 = x8_1->m60;
                x21_1 = x8_1->m68;
                if (x21_1) {
                    x21_1->__add_shared();
                    m0 = x10_1;
                    m8 = x21_1;
                    x21_1->__add_shared();
                    m10 = x9_3;
                    x21_1->__release_shared();
                } else {
                    m0 = x10_1;
                    m8 = nullptr;
                    m10 = x9_3;
                }
            } else {
                m0 = nullptr;
                m10 = nullptr;
                m8 = nullptr;
            }
            if (m10->m10 == p2) {
                return;
            }
            x21_2 = m8;
            if (x21_2) {
                x21_2->__release_shared();
            }
            x23_1 = x23_1 + 1;
            if (x23_1 >= x22_1) {
                break;
            }
            x8_1 = x1->m0;
            x9_1 = x8_1->m70;
            continue;
        } while (1);
    }
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
}
}

namespace at_89a5d0 {
struct C_89a5d0;
struct C_89a5d0_1;
struct C_89a5d0_2;
struct C_89a5d0_3;
struct C_89a5d0_4;
struct C_89a5d0 {
    void f_89a5d0(void* x1);
    void* m0;
    C_89a5d0_3* m8;
    void* m10;
};
struct C_89a5d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_89a5d0_2 {
    void* sub_0fa6440(void*, unsigned);
    char _0[0x60];
    void* m60;
    C_89a5d0_3* m68;
};
struct C_89a5d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_89a5d0_4 {
    void sub_083de70(void*);
    C_89a5d0_2* m0;
    C_89a5d0_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1cab410;
void C_89a5d0::f_89a5d0(void* x1) {
    void* x0_3;
    C_89a5d0_1* x19_2;
    C_89a5d0_2* x21_1;
    C_89a5d0_3* x21_2;
    void* x22_1;
    C_89a5d0_4 fr0;
    fr0.sub_083de70(&data_1cab410);
    x21_1 = fr0.m0;
    if (!x21_1) {
        goto L89a6d0;
    }
n1:;
    {
    auto c4_ = [&]() INLINE {
        C_89a5d0_1* x20_3e = fr0.m8;
        if (x20_3e) {
            ((Owner*)x20_3e)->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_3 = x21_1->sub_0fa6440(x1, 64);
    c4.on = false;
    }
    if (!x0_3) {
        goto L89a6d0;
    }
n2:;
    x22_1 = x21_1->m60;
    x21_2 = x21_1->m68;
    if (!x21_2) {
        goto L89a65c;
    }
n3:;
    ((Owner*)x21_2)->__add_shared();
    ((Owner*)x21_2)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L89a698;
    }
L89a65c:;
    m0 = x22_1;
    m8 = x21_2;
    m10 = x0_3;
    goto tail1;
L89a684:;
    return;
L89a698:;
    x21_2->v2();
    ((Owner*)x21_2)->__release_weak();
    goto L89a65c;
L89a6b4:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    goto L89a684;
L89a6d0:;
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
tail1:;
    x19_2 = fr0.m8;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L89a6b4;
    }
    goto L89a684;
}
}

namespace at_89b4a0 {
struct C_89b4a0;
struct C_89b4a0_1;
struct C_89b4a0_2;
struct C_89b4a0 {
    void f_89b4a0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    char _20[0x8];
    C_89b4a0_1* m28;
    char _30[0x18];
    void* m48;
    void* m50;
    void* m58;
    char _60[0x8];
    C_89b4a0_2* m68;
    char _70[0x10];
    std::__1::recursive_mutex m80;
};
struct C_89b4a0_1 {
    void sub_014fb00();
};
struct C_89b4a0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc6900;
void C_89b4a0::f_89b4a0() {
    m0 = &data_1bc6900;
    m48 = &data_1b59608;
    m80.~recursive_mutex();
    m68->sub_00b0b60();
    C_89b4a0_1* x0_3 = m28;
    m48 = &data_1b59650;
    m50 = &data_1b59698;
    m58 = nullptr;
    x0_3->sub_014fb00();
    void* x0_4 = m18;
    m18 = nullptr;
    if (x0_4) {
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m10;
    if (!x0_5) {
        return;
    }
    x0_5->__release_weak();
}
}

namespace at_89b530 {
struct C_89b530;
struct C_89b530_1;
struct C_89b530_2;
struct C_89b530 {
    void f_89b530();
    void* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    char _20[0x8];
    C_89b530_1* m28;
    char _30[0x18];
    void* m48;
    void* m50;
    void* m58;
    char _60[0x8];
    C_89b530_2* m68;
    char _70[0x10];
    std::__1::recursive_mutex m80;
};
struct C_89b530_1 {
    void sub_014fb00();
};
struct C_89b530_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc6900;
void C_89b530::f_89b530() {
    m0 = &data_1bc6900;
    m48 = &data_1b59608;
    m80.~recursive_mutex();
    m68->sub_00b0b60();
    C_89b530_1* x0_3 = m28;
    m48 = &data_1b59650;
    m50 = &data_1b59698;
    m58 = nullptr;
    x0_3->sub_014fb00();
    void* x0_4 = m18;
    m18 = nullptr;
    if (x0_4) {
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m10;
    if (x0_5) {
        x0_5->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_89b5f0 {
struct C_89b5f0;
struct C_89b5f0_1;
struct C_89b5f0_2;
struct C_89b5f0 {
    void f_89b5f0();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    void* m30;
    char _38[0x8];
    C_89b5f0_1* m40;
    char _48[0x18];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_89b5f0_2* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_89b5f0_1 {
    void sub_014fb00();
};
struct C_89b5f0_2 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc68c8;
extern char data_1bc6900;
void C_89b5f0::f_89b5f0() {
    m0 = &data_1bc68c8;
    m18 = &data_1bc6900;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    C_89b5f0_1* x0_3 = m40;
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    x0_3->sub_014fb00();
    void* x0_4 = m30;
    m30 = nullptr;
    if (x0_4) {
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m28;
    if (x0_5) {
        x0_5->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_89b690 {
struct C_89b690;
struct C_89b690_1;
struct C_89b690_2;
struct C_89b690 {
    void f_89b690();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    void* m30;
    char _38[0x8];
    C_89b690_1* m40;
    char _48[0x18];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_89b690_2* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_89b690_1 {
    void sub_014fb00();
};
struct C_89b690_2 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc68c8;
extern char data_1bc6900;
void C_89b690::f_89b690() {
    m0 = &data_1bc68c8;
    m18 = &data_1bc6900;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    C_89b690_1* x0_3 = m40;
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    x0_3->sub_014fb00();
    void* x0_4 = m30;
    m30 = nullptr;
    if (x0_4) {
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m28;
    if (x0_5) {
        x0_5->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_89b740 {
struct C_89b740;
struct C_89b740_1;
struct C_89b740_2;
struct C_89b740 {
    void f_89b740();
    char _0[0x18];
    void* m18;
    char _20[0x8];
    Owner* m28;
    void* m30;
    char _38[0x8];
    C_89b740_1* m40;
    char _48[0x18];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_89b740_2* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_89b740_1 {
    void sub_014fb00();
};
struct C_89b740_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc6900;
void C_89b740::f_89b740() {
    m18 = &data_1bc6900;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    C_89b740_1* x0_3 = m40;
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    x0_3->sub_014fb00();
    void* x0_4 = m30;
    m30 = nullptr;
    if (x0_4) {
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m28;
    if (!x0_5) {
        return;
    }
    x0_5->__release_weak();
}
}

namespace at_89b7e0 {
struct C_89b7e0;
struct C_89b7e0_1;
struct C_89b7e0_2;
struct C_89b7e0_3;
struct C_89b7e0_7;
struct C_89b7e0_6;
struct C_89b7e0_4;
struct C_89b7e0_5;
struct C_89b7e0 {
    unsigned sub_089b960(void*, void*);
    unsigned long f_89b7e0(void* x1);
};
struct C_89b7e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_89b7e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct TC_89b7e0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_89b7e0_3 {
    C_89b7e0_5* m0;
};
struct C_89b7e0_7 {
};
struct C_89b7e0_6 {
};
struct C_89b7e0_4 {
    void sub_0899d10();
    char _0[0x20];
    C_89b7e0_3* m20;
    char _28[0x8];
    C_89b7e0_6 m30;
    char _31[0x1f];
    C_89b7e0_2* m50;
    char _58[0x8];
    C_89b7e0_7 m60;
    char _61[0x1f];
    C_89b7e0_1* m80;
    char _88[0x8];
};
struct C_89b7e0_5 {
    char _0[0x20];
    void* m20;
    void* m28;
};
unsigned long C_89b7e0::f_89b7e0(void* x1) {
    unsigned x0_3;
    C_89b7e0_1* x0_4p;
    C_89b7e0_2* x0_5p;
    C_89b7e0_3* x0_6p;
    C_89b7e0_4 fr0;
    fr0.sub_0899d10();
    {
    auto c6_ = [&]() INLINE {
        C_89b7e0_1* x0_9pe = fr0.m80;
        if ((void*)&fr0.m60 == (void*)x0_9pe) {
            x0_9pe->v4();
        } else {
            if (x0_9pe) {
                x0_9pe->v5();
            }
        }
        C_89b7e0_2* x0_10pe = fr0.m50;
        if ((void*)&fr0.m30 == (void*)x0_10pe) {
            x0_10pe->v4();
        } else {
            if (x0_10pe) {
                x0_10pe->v5();
            }
        }
        C_89b7e0_3* x0_11pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_11pe) {
            ((TC_89b7e0_3*)x0_11pe)->v4();
        } else {
            if (x0_11pe) {
                ((TC_89b7e0_3*)x0_11pe)->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_3 = sub_089b960(&fr0, x1);
    c6.on = false;
    }
    x0_4p = fr0.m80;
    if ((void*)&fr0.m60 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    x0_5p = fr0.m50;
    if ((void*)&fr0.m30 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    x0_6p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_6p) {
        if (x0_6p) {
            ((void (*)(unsigned))x0_6p->m0->m28)((unsigned)(unsigned long)x0_6p);
        }
    } else {
        ((void (*)(unsigned))x0_6p->m0->m20)((unsigned)(unsigned long)x0_6p);
    }
    return (unsigned long)x0_3;
}
}

namespace at_89e0b0 {
struct C_89e0b0;
struct C_89e0b0_4;
struct C_89e0b0_1;
struct C_89e0b0_2;
struct C_89e0b0_3;
struct C_89e0b0 {
    void sub_089e160(void*, void*, unsigned);
    void f_89e0b0(void* x1, C_89e0b0_2* x2, void* x3, C_89e0b0_3* x4);
};
struct C_89e0b0_4 {
    void sub_0031100(void*);
};
struct C_89e0b0_1 {
    void sub_00319f0() noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
    char _28[0x8];
    C_89e0b0_4 m30;
    char _31[0x1bf];
};
struct C_89e0b0_2 {
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
};
struct C_89e0b0_3 {
    unsigned char m0;
};
void C_89e0b0::f_89e0b0(void* x1, C_89e0b0_2* x2, void* x3, C_89e0b0_3* x4) {
    Owner* x8_5;
    C_89e0b0_1 fr0;
    fr0.m0 = x2->m0;
    fr0.m8 = x2->m8;
    fr0.m10 = x2->m10;
    fr0.m18 = x2->m18;
    x8_5 = x2->m20;
    fr0.m20 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    fr0.m30.sub_0031100(x1);
    {
    auto c5_ = [&]() INLINE {
        fr0.sub_00319f0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_089e160(&fr0, x3, x4->m0);
    c5.on = false;
    }
    fr0.sub_00319f0();
}
}

namespace at_89f060 {
struct C_89f060;
struct C_89f060_1;
struct C_89f060 {
    void sub_0944b50();
    void f_89f060();
    void* m0;
    char _8[0x2f8];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_89f060_1* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
};
struct C_89f060_1 {
    void sub_00d7b40();
};
extern char data_1b5b270;
extern char data_1b5b288;
extern char data_1b5b2d0;
extern char data_1bc9d50;
void C_89f060::f_89f060() {
    m0 = &data_1bc9d50;
    m300 = &data_1b5b288;
    m338.~recursive_mutex();
    m320->sub_00d7b40();
    m300 = &data_1b5b2d0;
    m308 = &data_1b5b270;
    m310 = nullptr;
    sub_0944b50();
}
}

namespace at_89f0d0 {
struct C_89f0d0;
struct C_89f0d0_1;
struct C_89f0d0 {
    void sub_0944b50();
    void f_89f0d0();
    void* m0;
    char _8[0x2f8];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_89f0d0_1* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
};
struct C_89f0d0_1 {
    void sub_00d7b40();
};
extern char data_1b5b270;
extern char data_1b5b288;
extern char data_1b5b2d0;
extern char data_1bc9d50;
void C_89f0d0::f_89f0d0() {
    m0 = &data_1bc9d50;
    m300 = &data_1b5b288;
    m338.~recursive_mutex();
    m320->sub_00d7b40();
    m300 = &data_1b5b2d0;
    m308 = &data_1b5b270;
    m310 = nullptr;
    sub_0944b50();
    ::operator delete(this);
}
}

}
// family 0x0890950 _ZN3per9at_8909508C_8909508f_890950Ev
// family 0x0891090 _ZN3per9at_8910908C_8910908f_891090EPvj
// family 0x08914f0 _ZN3per9at_8914f08C_8914f08f_8914f0Ev
// family 0x0892320 _ZN3per9at_8923208f_892320EPvS1_
// family 0x0892400 _ZN3per9at_8924008C_8924008f_892400Ev
// family 0x0892740 _ZN3per9at_8927408f_892740EPNS0_10C_892740_0EPNS0_10C_892740_1E
// family 0x0892a70 _ZN3per9at_892a708C_892a708f_892a70EPNS0_10C_892a70_2E
// family 0x0893de0 _ZN3per9at_893de08C_893de08f_893de0Ej
// family 0x0894180 _ZN3per9at_8941808C_8941808f_894180Ev
// family 0x08944d0 _ZN3per9at_8944d08C_8944d08f_8944d0Ev
// family 0x0894d00 _ZN3per9at_894d008C_894d008f_894d00EPvPNS0_10C_894d00_2ES2_PNS0_10C_894d00_3EPNS0_10C_894d00_4E
// family 0x0897440 _ZN3per9at_8974408C_8974408f_897440Ej
// family 0x08977c0 _ZN3per9at_8977c08C_8977c08f_8977c0Ef
// family 0x0897960 _ZN3per9at_8979608C_8979608f_897960Ev
// family 0x0897a20 _ZN3per9at_897a208f_897a20Ev
// family 0x0898420 _ZN3per9at_8984208C_8984208f_898420Ev
// family 0x08996e0 _ZN3per9at_8996e08f_8996e0EPNS0_10C_8996e0_0E
// family 0x08999f0 _ZN3per9at_8999f08C_8999f08f_8999f0Ev
// family 0x0899b60 _ZN3per9at_899b608C_899b608f_899b60Ev
// family 0x0899bc0 _ZN3per9at_899bc08C_899bc08f_899bc0EPNS0_10C_899bc0_4Eh
// family 0x089a5d0 _ZN3per9at_89a5d08C_89a5d08f_89a5d0EPv
// family 0x089b4a0 _ZN3per9at_89b4a08C_89b4a08f_89b4a0Ev
// family 0x089b530 _ZN3per9at_89b5308C_89b5308f_89b530Ev
// family 0x089b5f0 _ZN3per9at_89b5f08C_89b5f08f_89b5f0Ev
// family 0x089b690 _ZN3per9at_89b6908C_89b6908f_89b690Ev
// family 0x089b740 _ZN3per9at_89b7408C_89b7408f_89b740Ev
// family 0x089b7e0 _ZN3per9at_89b7e08C_89b7e08f_89b7e0EPv
// family 0x089e0b0 _ZN3per9at_89e0b08C_89e0b08f_89e0b0EPvPNS0_10C_89e0b0_2ES2_PNS0_10C_89e0b0_3E
// family 0x089f060 _ZN3per9at_89f0608C_89f0608f_89f060Ev
// family 0x089f0d0 _ZN3per9at_89f0d08C_89f0d08f_89f0d0Ev
