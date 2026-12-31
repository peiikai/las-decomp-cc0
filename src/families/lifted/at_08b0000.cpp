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
namespace at_8b1f30 {
struct Own;
struct C_8b1f30_0;
struct C_8b1f30_1;
struct C_8b1f30_2;
struct C_8b1f30_0 {
    C_8b1f30_0() {}
    C_8b1f30_0(const C_8b1f30_0&);
    C_8b1f30_2* m0;
    Owner* m8;
};
struct C_8b1f30_1 {
    C_8b1f30_2* m0;
    Owner* m8;
};
struct C_8b1f30_2 {
    char _0[0x180];
    unsigned char m180;
};
void sub_09519f0();
void lib_placed_sub_09519f0(void*, void*, void*, void*) __asm__("placed:sub_09519f0");
C_8b1f30_0 f_8b1f30(void* x0, void* x1, void* x2) {
    C_8b1f30_0 result;
    C_8b1f30_1 fr0;
    new (&fr0) Ret(((Ret (*)(unsigned long, unsigned long, unsigned long))sub_09519f0)((unsigned long)x0, (unsigned long)x1, (unsigned long)x2));
    C_8b1f30_2* x8_2 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x20_1))) {
        C_8b1f30_2* x8_5 = fr0.m0;
        Owner* x9_3 = fr0.m8;
        x8_5->m180 = 0;
        result.m0 = x8_5;
        result.m8 = x9_3;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
    } else {
        Owner* x20_2 = fr0.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    return result;
}
}

namespace at_8b42d0 {
struct C_8b42d0;
struct C_8b42d0_1;
struct C_8b42d0 {
    void sub_0944b50();
    void f_8b42d0();
    void* m0;
    char _8[0x2f8];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_8b42d0_1* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x27];
    Owner* m360;
};
struct C_8b42d0_1 {
    void sub_00d7b40();
};
extern char data_1b5b270;
extern char data_1b5b288;
extern char data_1b5b2d0;
extern char data_1bc9588;
extern char data_1bc9d50;
void C_8b42d0::f_8b42d0() {
    Owner* x20_1 = m360;
    m0 = &data_1bc9588;
    if (x20_1) {
        x20_1->__release_shared();
    }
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

namespace at_8b4380 {
struct C_8b4380;
struct C_8b4380_1;
struct C_8b4380 {
    void sub_0944b50();
    void f_8b4380();
    void* m0;
    char _8[0x2f8];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_8b4380_1* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x27];
    Owner* m360;
};
struct C_8b4380_1 {
    void sub_00d7b40();
};
extern char data_1b5b270;
extern char data_1b5b288;
extern char data_1b5b2d0;
extern char data_1bc9588;
extern char data_1bc9d50;
void C_8b4380::f_8b4380() {
    Owner* x20_1 = m360;
    m0 = &data_1bc9588;
    if (x20_1) {
        x20_1->__release_shared();
    }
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

namespace at_8b6710 {
struct C_8b6710_0;
struct C_8b6710_1;
struct C_8b6710_2;
struct C_8b6710_3;
struct C_8b6710_4;
struct C_8b6710_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual C_8b6710_1* v5(void*);
};
struct C_8b6710_1 {
    char _0[0xb9];
    unsigned char mb9;
};
struct C_8b6710_2 {
    char _0[0x208];
    C_8b6710_0* m208;
};
struct C_8b6710_3 {
    void sub_001b730(void*) noexcept;
    C_8b6710_2* m0;
    Owner* m8;
};
struct C_8b6710_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_8b6710(void* x0) {
    C_8b6710_0* x0_2;
    C_8b6710_1* x0_3;
    unsigned x19_2;
    Owner* x20_2;
    C_8b6710_2* x8_2;
    C_8b6710_3 fr10;
    fr10.sub_001b730(((C_8b6710_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (!x8_2) {
        goto L8b67a0;
    }
n2:;
    x0_2 = x8_2->m208;
    if (!x0_2) {
        goto L8b67a0;
    }
n3:;
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3 = x0_2->v5(x0);
    c11.on = false;
    }
    if (!x0_3) {
        goto L8b67a0;
    }
n4:;
    x19_2 = x0_3->mb9 == 1;
    goto tail1;
L8b678c:;
    return x19_2;
L8b67a0:;
    x19_2 = 0;
tail1:;
    x20_2 = fr10.m8;
    if (!x20_2) {
        goto L8b678c;
    }
L8b67b0:;
    x20_2->__release_shared();
    goto L8b678c;
}
}

namespace at_8b71a0 {
struct C_8b71a0 {
    void sub_001de40();
    void f_8b71a0();
    char _0[0x2d0];
    void* m2d0;
    Owner* m2d8;
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    Owner* m2f8;
};
void C_8b71a0::f_8b71a0() {
    Owner* x20_1 = m2d8;
    m2d0 = nullptr;
    m2d8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2f8;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_8b76c0 {
struct C_8b76c0_3;
struct C_8b76c0;
struct C_8b76c0_1;
struct C_8b76c0_2;
struct C_8b76c0_4;
struct C_8b76c0_3 {
};
struct C_8b76c0 {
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
    virtual void v29(void*);
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    void f_8b76c0();
    char _8[0x78];
    C_8b76c0_1* m80;
    C_8b76c0_2* m88;
    char _90[0x16];
    unsigned char ma6;
    char _a7[0x1b9];
    C_8b76c0_3 m260;
    char _261[0x8f];
    C_8b76c0_4* m2f0;
};
struct C_8b76c0_1 {
    void sub_0fb68e0(void*);
};
struct C_8b76c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_8b76c0_4 {
    char _0[0x2e4];
    unsigned char m2e4;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_8b76c0::f_8b76c0() {
    C_8b76c0_1* x0_1;
    C_8b76c0_2* x20_1;
    C_8b76c0_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L8b7704;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L8b7758;
    }
L8b7704:;
    if (!x21_1) {
        goto L8b7718;
    }
L8b7708:;
    x0_1 = m80;
    if (!x0_1) {
        goto L8b7718;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L8b7718:;
    v29(nullptr);
    ma6 = 1;
    m2f0->m2e4 = 0;
    v38();
    return;
L8b7758:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L8b7708;
    }
    goto L8b7718;
}
}

namespace at_8b8410 {
struct C_8b8410;
struct C_8b8410_1;
struct C_8b8410 {
    void f_8b8410();
    char _0[0x2f0];
    C_8b8410_1* m2f0;
    char _2f8[0x14];
    unsigned m30c;
};
struct C_8b8410_1 {
    char _0[0x2e4];
    unsigned char m2e4;
};
void C_8b8410::f_8b8410() {
    m2f0->m2e4 = 0;
    m30c = 0;
}
}

namespace at_8b9480 {
struct C_8b9480;
struct C_8b9480_1;
struct C_8b9480 {
    unsigned f_8b9480(C_8b9480_1* x1);
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x227];
    unsigned char m2e8;
};
struct C_8b9480_1 {
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x227];
    unsigned char m2e8;
};
unsigned C_8b9480::f_8b9480(C_8b9480_1* x1) {
    unsigned x8_3;
    unsigned x9_3;
    if (m2e8 != x1->m2e8) {
        return 0;
    }
    if (mc0 == 3) {
        x8_3 = mbc;
    } else {
        x8_3 = 0xffffffff;
    }
    if (x1->mc0 == 3) {
        x9_3 = x1->mbc;
    } else {
        x9_3 = 0xffffffff;
    }
    return x8_3 == x9_3;
}
}

namespace at_8b94e0 {
struct C_8b94e0;
struct C_8b94e0_1;
struct C_8b94e0_2;
struct C_8b94e0 {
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
    void f_8b94e0();
    char _8[0x2e8];
    C_8b94e0_2* m2f0;
};
struct C_8b94e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
};
struct C_8b94e0_2 {
    char _0[0x1d8];
    C_8b94e0_1* m1d8;
};
void C_8b94e0::f_8b94e0() {
    C_8b94e0_1* x0_1 = m2f0->m1d8;
    if (!x0_1 || !(x0_1->v3() >> 0 & 1)) {
        return;
    }
    v45();
    v44();
}
}

namespace at_8b9540 {
struct C_8b9540;
struct C_8b9540_1;
struct C_8b9540_2;
struct C_8b9540_3;
struct C_8b9540 {
    void f_8b9540();
    char _0[0x2f0];
    C_8b9540_3* m2f0;
    char _2f8[0x10];
    float m308;
};
struct C_8b9540_1 {
    char _0[0x1d0];
    void* m1d0;
};
struct C_8b9540_2 {
    float m0;
};
struct C_8b9540_3 {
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
};
C_8b9540_1* sub_081c070();
extern C_8b9540_2 data_1cc6e88;
void C_8b9540::f_8b9540() {
    float s8_1 = data_1cc6e88.m0;
    if (!sub_081c070()->m1d0) {
        float s0_1 = m308;
        if (!(s0_1 > 0.0f)) {
            return;
        }
        float s0_2 = s0_1 - s8_1;
        m308 = s0_2;
        if (s0_2 <= 0.0f) {
            m308 = 0;
            m2f0->v132((sub_081c070()->m1d0 == nullptr));
            return;
        }
        return;
    }
}
}

namespace at_8b95d0 {
struct C_8b95d0;
struct C_8b95d0_1;
struct C_8b95d0 {
    void f_8b95d0();
    char _0[0x30c];
    float m30c;
};
struct C_8b95d0_1 {
    float m0;
};
extern C_8b95d0_1 data_1cc6e88;
void C_8b95d0::f_8b95d0() {
    float s0_2 = data_1cc6e88.m0 + m30c;
    m30c = (s0_2 > 100000.0f ? 100000.0f : s0_2);
}
}

namespace at_8b9ae0 {
struct C_8b9ae0;
struct C_8b9ae0_1;
struct C_8b9ae0_2;
struct C_8b9ae0_3;
struct C_8b9ae0 {
    unsigned f_8b9ae0() noexcept;
    char _0[0x170];
    C_8b9ae0_1* m170;
    Owner* m178;
};
struct C_8b9ae0_1 {
    virtual unsigned v0(void*);
    char _8[0x670];
    unsigned char m678;
};
struct C_8b9ae0_2 {
    unsigned char m0;
};
struct C_8b9ae0_3 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b53138;
extern C_8b9ae0_2 data_1cab5b8;
extern __attribute__((aligned(8))) C_8b9ae0_3 data_1cab5c0;
unsigned C_8b9ae0::f_8b9ae0() noexcept {
    unsigned x0_10;
    C_8b9ae0_1* x19_1;
    Owner* x20_2;
    x19_1 = m170;
    if (!((unsigned long)__atomic_load_n(&data_1cab5b8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab5b8) != 0) {
        goto n6;
    }
L8b9b04:;
    if (!x19_1) {
        goto L8b9bb0;
    }
L8b9b08:;
    if (!(x19_1->v0(&data_1cab5c0) >> 0 & 1)) {
        goto L8b9bb0;
    }
n3:;
    x20_2 = m178;
    if (!x20_2) {
        goto L8b9b54;
    }
n4:;
    x20_2->__add_shared();
    x20_2->__release_shared();
L8b9b54:;
    x0_10 = x19_1->m678 != 0;
    goto L8b9bb4;
n6:;
    data_1cab5c0.m0 = &data_1b53138;
    __cxa_guard_release(&data_1cab5b8);
    if (x19_1) {
        goto L8b9b08;
    }
L8b9bb0:;
    x0_10 = 0;
L8b9bb4:;
    return x0_10;
}
}

namespace at_8bc610 {
struct C_8bc610;
struct C_8bc610_5;
struct C_8bc610_1;
struct C_8bc610_2;
struct C_8bc610_3;
struct C_8bc610_4;
struct C_8bc610 {
    void sub_08bc6c0(void*, unsigned, unsigned);
    void f_8bc610(void* x1, C_8bc610_2* x2, C_8bc610_3* x3, C_8bc610_4* x4);
};
struct C_8bc610_5 {
    void sub_0031100(void*);
};
struct C_8bc610_1 {
    void sub_00319f0() noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
    char _28[0x8];
    C_8bc610_5 m30;
    char _31[0x1bf];
};
struct C_8bc610_2 {
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
};
struct C_8bc610_3 {
    unsigned char m0;
};
struct C_8bc610_4 {
    unsigned m0;
};
void C_8bc610::f_8bc610(void* x1, C_8bc610_2* x2, C_8bc610_3* x3, C_8bc610_4* x4) {
    unsigned x3_1;
    void* x8_1;
    void* x8_2;
    unsigned x8_3;
    void* x8_4;
    Owner* x8_5;
    C_8bc610_1 fr0;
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
    x3_1 = x4->m0;
    {
    auto c5_ = [&]() INLINE {
        fr0.sub_00319f0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_08bc6c0(&fr0, x3->m0, x3_1);
    c5.on = false;
    }
    fr0.sub_00319f0();
}
}

}
// family 0x08b1f30 _ZN3per9at_8b1f308f_8b1f30EPvS1_S1_
// family 0x08b42d0 _ZN3per9at_8b42d08C_8b42d08f_8b42d0Ev
// family 0x08b4380 _ZN3per9at_8b43808C_8b43808f_8b4380Ev
// family 0x08b6710 _ZN3per9at_8b67108f_8b6710EPv
// family 0x08b71a0 _ZN3per9at_8b71a08C_8b71a08f_8b71a0Ev
// family 0x08b76c0 _ZN3per9at_8b76c08C_8b76c08f_8b76c0Ev
// family 0x08b8410 _ZN3per9at_8b84108C_8b84108f_8b8410Ev
// family 0x08b9480 _ZN3per9at_8b94808C_8b94808f_8b9480EPNS0_10C_8b9480_1E
// family 0x08b94e0 _ZN3per9at_8b94e08C_8b94e08f_8b94e0Ev
// family 0x08b9540 _ZN3per9at_8b95408C_8b95408f_8b9540Ev
// family 0x08b95d0 _ZN3per9at_8b95d08C_8b95d08f_8b95d0Ev
// family 0x08b9ae0 _ZN3per9at_8b9ae08C_8b9ae08f_8b9ae0Ev
// family 0x08bc610 _ZN3per9at_8bc6108C_8bc6108f_8bc610EPvPNS0_10C_8bc610_2EPNS0_10C_8bc610_3EPNS0_10C_8bc610_4E
