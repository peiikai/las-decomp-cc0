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
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Finalize() noexcept; void Free(void*) noexcept; void* Allocate(unsigned long, unsigned long) noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT condition_variable { void notify_all() noexcept; };
struct IMPORT mutex { void lock(); void unlock() noexcept; };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_10c11a0 {
struct C_10c11a0;
struct C_10c11a0_1;
struct C_10c11a0_2;
struct C_10c11a0_3;
struct C_10c11a0_4;
struct C_10c11a0 {
    void* f_10c11a0(C_10c11a0_2* x1, C_10c11a0_3* x2, C_10c11a0_4* x3);
    float m0;
};
struct C_10c11a0_1 {
    void* m0;
    void* m8;
    unsigned m10;
    float m14;
    float m18;
};
struct C_10c11a0_2 {
    float m0;
};
struct C_10c11a0_3 {
    float m0;
};
struct C_10c11a0_4 {
    float m0;
};
extern nn::mem::StandardAllocator data_1ccf668;
void* C_10c11a0::f_10c11a0(C_10c11a0_2* x1, C_10c11a0_3* x2, C_10c11a0_4* x3) {
    C_10c11a0_1* x0_3 = (C_10c11a0_1*)data_1ccf668.Allocate(28, 16);
    float s0_1 = x3->m0;
    float s1_1 = x1->m0;
    float s2_1 = x2->m0;
    x0_3->m10 = 0;
    x0_3->m0 = nullptr;
    x0_3->m8 = nullptr;
    x0_3->m14 = s2_1;
    x0_3->m18 = s1_1;
    if (s0_1 == -1.0f) {
        s0_1 = m0 * 0.009999999776482582f;
        float s1_3 = s2_1 * 0.49000000953674316f - s1_1 * 0.49000000953674316f;
        if (!(s0_1 < s1_3)) {
            s0_1 = s1_3;
        }
    }
    *(float*)&x0_3->m10 = s0_1;
    float s0_3 = m0;
    *(float*)((char*)x0_3 + 4) = s0_3 + s0_3;
    return x0_3;
}
}

namespace at_10c1250 {
struct C_10c1250 {
    void f_10c1250();
    void* m0;
    void* m8;
};
extern char data_1c50c18;
extern nn::mem::StandardAllocator data_1ccf668;
LOCAL void C_10c1250::f_10c1250() {
    void* x1_1 = m8;
    m0 = &data_1c50c18;
    m8 = nullptr;
    if (x1_1) {
        data_1ccf668.Free(x1_1);
    }
}
}

namespace at_10c1280 {
struct C_10c1280 {
    void f_10c1280();
    void* m0;
    void* m8;
};
extern char data_1c50c18;
extern nn::mem::StandardAllocator data_1ccf668;
void C_10c1280::f_10c1280() {
    void* x1_1 = m8;
    m0 = &data_1c50c18;
    m8 = nullptr;
    if (x1_1) {
        data_1ccf668.Free(x1_1);
    }
    ::operator delete(this);
}
}

namespace at_10c12c0 {
struct C_10c12c0;
struct C_10c12c0_1;
struct C_10c12c0 {
    unsigned long f_10c12c0();
    char _0[0x8];
    C_10c12c0_1* m8;
};
struct C_10c12c0_1 {
    unsigned sub_10c1300();
};
unsigned long C_10c12c0::f_10c12c0() {
    return (unsigned long)(m8->sub_10c1300() & 1);
}
}

namespace at_10c1300 {
struct C_10c1300_0 {
    char _0[0x10];
    float m10;
    float m14;
    float m18;
};
unsigned sub_10c0f60(unsigned);
unsigned lib__ZN2nn4cstd5IsInfEf(float) noexcept __asm__("_ZN2nn4cstd5IsInfEf");
unsigned lib__ZN2nn4cstd5IsNanEf(float) noexcept __asm__("_ZN2nn4cstd5IsNanEf");
unsigned f_10c1300(C_10c1300_0* x0) {
    float s0_5;
    float s1_1;
    float s8_1;
    float s8_2;
    float s8_3;
    float s8_4;
    unsigned x0_10;
    if (!(sub_10c0f60((unsigned)(unsigned long)x0) >> 0 & 1)) {
        goto L10c1398;
    }
n1:;
    s8_1 = x0->m14;
    if (lib__ZN2nn4cstd5IsNanEf(s8_1) >> 0 & 1 || lib__ZN2nn4cstd5IsInfEf(s8_1) >> 0 & 1) {
        goto L10c1398;
    }
n3:;
    s8_2 = x0->m18;
    if (lib__ZN2nn4cstd5IsNanEf(s8_2) >> 0 & 1 || lib__ZN2nn4cstd5IsInfEf(s8_2) >> 0 & 1) {
        goto L10c1398;
    }
n5:;
    s0_5 = x0->m14;
    s1_1 = x0->m18;
    if (!(s0_5 >= s1_1)) {
        goto L10c1398;
    }
n6:;
    s8_3 = s0_5 - s1_1;
    if (lib__ZN2nn4cstd5IsNanEf(s8_3) >> 0 & 1 || lib__ZN2nn4cstd5IsInfEf(s8_3) >> 0 & 1) {
        goto L10c1398;
    }
n8:;
    s8_4 = x0->m10;
    if (!(lib__ZN2nn4cstd5IsNanEf(s8_4) >> 0 & 1) && !(lib__ZN2nn4cstd5IsInfEf(s8_4) >> 0 & 1)) {
        goto L10c13ac;
    }
L10c1398:;
    x0_10 = 0;
L10c139c:;
    return x0_10;
L10c13ac:;
    x0_10 = x0->m10 <= x0->m14 - x0->m18;
    goto L10c139c;
}
}

namespace at_10c13d0 {
struct C_10c13d0;
struct C_10c13d0_1;
struct C_10c13d0_2;
struct C_10c13d0_3;
struct C_10c13d0 {
    void* f_10c13d0(C_10c13d0_2* x1, C_10c13d0_3* x2);
    float m0;
};
struct C_10c13d0_1 {
    void* m0;
    void* m8;
    unsigned m10;
    float m14;
    float m18;
};
struct C_10c13d0_2 {
    float m0;
};
struct C_10c13d0_3 {
    float m0;
};
extern nn::mem::StandardAllocator data_1ccf668;
void* C_10c13d0::f_10c13d0(C_10c13d0_2* x1, C_10c13d0_3* x2) {
    C_10c13d0_1* x0_3 = (C_10c13d0_1*)data_1ccf668.Allocate(28, 16);
    float s0_1 = x2->m0;
    float s1_1 = m0;
    float s2_1 = x1->m0;
    x0_3->m10 = 0;
    x0_3->m0 = nullptr;
    x0_3->m8 = nullptr;
    x0_3->m14 = s2_1;
    x0_3->m18 = s1_1;
    if (s0_1 == -1.0f) {
        float s1_3 = (s2_1 - s1_1) * 0.49000000953674316f;
        s0_1 = 0.10000000149011612f;
        if (!(s1_3 > s0_1)) {
            s0_1 = s1_3;
        }
    }
    *(float*)&x0_3->m10 = s0_1;
    *(unsigned*)((char*)x0_3 + 4) = 1056964608;
    return x0_3;
}
}

namespace at_10c1470 {
struct C_10c1470;
struct C_10c1470_1;
struct C_10c1470 {
    void sub_10c0de0() noexcept;
    void f_10c1470() noexcept;
    void* m0;
    char _8[0x30];
    C_10c1470_1* m38;
};
struct C_10c1470_1 {
    virtual void v0();
};
extern char data_1c50c50;
void C_10c1470::f_10c1470() noexcept {
    C_10c1470_1* x0_1;
    m0 = &data_1c50c50;
    x0_1 = m38;
    auto cw_ = [&]() INLINE {
        sub_10c0de0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_1->v0();
        cw.on = false;
        m38 = nullptr;
    }
    sub_10c0de0();
}
}

namespace at_10c1520 {
struct C_10c1520 {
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
    virtual void v35(unsigned, unsigned);
    void f_10c1520() noexcept;
};
void C_10c1520::f_10c1520() noexcept {
    v35(2, 1);
}
}

namespace at_10c1550 {
struct C_10c1550;
struct C_10c1550_1;
struct C_10c1550 {
    void sub_10c0de0() noexcept;
    void f_10c1550() noexcept;
    void* m0;
    char _8[0x30];
    C_10c1550_1* m38;
};
struct C_10c1550_1 {
    virtual void v0();
};
extern char data_1c50c80;
void C_10c1550::f_10c1550() noexcept {
    C_10c1550_1* x0_1;
    m0 = &data_1c50c80;
    x0_1 = m38;
    auto cw_ = [&]() INLINE {
        sub_10c0de0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_1->v0();
        cw.on = false;
        m38 = nullptr;
    }
    sub_10c0de0();
}
}

namespace at_10c1600 {
struct C_10c1600 {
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
    virtual void v41(unsigned, unsigned);
    void f_10c1600() noexcept;
};
void C_10c1600::f_10c1600() noexcept {
    v41(1, 1);
}
}

namespace at_10c1630 {
struct C_10c1630 {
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
    virtual void v41(unsigned, unsigned);
    void f_10c1630() noexcept;
};
void C_10c1630::f_10c1630() noexcept {
    v41(2, 1);
}
}

namespace at_10c1660 {
struct C_10c1660 {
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
    virtual float v41(unsigned, unsigned);
    float f_10c1660() noexcept;
};
float C_10c1660::f_10c1660() noexcept {
    return v41(4, 1);
}
}

namespace at_10c1690 {
struct C_10c1690;
struct C_10c1690_1;
struct C_10c1690_2;
struct C_10c1690_3;
struct C_10c1690_4;
struct C_10c1690_5;
struct C_10c1690 {
    void f_10c1690(C_10c1690_2* x1);
    C_10c1690_3* m0;
};
struct C_10c1690_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool v5(void*);
};
struct C_10c1690_2 {
    C_10c1690_4* m0;
};
struct C_10c1690_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_10c1690_4 {
    char _0[0x18];
    C_10c1690_5* m18;
    char _20[0x439];
    unsigned char m459;
};
struct C_10c1690_5 {
    C_10c1690_1* m0;
};
extern char data_16d79c2;
void C_10c1690::f_10c1690(C_10c1690_2* x1) {
    C_10c1690_1* x20_1 = x1->m0->m18->m0;
    bool x0_2 = x20_1->v5(&data_16d79c2);
    if (x20_1 && x0_2) {
        m0->v6(x20_1);
        x1->m0->m459 = 1;
    }
}
}

namespace at_10c1710 {
struct C_10c1710;
struct C_10c1710_1;
struct C_10c1710_2;
struct C_10c1710_3;
struct C_10c1710_4;
struct C_10c1710_5;
struct C_10c1710 {
    void f_10c1710(C_10c1710_2* x1);
    C_10c1710_3* m0;
};
struct C_10c1710_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool v5(void*);
};
struct C_10c1710_2 {
    C_10c1710_4* m0;
};
struct C_10c1710_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_10c1710_4 {
    char _0[0x18];
    C_10c1710_5* m18;
    char _20[0x439];
    unsigned char m459;
};
struct C_10c1710_5 {
    C_10c1710_1* m0;
};
extern char data_16d79c2;
void C_10c1710::f_10c1710(C_10c1710_2* x1) {
    C_10c1710_1* x20_1 = x1->m0->m18->m0;
    bool x0_2 = x20_1->v5(&data_16d79c2);
    if (x20_1 && x0_2) {
        m0->v7(x20_1);
        x1->m0->m459 = 0;
    }
}
}

namespace at_10c1cd0 {
struct C_10c1cd0;
struct C_10c1cd0_1;
struct C_10c1cd0 {
    void f_10c1cd0() noexcept;
    void* m0;
    C_10c1cd0_1* m8;
};
struct C_10c1cd0_1 {
    virtual void v0();
};
extern char data_1c50cb0;
void C_10c1cd0::f_10c1cd0() noexcept {
    m0 = &data_1c50cb0;
    C_10c1cd0_1* x0_1 = m8;
    if (x0_1) {
        x0_1->v0();
        m8 = nullptr;
    }
}
}

namespace at_10c1d20 {
struct C_10c1d20;
struct C_10c1d20_1;
struct C_10c1d20 {
    void f_10c1d20() noexcept;
    void* m0;
    C_10c1d20_1* m8;
};
struct C_10c1d20_1 {
    virtual void v0();
};
extern char data_1c50cb0;
void C_10c1d20::f_10c1d20() noexcept {
    m0 = &data_1c50cb0;
    C_10c1d20_1* x0_1 = m8;
    if (x0_1) {
        x0_1->v0();
    }
    ::operator delete(this);
}
}

namespace at_10c1db0 {
struct C_10c1db0 {
    void f_10c1db0();
    char _0[0x8];
    nn::mem::StandardAllocator m8;
};
void C_10c1db0::f_10c1db0() {
    void* x1;
    m8.Allocate((unsigned long)x1, 16);
}
}

namespace at_10c1e00 {
struct C_10c1e00 {
    void sub_10c1d70();
    void f_10c1e00();
    void* m0;
    unsigned char m8;
};
extern char data_1c50cd0;
void C_10c1e00::f_10c1e00() {
    m0 = &data_1c50cd0;
    sub_10c1d70();
    if (m8 != 0) {
        (*(nn::mem::StandardAllocator*)((char*)this + 8)).Finalize();
        return;
    }
}
}

namespace at_10c24d0 {
struct C_10c24d0;
struct C_10c24d0_1;
struct C_10c24d0_2;
struct C_10c24d0_3;
struct C_10c24d0 {
    void sub_10c2540();
    void f_10c24d0();
    char _0[0x58];
    C_10c24d0_2* m58;
    unsigned long m60;
};
struct C_10c24d0_1 {
    C_10c24d0_3* m0;
};
struct C_10c24d0_2 {
    char _0[0x50];
    unsigned m50;
};
struct C_10c24d0_3 {
    void* m0;
};
void C_10c24d0::f_10c24d0() {
    sub_10c2540();
    unsigned long x21_1 = 0;
    while (x21_1 < (unsigned long)m58->m50) {
        unsigned long x8_3 = m60;
        C_10c24d0_1* x0_1 = (C_10c24d0_1*)((char*)x8_3 + x21_1 * 80);
        void* x8_5 = x0_1->m0->m0;
        ((void (*)(unsigned long))x8_5)((unsigned long)x0_1);
        x21_1 = x21_1 + 1;
    }
}
}

namespace at_10c2ff0 {
void sub_00b3cf0();
void sub_10c3070();
extern char data_1cac9e8;
extern char data_1ccf630;
unsigned long f_10c2ff0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_10c3070();
    if ((void*)x1 != (void*)&data_1ccf630) {
        sub_00b3cf0();
        x0_1 = (void*)x1 == (void*)&data_1cac9e8;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_10c3140 {
struct C_10c3140;
struct C_10c3140_1;
struct C_10c3140 {
    void f_10c3140();
    void* m0;
    char _8[0x18];
    C_10c3140_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_10c3140_1 {
    void sub_10c2dc0();
};
extern char data_1c50e90;
void C_10c3140::f_10c3140() {
    m0 = &data_1c50e90;
    m38.~recursive_mutex();
    m20->sub_10c2dc0();
    ::operator delete(this);
}
}

namespace at_10c43e0 {
struct C_10c43e0;
struct C_10c43e0_1;
struct C_10c43e0_2;
struct C_10c43e0_3;
struct C_10c43e0 {
    void f_10c43e0(C_10c43e0_3* x1, float s0);
    char _0[0x670];
    C_10c43e0_2* m670;
};
struct C_10c43e0_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
};
struct C_10c43e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*);
    void sub_13c993c(void*, unsigned, float);
};
struct C_10c43e0_3 {
    V4 m0;
};
extern char data_16e1e2e;
void C_10c43e0::f_10c43e0(C_10c43e0_3* x1, float s0) {
    C_10c43e0_1 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = 0;
    if (x1) {
        V4 q0_1 = x1->m0;
        *(double*)&fr0.m0 = vGetD(q0_1);
        *(float*)&fr0.m8 = vGet(q0_1, 2);
    }
    C_10c43e0_2* x19_1 = m670;
    if (!(x19_1->v5(&data_16e1e2e) >> 0 & 1)) {
        x19_1 = nullptr;
    }
    x19_1->sub_13c993c(&fr0, 0, vGet(vOne(s0), 0));
}
}

namespace at_10c4470 {
struct C_10c4470;
struct C_10c4470_1;
struct C_10c4470_2;
struct C_10c4470_3;
struct C_10c4470_4;
struct C_10c4470_5;
struct C_10c4470 {
    void f_10c4470(C_10c4470_4* x1, C_10c4470_5* x2);
    char _0[0x670];
    C_10c4470_3* m670;
};
struct C_10c4470_1 {
    double m0;
    float m8;
    char _c[0x4];
};
struct C_10c4470_2 {
    double m0;
    float m8;
    char _c[0x4];
};
struct C_10c4470_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*, void*);
    void sub_13c9980(void*, void*, unsigned, unsigned);
};
struct C_10c4470_4 {
    V4 m0;
};
struct C_10c4470_5 {
    V4 m0;
};
extern char data_16e1e2e;
void C_10c4470::f_10c4470(C_10c4470_4* x1, C_10c4470_5* x2) {
    C_10c4470_1 fr10;
    C_10c4470_2 fr0;
    C_10c4470_3* x19_1 = m670;
    if (!(x19_1->v5(&data_16e1e2e, x2) >> 0 & 1)) {
        x19_1 = nullptr;
    }
    V4 q0_1 = x1->m0;
    fr10.m0 = vGetD(q0_1);
    fr10.m8 = vGet(q0_1, 2);
    V4 q0_2 = x2->m0;
    fr0.m0 = vGetD(q0_2);
    fr0.m8 = vGet(q0_2, 2);
    x19_1->sub_13c9980(&fr10, &fr0, 1, 1);
}
}

namespace at_10c49d0 {
void sub_00b3cf0();
void sub_10c4b60();
extern char data_1cac9e8;
extern char data_1ccf640;
unsigned long f_10c49d0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_10c4b60();
    if ((void*)x1 != (void*)&data_1ccf640) {
        sub_00b3cf0();
        x0_1 = (void*)x1 == (void*)&data_1cac9e8;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_10c4bb0 {
struct C_10c4bb0;
struct C_10c4bb0_1;
struct C_10c4bb0 {
    void sub_10c4ca0(void*) noexcept;
    void f_10c4bb0(void* x1) noexcept;
};
struct C_10c4bb0_1 {
    void sub_10c4c30(void*);
    char _0[0x8];
    Owner* m8;
};
void C_10c4bb0::f_10c4bb0(void* x1) noexcept {
    C_10c4bb0_1 fr0;
    fr0.sub_10c4c30(((char*)x1 + 8));
    sub_10c4ca0(&fr0);
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_10c56d0 {
float f_10c56d0(unsigned p0, V4 q0) {
    float s1_1;
    float s1_2;
    float s1_3;
    float s2_1;
    float s2_2;
    switch ((unsigned long)p0) {
    case 0: goto L10c5758;
    case 1: goto L10c56f0;
    case 2: goto L10c5700;
    case 3: goto L10c5708;
    case 4: goto L10c5724;
    case 5: goto L10c5740;
    default: goto L10c56f8;
    }
L10c56f0:;
    return vGet(q0, 1);
L10c56f8:;
    return 1.0f;
L10c5700:;
    return vGet(q0, 2);
L10c5708:;
    s1_1 = vGet(q0, 1);
    s2_1 = vGet(q0, 2);
    if (!(s1_1 > s2_1)) {
        goto L10c575c;
    }
L10c5718:;
    return (s1_1 < vGet(q0, 0) ? vGet(q0, 0) : s1_1);
L10c5724:;
    s1_2 = vGet(q0, 1);
    s2_2 = vGet(q0, 2);
    s1_3 = (s1_2 < s2_2 ? s1_2 : s2_2);
    return (s1_3 > vGet(q0, 0) ? vGet(q0, 0) : s1_3);
L10c5740:;
    q0 = vOne((vSum2(q0) + vGet(q0, 2)) * 0.3333333432674408f);
L10c5758:;
    return vGet(q0, 0);
L10c575c:;
    s1_1 = s2_1;
    goto L10c5718;
}
}

namespace at_10c5780 {
struct C_10c5780;
struct C_10c5780_1;
struct C_10c5780 {
    void f_10c5780(void* x1, void* x2, void* x3, void* x4);
    char _0[0x30];
    C_10c5780_1* m30;
};
struct C_10c5780_1 {
    void sub_10c5790(void*, void*, void*, void*);
};
void C_10c5780::f_10c5780(void* x1, void* x2, void* x3, void* x4) {
    C_10c5780_1* x0_1 = m30;
    if (x0_1) {
        x0_1->sub_10c5790(x1, x2, x3, x4);
        return;
    }
}
}

namespace at_10c5800 {
struct C_10c5800;
struct C_10c5800_1;
struct C_10c5800 {
    void sub_10c5860();
    void f_10c5800();
    void* m0;
    Owner* m8;
};
struct C_10c5800_1 {
    void* m0;
    Owner* m8;
};
extern C_10c5800_1 data_1ccf6b0;
void C_10c5800::f_10c5800() {
    sub_10c5860();
    void* x9_1 = m0;
    Owner* x8_1 = m8;
    if (x8_1) {
        x8_1->__add_weak();
    }
    Owner* x0_1 = data_1ccf6b0.m8;
    data_1ccf6b0.m0 = x9_1;
    data_1ccf6b0.m8 = x8_1;
    if (!x0_1) {
        return;
    }
    x0_1->__release_weak();
}
}

namespace at_10c5860 {
struct C_10c5860;
struct C_10c5860_1;
struct C_10c5860 {
    void sub_10c5c00(void*);
    void f_10c5860();
};
struct C_10c5860_1 {
    void sub_10c58a0();
};
extern nn::mem::StandardAllocator data_1ccf668;
void C_10c5860::f_10c5860() {
    C_10c5860_1* x0_3 = (C_10c5860_1*)data_1ccf668.Allocate(128, 16);
    x0_3->sub_10c58a0();
    sub_10c5c00(x0_3);
}
}

namespace at_10c60c0 {
struct C_10c60c0;
struct C_10c60c0_1;
struct C_10c60c0 {
    void f_10c60c0();
    char _0[0x38];
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    void* m68;
    C_10c60c0_1* m70;
};
struct C_10c60c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_10c60c0::f_10c60c0() {
    Owner* x20_1 = m40;
    m38 = nullptr;
    m40 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m50;
    m48 = nullptr;
    m50 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m60;
    m58 = nullptr;
    m60 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    C_10c60c0_1* x20_4 = m70;
    m68 = nullptr;
    m70 = nullptr;
    if (!x20_4 || __atomic_fetch_sub((unsigned long*)((char*)x20_4 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_4->v2();
    ((Owner*)x20_4)->__release_weak();
}
}

namespace at_10c61e0 {
struct C_10c61e0;
struct C_10c61e0_1;
struct C_10c61e0_2;
struct C_10c61e0_3;
struct C_10c61e0_4;
struct C_10c61e0 {
    void f_10c61e0(void* x1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7);
    char _0[0x28];
    C_10c61e0_2* m28;
    C_10c61e0_3* m30;
    C_10c61e0_4* m38;
};
struct C_10c61e0_1 {
    void sub_13c25a4(void*, void*, void*, void*, void*, void*, void*, float, float, float, float, float, float, float, float);
};
struct C_10c61e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_10c61e0_3 {
    virtual void v0();
};
struct C_10c61e0_4 {
    virtual void v0();
};
void C_10c61e0::f_10c61e0(void* x1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7) {
    C_10c61e0_1* undef;
    undef->sub_13c25a4(undef, undef, undef, undef, x5, x6, x7, s0, s1, s2, s3, s4, s5, s6, s7);
    m30->v0();
    m28->v2();
    m38->v0();
}
}

namespace at_10c6310 {
struct C_10c6310;
struct C_10c6310_1;
struct C_10c6310 {
    void sub_10c6650(void*);
    void f_10c6310();
};
struct C_10c6310_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1c51058;
extern nn::mem::StandardAllocator data_1ccf668;
void C_10c6310::f_10c6310() {
    C_10c6310_1* x0_3 = (C_10c6310_1*)data_1ccf668.Allocate(64, 16);
    x0_3->m30 = nullptr;
    x0_3->m38 = nullptr;
    x0_3->m20 = nullptr;
    x0_3->m28 = nullptr;
    x0_3->m10 = nullptr;
    x0_3->m18 = nullptr;
    x0_3->m0 = &data_1c51058;
    x0_3->m8 = nullptr;
    sub_10c6650(x0_3);
}
}

namespace at_10c65a0 {
struct C_10c65a0;
struct C_10c65a0_1;
struct C_10c65a0 {
    void f_10c65a0();
    char _0[0x18];
    C_10c65a0_1* m18;
};
struct C_10c65a0_1 {
    virtual void v0();
};
extern nn::mem::StandardAllocator data_1ccf668;
LOCAL void C_10c65a0::f_10c65a0() {
    C_10c65a0_1* x19_1 = m18;
    x19_1->v0();
    data_1ccf668.Free(x19_1);
}
}

namespace at_10c65f0 {
struct C_10c65f0_0 {
    void sub_124e970();
    void sub_124e990();
    void sub_124e9b0();
    void sub_124e9c0();
};
C_10c65f0_0* sub_124e960(unsigned, void*, void*, unsigned, void*);
void* f_10c65f0(void* x0, void* x1) {
    C_10c65f0_0* x0_2 = sub_124e960(50593792, x0, x1, 0, nullptr);
    if (x0_2) {
        x0_2->sub_124e970();
        x0_2->sub_124e990();
        x0_2->sub_124e9b0();
        x0_2->sub_124e9c0();
    }
    return x0_2;
}
}

namespace at_10c6810 {
struct C_10c6810;
struct C_10c6810_1;
struct C_10c6810 {
    void f_10c6810(void* x1, void* x2, void* x3, void* x4);
    char _0[0x8];
    C_10c6810_1* m8;
};
struct C_10c6810_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*, void*, void*, void*);
};
void C_10c6810::f_10c6810(void* x1, void* x2, void* x3, void* x4) {
    m8->v2(x1, x2, x3, x4);
}
}

namespace at_10c6850 {
struct C_10c6850;
struct C_10c6850_1;
struct C_10c6850 {
    void f_10c6850(void* x1);
    char _0[0x8];
    C_10c6850_1* m8;
};
struct C_10c6850_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_10c6850::f_10c6850(void* x1) {
    m8->v3(x1);
}
}

namespace at_10c6950 {
struct C_10c6950;
struct C_10c6950_1;
struct C_10c6950_2;
struct C_10c6950 {
    void sub_10c69b0(void*);
    void f_10c6950(void* x1, C_10c6950_2* x2);
};
struct C_10c6950_1 {
    void sub_10c9d60(void*, unsigned);
};
struct C_10c6950_2 {
    unsigned m0;
};
extern nn::mem::StandardAllocator data_1ccf668;
void C_10c6950::f_10c6950(void* x1, C_10c6950_2* x2) {
    C_10c6950_1* x0_3 = (C_10c6950_1*)data_1ccf668.Allocate(736, 16);
    x0_3->sub_10c9d60(x1, x2->m0);
    sub_10c69b0(x0_3);
}
}

namespace at_10c6b80 {
struct C_10c6b80_0;
struct C_10c6b80_1;
struct C_10c6b80_0 {
    char _0[0x38];
    void* m38;
    C_10c6b80_1* m40;
};
struct C_10c6b80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(unsigned);
};
void f_10c6b80(unsigned long x0, unsigned p1) {
    unsigned long x1 = p1;
    C_10c6b80_0* x8_1 = (C_10c6b80_0*)(x0 + ((unsigned long)(unsigned)x1 << 4));
    C_10c6b80_1* x19_1 = x8_1->m40;
    x8_1->m38 = nullptr;
    x8_1->m40 = nullptr;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2((unsigned)x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_10c8cf0 {
struct C_10c8cf0;
struct C_10c8cf0_1;
struct C_10c8cf0_2;
struct C_10c8cf0_3;
struct C_10c8cf0_4;
struct C_10c8cf0_5;
struct C_10c8cf0_6;
struct C_10c8cf0 {
    void sub_10c64b0(void*);
    void f_10c8cf0(C_10c8cf0_4* x1, C_10c8cf0_5* x2);
    C_10c8cf0_6* m0;
    Owner* m8;
};
struct C_10c8cf0_1 {
    virtual void v0();
};
struct C_10c8cf0_2 {
    char _0[0x10];
    void* m10;
};
struct C_10c8cf0_3 {
    C_10c8cf0_1* m0;
};
struct C_10c8cf0_4 {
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
    virtual C_10c8cf0_1* v33(void*, void*, float, float, float);
};
struct C_10c8cf0_5 {
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
};
struct C_10c8cf0_6 {
    char _0[0x8];
    C_10c8cf0_2* m8;
};
void C_10c8cf0::f_10c8cf0(C_10c8cf0_4* x1, C_10c8cf0_5* x2) {
    float s0_1;
    float s1_1;
    float s2_1;
    C_10c8cf0_1* x0_2;
    void* x21_1;
    C_10c8cf0_2* x8_4;
    C_10c8cf0_3 frh;
    s0_1 = x2->m0;
    s1_1 = x2->m4;
    s2_1 = x2->m8;
    x21_1 = x2->m10;
    x0_2 = x1->v33(x1, x2, s0_1, s1_1, s2_1);
    frh.m0 = x0_2;
    sub_10c64b0(&frh);
    if (x21_1) {
        x8_4 = m0->m8;
        if (x8_4) {
            x8_4->m10 = x21_1;
        }
    }
    {
    auto c3_ = [&]() INLINE {
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_2->v0();
    c3.on = false;
    }
}
}

namespace at_10c9810 {
struct C_10c9810;
struct C_10c9810_1;
struct C_10c9810_2;
struct C_10c9810 {
    void sub_10c9870(void*);
    void f_10c9810(C_10c9810_2* x1);
};
struct C_10c9810_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_10c9810_2 {
    void* m0;
};
extern char data_1c50c80;
extern nn::mem::StandardAllocator data_1ccf668;
void C_10c9810::f_10c9810(C_10c9810_2* x1) {
    C_10c9810_1* x0_3 = (C_10c9810_1*)data_1ccf668.Allocate(64, 16);
    void* x8_1 = x1->m0;
    x0_3->m20 = nullptr;
    x0_3->m28 = nullptr;
    x0_3->m10 = nullptr;
    x0_3->m18 = nullptr;
    x0_3->m0 = &data_1c50c80;
    x0_3->m8 = nullptr;
    x0_3->m30 = nullptr;
    x0_3->m38 = x8_1;
    sub_10c9870(x0_3);
}
}

namespace at_10c9a00 {
struct C_10c9a00;
struct C_10c9a00_1;
struct C_10c9a00_2;
struct C_10c9a00 {
    void sub_10c9a60(void*);
    void f_10c9a00(C_10c9a00_2* x1);
};
struct C_10c9a00_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_10c9a00_2 {
    void* m0;
};
extern char data_1c50c50;
extern nn::mem::StandardAllocator data_1ccf668;
void C_10c9a00::f_10c9a00(C_10c9a00_2* x1) {
    C_10c9a00_1* x0_3 = (C_10c9a00_1*)data_1ccf668.Allocate(64, 16);
    void* x8_1 = x1->m0;
    x0_3->m20 = nullptr;
    x0_3->m28 = nullptr;
    x0_3->m10 = nullptr;
    x0_3->m18 = nullptr;
    x0_3->m0 = &data_1c50c50;
    x0_3->m8 = nullptr;
    x0_3->m30 = nullptr;
    x0_3->m38 = x8_1;
    sub_10c9a60(x0_3);
}
}

namespace at_10ca3c0 {
struct C_10ca3c0_0 {
    void sub_10ca560();
};
extern nn::mem::StandardAllocator data_1ccf668;
void* f_10ca3c0() {
    C_10ca3c0_0* x0_3 = (C_10ca3c0_0*)data_1ccf668.Allocate(216, 16);
    x0_3->sub_10ca560();
    return x0_3;
}
}

namespace at_10ca400 {
struct C_10ca400_0;
struct C_10ca400_1;
struct C_10ca400_0 {
    C_10ca400_0() {}
    C_10ca400_0(const C_10ca400_0&);
    unsigned short m0;
};
struct C_10ca400_1 {
    unsigned short m0;
};
C_10ca400_0 f_10ca400(void* x0, void* x1, void* x2, void* x3, void* x4, void* x5, C_10ca400_1* x6) {
    C_10ca400_0 result;
    x6->m0 = 1557;
    result.m0 = 0;
    return result;
}
}

namespace at_10ca410 {
struct C_10ca410;
struct C_10ca410_1;
struct C_10ca410 {
    void f_10ca410();
    C_10ca410_1* m0;
    C_10ca410_1* m8;
};
struct C_10ca410_1 {
    void sub_10ca4e0();
    char _0[0x20];
};
void C_10ca410::f_10ca410() {
    C_10ca410_1* x21_1 = m0;
    if (x21_1) {
        C_10ca410_1* x20_1 = m8;
        while (x20_1 != x21_1) {
            x20_1 = x20_1 - 1;
            x20_1->sub_10ca4e0();
        }
        C_10ca410_1* x0_2 = m0;
        m8 = x21_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_10ca560 {
struct C_10ca560_1;
struct C_10ca560;
struct C_10ca560_1 {
};
struct C_10ca560 {
    void f_10ca560();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_10ca560_1 m40;
    char _41[0x8f];
    void* md0;
};
void* lib__ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE(void*, void*, unsigned, unsigned, unsigned, void*) __asm__("_ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE");
void* lib__ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib(unsigned, unsigned, unsigned, unsigned) __asm__("_ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib");
extern char data_1c512b8;
extern nn::mem::StandardAllocator data_1ccf668;
void C_10ca560::f_10ca560() {
    m0 = &data_1c512b8;
    m8 = nullptr;
    m30 = nullptr;
    m38 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    void* x20_1 = lib__ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib(80, 1024, 16, 0);
    void* x0_5 = data_1ccf668.Allocate((unsigned long)x20_1, 128);
    void* x1_3 = m8;
    m8 = x0_5;
    if (x1_3) {
        data_1ccf668.Free(x1_3);
        x0_5 = m8;
    }
    md0 = lib__ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE(x0_5, x20_1, 80, 4, 16, &m40);
}
}

namespace at_10ccb30 {
void sub_00b3cf0();
void sub_10cce80();
extern char data_1cac9e8;
extern char data_1ccf6e0;
unsigned long f_10ccb30(void* x0, void* x1) {
    unsigned long x0_1;
    sub_10cce80();
    if ((void*)x1 != (void*)&data_1ccf6e0) {
        sub_00b3cf0();
        x0_1 = (void*)x1 == (void*)&data_1cac9e8;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_10cce40 {
struct C_10cce40;
struct C_10cce40_1;
struct C_10cce40 {
    void f_10cce40();
    C_10cce40_1* m0;
};
struct C_10cce40_1 {
    void sub_10ccaa0();
};
extern nn::mem::StandardAllocator data_1ccf668;
void C_10cce40::f_10cce40() {
    C_10cce40_1* x0_1 = m0;
    if (x0_1) {
        x0_1->sub_10ccaa0();
        data_1ccf668.Free(m0);
        m0 = nullptr;
    }
}
}

namespace at_10cced0 {
struct C_10cced0 {
    void f_10cced0();
    void* m0;
    char _8[0x8];
    void* m10;
};
extern char data_1c51358;
void C_10cced0::f_10cced0() {
    m0 = &data_1c51358;
    m10 = nullptr;
}
}

namespace at_10ccf00 {
struct C_10ccf00;
struct C_10ccf00_1;
struct C_10ccf00 {
    void f_10ccf00();
    char _0[0x10];
    C_10ccf00_1* m10;
};
struct C_10ccf00_1 {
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
    virtual void v21(void*);
};
void C_10ccf00::f_10ccf00() {
    m10->v21(this);
}
}

namespace at_10ccf20 {
struct C_10ccf20;
struct C_10ccf20_1;
struct C_10ccf20 {
    void f_10ccf20();
    char _0[0x10];
    C_10ccf20_1* m10;
};
struct C_10ccf20_1 {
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
    virtual void v20(void*);
};
void C_10ccf20::f_10ccf20() {
    m10->v20(this);
}
}

namespace at_10ccf50 {
struct C_10ccf50;
struct C_10ccf50_1;
struct C_10ccf50 {
    void f_10ccf50();
    char _0[0x18];
    C_10ccf50_1* m18;
};
struct C_10ccf50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_10ccf50::f_10ccf50() {
    C_10ccf50_1* x0_1 = m18;
    if (x0_1) {
        x0_1->v5();
        return;
    }
}
}

namespace at_10ccf80 {
struct C_10ccf80;
struct C_10ccf80_1;
struct C_10ccf80_2;
struct C_10ccf80_3;
struct C_10ccf80 {
    void f_10ccf80();
    char _0[0x28];
    C_10ccf80_1* m28;
};
struct C_10ccf80_1 {
    char _0[0xb0];
    C_10ccf80_2* mb0;
    char _b8[0x120];
    unsigned char m1d8;
    char _1d9[0x7];
    std::__1::mutex m1e0;
    char _1e1[0x1f];
    std::__1::condition_variable m200;
    char _201[0x7];
    unsigned char m208;
};
struct C_10ccf80_2 {
    C_10ccf80_3* m0;
};
struct C_10ccf80_3 {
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
    virtual void v62(unsigned, void*);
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
    virtual void v89(unsigned, unsigned);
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
    virtual void v103(void*, unsigned);
    virtual void v104();
};
void C_10ccf80::f_10ccf80() {
    std::__1::mutex* x19_1;
    C_10ccf80_1* x8_10;
    x19_1 = &m28->m1e0;
    x19_1->lock();
    auto cw_ = [&]() INLINE {
        x19_1->unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m28->mb0->m0->v103(nullptr, 0);
    cw.on = false;
    cw.on = true;
    m28->mb0->m0->v62(1, nullptr);
    cw.on = false;
    x8_10 = m28;
    if (x8_10->m208 != 0) {
        cw.on = true;
        x8_10->mb0->m0->v89(1, 1);
        cw.on = false;
        x8_10 = m28;
    }
    cw.on = true;
    x8_10->mb0->m0->v104();
    cw.on = false;
    __atomic_store_n(&m28->m1d8, 1, __ATOMIC_RELEASE);
    m28->m200.notify_all();
    x19_1->unlock();
}
}

namespace at_10cd880 {
struct C_10cd880;
struct C_10cd880_1;
struct C_10cd880 {
    void f_10cd880();
    void* m0;
    C_10cd880_1* m8;
    C_10cd880_1* m10;
};
struct C_10cd880_1 {
    char _0[0x8];
    Owner* m8;
};
void C_10cd880::f_10cd880() {
    C_10cd880_1* x9_1;
    C_10cd880_1* x20_1 = m8;
    C_10cd880_1* x8_1 = m10;
    if ((void*)x8_1 != (void*)x20_1) {
        do {
            x9_1 = x8_1 - 1;
            m10 = x9_1;
            Owner* x0_1 = x8_1[-1].m8;
            if (x0_1) {
                x0_1->__release_weak();
                x9_1 = m10;
            }
            x8_1 = x9_1;
        } while ((void*)x9_1 != (void*)x20_1);
    }
    void* x0_2 = m0;
    if (x0_2) {
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_10ce4f0 {
void sub_0e40a00();
extern char data_1cc1b10;
unsigned long f_10ce4f0(void* x0, void* x1) {
    sub_0e40a00();
    return (unsigned long)((void*)x1 == (void*)&data_1cc1b10);
}
}

namespace at_10cf1a0 {
struct C_10cf1a0;
struct C_10cf1a0_1;
struct C_10cf1a0_2;
struct C_10cf1a0_3;
struct C_10cf1a0 {
    void f_10cf1a0(C_10cf1a0_3* x1);
    void* m0;
    Owner* m8;
};
struct C_10cf1a0_1 {
    void sub_10cf220();
};
struct C_10cf1a0_2 {
    char _0[0x28];
    void* m28;
    Owner* m30;
};
struct C_10cf1a0_3 {
    char _0[0x8];
    C_10cf1a0_2* m8;
    Owner* m10;
};
LOCAL void C_10cf1a0::f_10cf1a0(C_10cf1a0_3* x1) {
    Owner* x0_1;
    Owner* x0_3;
    C_10cf1a0_1* x20_1;
    C_10cf1a0_2* x21_2;
    void* x8_1;
    x0_1 = x1->m10;
    if (!x0_1) {
        goto lock1z;
    }
n1:;
    x20_1 = (C_10cf1a0_1*)x0_1->lock();
    goto lock1y;
lock1z:;
    x20_1 = nullptr;
lock1y:;
    if (!x20_1) {
        goto lock1o;
    }
lock1g:;
    x21_2 = x1->m8;
    goto n2;
lock1o:;
    x21_2 = nullptr;
n2:;
    if (!x21_2) {
        goto L10cf208;
    }
n3:;
    x0_3 = x21_2->m30;
    if (!x0_3) {
        goto L10cf210;
    }
n4:;
    x0_3 = x0_3->lock();
    if (!x0_3) {
        goto L10cf210;
    }
n5:;
    x8_1 = x21_2->m28;
L10cf1e8:;
    m0 = x8_1;
    m8 = x0_3;
L10cf1ec:;
    x20_1->sub_10cf220();
    return;
    x20_1 = nullptr;
L10cf208:;
    m0 = nullptr;
    m8 = nullptr;
    goto L10cf1ec;
L10cf210:;
    x8_1 = nullptr;
    goto L10cf1e8;
}
}

namespace at_10cf3a0 {
struct C_10cf3a0;
struct C_10cf3a0_1;
struct C_10cf3a0_2;
struct C_10cf3a0 {
    void f_10cf3a0(void* x1);
    void* m0;
    Owner* m8;
};
struct C_10cf3a0_1 {
    char _0[0x28];
    void* m28;
    Owner* m30;
};
struct C_10cf3a0_2 {
    void sub_10cf1a0(void*);
    C_10cf3a0_1* m0;
    Owner* m8;
};
void C_10cf3a0::f_10cf3a0(void* x1) {
    Owner* x0_2;
    Owner* x19_2;
    C_10cf3a0_1* x20_1;
    void* x8_1;
    C_10cf3a0_2 fr0;
    fr0.sub_10cf1a0(x1);
    x20_1 = fr0.m0;
    if (x20_1) {
        x0_2 = x20_1->m30;
        if (x0_2) {
            x0_2 = x0_2->lock();
            if (x0_2) {
                x8_1 = x20_1->m28;
            } else {
L10cf438:;
                x8_1 = nullptr;
            }
        } else {
            goto L10cf438;
        }
        m0 = x8_1;
        m8 = x0_2;
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_10cf9e0 {
struct C_10cf9e0;
struct C_10cf9e0_1;
struct C_10cf9e0_2;
struct C_10cf9e0_3;
struct C_10cf9e0_4;
struct C_10cf9e0 {
    void sub_0fb9120(void*);
    void f_10cf9e0();
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    C_10cf9e0_1* m80;
    C_10cf9e0_1* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_10cf9e0_1 {
    C_10cf9e0_2* m0;
};
struct C_10cf9e0_2 {
    C_10cf9e0_3* m0;
    C_10cf9e0_3* m8;
};
struct C_10cf9e0_3 {
    C_10cf9e0_4* m0;
};
struct C_10cf9e0_4 {
    void* m0;
};
extern char data_1c51518;
extern char data_1c51600;
void C_10cf9e0::f_10cf9e0() {
    C_10cf9e0_1* x20_1 = m80;
    C_10cf9e0_1* x23_1 = m88;
    m0 = &data_1c51600;
    m98 = ((char*)&data_1c51600 + 136);
    ma0 = ((char*)&data_1c51600 + 208);
    if (x20_1 != x23_1) {
        do {
            C_10cf9e0_2* x21_1 = x20_1->m0;
            if (x21_1) {
                C_10cf9e0_3* x22_1 = x21_1->m0;
                C_10cf9e0_3* x24_1 = x21_1->m8;
                if (x22_1 != x24_1) {
                    do {
                        C_10cf9e0_4* x0_1 = x22_1->m0;
                        x0_1->m0 = nullptr;
                        if (x0_1) {
                            ::operator delete(x0_1);
                        }
                        x22_1 = x22_1 + 1;
                    } while (x24_1 != x22_1);
                    x22_1 = x21_1->m0;
                }
                x21_1->m8 = x22_1;
                if (x22_1) {
                    x21_1->m8 = x22_1;
                    ::operator delete(x22_1);
                }
                ::operator delete(x21_1);
            }
            x20_1 = x20_1 + 1;
        } while (x20_1 != x23_1);
        x20_1 = m80;
    }
    m88 = x20_1;
    if (x20_1) {
        m88 = x20_1;
        ::operator delete(x20_1);
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(&data_1c51518);
}
}

namespace at_10cffa0 {
struct C_10cffa0_1;
struct C_10cffa0;
struct C_10cffa0_1 {
};
struct C_10cffa0 {
    void f_10cffa0();
    char _0[0x48];
    C_10cffa0_1 m48;
    char _49[0x147];
    void* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
    void* m1b0;
    void* m1b8;
    void* m1c0;
    void* m1c8;
    void* m1d0;
    void* m1d8;
};
void lib__ZN2nn3mem17StandardAllocatorC1Ev(void*) __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_1c51a30;
void C_10cffa0::f_10cffa0() {
    lib__ZN2nn3mem17StandardAllocatorC1Ev(this);
    void* x0_1 = &m48;
    void* x20_1 = &m190;
    (unsigned long)__builtin_memset(x0_1, 0, 328);
    void* x8_1 = &m1a8;
    m1a0 = nullptr;
    m1a8 = x8_1;
    m1b0 = x8_1;
    m1b8 = nullptr;
    void* x8_2 = &m1c0;
    m190 = x20_1;
    m198 = x20_1;
    m1c0 = x8_2;
    m1c8 = x8_2;
    m1d0 = nullptr;
    m1d8 = &data_1c51a30;
}
}

}
// family 0x10c11a0 _ZN3per10at_10c11a09C_10c11a09f_10c11a0EPNS0_11C_10c11a0_2EPNS0_11C_10c11a0_3EPNS0_11C_10c11a0_4E
// family 0x10c1250 _ZN3per10at_10c12509C_10c12509f_10c1250Ev
// family 0x10c1280 _ZN3per10at_10c12809C_10c12809f_10c1280Ev
// family 0x10c12c0 _ZN3per10at_10c12c09C_10c12c09f_10c12c0Ev
// family 0x10c1300 _ZN3per10at_10c13009f_10c1300EPNS0_11C_10c1300_0E
// family 0x10c13d0 _ZN3per10at_10c13d09C_10c13d09f_10c13d0EPNS0_11C_10c13d0_2EPNS0_11C_10c13d0_3E
// family 0x10c1470 _ZN3per10at_10c14709C_10c14709f_10c1470Ev
// family 0x10c1520 _ZN3per10at_10c15209C_10c15209f_10c1520Ev
// family 0x10c1550 _ZN3per10at_10c15509C_10c15509f_10c1550Ev
// family 0x10c1600 _ZN3per10at_10c16009C_10c16009f_10c1600Ev
// family 0x10c1630 _ZN3per10at_10c16309C_10c16309f_10c1630Ev
// family 0x10c1660 _ZN3per10at_10c16609C_10c16609f_10c1660Ev
// family 0x10c1690 _ZN3per10at_10c16909C_10c16909f_10c1690EPNS0_11C_10c1690_2E
// family 0x10c1710 _ZN3per10at_10c17109C_10c17109f_10c1710EPNS0_11C_10c1710_2E
// family 0x10c1cd0 _ZN3per10at_10c1cd09C_10c1cd09f_10c1cd0Ev
// family 0x10c1d20 _ZN3per10at_10c1d209C_10c1d209f_10c1d20Ev
// family 0x10c1db0 _ZN3per10at_10c1db09C_10c1db09f_10c1db0Ev
// family 0x10c1e00 _ZN3per10at_10c1e009C_10c1e009f_10c1e00Ev
// family 0x10c24d0 _ZN3per10at_10c24d09C_10c24d09f_10c24d0Ev
// family 0x10c2ff0 _ZN3per10at_10c2ff09f_10c2ff0EPvS1_
// family 0x10c3140 _ZN3per10at_10c31409C_10c31409f_10c3140Ev
// family 0x10c43e0 _ZN3per10at_10c43e09C_10c43e09f_10c43e0EPNS0_11C_10c43e0_3Ef
// family 0x10c4470 _ZN3per10at_10c44709C_10c44709f_10c4470EPNS0_11C_10c4470_4EPNS0_11C_10c4470_5E
// family 0x10c49d0 _ZN3per10at_10c49d09f_10c49d0EPvS1_
// family 0x10c4bb0 _ZN3per10at_10c4bb09C_10c4bb09f_10c4bb0EPv
// family 0x10c56d0 _ZN3per10at_10c56d09f_10c56d0EjDv4_f
// family 0x10c5780 _ZN3per10at_10c57809C_10c57809f_10c5780EPvS2_S2_S2_
// family 0x10c5800 _ZN3per10at_10c58009C_10c58009f_10c5800Ev
// family 0x10c5860 _ZN3per10at_10c58609C_10c58609f_10c5860Ev
// family 0x10c60c0 _ZN3per10at_10c60c09C_10c60c09f_10c60c0Ev
// family 0x10c61e0 _ZN3per10at_10c61e09C_10c61e09f_10c61e0EPvS2_S2_S2_S2_S2_S2_ffffffff
// family 0x10c6310 _ZN3per10at_10c63109C_10c63109f_10c6310Ev
// family 0x10c65a0 _ZN3per10at_10c65a09C_10c65a09f_10c65a0Ev
// family 0x10c65f0 _ZN3per10at_10c65f09f_10c65f0EPvS1_
// family 0x10c6810 _ZN3per10at_10c68109C_10c68109f_10c6810EPvS2_S2_S2_
// family 0x10c6850 _ZN3per10at_10c68509C_10c68509f_10c6850EPv
// family 0x10c6950 _ZN3per10at_10c69509C_10c69509f_10c6950EPvPNS0_11C_10c6950_2E
// family 0x10c6b80 _ZN3per10at_10c6b809f_10c6b80Emj
// family 0x10c8cf0 _ZN3per10at_10c8cf09C_10c8cf09f_10c8cf0EPNS0_11C_10c8cf0_4EPNS0_11C_10c8cf0_5E
// family 0x10c9810 _ZN3per10at_10c98109C_10c98109f_10c9810EPNS0_11C_10c9810_2E
// family 0x10c9a00 _ZN3per10at_10c9a009C_10c9a009f_10c9a00EPNS0_11C_10c9a00_2E
// family 0x10ca3c0 _ZN3per10at_10ca3c09f_10ca3c0Ev
// family 0x10ca400 _ZN3per10at_10ca4009f_10ca400EPvS1_S1_S1_S1_S1_PNS0_11C_10ca400_1E
// family 0x10ca410 _ZN3per10at_10ca4109C_10ca4109f_10ca410Ev
// family 0x10ca560 _ZN3per10at_10ca5609C_10ca5609f_10ca560Ev
// family 0x10ccb30 _ZN3per10at_10ccb309f_10ccb30EPvS1_
// family 0x10cce40 _ZN3per10at_10cce409C_10cce409f_10cce40Ev
// family 0x10cced0 _ZN3per10at_10cced09C_10cced09f_10cced0Ev
// family 0x10ccf00 _ZN3per10at_10ccf009C_10ccf009f_10ccf00Ev
// family 0x10ccf20 _ZN3per10at_10ccf209C_10ccf209f_10ccf20Ev
// family 0x10ccf50 _ZN3per10at_10ccf509C_10ccf509f_10ccf50Ev
// family 0x10ccf80 _ZN3per10at_10ccf809C_10ccf809f_10ccf80Ev
// family 0x10cd880 _ZN3per10at_10cd8809C_10cd8809f_10cd880Ev
// family 0x10ce4f0 _ZN3per10at_10ce4f09f_10ce4f0EPvS1_
// family 0x10cf1a0 _ZN3per10at_10cf1a09C_10cf1a09f_10cf1a0EPNS0_11C_10cf1a0_3E
// family 0x10cf3a0 _ZN3per10at_10cf3a09C_10cf3a09f_10cf3a0EPv
// family 0x10cf9e0 _ZN3per10at_10cf9e09C_10cf9e09f_10cf9e0Ev
// family 0x10cffa0 _ZN3per10at_10cffa09C_10cffa09f_10cffa0Ev
