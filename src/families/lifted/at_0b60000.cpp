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
#include "actor/copies.h"
#include "actor/length.h"
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_b60090 {
struct C_b60090;
struct C_b60090_1;
struct C_b60090_2;
struct C_b60090_3;
struct C_b60090_4;
struct C_b60090_5;
struct C_b60090 {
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
    virtual float v45(float, float, float);
    void f_b60090();
    char _8[0x300];
    C_b60090_4* m308;
    char _310[0x61c];
    float m92c;
    char _930[0x18];
    float m948;
};
struct C_b60090_1 {
    void sub_0882780();
};
struct C_b60090_2 {
    C_b60090_5* m0;
    void* m8;
};
struct C_b60090_3 {
    unsigned char m0;
};
struct C_b60090_4 {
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
    virtual void v27(float);
};
struct C_b60090_5 {
    void sub_0882da0(void*);
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_b60090_1 data_1cb1a60;
extern C_b60090_2 data_1cb2068;
extern C_b60090_3 data_1cb2410;
void C_b60090::f_b60090() {
    v45((float)bits<unsigned>(m92c) * 1.462918119976564e-09f, (float)bits<unsigned>(m948) * 1.462918119976564e-09f, 0.0f);
    m308->v27(1.0f);
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cb2410);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        cw.on = true;
        data_1cb1a60.sub_0882780();
        cw.on = false;
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    data_1cb2068.m0->sub_0882da0(data_1cb2068.m8);
}
}

namespace at_b60770 {
struct C_b60770;
struct C_b60770_1;
struct C_b60770_2;
struct C_b60770_3;
struct C_b60770_4;
struct C_b60770_5;
struct C_b60770 {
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
    virtual float v45(float, float, float);
    void f_b60770();
    char _8[0x300];
    C_b60770_4* m308;
    char _310[0x61c];
    float m92c;
    float m930;
    char _934[0x14];
    float m948;
};
struct C_b60770_1 {
    void sub_0882780();
};
struct C_b60770_2 {
    C_b60770_5* m0;
    void* m8;
};
struct C_b60770_3 {
    unsigned char m0;
};
struct C_b60770_4 {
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
    virtual void v27(float);
};
struct C_b60770_5 {
    void sub_0882da0(void*);
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_b60770_1 data_1cb1a60;
extern C_b60770_2 data_1cb2068;
extern C_b60770_3 data_1cb2410;
void C_b60770::f_b60770() {
    m92c = 2.0f;
    m930 = 2.0f;
    v45(1.5707963705062866f, (float)bits<unsigned>(m948) * 1.462918119976564e-09f, 0.0f);
    m308->v27(1.0f);
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cb2410);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        cw.on = true;
        data_1cb1a60.sub_0882780();
        cw.on = false;
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    data_1cb2068.m0->sub_0882da0(data_1cb2068.m8);
}
}

namespace at_b60860 {
struct C_b60860;
struct C_b60860_1;
struct C_b60860 {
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
    virtual void v73(unsigned, unsigned, float);
    void sub_0b632c0();
    void f_b60860(unsigned char p1);
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b60860_1* m968;
};
struct C_b60860_1 {
    char _0[0x48];
    unsigned m48;
    unsigned m4c;
};
void C_b60860::f_b60860(unsigned char p1) {
    v73(0, 1, -1.0f);
    C_b60860_1* x8_3 = m968;
    unsigned long x8_4 = x8_3->m4c;
    m924 = x8_3->m48;
    m928 = (unsigned)x8_4;
    if (p1 == 14) {
        return;
    }
    sub_0b632c0();
}
}

namespace at_b60d50 {
struct C_b60d50;
struct C_b60d50_1;
struct C_b60d50_2;
struct C_b60d50_3;
struct C_b60d50 {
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
    virtual C_b60d50_1* v43();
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
    virtual void v73(unsigned, unsigned, float);
    void f_b60d50();
    char _8[0x938];
    unsigned m940;
    unsigned m944;
};
struct C_b60d50_1 {
    V4 m0;
};
struct C_b60d50_2 {
    void sub_0882780();
};
struct C_b60d50_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void sub_0883f60(unsigned, float);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
float lib_atan2f(float, float) __asm__("atan2f");
extern char data_1b50000;
extern C_b60d50_2 data_1cb1a60;
extern C_b60d50_3 data_1cb2410;
void C_b60d50::f_b60d50() {
    V4 q0_13;
    V4 q1_1;
    V4 q6_1;
    C_b60d50_1* x0_2;
    v73(10, 1, -1.0f);
    x0_2 = v43();
    q6_1 = *(V4*)&nn::util::Vector3f::ConstantUnitZ;
    q1_1 = x0_2->m0;
    q0_13 = vRotate(q6_1, q1_1);
    m940 = (unsigned)(long)(atan2f(vGet(q0_13, 0), vGet(q0_13, 2)) * 2147483648.0f / 3.1415927410125732f);
    m944 = 0;
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2410);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1cb1a60.sub_0882780();
        c4.on = false;
        }
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    sub_0883f60(41, 0.5f);
}
}

namespace at_b612c0 {
struct C_b612c0;
struct C_b612c0_1;
struct C_b612c0_2;
struct C_b612c0_3;
struct C_b612c0_4;
struct C_b612c0 {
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
    virtual void v45(float, float, float);
    void f_b612c0();
    char _8[0x924];
    float m92c;
    char _930[0x18];
    float m948;
};
struct C_b612c0_1 {
    void sub_0882780();
};
struct C_b612c0_2 {
    C_b612c0_4* m0;
    void* m8;
};
struct C_b612c0_3 {
    unsigned char m0;
};
struct C_b612c0_4 {
    void sub_0882da0(void*);
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_b612c0_1 data_1cb1a60;
extern C_b612c0_2 data_1cb2068;
extern C_b612c0_3 data_1cb2410;
void C_b612c0::f_b612c0() {
    v45((float)bits<unsigned>(m92c) * 1.462918119976564e-09f, (float)bits<unsigned>(m948) * 1.462918119976564e-09f, 0.0f);
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cb2410);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        cw.on = true;
        data_1cb1a60.sub_0882780();
        cw.on = false;
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    data_1cb2068.m0->sub_0882da0(data_1cb2068.m8);
}
}

namespace at_b61390 {
struct C_b61390;
struct C_b61390_1;
struct C_b61390 {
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
    virtual void v73(unsigned, unsigned, float);
    void sub_0b5b3f0();
    void f_b61390();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b61390_1* m968;
};
struct C_b61390_1 {
    char _0[0x18];
    unsigned m18;
};
void C_b61390::f_b61390() {
    v73(0, 1, -1.0f);
    unsigned long x8_4 = m968->m18;
    m924 = 0;
    m928 = (unsigned)x8_4;
    sub_0b5b3f0();
}
}

namespace at_b61560 {
struct C_b61560;
struct C_b61560_1;
struct C_b61560 {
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
    virtual void v73(unsigned, unsigned, float);
    void f_b61560();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b61560_1* m968;
    char _970[0x80];
    unsigned m9f0;
};
struct C_b61560_1 {
    char _0[0x18];
    unsigned m18;
};
void C_b61560::f_b61560() {
    v73(0, 1, -1.0f);
    unsigned long x8_4 = m968->m18;
    m924 = 0;
    m928 = (unsigned)x8_4;
    if (m9f0 == 0) {
        m9f0 = 10;
    }
}
}

namespace at_b615c0 {
struct C_b615c0 {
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
    virtual void v45(float, float, float);
    void sub_0b5b140();
    void sub_0b62a30();
    void f_b615c0();
    char _8[0x400];
    unsigned m408;
    char _40c[0x520];
    float m92c;
    char _930[0x18];
    float m948;
};
void C_b615c0::f_b615c0() {
    sub_0b5b140();
    v45((float)bits<unsigned>(m92c) * 1.462918119976564e-09f, (float)bits<unsigned>(m948) * 1.462918119976564e-09f, 0.0f);
    if (m408 < 45) {
        return;
    }
    sub_0b62a30();
}
}

namespace at_b61640 {
struct C_b61640;
struct C_b61640_1;
struct C_b61640_2;
struct C_b61640_3;
struct C_b61640 {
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
    virtual void v73(unsigned, unsigned, float);
    void f_b61640();
    char _8[0x300];
    C_b61640_2* m308;
    char _310[0x614];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b61640_1* m968;
    char _970[0xb8];
    unsigned char ma28;
};
struct C_b61640_1 {
    char _0[0x58];
    float m58;
    float m5c;
    char _60[0x74];
    unsigned md4;
    unsigned md8;
};
struct C_b61640_2 {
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
    virtual void v27(float);
};
struct C_b61640_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_b61640_3 data_1c341f8;
void C_b61640::f_b61640() {
    v73(6, 1, -1.0f);
    C_b61640_1* x8_3 = m968;
    unsigned x10_1 = x8_3->md8;
    m924 = x8_3->md4;
    m928 = x10_1;
    float s0_2 = x8_3->m58;
    float s1_1 = x8_3->m5c;
    unsigned x8_4 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x10_3 = data_1c341f8.m8;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x8_5 = x8_4 ^ x8_4 << 11;
    unsigned x8_8 = x8_5 ^ x8_5 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = x10_3;
    data_1c341f8.mc = x8_8;
    data_1c341f8.m8 = x11_1;
    C_b61640_2* x0_1 = m308;
    x0_1->v27(s0_2 + (s1_1 - s0_2) * ((float)x8_8 * 2.3283064365386963e-10f));
    ma28 = 0;
}
}

namespace at_b620b0 {
struct C_b620b0;
struct C_b620b0_1;
struct C_b620b0_2;
struct C_b620b0_3;
struct C_b620b0 {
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
    virtual void v73(unsigned, unsigned, float);
    unsigned sub_0b63060();
    void f_b620b0();
    char _8[0x78];
    C_b620b0_3* m80;
    char _88[0x240];
    C_b620b0_2* m2c8;
    char _2d0[0x6a0];
    void* m970;
    void* m978;
    char _980[0x60];
    unsigned m9e0;
    unsigned m9e4;
    char _9e8[0x42];
    unsigned char ma2a;
};
struct C_b620b0_1 {
    void* m0;
    void* m8;
};
struct C_b620b0_2 {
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
struct C_b620b0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b620b0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_b620b0_1 data_1cc6e10;
void C_b620b0::f_b620b0() {
    C_b620b0_1* x8_7;
    v73(5, 1, -1.0f);
    C_b620b0_2* x0_1 = m2c8;
    x0_1->v21(0);
    unsigned x0_3 = sub_0b63060();
    C_b620b0_3* x20_1 = m80;
    m9e0 = (unsigned)(short)x0_3;
    m9e4 = 0;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_7 = &x20_1->mb0;
    } else {
        x8_7 = &data_1cc6e10;
    }
    m978 = x8_7->m8;
    m970 = x8_7->m0;
    ma2a = 0;
}
}

namespace at_b62590 {
struct C_b62590;
struct C_b62590_1;
struct C_b62590 {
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
    virtual void v73(unsigned, unsigned, float);
    float sub_0b5c110();
    void f_b62590();
    char _8[0x91c];
    float m924;
    unsigned m928;
    char _92c[0x3c];
    C_b62590_1* m968;
    char _970[0xa8];
    void* ma18;
};
struct C_b62590_1 {
    char _0[0x24];
    unsigned m24;
    char _28[0x4c];
    float m74;
};
void C_b62590::f_b62590() {
    v73(2, 1, -1.0f);
    float s0_3 = m968->m74 * sub_0b5c110();
    unsigned long x8_5 = m968->m24;
    m924 = s0_3;
    m928 = (unsigned)x8_5;
    ma18 = nullptr;
}
}

namespace at_b62980 {
struct C_b62980;
struct C_b62980_1;
struct C_b62980 {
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
    virtual void v73(unsigned, unsigned, float);
    void f_b62980();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b62980_1* m968;
};
struct C_b62980_1 {
    char _0[0x18];
    unsigned m18;
};
void C_b62980::f_b62980() {
    v73(0, 1, -1.0f);
    unsigned long x8_4 = m968->m18;
    m924 = 0;
    m928 = (unsigned)x8_4;
}
}

namespace at_b629d0 {
struct C_b629d0;
struct C_b629d0_1;
struct C_b629d0 {
    void sub_0b5b140();
    unsigned sub_0b5b790();
    void sub_0b5b9c0();
    void sub_0b62a30();
    void f_b629d0();
    char _0[0x408];
    unsigned m408;
    char _40c[0x55c];
    C_b629d0_1* m968;
};
struct C_b629d0_1 {
    char _0[0xf0];
    unsigned mf0;
};
void C_b629d0::f_b629d0() {
    sub_0b5b140();
    if (sub_0b5b790() >> 0 & 1) {
        sub_0b5b9c0();
        return;
    }
    if (m408 < m968->mf0) {
        return;
    }
    sub_0b62a30();
}
}

namespace at_b62af0 {
struct C_b62af0_0;
struct C_b62af0_1;
struct C_b62af0_2;
struct C_b62af0_3;
struct C_b62af0_4;
struct C_b62af0_0 {
    char _0[0x80];
    C_b62af0_2* m80;
    char _88[0x718];
    void* m7a0;
    void* m7a8;
};
struct C_b62af0_1 {
    float m0;
};
struct C_b62af0_2 {
    char _0[0xb0];
    C_b62af0_1 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_b62af0_3 {
    char _0[0x2a8];
    C_b62af0_0* m2a8;
    Owner* m2b0;
};
struct C_b62af0_4 {
    void* m0;
    void* m8;
};
void sub_0b5b390(void*) noexcept;
void sub_0fb63e0(void*);
extern C_b62af0_1 data_1cc6e10;
unsigned f_b62af0(C_b62af0_3* x0, C_b62af0_4* x1) noexcept {
    V4 q0_1;
    Owner* x19_1;
    unsigned x20_2;
    C_b62af0_0* x21_2;
    C_b62af0_1* x8_5;
    Owner* x0_1 = x0->m2b0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m2a8;
    }
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x20_2 = 0;
    } else {
        x1->m8 = x21_2->m7a8;
        x1->m0 = x21_2->m7a0;
        V4 q2_1 = *(V4*)x1;
        C_b62af0_2* x21_3 = x21_2->m80;
        if (x21_3) {
            q0_1 = q2_1;
            if (x21_3->me0 != 0) {
                sub_0fb63e0(x21_3);
                q0_1 = *(V4*)x1;
                q2_1 = q2_1;
            }
            x8_5 = &x21_3->mb0;
        } else {
            q0_1 = q2_1;
            x8_5 = &data_1cc6e10;
        }
        *(V4*)x1 = vMix(q0_1, vOne((vGet(q2_1, 0) + x8_5->m0) * 0.5f), 4, 1, 2, 3);
        x20_2 = 1;
    }
    sub_0b5b390(x19_1);
    return x20_2;
}
}

namespace at_b62fe0 {
struct C_b62fe0_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_b62fe0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern char data_1cb9068;
unsigned long f_b62fe0(unsigned long x0) {
    C_b62fe0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 16) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)&data_1cb9068 + (x0 << 3);
}
}

namespace at_b630a0 {
struct C_b630a0;
struct C_b630a0_1;
struct C_b630a0_2;
struct C_b630a0_3;
struct C_b630a0 {
    float f_b630a0();
    char _0[0x80];
    C_b630a0_1* m80;
    char _88[0x44];
    float mcc;
    char _d0[0x898];
    C_b630a0_2* m968;
};
struct C_b630a0_1 {
    C_b630a0_3* sub_0b5cd80();
};
struct C_b630a0_2 {
    char _0[0x50];
    float m50;
};
struct C_b630a0_3 {
    float m0;
};
float C_b630a0::f_b630a0() {
    float s8_1 = m968->m50;
    float s0_1 = m80->sub_0b5cd80()->m0;
    return s8_1 * (s0_1 / mcc + -1.0f + 1.0f);
}
}

namespace at_b63260 {
struct C_b63260;
struct C_b63260_1;
struct C_b63260_2;
struct C_b63260_3;
struct C_b63260 {
    float f_b63260();
    char _0[0x80];
    C_b63260_1* m80;
    char _88[0x44];
    float mcc;
    char _d0[0x898];
    C_b63260_2* m968;
};
struct C_b63260_1 {
    C_b63260_3* sub_0b5cd80();
};
struct C_b63260_2 {
    char _0[0x40];
    float m40;
};
struct C_b63260_3 {
    float m0;
};
float C_b63260::f_b63260() {
    float s8_1 = m968->m40;
    float s0_1 = m80->sub_0b5cd80()->m0;
    return s8_1 * (s0_1 / mcc + -1.0f + 1.0f);
}
}

namespace at_b632c0 {
struct C_b632c0;
struct C_b632c0_1;
struct C_b632c0_2;
struct C_b632c0 {
    void f_b632c0();
    char _0[0x968];
    C_b632c0_2* m968;
    char _970[0x68];
    unsigned m9d8;
};
struct C_b632c0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_b632c0_2 {
    char _0[0x8e];
    short m8e;
};
extern C_b632c0_1 data_1c341f8;
void C_b632c0::f_b632c0() {
    unsigned long x8_2 = (unsigned)m968->m8e;
    unsigned x10_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x12_1 = data_1c341f8.mc;
    unsigned x10_2 = x10_1 ^ x10_1 << 11;
    unsigned x10_5 = x10_2 ^ x10_2 >> 8 ^ x12_1 ^ x12_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x12_1;
    data_1c341f8.mc = x10_5;
    m9d8 = x10_5 - x10_5 / (unsigned)x8_2 * (unsigned)x8_2;
}
}

namespace at_b63310 {
struct C_b63310;
struct C_b63310_1;
struct C_b63310_2;
struct C_b63310_3;
struct C_b63310_4;
struct C_b63310 {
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
    virtual bool v42();
    void f_b63310();
    char _8[0xa18];
    unsigned ma20;
    char _a24[0x3];
    unsigned char ma27;
};
struct C_b63310_1 {
    void sub_0882780();
};
struct C_b63310_2 {
    C_b63310_4* m0;
    void* m8;
};
struct C_b63310_3 {
    unsigned char m0;
};
struct C_b63310_4 {
    void sub_0882da0(void*);
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void sub_0883f60(unsigned, float);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_b63310_1 data_1cb1a60;
extern __attribute__((aligned(8))) C_b63310_2 data_1cb2068;
extern C_b63310_3 data_1cb2410;
void C_b63310::f_b63310() {
    if (ma20 != 0) {
        if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
            {
            auto c11_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cb2410);
            };
            Guard<decltype(c11_)> c11{c11_, true};
            data_1cb1a60.sub_0882780();
            c11.on = false;
            }
            sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
            __cxa_guard_release(&data_1cb2410);
        }
        sub_0883f60(ma20, 0.5f);
        ma20 = 0;
    }
    if (ma27 != (v42())) {
        ma27 = v42();
        if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
            {
            auto c12_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cb2410);
            };
            Guard<decltype(c12_)> c12{c12_, true};
            data_1cb1a60.sub_0882780();
            c12.on = false;
            }
            sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
            __cxa_guard_release(&data_1cb2410);
        }
        data_1cb2068.m0->sub_0882da0(data_1cb2068.m8);
        ma20 = (ma27 == 0 ? 37 : 39);
    }
}
}

namespace at_b63e20 {
struct C_b63e20_0 {
    float m0;
};
extern C_b63e20_0 data_16afde8;
float f_b63e20() {
    return data_16afde8.m0;
}
}

namespace at_b64bd0 {
struct C_b64bd0;
struct C_b64bd0_1;
struct C_b64bd0 {
    void f_b64bd0(C_b64bd0_1* x1);
    char _0[0xa80];
    void* ma80;
    void* ma88;
    char _a90[0x5c];
    unsigned maec;
};
struct C_b64bd0_1 {
    void* m0;
    void* m8;
};
void C_b64bd0::f_b64bd0(C_b64bd0_1* x1) {
    ma88 = x1->m8;
    ma80 = x1->m0;
    maec = 0;
}
}

namespace at_b651e0 {
struct C_b651e0;
struct C_b651e0_1;
struct C_b651e0_2;
struct C_b651e0 {
    void f_b651e0() noexcept;
    char _0[0x80];
    C_b651e0_2* m80;
    char _88[0x908];
    void* m990;
    void* m998;
};
struct C_b651e0_1 {
    void* m0;
    void* m8;
};
struct C_b651e0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b651e0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_b651e0_1 data_1cc6e10;
void C_b651e0::f_b651e0() noexcept {
    C_b651e0_1* x8_2;
    C_b651e0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    m998 = x8_2->m8;
    m990 = x8_2->m0;
}
}

namespace at_b65240 {
struct C_b65240 {
    unsigned f_b65240();
    char _0[0x40d];
    unsigned char m40d;
    char _40e[0x682];
    unsigned ma90;
};
unsigned C_b65240::f_b65240() {
    if (m40d == 5) {
        return ma90 == 0;
    }
    return 0;
}
}

namespace at_b654a0 {
struct C_b654a0;
struct C_b654a0_2;
struct C_b654a0_1;
struct C_b654a0_3;
struct C_b654a0_4;
struct C_b654a0 {
    void sub_0b67b70(unsigned, float);
    void f_b654a0();
    char _0[0x80];
    C_b654a0_1* m80;
    char _88[0x240];
    C_b654a0_4* m2c8;
    Owner* m2d0;
};
struct C_b654a0_2 {
    Wide m0;
};
struct C_b654a0_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*);
    char _0[0xb0];
    C_b654a0_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_b654a0_3 {
    Wide m0;
};
struct C_b654a0_4 {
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
extern C_b654a0_2 data_1cc6e10;
void C_b654a0::f_b654a0() {
    C_b654a0_1* x0_1;
    C_b654a0_2* x8_3;
    C_b654a0_3 fr0;
    sub_0b67b70(1, 1.399999976158142f);
    C_b654a0_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x0_1 = m80;
        x8_3 = &x20_1->mb0;
    } else {
        x0_1 = nullptr;
        x8_3 = &data_1cc6e10;
    }
    put16(fr0.m0, x8_3->m0);
    *(V4*)&fr0.m0 = vMix(*(V4*)&fr0.m0, vOne(-10.0f), 4, 1, 2, 3);
    if (x0_1) {
        x0_1->sub_0fb6e00(&fr0);
    }
    C_b654a0_4* x0_2 = m2c8;
    Owner* x19_2 = m2d0;
    if (x19_2) {
        x19_2->__add_shared();
        x0_2->v21(0);
        x19_2->__release_shared();
    } else {
        x0_2->v21(0);
    }
}
}

namespace at_b65730 {
struct C_b65730 {
    unsigned sub_0b5bb50();
    void sub_0b67b70(unsigned, float);
    void f_b65730();
};
void C_b65730::f_b65730() {
    sub_0b67b70(sub_0b5bb50() & 1, 1.0f);
}
}

namespace at_b65760 {
struct C_b65760 {
    unsigned sub_0b5b790();
    void sub_0b5b9c0();
    unsigned sub_0b5cf80();
    void sub_0b5d040();
    unsigned sub_0b65270();
    unsigned sub_0b67690(unsigned, float);
    void f_b65760();
    char _0[0x8f0];
    unsigned m8f0;
};
void C_b65760::f_b65760() {
    unsigned x8_1;
    if (!(sub_0b67690(0, 1.0f) >> 0 & 1)) {
        goto Lb657a0;
    }
n1:;
    if (!(sub_0b65270() >> 0 & 1)) {
        goto Lb657bc;
    }
n2:;
    x8_1 = 11;
Lb65790:;
    m8f0 = x8_1;
Lb65794:;
    return;
Lb657a0:;
    if (!(sub_0b5cf80() >> 0 & 1)) {
        goto Lb65794;
    }
n3:;
    sub_0b5d040();
    return;
Lb657bc:;
    if (!(sub_0b5b790() >> 0 & 1)) {
        goto Lb657d8;
    }
n4:;
    sub_0b5b9c0();
    return;
Lb657d8:;
    x8_1 = 2;
    goto Lb65790;
}
}

namespace at_b66700 {
struct C_b66700;
struct C_b66700_1;
struct C_b66700_2;
struct C_b66700_3;
struct C_b66700_4;
struct C_b66700_5;
struct C_b66700_6;
struct C_b66700_7;
struct C_b66700_8;
struct C_b66700 {
    void f_b66700();
    char _0[0x2d8];
    C_b66700_3* m2d8;
    Owner* m2e0;
};
struct C_b66700_1 {
    void sub_0882da0(void*);
};
struct C_b66700_2 {
    void sub_10d4ee0(void*, void*);
};
struct C_b66700_3 {
    char _0[0x58];
    C_b66700_2* m58;
};
struct C_b66700_4 {
    void* m0;
    unsigned long m8;
};
struct C_b66700_5 {
    void* m0;
    unsigned long m8;
};
struct C_b66700_6 {
    void sub_0882780();
};
struct C_b66700_7 {
    C_b66700_1* m0;
    void* m8;
};
struct C_b66700_8 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c9de8;
extern char data_16dc7b9;
extern char data_16e3513;
extern char data_1b50000;
extern C_b66700_6 data_1cb1a60;
extern __attribute__((aligned(8))) C_b66700_7 data_1cb2068;
extern C_b66700_8 data_1cb2410;
void C_b66700::f_b66700() {
    C_b66700_1* x0_1;
    C_b66700_2* x0_2;
    C_b66700_2* x0_3;
    Owner* x19_2;
    void* x1_1;
    Owner* x20_1;
    C_b66700_3* x8_11;
    C_b66700_3* x8_6;
    C_b66700_4 fr10;
    C_b66700_5 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        {
        auto c14_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2410);
        };
        Guard<decltype(c14_)> c14{c14_, true};
        data_1cb1a60.sub_0882780();
        c14.on = false;
        }
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    x0_1 = data_1cb2068.m0;
    x1_1 = data_1cb2068.m8;
    x0_1->sub_0882da0(x1_1);
    x8_6 = m2d8;
    x20_1 = m2e0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    fr0.m0 = &data_16c9de8;
    fr0.m8 = 10;
    x0_2 = x8_6->m58;
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        cw.on = true;
        x0_2->sub_10d4ee0(&fr10, &fr0);
        cw.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_11 = m2d8;
    x19_2 = m2e0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    fr0.m0 = &data_16e3513;
    fr0.m8 = 11;
    x0_3 = x8_11->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        {
        auto c13_ = [&]() INLINE {
            if (x19_2) {
                x19_2->__release_shared();
            }
        };
        Guard<decltype(c13_)> c13{c13_, true};
        x0_3->sub_10d4ee0(&fr10, &fr0);
        c13.on = false;
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b66950 {
struct C_b66950;
struct C_b66950_1;
struct C_b66950 {
    void sub_0b67b70(unsigned, float);
    void f_b66950();
};
struct C_b66950_1 {
    float m0;
};
extern C_b66950_1 data_16af8ec;
void C_b66950::f_b66950() {
    sub_0b67b70(0, data_16af8ec.m0);
}
}

namespace at_b66960 {
struct C_b66960 {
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
    virtual void v45(float, float, float);
    unsigned sub_0b5bf60();
    unsigned sub_0b67690(unsigned, float);
    void sub_0b67b70(unsigned, float);
    void sub_0fac040();
    void f_b66960();
    char _8[0x924];
    float m92c;
    char _930[0x18];
    unsigned m948;
    unsigned m94c;
};
void C_b66960::f_b66960() {
    if (sub_0b67690(0, 1.399999976158142f) >> 0 & 1) {
        sub_0b67b70(0, 1.399999976158142f);
    }
    unsigned x8_2 = m948;
    unsigned x9_4 = (unsigned)(int)((float)(int)-x8_2 * 0.15000000596046448f) + m94c;
    unsigned x8_3 = x8_2 + x9_4;
    m948 = x8_3;
    float s0_6 = m92c;
    m94c = (unsigned)(int)((float)(int)x9_4 * 0.30000001192092896f);
    v45((float)bits<unsigned>(s0_6) * 1.462918119976564e-09f, (float)x8_3 * 1.462918119976564e-09f, 0.0f);
    if (sub_0b5bf60() >> 0 & 1) {
        sub_0fac040();
        return;
    }
}
}

namespace at_b66a40 {
struct C_b66a40 {
    void sub_0b67b70(unsigned, float);
    void f_b66a40();
};
void C_b66a40::f_b66a40() {
    sub_0b67b70(1, 1.0f);
}
}

namespace at_b66a50 {
struct C_b66a50;
struct C_b66a50_2;
struct C_b66a50_1;
struct C_b66a50 {
    unsigned sub_0b5b790();
    void sub_0b5b9c0();
    unsigned sub_0b5bb50();
    unsigned sub_0b67690(unsigned, float);
    void sub_0b67b70(unsigned, float);
    void f_b66a50();
    char _0[0x80];
    C_b66a50_1* m80;
    char _88[0x1d8];
    float m260;
    char _264[0x68c];
    unsigned m8f0;
};
struct C_b66a50_2 {
    float m0;
};
struct C_b66a50_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b66a50_2 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
extern C_b66a50_2 data_1cc6e10;
void C_b66a50::f_b66a50() {
    C_b66a50_1* x20_1;
    C_b66a50_1* x20_2;
    C_b66a50_2* x8_2;
    C_b66a50_2* x8_4;
    if (sub_0b5b790() >> 0 & 1) {
        sub_0b5b9c0();
        return;
    }
    if (sub_0b67690(0, 1.0f) >> 0 & 1) {
        if (sub_0b5bb50() >> 0 & 1) {
            x20_1 = m80;
            if (x20_1) {
                if (x20_1->me0 != 0) {
                    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
                }
                x8_2 = &x20_1->mb0;
            } else {
                x8_2 = &data_1cc6e10;
            }
            if (!(x8_2->m0 >= m260)) {
Lb66abc:;
                if (sub_0b5bb50() >> 0 & 1) {
                    sub_0b67b70(sub_0b5bb50() & 1, 1.0f);
                    return;
                }
                x20_2 = m80;
                if (x20_2) {
                    if (x20_2->me0 != 0) {
                        [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
                    }
                    x8_4 = &x20_2->mb0;
                } else {
                    x8_4 = &data_1cc6e10;
                }
                if (x8_4->m0 <= m260) {
Lb66b0c:;
                    m8f0 = 1;
                    return;
                }
                sub_0b67b70(sub_0b5bb50() & 1, 1.0f);
                return;
            }
            goto Lb66b0c;
        }
        goto Lb66abc;
    }
}
}

namespace at_b66b60 {
struct C_b66b60 {
    unsigned sub_0b5bb50();
    void sub_0b67b70(unsigned, float);
    void f_b66b60();
    char _0[0x92c];
    unsigned m92c;
    unsigned m930;
    char _934[0x4c];
    float m980;
    char _984[0x2c];
    float m9b0;
    char _9b4[0xcc];
    V4 ma80;
    char _a90[0x58];
    unsigned mae8;
    unsigned maec;
};
V4 sub_07c58a0(unsigned);
void C_b66b60::f_b66b60() {
    unsigned x0_1 = (m9b0 - m980 > 0.0f ? 1073741824 : 0xc0000000);
    m92c = x0_1;
    m930 = x0_1;
    V4 q0_3 = sub_07c58a0(x0_1);
    maec = 0;
    ma80 = q0_3;
    sub_0b67b70(sub_0b5bb50() & 1, 1.7999999523162842f);
    mae8 = 178956976;
    if (sub_0b5bb50() >> 0 & 1) {
        mae8 = -mae8;
    }
}
}

namespace at_b66f90 {
struct C_b66f90 {
    void sub_0b5a970();
    void f_b66f90();
    char _0[0xae0];
    unsigned mae0;
    unsigned mae4;
    char _ae8[0x4];
    float maec;
};
void C_b66f90::f_b66f90() {
    sub_0b5a970();
    float s0_1 = maec;
    mae4 = 0;
    mae0 = (unsigned)(long)(s0_1 * 2147483648.0f / 3.1415927410125732f);
}
}

namespace at_b67340 {
struct C_b67340;
struct C_b67340_1;
struct C_b67340 {
    unsigned sub_0b5bb50();
    void sub_0b67b70(unsigned, float);
    void f_b67340();
};
struct C_b67340_1 {
    float m0;
};
extern C_b67340_1 data_16af8ec;
void C_b67340::f_b67340() {
    unsigned x1_1 = sub_0b5bb50() & 1;
    sub_0b67b70(x1_1, data_16af8ec.m0);
}
}

namespace at_b67370 {
struct C_b67370;
struct C_b67370_1;
struct C_b67370_2;
struct C_b67370_3;
struct C_b67370 {
    unsigned sub_0b5bb50() noexcept;
    unsigned sub_0b67690(unsigned, float) noexcept;
    void sub_0b67b70(unsigned, float) noexcept;
    void f_b67370() noexcept;
    char _0[0x80];
    C_b67370_2* m80;
    char _88[0x380];
    unsigned m408;
    char _40c[0x4e4];
    unsigned m8f0;
    char _8f4[0x74];
    C_b67370_3* m968;
    char _970[0x50];
    V4 m9c0;
};
struct C_b67370_1 {
    V4 m0;
};
struct C_b67370_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b67370_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_b67370_3 {
    char _0[0xe8];
    float me8;
    unsigned mec;
};
extern C_b67370_1 data_1cc6e10;
void C_b67370::f_b67370() noexcept {
    C_b67370_1* x8_3;
    if (sub_0b67690(0, 1.399999976158142f) >> 0 & 1) {
        C_b67370_2* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_3 = &x20_1->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        C_b67370_3* x8_4 = m968;
        V4 q0_3 = vSub(m9c0, x8_3->m0);
        float s0_71 = vGet(vDot(q0_3, q0_3), 0);
        float s1_3 = x8_4->me8;
        if (s0_71 >= s1_3 * s1_3 || m408 >= x8_4->mec) {
            m8f0 = 20;
            return;
        }
        sub_0b67b70(sub_0b5bb50() & 1, 1.399999976158142f);
        return;
    }
}
}

namespace at_b68ba0 {
struct C_b68ba0_0;
struct C_b68ba0_1;
struct C_b68ba0_0 {
    char _0[0x924];
    unsigned m924;
    float m928;
};
struct C_b68ba0_1 {
    C_b68ba0_0* m0;
    Owner* m8;
};
void sub_0b643a0(void*);
LOCAL void f_b68ba0(C_b68ba0_1* x0) {
    Owner* x19_1;
    C_b68ba0_0* x20_2;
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
        x20_2->m924 = 0;
        x20_2->m928 = 0.1f;
    }
    sub_0b643a0(x19_1);
}
}

namespace at_b69870 {
struct C_b69870_0;
struct C_b69870_1;
struct C_b69870_2;
struct C_b69870_3;
struct C_b69870_0 {
    void* m0;
    Owner* m8;
};
struct C_b69870_1 {
    void* m0;
    Owner* m8;
};
struct C_b69870_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_b69870_3 {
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
    void* m8;
    void* m10;
};
void sub_001e6f0();
void sub_09f94f0(void*);
void sub_0b6a1e0(void*, void*, void*);
void sub_0b6a7d0(void*);
void sub_0b6ab40(void*, void*);
void sub_0b6aff0(void*);
void sub_0b6b220(void*);
void sub_0b6b2f0(void*);
void sub_0b6b480(void*, void*);
void sub_0b6b750(void*);
void lib_placed_sub_001e6f0(void*, void*) __asm__("placed:sub_001e6f0");
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void f_b69870(C_b69870_3* x0) {
    Owner* x0_13;
    Owner* x0_2;
    Owner* x20_1;
    Owner* x20_2;
    C_b69870_0 fr20;
    C_b69870_1 fr10;
    C_b69870_2 fr0;
    sub_0b6a1e0(&fr20, x0->m8, x0->m10);
    x0_2 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x0_2;
    if (x0_2) {
        x0_2->__add_weak();
    }
    sub_09f94f0(x0_2);
    {
    auto c7_ = [&]() INLINE {
        Owner* x0_19e = fr10.m8;
        if (x0_19e) {
            x0_19e->__release_weak();
        }
    };
    new (&fr0) Ret(((Ret (*)(unsigned long))sub_001e6f0)((unsigned long)x0));
    Guard<decltype(c7_)> c7{c7_, true};
    c7.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    {
    auto c8_ = [&]() INLINE {
        Owner* x0_19e = fr10.m8;
        if (x0_19e) {
            x0_19e->__release_weak();
        }
    };
    Guard<decltype(c8_)> c8{c8_, true};
    sub_0b6a7d0(x0);
    sub_0b6ab40(x0, &fr10);
    sub_0b6aff0(x0);
    sub_0b6b220(x0);
    sub_0b6b2f0(x0);
    sub_0b6b480(x0, &fr10);
    sub_0b6b750(x0);
    put<21>(&fr20, x0);
    c8.on = false;
    }
    x20_2 = fr20.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    {
    auto c9_ = [&]() INLINE {
        Owner* x0_19e = fr10.m8;
        if (x0_19e) {
            x0_19e->__release_weak();
        }
    };
    x0->v18();
    Guard<decltype(c9_)> c9{c9_, true};
    c9.on = false;
    }
    x0_13 = fr10.m8;
    if (x0_13) {
        x0_13->__release_weak();
    }
}
}

namespace at_b6a5a0 {
struct C_b6a5a0_1;
struct C_b6a5a0;
struct C_b6a5a0_1 {
    void sub_0b6a020(unsigned);
    void sub_0b6a600();
};
struct C_b6a5a0 {
    void sub_0b6a650();
    void f_b6a5a0();
    char _0[0x2f0];
    C_b6a5a0_1 m2f0;
    char _2f1[0xc];
    unsigned char m2fd;
    char _2fe[0x132];
    unsigned char m430;
    char _431[0x43];
    unsigned char m474;
};
void C_b6a5a0::f_b6a5a0() {
    unsigned x1_1 = m430;
    if (x1_1 <= 3) {
        if (m2fd != x1_1) {
            m2f0.sub_0b6a020(x1_1);
        }
        m430 = 4;
    }
    m2f0.sub_0b6a600();
    sub_0b6a650();
    m474 = 0;
}
}

namespace at_b6b220 {
struct C_b6b220 {
    void f_b6b220();
    char _0[0x330];
    C_b6b220* m330;
    Method m338;
    Method m348;
    Method m358;
    Method m368;
    Method m378;
    Method m388;
    Method m398;
    Method m3a8;
    Method m3b8;
    Method m3c8;
    Method m3d8;
    Method m3e8;
    char _3f8[0x8];
    unsigned char m400;
    char _401[0x7];
    void* m408;
    void* m410;
    void* m418;
    void* m420;
};
struct At { void sub_0b6cd00(); void sub_0b6cd20(); void sub_0b6cdf0(); void sub_0b6ce40(); void sub_0b6ce60(); void sub_0b6cee0(); };
extern char data_16d7904;
extern char data_16e6ffd;
extern char data_16ea7d3;
extern char data_16ea828;
void C_b6b220::f_b6b220() {
    m330 = this;
    m338 = (Method)nullptr;
    m348 = (Method)&At::sub_0b6cd00;
    m358 = (Method)nullptr;
    m408 = &data_16d7904;
    m368 = (Method)&At::sub_0b6cd20;
    m378 = (Method)&At::sub_0b6cdf0;
    m388 = (Method)nullptr;
    m410 = &data_16ea7d3;
    m398 = (Method)nullptr;
    m3a8 = (Method)&At::sub_0b6ce40;
    m3b8 = (Method)nullptr;
    m418 = &data_16ea828;
    m3c8 = (Method)&At::sub_0b6ce60;
    m400 = 0;
    m3d8 = (Method)&At::sub_0b6cee0;
    m3e8 = (Method)nullptr;
    m420 = &data_16e6ffd;
}
}

namespace at_b6b2f0 {
struct C_b6b2f0_4;
struct C_b6b2f0_5;
struct C_b6b2f0;
struct C_b6b2f0_1;
struct C_b6b2f0_2;
struct C_b6b2f0_3;
struct C_b6b2f0_4 {
};
struct C_b6b2f0_5 {
};
struct C_b6b2f0 {
    void f_b6b2f0() noexcept;
    char _0[0x1b0];
    C_b6b2f0_4 m1b0;
    char _1b1[0x11f];
    void* m2d0;
    Owner* m2d8;
    char _2e0[0x10];
    C_b6b2f0_5 m2f0;
    char _2f1[0x147];
    void* m438;
    Owner* m440;
};
struct C_b6b2f0_1 {
    void sub_0e3ea00(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_b6b2f0_2 {
    void* m0;
    Owner* m8;
};
struct C_b6b2f0_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16d26ec;
void C_b6b2f0::f_b6b2f0() noexcept {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x2_1;
    void* x4_1;
    void* x8_1;
    void* x8_6;
    Owner* x9_3;
    C_b6b2f0_1 fr20;
    C_b6b2f0_2 fr10;
    C_b6b2f0_3 fr0;
    x8_1 = m2d0;
    x19_1 = m2d8;
    x2_1 = &m1b0;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr0.m0 = &data_16d26ec;
    x4_1 = &m2f0;
    fr0.m8 = 28;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_0e3ea00(this, x2_1, &fr10, x4_1, &fr0);
    cw.on = false;
    x8_6 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x19_2 = m440;
    m438 = x8_6;
    m440 = x9_3;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr10.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_b6bcc0 {
struct C_b6bcc0;
struct C_b6bcc0_1;
struct C_b6bcc0_2;
struct C_b6bcc0_3;
struct C_b6bcc0_4;
struct C_b6bcc0_5;
struct C_b6bcc0_6;
struct C_b6bcc0_7;
struct C_b6bcc0 {
    unsigned f_b6bcc0(C_b6bcc0_6* x1, C_b6bcc0_7* x2);
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_b6bcc0_1 {
    C_b6bcc0_4* m0;
    void* m8;
};
struct C_b6bcc0_2 {
    unsigned char m0;
};
struct C_b6bcc0_3 {
    unsigned char m0;
};
struct C_b6bcc0_4 {
    unsigned char m0;
};
struct C_b6bcc0_5 {
    void* m0;
    Owner* m8;
};
struct C_b6bcc0_6 {
    unsigned long m0;
};
struct C_b6bcc0_7 {
    C_b6bcc0_1* m0;
};
void sub_0b6bde0(unsigned, void*);
void sub_0b6bea0(unsigned, void*);
extern C_b6bcc0_3 data_16e3552;
extern char data_16e355e;
extern C_b6bcc0_2 data_16e510b;
extern char data_16e5117;
unsigned C_b6bcc0::f_b6bcc0(C_b6bcc0_6* x1, C_b6bcc0_7* x2) {
    unsigned long x0_1;
    unsigned x0_3;
    C_b6bcc0_1* x10_1;
    C_b6bcc0_2* x10_4;
    C_b6bcc0_3* x10_6;
    C_b6bcc0_4* x11_1;
    unsigned x12_3;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    Owner* x19_1;
    C_b6bcc0_4* x9_1;
    C_b6bcc0_5 fr0;
    x10_1 = x2->m0;
    x9_1 = x10_1->m0;
    if (x9_1 && (unsigned long)x10_1->m8 == 12) {
        x0_1 = x1->m0;
        x10_4 = &data_16e510b;
        x11_1 = x9_1;
        do {
            if (x10_4 < (__typeof__(x10_4))&data_16e5117) {
                x13_1 = x11_1->m0;
                x11_1 = x11_1 + 1;
                x14_1 = x10_4->m0;
                x10_4 = x10_4 + 1;
                if (x13_1 != x14_1) {
                    break;
                }
                continue;
            }
            x19_1 = m10;
            fr0.m0 = m8;
            fr0.m8 = x19_1;
            if (x19_1) {
                x19_1->__add_weak();
                sub_0b6bde0((unsigned)x0_1, &fr0);
Lb6bd74:;
                x19_1->__release_weak();
            } else {
                sub_0b6bde0((unsigned)x0_1, &fr0);
            }
Lb6bd7c:;
            x0_3 = 1;
            return x0_3;
        } while (1);
        x10_6 = &data_16e3552;
        do {
            if (x10_6 < (__typeof__(x10_6))&data_16e355e) {
                x12_3 = x9_1->m0;
                x9_1 = x9_1 + 1;
                x13_2 = x10_6->m0;
                x10_6 = x10_6 + 1;
                if (x12_3 != x13_2) {
                    break;
                }
                continue;
            }
            x19_1 = m10;
            fr0.m0 = m8;
            fr0.m8 = x19_1;
            if (x19_1) {
                x19_1->__add_weak();
                sub_0b6bea0((unsigned)x0_1, &fr0);
                goto Lb6bd74;
            }
            sub_0b6bea0((unsigned)x0_1, &fr0);
            goto Lb6bd7c;
        } while (1);
    }
    x0_3 = 0;
    return x0_3;
}
}

namespace at_b6c0d0 {
struct C_b6c0d0_0 {
    void* m0;
    Owner* m8;
};
void sub_09f94f0(void*) noexcept;
void sub_0b6c190();
LOCAL void f_b6c0d0(C_b6c0d0_0* x0) {
    Owner* x0_1;
    Owner* x19_1;
    void* x9_1;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_09f94f0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        cw.on = true;
        sub_0b6c190();
        cw.on = false;
    }
    sub_09f94f0(x19_1);
}
}

namespace at_b6c190 {
struct C_b6c190_0;
struct C_b6c190_1;
struct C_b6c190_0 {
    char _0[0x4b8];
    C_b6c190_1* m4b8;
    Owner* m4c0;
};
struct C_b6c190_1 {
    void sub_0d53bb0(unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_b6c190() {
    C_b6c190_0* x19_1;
    Owner* x19_2;
    C_b6c190_1* x20_2;
    bool x21_1;
    x19_1 = (C_b6c190_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x20_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1) {
        {
        auto c10_ = [&]() INLINE {
            if (x19_2) {
                x19_2->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        x20_2->sub_0d53bb0(0);
        c10.on = false;
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b6c580 {
struct C_b6c580;
struct C_b6c580_1;
struct C_b6c580_2;
struct C_b6c580_3;
struct C_b6c580_4;
struct C_b6c580_5;
struct C_b6c580_6;
struct C_b6c580_7;
struct C_b6c580_8;
struct C_b6c580_9;
struct C_b6c580 {
    void f_b6c580();
    char _0[0x448];
    void* m448;
    C_b6c580_4* m450;
};
struct C_b6c580_1 {
    void sub_0fb83f0(void*, unsigned, void*);
};
struct C_b6c580_2 {
    char _0[0x4b8];
    C_b6c580_5* m4b8;
    C_b6c580_3* m4c0;
};
struct C_b6c580_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_b6c580_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_b6c580_5 {
    char _0[0x2a8];
    C_b6c580_1* m2a8;
};
struct C_b6c580_6 {
    unsigned char m0;
    char _1[0x7];
};
struct C_b6c580_7 {
    void* m0;
    C_b6c580_4* m8;
};
struct C_b6c580_8 {
    C_b6c580_2* m0;
};
struct C_b6c580_9 {
    void* m0;
};
void sub_0007370(unsigned);
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern __attribute__((aligned(8))) C_b6c580_8 data_1c97188;
extern __attribute__((aligned(8))) C_b6c580_9 data_1c97190;
void C_b6c580::f_b6c580() {
    C_b6c580_1* x0_1;
    C_b6c580_2* x0_10;
    C_b6c580_2* x0_9;
    C_b6c580_2* x19_1;
    C_b6c580_3* x19_2;
    C_b6c580_4* x20_2;
    C_b6c580_5* x21_2;
    bool x22_1;
    void* x8_17;
    void* x8_4;
    C_b6c580_6 fr18;
    C_b6c580_7 fr8;
    auto cw_ = [&]() INLINE {
        if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            goto Lb6c7b0;
        }
Lb6c774:;
        if (!x19_2) {
            goto Lb6c7cc;
        }
Lb6c778:;
        if (__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            goto Lb6c7cc;
        }
n4:;
        x19_2->v2();
        ((Owner*)x19_2)->__release_weak();
        return;
Lb6c7b0:;
        x20_2->v2();
        ((Owner*)x20_2)->__release_weak();
        if (x19_2) {
            goto Lb6c778;
        }
Lb6c7cc:;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = data_1c97188.m0;
    if (!x19_1) {
        goto Lb6c6f8;
    }
Lb6c5a4:;
    x21_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (!x19_2) {
        goto Lb6c5d4;
    }
n2:;
    ((Owner*)x19_2)->__add_shared();
    ((Owner*)x19_2)->__add_shared();
Lb6c5d4:;
    x22_1 = isAlive((const void*)x21_2);
    if (x19_2) {
        goto Lb6c6b8;
    }
Lb6c600:;
    if (!x22_1) {
        goto Lb6c660;
    }
Lb6c604:;
    x8_4 = m448;
    x20_2 = m450;
    fr8.m0 = x8_4;
    fr8.m8 = x20_2;
    if (!x20_2) {
        goto Lb6c628;
    }
n6:;
    ((Owner*)x20_2)->__add_shared();
Lb6c628:;
    x0_1 = x21_2->m2a8;
    fr18.m0 = 3;
    cw.on = true;
    x0_1->sub_0fb83f0(&fr8, 1, &fr18);
    cw.on = false;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lb6c6d8;
    }
Lb6c660:;
    if (!x19_2) {
        goto Lb6c67c;
    }
Lb6c664:;
    ((Owner*)x19_2)->__release_shared();
Lb6c67c:;
    return;
Lb6c6b8:;
    ((Owner*)x19_2)->__release_shared();
    goto Lb6c600;
Lb6c6d8:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x19_2) {
        goto Lb6c664;
    }
    goto Lb6c67c;
Lb6c6f8:;
    x0_9 = (C_b6c580_2*)::operator new(1728);
    x19_1 = x0_9;
    {
    auto c10_ = [&]() INLINE {
        ::operator delete(x19_1);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_0007370((unsigned)(unsigned long)x0_9);
    c10.on = false;
    }
    x0_10 = data_1c97188.m0;
    data_1c97188.m0 = x19_1;
    if (x0_10) {
        goto Lb6c728;
    }
Lb6c714:;
    data_1c97190.m0 = (void*)sub_001bcf0;
    goto Lb6c5a4;
Lb6c728:;
    x8_17 = data_1c97190.m0;
    ((void (*)(unsigned long))x8_17)((unsigned long)x0_10);
    x19_1 = data_1c97188.m0;
    goto Lb6c714;
}
}

namespace at_b6cd00 {
struct C_b6cd00 {
    void f_b6cd00();
    char _0[0x430];
    unsigned char m430;
    char _431[0x43];
    unsigned char m474;
};
void C_b6cd00::f_b6cd00() {
    if (m474 != 0) {
        m430 = 1;
    }
}
}

namespace at_b6cd20 {
struct C_b6cd20;
struct C_b6cd20_1;
struct C_b6cd20_2;
struct C_b6cd20_3;
struct C_b6cd20_4;
struct C_b6cd20_5;
struct C_b6cd20 {
    void f_b6cd20();
    char _0[0x260];
    V4 m260;
    char _270[0x1c8];
    C_b6cd20_3* m438;
    char _440[0x30];
    float m470;
};
struct C_b6cd20_1 {
    void* m0;
    unsigned long m8;
};
struct C_b6cd20_2 {
    void* m0;
    unsigned long m8;
};
struct C_b6cd20_3 {
    char _0[0x58];
    C_b6cd20_5* m58;
    char _60[0x8];
    C_b6cd20_4* m68;
};
struct C_b6cd20_4 {
    char _0[0x30];
    V4 m30;
    V4 m40;
    V4 m50;
};
struct C_b6cd20_5 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16ea7d3;
void C_b6cd20::f_b6cd20() {
    C_b6cd20_1 fr10;
    C_b6cd20_2 fr0;
    C_b6cd20_3* x8_1 = m438;
    if (x8_1->m58) {
        V4 q0_1 = *(V4*)&nn::util::Vector3f::ConstantOne;
        V4 q1_1 = *(V4*)&nn::util::Quaternion::ConstantIdentity;
        auto v_8_ = m260;
        C_b6cd20_4* x8_2 = x8_1->m68;
        x8_2->m30 = vPut(v_8_, 1, m470);
        x8_2->m40 = q1_1;
        x8_2->m50 = q0_1;
        C_b6cd20_3* x19_1 = m438;
        C_b6cd20_5* x0_1 = x19_1->m58;
        fr0.m0 = &data_16ea7d3;
        fr0.m8 = 4;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_b6cd20_5* x0_2 = x19_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
        }
    } else {
        fr0.m0 = &data_16ea7d3;
        fr0.m8 = 4;
    }
}
}

namespace at_b6cdf0 {
struct C_b6cdf0;
struct C_b6cdf0_1;
struct C_b6cdf0 {
    unsigned sub_0b6cf30(float);
    void f_b6cdf0();
    char _0[0x430];
    unsigned char m430;
    char _431[0x43];
    unsigned char m474;
};
struct C_b6cdf0_1 {
    float m0;
};
extern C_b6cdf0_1 data_16af86c;
void C_b6cdf0::f_b6cdf0() {
    unsigned x8_3;
    if (m474 == 0) {
        goto Lb6ce24;
    }
n1:;
    if (sub_0b6cf30(data_16af86c.m0) >> 0 & 1) {
        goto Lb6ce2c;
    }
n2:;
    x8_3 = 2;
    goto Lb6ce28;
Lb6ce24:;
    x8_3 = 3;
Lb6ce28:;
    m430 = x8_3;
Lb6ce2c:;
}
}

namespace at_b6ce40 {
struct C_b6ce40 {
    void f_b6ce40();
    char _0[0x430];
    unsigned char m430;
    char _431[0x43];
    unsigned char m474;
};
void C_b6ce40::f_b6ce40() {
    if (m474 != 0) {
        return;
    }
    m430 = 3;
}
}

namespace at_b6ce60 {
struct C_b6ce60;
struct C_b6ce60_1;
struct C_b6ce60_2;
struct C_b6ce60_3;
struct C_b6ce60_4;
struct C_b6ce60 {
    void f_b6ce60();
    char _0[0x438];
    C_b6ce60_3* m438;
};
struct C_b6ce60_1 {
    void* m0;
    unsigned long m8;
};
struct C_b6ce60_2 {
    void* m0;
    unsigned long m8;
};
struct C_b6ce60_3 {
    char _0[0x58];
    C_b6ce60_4* m58;
};
struct C_b6ce60_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16de788;
void C_b6ce60::f_b6ce60() {
    C_b6ce60_1 fr10;
    C_b6ce60_2 fr0;
    C_b6ce60_3* x19_1 = m438;
    fr0.m0 = &data_16de788;
    fr0.m8 = 2;
    C_b6ce60_4* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b6ce60_4* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_b6cee0 {
struct C_b6cee0 {
    unsigned sub_0b6cf30(float);
    void f_b6cee0();
    char _0[0x430];
    unsigned char m430;
    char _431[0x43];
    unsigned char m474;
};
void C_b6cee0::f_b6cee0() {
    unsigned x8_2;
    if (m474 == 0) {
        goto Lb6cf0c;
    }
n1:;
    x8_2 = 1;
Lb6cefc:;
    m430 = x8_2;
Lb6cf00:;
    return;
Lb6cf0c:;
    if (sub_0b6cf30(0.0f) >> 0 & 1) {
        goto Lb6cf00;
    }
n2:;
    x8_2 = 0;
    goto Lb6cefc;
}
}

namespace at_b6f8f0 {
struct C_b6f8f0 {
    void f_b6f8f0();
    char _0[0x350];
    C_b6f8f0* m350;
    void* m358;
    void* m360;
    void* m368;
    void* m370;
    void* m378;
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    void* m3b8;
    void* m3c0;
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    void* m3e8;
    void* m3f0;
    void* m3f8;
    void* m400;
    void* m408;
    void* m410;
    char _418[0x8];
    unsigned char m420;
    char _421[0x7];
    void* m428;
    void* m430;
    void* m438;
    void* m440;
};
void sub_0b6fbd0();
void sub_0b6fbe0();
void sub_0b6fe00();
void sub_0b6fe10();
void sub_0b6ffa0();
void sub_0b70010();
void sub_0b700a0();
void sub_0b700b0();
void sub_0b70310();
void sub_0b70320();
void sub_0b70340();
void sub_0b704f0();
extern char data_16b6f3c;
extern char data_16c9e18;
extern char data_16cb80a;
extern char data_16d7904;
void C_b6f8f0::f_b6f8f0() {
    m358 = (void*)sub_0b6fbd0;
    m368 = (void*)sub_0b6fbe0;
    m378 = (void*)sub_0b6fe00;
    m428 = &data_16d7904;
    m388 = (void*)sub_0b6fe10;
    m398 = (void*)sub_0b6ffa0;
    m3a8 = (void*)sub_0b70010;
    m430 = &data_16b6f3c;
    m3b8 = (void*)sub_0b700a0;
    m3c8 = (void*)sub_0b700b0;
    m3d8 = (void*)sub_0b70310;
    m438 = &data_16c9e18;
    m3e8 = (void*)sub_0b70320;
    m3f8 = (void*)sub_0b70340;
    m408 = (void*)sub_0b704f0;
    m350 = this;
    m360 = nullptr;
    m370 = nullptr;
    m380 = nullptr;
    m390 = nullptr;
    m3a0 = nullptr;
    m3b0 = nullptr;
    m3c0 = nullptr;
    m3d0 = nullptr;
    m3e0 = nullptr;
    m3f0 = nullptr;
    m400 = nullptr;
    m410 = nullptr;
    m420 = 0;
    m440 = &data_16cb80a;
}
}

namespace at_b6fb30 {
struct C_b6fb30_0;
struct C_b6fb30_1;
struct C_b6fb30_2;
struct C_b6fb30_3;
struct C_b6fb30_4;
struct C_b6fb30_5;
struct C_b6fb30_0 {
    void* m0;
    unsigned long m8;
};
struct C_b6fb30_1 {
    void* m0;
    unsigned long m8;
};
struct C_b6fb30_2 {
    char _0[0x58];
    void* m58;
};
struct C_b6fb30_3 {
    char _0[0x8];
    C_b6fb30_5* m8;
};
struct C_b6fb30_4 {
    unsigned char m0;
};
struct C_b6fb30_5 {
    char _0[0x2d8];
    C_b6fb30_2* m2d8;
};
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
bool sub_10d5400(void*, void*, void*);
extern char data_16dad03;
extern char data_16dc7b9;
void f_b6fb30(C_b6fb30_3* x0, C_b6fb30_4* x1) {
    if (x1->m0 != 1) {
        C_b6fb30_2* x20_1 = x0->m8->m2d8;
    C_b6fb30_0 fr10;
    C_b6fb30_1 fr0;
        fr0.m0 = &data_16dad03;
        fr0.m8 = 13;
        void* x0_1 = x20_1->m58;
        if (x0_1 && !sub_10d5400(x0_1, &data_16dc7b9, &fr0)) {
            void* x0_3 = x20_1->m58;
            if (x0_3) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                sub_10d4ee0(x0_3, &fr10, &fr0);
                void* x0_4 = x20_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                sub_10d4410(x0_4, &fr10, &fr0);
            }
        }
    }
}
}

namespace at_b6fe10 {
struct C_b6fe10;
struct C_b6fe10_1;
struct C_b6fe10_2;
struct C_b6fe10_3;
struct C_b6fe10_4;
struct C_b6fe10_5;
struct C_b6fe10 {
    void sub_0b70630();
    void f_b6fe10();
    char _0[0x2c8];
    C_b6fe10_2* m2c8;
    Owner* m2d0;
    char _2d8[0x188];
    Wide m460;
};
struct C_b6fe10_1 {
    unsigned long m0;
    void* m8;
};
struct C_b6fe10_2 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_b6fe10_4* v24(unsigned);
};
struct C_b6fe10_3 {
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
    virtual Pair v23();
};
struct C_b6fe10_4 {
    C_b6fe10_5* m0;
};
struct C_b6fe10_5 {
    char _0[0x18];
    C_b6fe10_3* m18;
};
void C_b6fe10::f_b6fe10() {
    C_b6fe10_1 fr0;
    sub_0b70630();
    put16(m460, *(Wide*)&nn::util::Vector3f::ConstantZero);
    C_b6fe10_2* x20_1 = m2c8;
    Owner* x19_2 = m2d0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    if (x20_1 && x20_1->v23() != 0) {
        C_b6fe10_3* x0_5 = x20_1->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
        unsigned long x0_6 = pairA(pr1);
        fr0.m0 = x0_6;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_6 & 0xffffdfff;
        x20_1->v19(0, &fr0);
        if (x20_1->v23() >= 2) {
            unsigned x21_1 = 1;
            do {
                C_b6fe10_3* x0_12 = x20_1->v24(x21_1)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_12->v23(); }();
                unsigned long x0_13 = pairA(pr3);
                fr0.m0 = x0_13;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = (unsigned)x0_13 & 0xffffdfff;
                x20_1->v19(x21_1, &fr0);
                x21_1 = x21_1 + 1;
            } while (x21_1 < x20_1->v23());
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b6ffa0 {
struct C_b6ffa0 {
    void sub_0b70560();
    void f_b6ffa0();
    char _0[0x480];
    unsigned m480;
    unsigned m484;
};
void C_b6ffa0::f_b6ffa0() {
    sub_0b70560();
    unsigned x8_1 = m480;
    unsigned x9_4 = m484 + (unsigned)(int)((float)(int)-x8_1 * 0.05000000074505806f);
    m480 = x9_4 + x8_1;
    m484 = (unsigned)(int)((float)(int)x9_4 * 0.30000001192092896f);
}
}

}
// family 0x0b60090 _ZN3per9at_b600908C_b600908f_b60090Ev
// family 0x0b60770 _ZN3per9at_b607708C_b607708f_b60770Ev
// family 0x0b60860 _ZN3per9at_b608608C_b608608f_b60860Eh
// family 0x0b60d50 _ZN3per9at_b60d508C_b60d508f_b60d50Ev
// family 0x0b612c0 _ZN3per9at_b612c08C_b612c08f_b612c0Ev
// family 0x0b61390 _ZN3per9at_b613908C_b613908f_b61390Ev
// family 0x0b61560 _ZN3per9at_b615608C_b615608f_b61560Ev
// family 0x0b615c0 _ZN3per9at_b615c08C_b615c08f_b615c0Ev
// family 0x0b61640 _ZN3per9at_b616408C_b616408f_b61640Ev
// family 0x0b620b0 _ZN3per9at_b620b08C_b620b08f_b620b0Ev
// family 0x0b62590 _ZN3per9at_b625908C_b625908f_b62590Ev
// family 0x0b62980 _ZN3per9at_b629808C_b629808f_b62980Ev
// family 0x0b629d0 _ZN3per9at_b629d08C_b629d08f_b629d0Ev
// family 0x0b62af0 _ZN3per9at_b62af08f_b62af0EPNS0_10C_b62af0_3EPNS0_10C_b62af0_4E
// family 0x0b62fe0 _ZN3per9at_b62fe08f_b62fe0Em
// family 0x0b630a0 _ZN3per9at_b630a08C_b630a08f_b630a0Ev
// family 0x0b63260 _ZN3per9at_b632608C_b632608f_b63260Ev
// family 0x0b632c0 _ZN3per9at_b632c08C_b632c08f_b632c0Ev
// family 0x0b63310 _ZN3per9at_b633108C_b633108f_b63310Ev
// family 0x0b63e20 _ZN3per9at_b63e208f_b63e20Ev
// family 0x0b64bd0 _ZN3per9at_b64bd08C_b64bd08f_b64bd0EPNS0_10C_b64bd0_1E
// family 0x0b651e0 _ZN3per9at_b651e08C_b651e08f_b651e0Ev
// family 0x0b65240 _ZN3per9at_b652408C_b652408f_b65240Ev
// family 0x0b654a0 _ZN3per9at_b654a08C_b654a08f_b654a0Ev
// family 0x0b65730 _ZN3per9at_b657308C_b657308f_b65730Ev
// family 0x0b65760 _ZN3per9at_b657608C_b657608f_b65760Ev
// family 0x0b66700 _ZN3per9at_b667008C_b667008f_b66700Ev
// family 0x0b66950 _ZN3per9at_b669508C_b669508f_b66950Ev
// family 0x0b66960 _ZN3per9at_b669608C_b669608f_b66960Ev
// family 0x0b66a40 _ZN3per9at_b66a408C_b66a408f_b66a40Ev
// family 0x0b66a50 _ZN3per9at_b66a508C_b66a508f_b66a50Ev
// family 0x0b66b60 _ZN3per9at_b66b608C_b66b608f_b66b60Ev
// family 0x0b66f90 _ZN3per9at_b66f908C_b66f908f_b66f90Ev
// family 0x0b67340 _ZN3per9at_b673408C_b673408f_b67340Ev
// family 0x0b67370 _ZN3per9at_b673708C_b673708f_b67370Ev
// family 0x0b68ba0 _ZN3per9at_b68ba08f_b68ba0EPNS0_10C_b68ba0_1E
// family 0x0b69870 _ZN3per9at_b698708f_b69870EPNS0_10C_b69870_3E
// family 0x0b6a5a0 _ZN3per9at_b6a5a08C_b6a5a08f_b6a5a0Ev
// family 0x0b6b220 _ZN3per9at_b6b2208C_b6b2208f_b6b220Ev
// family 0x0b6b2f0 _ZN3per9at_b6b2f08C_b6b2f08f_b6b2f0Ev
// family 0x0b6bcc0 _ZN3per9at_b6bcc08C_b6bcc08f_b6bcc0EPNS0_10C_b6bcc0_6EPNS0_10C_b6bcc0_7E
// family 0x0b6c0d0 _ZN3per9at_b6c0d08f_b6c0d0EPNS0_10C_b6c0d0_0E
// family 0x0b6c190 _ZN3per9at_b6c1908f_b6c190Ev
// family 0x0b6c580 _ZN3per9at_b6c5808C_b6c5808f_b6c580Ev
// family 0x0b6cd00 _ZN3per9at_b6cd008C_b6cd008f_b6cd00Ev
// family 0x0b6cd20 _ZN3per9at_b6cd208C_b6cd208f_b6cd20Ev
// family 0x0b6cdf0 _ZN3per9at_b6cdf08C_b6cdf08f_b6cdf0Ev
// family 0x0b6ce40 _ZN3per9at_b6ce408C_b6ce408f_b6ce40Ev
// family 0x0b6ce60 _ZN3per9at_b6ce608C_b6ce608f_b6ce60Ev
// family 0x0b6cee0 _ZN3per9at_b6cee08C_b6cee08f_b6cee0Ev
// family 0x0b6f8f0 _ZN3per9at_b6f8f08C_b6f8f08f_b6f8f0Ev
// family 0x0b6fb30 _ZN3per9at_b6fb308f_b6fb30EPNS0_10C_b6fb30_3EPNS0_10C_b6fb30_4E
// family 0x0b6fe10 _ZN3per9at_b6fe108C_b6fe108f_b6fe10Ev
// family 0x0b6ffa0 _ZN3per9at_b6ffa08C_b6ffa08f_b6ffa0Ev
