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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_974a50 {
struct C_974a50;
struct C_974a50_1;
struct C_974a50_2;
struct C_974a50_3;
struct C_974a50_4;
struct C_974a50_5;
struct C_974a50 {
    void sub_001de40() noexcept;
    void f_974a50() noexcept;
    char _0[0xff0];
    unsigned mff0;
    char _ff4[0x4];
    void* mff8;
    Owner* m1000;
    void* m1008;
    Owner* m1010;
    void* m1018;
    Owner* m1020;
    void* m1028;
    Owner* m1030;
    void* m1038;
    Owner* m1040;
    void* m1048;
    Owner* m1050;
    void* m1058;
    Owner* m1060;
    void* m1068;
    Owner* m1070;
    void* m1078;
    Owner* m1080;
    void* m1088;
    Owner* m1090;
    void* m1098;
    Owner* m10a0;
    void* m10a8;
    Owner* m10b0;
    void* m10b8;
    Owner* m10c0;
    void* m10c8;
    Owner* m10d0;
    void* m10d8;
    Owner* m10e0;
    void* m10e8;
    Owner* m10f0;
    void* m10f8;
    Owner* m1100;
    char _1108[0x34];
    unsigned char m113c;
};
struct C_974a50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_974a50_2 {
    char _0[0x278];
    C_974a50_1* m278;
};
struct C_974a50_3 {
    void sub_001b730(void*);
    C_974a50_2* m0;
    Owner* m8;
};
struct C_974a50_4 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_974a50_5 {
    unsigned long m0;
};
void sub_0007370();
void sub_001bcf0();
extern __attribute__((aligned(8))) C_974a50_5 data_1cb8228;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_974a50::f_974a50() noexcept {
    C_974a50_1* x0_2;
    unsigned x1_2;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_13;
    Owner* x20_14;
    Owner* x20_15;
    Owner* x20_16;
    Owner* x20_17;
    Owner* x20_18;
    Owner* x20_19;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    C_974a50_2* x8_5;
    C_974a50_3 fr10;
    if (m113c != 0) {
        data_1cb8228.m0 = data_1cb8228.m0 - 1;
    }
    if (mff0 != 0) {
        fr10.sub_001b730(((C_974a50_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
        x8_5 = fr10.m0;
        if (x8_5) {
            x0_2 = x8_5->m278;
            x1_2 = mff0;
            auto cw_ = [&]() INLINE {
                Owner* x20_20e = fr10.m8;
                if (x20_20e) {
                    x20_20e->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->v5(x1_2);
            cw.on = false;
        }
        mff0 = 0;
        x20_2 = fr10.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    x20_3 = m1000;
    mff8 = nullptr;
    m1000 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = m1010;
    m1008 = nullptr;
    m1010 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x20_5 = m1020;
    m1018 = nullptr;
    m1020 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = m1030;
    m1028 = nullptr;
    m1030 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    x20_7 = m1040;
    m1038 = nullptr;
    m1040 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = m1050;
    m1048 = nullptr;
    m1050 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    x20_9 = m1060;
    m1058 = nullptr;
    m1060 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = m1070;
    m1068 = nullptr;
    m1070 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    x20_11 = m1080;
    m1078 = nullptr;
    m1080 = nullptr;
    if (x20_11) {
        x20_11->__release_shared();
    }
    x20_12 = m1090;
    m1088 = nullptr;
    m1090 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    x20_13 = m10a0;
    m1098 = nullptr;
    m10a0 = nullptr;
    if (x20_13) {
        x20_13->__release_shared();
    }
    x20_14 = m10b0;
    m10a8 = nullptr;
    m10b0 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    x20_15 = m10c0;
    m10b8 = nullptr;
    m10c0 = nullptr;
    if (x20_15) {
        x20_15->__release_shared();
    }
    x20_16 = m10d0;
    m10c8 = nullptr;
    m10d0 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    x20_17 = m10e0;
    m10d8 = nullptr;
    m10e0 = nullptr;
    if (x20_17) {
        x20_17->__release_shared();
    }
    x20_18 = m10f0;
    m10e8 = nullptr;
    m10f0 = nullptr;
    if (x20_18) {
        x20_18->__release_shared();
    }
    x20_19 = m1100;
    m10f8 = nullptr;
    m1100 = nullptr;
    if (x20_19) {
        x20_19->__release_shared();
    }
    sub_001de40();
}
}

namespace at_975430 {
struct C_975430 {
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
    void f_975430();
    char _8[0x1134];
    unsigned char m113c;
};
void C_975430::f_975430() {
    if (m113c == 0) {
        return;
    }
    v24();
}
}

namespace at_975450 {
struct C_975450 {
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
    void f_975450();
    char _8[0x1134];
    unsigned char m113c;
};
void C_975450::f_975450() {
    if (m113c == 0) {
        return;
    }
    v25();
}
}

namespace at_9765d0 {
struct C_9765d0;
struct C_9765d0_1;
struct C_9765d0_2;
struct C_9765d0_3;
struct C_9765d0 {
    void sub_097b9a0();
    void f_9765d0();
    char _0[0x1018];
    C_9765d0_3* m1018;
    char _1020[0x98];
    C_9765d0_2* m10b8;
    char _10c0[0x8];
    C_9765d0_1* m10c8;
    char _10d0[0x40];
    void* m1110;
    void* m1118;
    Wide m1120;
    char _1130[0x18];
    unsigned m1148;
};
struct C_9765d0_1 {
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
struct C_9765d0_2 {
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
struct C_9765d0_3 {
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
void C_9765d0::f_9765d0() {
    m1148 = 0;
    sub_097b9a0();
    C_9765d0_1* x0_1 = m10c8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_9765d0_2* x0_2 = m10b8;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_9765d0_3* x0_3 = m1018;
    x0_3->v21(1);
    m1118 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1110 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m1120, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_976760 {
struct C_976760;
struct C_976760_1;
struct C_976760_2;
struct C_976760 {
    void f_976760() noexcept;
    char _0[0x10b8];
    C_976760_2* m10b8;
    char _10c0[0x8];
    C_976760_1* m10c8;
};
struct C_976760_1 {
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
struct C_976760_2 {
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
void C_976760::f_976760() noexcept {
    C_976760_1* x0_1 = m10c8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_976760_2* x0_2 = m10b8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_9767f0 {
struct C_9767f0;
struct C_9767f0_1;
struct C_9767f0_2;
struct C_9767f0_3;
struct C_9767f0 {
    void sub_097b880(unsigned);
    void sub_097c500();
    void f_9767f0();
    char _0[0x1018];
    C_9767f0_2* m1018;
    char _1020[0x18];
    C_9767f0_1* m1038;
    char _1040[0xa8];
    C_9767f0_3* m10e8;
    char _10f0[0x20];
    void* m1110;
    void* m1118;
    Wide m1120;
};
struct C_9767f0_1 {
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
struct C_9767f0_2 {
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
struct C_9767f0_3 {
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
void C_9767f0::f_9767f0() {
    sub_097c500();
    sub_097b880(3);
    C_9767f0_1* x0_2 = m1038;
    bool x8_1 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_9767f0_2* x0_3 = m1018;
    x0_3->v21(0);
    C_9767f0_3* x0_4 = m10e8;
    bool x8_5 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_5 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
    m1118 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1110 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m1120, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_976de0 {
struct C_976de0;
struct C_976de0_1;
struct C_976de0_2;
struct C_976de0 {
    void f_976de0() noexcept;
    char _0[0x1038];
    C_976de0_2* m1038;
    char _1040[0xa8];
    C_976de0_1* m10e8;
};
struct C_976de0_1 {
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
struct C_976de0_2 {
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
void C_976de0::f_976de0() noexcept {
    C_976de0_1* x0_1 = m10e8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_976de0_2* x0_2 = m1038;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_976e90 {
struct C_976e90;
struct C_976e90_1;
struct C_976e90_2;
struct C_976e90_3;
struct C_976e90 {
    void sub_097b880(unsigned);
    void f_976e90();
    char _0[0x1018];
    C_976e90_2* m1018;
    Owner* m1020;
    char _1028[0xe8];
    V4 m1110;
};
struct C_976e90_1 {
    void sub_097cb10();
    C_976e90_2* m0;
    Owner* m8;
};
struct C_976e90_2 {
    C_976e90_3* m0;
    char _8[0x1a8];
    void* m1b0;
    void* m1b8;
};
struct C_976e90_3 {
    char _0[0xa8];
    void* ma8;
};
V4 sub_0d56b80();
void C_976e90::f_976e90() {
    C_976e90_1 fr0;
    sub_097b880(4);
    C_976e90_2* x0_1 = m1018;
    void* x8_2 = x0_1->m0->ma8;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 1);
    C_976e90_2* x8_3 = m1018;
    Owner* x20_1 = m1020;
    fr0.m0 = x8_3;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
        fr0.sub_097cb10();
        x20_1->__release_shared();
    } else {
        fr0.sub_097cb10();
    }
    m1110 = sub_0d56b80();
    C_976e90_2* x8_7 = m1018;
    void* x10_2 = *(void**)&nn::util::Vector3f::ConstantZero;
    void* x9_5 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x8_7->m1b0 = x10_2;
    x8_7->m1b8 = x9_5;
}
}

namespace at_977090 {
struct C_977090;
struct C_977090_1;
struct C_977090_2;
struct C_977090 {
    void sub_097b880(unsigned) noexcept;
    void sub_097c500() noexcept;
    void f_977090() noexcept;
    char _0[0x1018];
    C_977090_1* m1018;
    char _1020[0x98];
    C_977090_2* m10b8;
    char _10c0[0x88];
    unsigned m1148;
};
struct C_977090_1 {
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
struct C_977090_2 {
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
void C_977090::f_977090() noexcept {
    m1148 = 0;
    sub_097c500();
    m1018->m1c4 = 0;
    C_977090_1* x8_2 = m1018;
    put16(x8_2->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_097b880(4);
    C_977090_2* x0_2 = m10b8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_977700 {
struct C_977700;
struct C_977700_1;
struct C_977700_2;
struct C_977700_3;
struct C_977700_4;
struct C_977700 {
    void sub_097b9a0() noexcept;
    void f_977700() noexcept;
    char _0[0x80];
    C_977700_3* m80;
    char _88[0xf90];
    C_977700_2* m1018;
    char _1020[0xa8];
    C_977700_4* m10c8;
};
struct C_977700_1 {
    void* m0;
    void* m8;
};
struct C_977700_2 {
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
struct C_977700_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_977700_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_977700_4 {
    char _0[0x60];
    void* m60;
    void* m68;
};
extern C_977700_1 data_1cc6e10;
void C_977700::f_977700() noexcept {
    C_977700_1* x8_6;
    sub_097b9a0();
    m1018->m1c4 = 1;
    C_977700_2* x9_2 = m1018;
    put16(x9_2->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    C_977700_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_6 = &x20_1->mb0;
    } else {
        x8_6 = &data_1cc6e10;
    }
    C_977700_4* x9_3 = m10c8;
    x9_3->m68 = x8_6->m8;
    x9_3->m60 = x8_6->m0;
}
}

namespace at_977790 {
struct C_977790;
struct C_977790_1;
struct C_977790 {
    void sub_097b880(unsigned);
    void f_977790();
    char _0[0x1018];
    C_977790_1* m1018;
    char _1020[0x100];
    Wide m1120;
};
struct C_977790_1 {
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
void C_977790::f_977790() {
    sub_097b880(4);
    C_977790_1* x0_1 = m1018;
    x0_1->v21(1);
    put16(m1120, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_977880 {
struct C_977880;
struct C_977880_1;
struct C_977880_2;
struct C_977880_3;
struct C_977880_4;
struct C_977880 {
    void sub_097b880(unsigned) noexcept;
    void sub_097b9a0() noexcept;
    void f_977880() noexcept;
    char _0[0x80];
    C_977880_2* m80;
    char _88[0x1030];
    C_977880_4* m10b8;
    char _10c0[0x8];
    C_977880_3* m10c8;
    char _10d0[0x40];
    void* m1110;
    void* m1118;
    Wide m1120;
    char _1130[0x18];
    unsigned m1148;
};
struct C_977880_1 {
    void* m0;
    void* m8;
};
struct C_977880_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_977880_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_977880_3 {
    char _0[0x60];
    void* m60;
    void* m68;
};
struct C_977880_4 {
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
extern C_977880_1 data_1cc6e10;
void C_977880::f_977880() noexcept {
    C_977880_1* x8_2;
    m1148 = 0;
    sub_097b9a0();
    C_977880_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    C_977880_3* x9_1 = m10c8;
    x9_1->m68 = x8_2->m8;
    x9_1->m60 = x8_2->m0;
    sub_097b880(5);
    C_977880_4* x0_2 = m10b8;
    bool x8_4 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_4 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    m1118 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1110 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m1120, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_977a70 {
struct C_977a70;
struct C_977a70_1;
struct C_977a70 {
    void f_977a70() noexcept;
    char _0[0x10b8];
    C_977a70_1* m10b8;
};
struct C_977a70_1 {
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
void C_977a70::f_977a70() noexcept {
    C_977a70_1* x0_1 = m10b8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_977ac0 {
struct C_977ac0;
struct C_977ac0_1;
struct C_977ac0 {
    void sub_097b880(unsigned) noexcept;
    void sub_097c500() noexcept;
    void f_977ac0() noexcept;
    char _0[0x10b8];
    C_977ac0_1* m10b8;
    char _10c0[0x60];
    Wide m1120;
    char _1130[0x18];
    unsigned m1148;
};
struct C_977ac0_1 {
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
void C_977ac0::f_977ac0() noexcept {
    m1148 = 0;
    sub_097c500();
    sub_097b880(2);
    C_977ac0_1* x0_2 = m10b8;
    bool x8_1 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_1 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    put16(m1120, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_9782a0 {
struct C_9782a0;
struct C_9782a0_1;
struct C_9782a0_2;
struct C_9782a0_3;
struct C_9782a0_4;
struct C_9782a0 {
    void sub_097b9a0() noexcept;
    void f_9782a0() noexcept;
    char _0[0x80];
    C_9782a0_2* m80;
    char _88[0x1030];
    C_9782a0_4* m10b8;
    char _10c0[0x8];
    C_9782a0_3* m10c8;
};
struct C_9782a0_1 {
    void* m0;
    void* m8;
};
struct C_9782a0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9782a0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_9782a0_3 {
    char _0[0x60];
    void* m60;
    void* m68;
};
struct C_9782a0_4 {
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
extern C_9782a0_1 data_1cc6e10;
void C_9782a0::f_9782a0() noexcept {
    C_9782a0_1* x8_2;
    sub_097b9a0();
    C_9782a0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    C_9782a0_3* x9_1 = m10c8;
    x9_1->m68 = x8_2->m8;
    x9_1->m60 = x8_2->m0;
    C_9782a0_4* x0_1 = m10b8;
    bool x8_4 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_4 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_9787a0 {
struct C_9787a0_3;
struct C_9787a0;
struct C_9787a0_1;
struct C_9787a0_2;
struct C_9787a0_3 {
    void sub_0975d30(unsigned);
};
struct C_9787a0 {
    void f_9787a0();
    char _0[0x1018];
    C_9787a0_1* m1018;
    char _1020[0xf0];
    V4 m1110;
    V4 m1120;
    char _1130[0x14];
    float m1144;
    char _1148[0x8];
    C_9787a0_3 m1150;
};
struct C_9787a0_1 {
    char _0[0x180];
    V4 m180;
};
struct C_9787a0_2 {
    float m0;
};
extern C_9787a0_2 data_1cc6e88;
void C_9787a0::f_9787a0() {
    V4 q0_1 = m1110;
    V4 q2_1 = vOne(data_1cc6e88.m0);
    C_9787a0_1* x8_2 = m1018;
    V4 q0_2 = vFma(q0_1, vMake(0.25f, 0.25f, 0.25f, 0.25f), vSub(m1120, q0_1));
    m1110 = q0_2;
    x8_2->m180 = vAdd(x8_2->m180, vMul(q0_2, vDup(q2_1, 0)));
    float s0_6 = m1144 - vGet(q2_1, 0);
    m1144 = s0_6;
    if (!(s0_6 <= 0.0f)) {
        return;
    }
    m1150.sub_0975d30(8);
}
}

namespace at_978800 {
struct C_978800;
struct C_978800_1;
struct C_978800 {
    void f_978800();
    char _0[0x1120];
    V4 m1120;
    char _1130[0x14];
    float m1144;
};
struct C_978800_1 {
    V4 m0;
};
extern C_978800_1 data_16ae310;
void C_978800::f_978800() {
    V4 q0_1 = data_16ae310.m0;
    m1144 = 2.0f;
    m1120 = q0_1;
}
}

namespace at_979a20 {
struct Own;
struct C_979a20 {
    void f_979a20();
    void* m0;
};
void sub_0fac040(unsigned long);
void C_979a20::f_979a20() {
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x20_2 = (unsigned long)x20_2_s.get();
    if (isAlive<Own, 0>(x20_2_s)) {
        sub_0fac040(x20_2);
    }
}
}

namespace at_97a170 {
struct C_97a170;
struct C_97a170_1;
struct C_97a170_2;
struct C_97a170_3;
struct C_97a170_4;
struct C_97a170_5;
struct C_97a170 {
    void f_97a170(C_97a170_5* x1);
    char _0[0x8];
    C_97a170_2* m8;
};
struct C_97a170_1 {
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
    virtual void v17(void*, float, float);
};
struct C_97a170_2 {
    char _0[0x1008];
    C_97a170_1* m1008;
};
struct C_97a170_3 {
    char _0[0x1610];
    void* m1610;
    Owner* m1618;
};
struct C_97a170_4 {
    void* m0;
    Owner* m8;
};
struct C_97a170_5 {
    unsigned char m0;
};
void C_97a170::f_97a170(C_97a170_5* x1) {
    C_97a170_1* x0_1;
    Owner* x19_1;
    C_97a170_2* x8_1;
    C_97a170_3* x8_2;
    Owner* x8_3;
    C_97a170_4 fr0;
    x8_1 = m8;
    x0_1 = x8_1->m1008;
    x8_2 = (C_97a170_3*)((char*)x8_1 + ((unsigned long)(x1->m0 != 0) << 4));
    fr0.m0 = x8_2->m1610;
    x8_3 = x8_2->m1618;
    fr0.m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_97a850 {
struct C_97a850_0;
struct C_97a850_1;
struct C_97a850_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_97a850_1 {
    void* m0;
    C_97a850_0* m8;
};
void f_97a850(void* x0, C_97a850_1* x1) {
    C_97a850_0* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        ((Owner*)x19_1)->__release_shared();
        if (__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            return;
        }
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
        return;
    }
}
}

namespace at_97b430 {
struct C_97b430 {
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
    void f_97b430();
    char _8[0x160];
    unsigned m168;
};
void C_97b430::f_97b430() {
    if ((int)v17() >= 2) {
        unsigned x8_4 = m168 - 1;
        m168 = x8_4 & ~(unsigned)((int)x8_4 >> 31);
    }
}
}

namespace at_97b480 {
struct C_97b480 {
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
    virtual void v18(unsigned);
    virtual unsigned v19();
    void f_97b480();
};
void C_97b480::f_97b480() {
    v18(v19());
}
}

namespace at_97b4c0 {
struct C_97b4c0 {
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
    virtual void v18(unsigned);
    void f_97b4c0();
};
void C_97b4c0::f_97b4c0() {
    v18(1);
}
}

namespace at_97c440 {
struct C_97c440;
struct C_97c440_1;
struct C_97c440 {
    unsigned f_97c440();
    char _0[0x1078];
    C_97c440_1* m1078;
    void* m1080;
};
struct C_97c440_1 {
    char _0[0x180];
    unsigned m180;
};
unsigned C_97c440::f_97c440() {
    unsigned x0_3;
    C_97c440_1* x8_1 = m1078;
    void* x20_1 = m1080;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x0_3 = 1;
    } else {
        x0_3 = (m1078->m180 & 960) == 64;
    }
    return x0_3;
}
}

namespace at_97c500 {
struct C_97c500;
struct C_97c500_1;
struct C_97c500_2;
struct C_97c500_3;
struct C_97c500_4;
struct C_97c500 {
    void f_97c500();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x30];
    C_97c500_2* m48;
    Owner* m50;
};
struct C_97c500_1 {
    char _0[0x498];
    C_97c500_2* m498;
    Owner* m4a0;
};
struct C_97c500_2 {
    void sub_0fb3360(void*);
};
struct C_97c500_3 {
    void* m0;
    Owner* m8;
};
struct C_97c500_4 {
    void sub_0975470(void*, void*);
    void* m0;
    Owner* m8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_97c500::f_97c500() {
    Owner* x0_1;
    Owner* x0_2;
    C_97c500_1* x19_1;
    Owner* x19_2;
    Owner* x20_2;
    Owner* x20_3;
    C_97c500_2* x21_2;
    C_97c500_2* x23_1;
    Owner* x8_4;
    C_97c500_3 fr10;
    C_97c500_4 fr0;
    x19_1 = (C_97c500_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x19_1->m498;
    x19_2 = x19_1->m4a0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    if (x21_2) {
        x0_1 = m50;
        if (x0_1) {
            x0_2 = x0_1->lock();
            if (x0_2) {
                x23_1 = m48;
                x0_2->__release_shared();
                if (x23_1 != x21_2) {
L97c584:;
                    {
                    auto c01_ = [&]() INLINE {
                        if (x19_2) {
                            x19_2->__release_shared();
                        }
                    };
                    Guard<decltype(c01_)> c01{c01_, true};
                    fr0.sub_0975470(m8, m10);
                    fr10.m0 = fr0.m0;
                    x8_4 = fr0.m8;
                    fr0.m0 = nullptr;
                    fr0.m8 = nullptr;
                    fr10.m8 = x8_4;
                    {
                    auto c17_ = [&]() INLINE {
                        Owner* x21_3e = fr10.m8;
                        if (x21_3e) {
                            x21_3e->__release_shared();
                        }
                        Owner* x21_4e = fr0.m8;
                        if (x21_4e) {
                            x21_4e->__release_shared();
                        }
                    };
                    Guard<decltype(c17_)> c17{c17_, true};
                    x21_2->sub_0fb3360(&fr10);
                    c17.on = false;
                    }
                    c01.on = false;
                    }
                    x20_2 = fr10.m8;
                    if (x20_2) {
                        x20_2->__release_shared();
                    }
                    x20_3 = fr0.m8;
                    if (x20_3) {
                        x20_3->__release_shared();
                    }
                }
            } else {
                goto L97c584;
            }
        } else {
            goto L97c584;
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_97cd00 {
struct C_97cd00;
struct C_97cd00_1;
struct C_97cd00_2;
struct C_97cd00_3;
struct C_97cd00_4;
struct C_97cd00 {
    void f_97cd00(void* x1) noexcept;
    char _0[0x8];
    C_97cd00_2* m8;
    Owner* m10;
};
struct C_97cd00_1 {
    V4 sub_002ef50(void*) noexcept;
};
struct C_97cd00_2 {
    char _0[0x80];
    C_97cd00_4* m80;
    char _88[0xf90];
    C_97cd00_3* m1018;
};
struct C_97cd00_3 {
    char _0[0x180];
    V4 m180;
};
struct C_97cd00_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_97cd00_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern C_97cd00_1 data_1cc6e10;
void C_97cd00::f_97cd00(void* x1) noexcept {
    Owner* x0_2;
    C_97cd00_1* x0_3;
    C_97cd00_2* x21_2;
    Owner* x0_1 = m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_2 = nullptr;
    } else {
        x21_2 = m8;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x0_2))) {
        C_97cd00_3* x23_2 = x21_2->m1018;
        C_97cd00_4* x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                x21_3->sub_0fb63e0();
            }
            x0_3 = &x21_3->mb0;
        } else {
            x0_3 = &data_1cc6e10;
        }
        V4 q0_1 = x0_3->sub_002ef50(x1);
        x23_2->m180 = vAdd(q0_1, x23_2->m180);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_97d830 {
struct Own;
struct C_97d830;
struct C_97d830_1;
struct C_97d830_2;
struct C_97d830_3;
struct C_97d830 {
    void sub_097d990(void*);
    void f_97d830(C_97d830_2* x1);
    void* m0;
    C_97d830_1* m8;
};
struct C_97d830_1 {
    void sub_097d930();
};
struct C_97d830_2 {
    C_97d830_3* sub_0022780(unsigned long);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_97d830_3 {
    void* m0;
};
void C_97d830::f_97d830(C_97d830_2* x1) {
    unsigned long t1;
    unsigned long x21_1;
    C_97d830_1* x22_1;
    unsigned long x8_1;
    void* x8_3;
    x8_1 = x1->m100;
    t1 = x1->m108;
    if (t1 != x8_1) {
        x21_1 = 0;
        do {
            sub_097d990(x1->sub_0022780(x21_1)->m0);
            x8_3 = m0;
            x22_1 = m8;
            if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_3, (Owner*)x22_1))) {
                return;
            }
            m8->sub_097d930();
            x21_1 = x21_1 + 1;
        } while (x21_1 < (long)(t1 - x8_1) >> 3);
    }
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_97dc40 {
struct C_97dc40;
struct C_97dc40_1;
struct C_97dc40_2;
struct C_97dc40_3;
struct C_97dc40 {
    void f_97dc40(void* x1, void* x2);
    C_97dc40_2* m0;
    Owner* m8;
};
struct C_97dc40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_97dc40_2 {
    char _0[0x1048];
    C_97dc40_3* m1048;
};
struct C_97dc40_3 {
    void sub_0131560(void*, void*);
};
void C_97dc40::f_97dc40(void* x1, void* x2) {
    Owner* x0_1;
    C_97dc40_1* x0_2;
    C_97dc40_2* x8_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_97dc40_1*)x0_1->lock();
        if (x0_2) {
            x8_1 = m0;
            if (x8_1) {
                cw.on = true;
                x8_1->m1048->sub_0131560(x1, x2);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_97e300 {
struct Own;
struct C_97e300;
struct C_97e300_1;
struct C_97e300 {
    bool f_97e300(void* x1);
    void* m0;
};
struct C_97e300_1 {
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
    virtual bool v37(void*);
};
bool C_97e300::f_97e300(void* x1) {
    bool x0_4;
    bool x20_2;
    C_97e300_1* x21_2;
    {
    std::shared_ptr<Item<Own, 0>> x21_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x21_2 = (C_97e300_1*)x21_2_s.get();
    if (isAlive<Own, 0>(x21_2_s) != 0) {
        x0_4 = x21_2->v37(x1);
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    }
    return x20_2;
}
}

}
// family 0x0974a50 _ZN3per9at_974a508C_974a508f_974a50Ev
// family 0x0975430 _ZN3per9at_9754308C_9754308f_975430Ev
// family 0x0975450 _ZN3per9at_9754508C_9754508f_975450Ev
// family 0x09765d0 _ZN3per9at_9765d08C_9765d08f_9765d0Ev
// family 0x0976760 _ZN3per9at_9767608C_9767608f_976760Ev
// family 0x09767f0 _ZN3per9at_9767f08C_9767f08f_9767f0Ev
// family 0x0976de0 _ZN3per9at_976de08C_976de08f_976de0Ev
// family 0x0976e90 _ZN3per9at_976e908C_976e908f_976e90Ev
// family 0x0977090 _ZN3per9at_9770908C_9770908f_977090Ev
// family 0x0977700 _ZN3per9at_9777008C_9777008f_977700Ev
// family 0x0977790 _ZN3per9at_9777908C_9777908f_977790Ev
// family 0x0977880 _ZN3per9at_9778808C_9778808f_977880Ev
// family 0x0977a70 _ZN3per9at_977a708C_977a708f_977a70Ev
// family 0x0977ac0 _ZN3per9at_977ac08C_977ac08f_977ac0Ev
// family 0x09782a0 _ZN3per9at_9782a08C_9782a08f_9782a0Ev
// family 0x09787a0 _ZN3per9at_9787a08C_9787a08f_9787a0Ev
// family 0x0978800 _ZN3per9at_9788008C_9788008f_978800Ev
// family 0x0979a20 _ZN3per9at_979a208C_979a208f_979a20Ev
// family 0x097a170 _ZN3per9at_97a1708C_97a1708f_97a170EPNS0_10C_97a170_5E
// family 0x097a850 _ZN3per9at_97a8508f_97a850EPvPNS0_10C_97a850_1E
// family 0x097b430 _ZN3per9at_97b4308C_97b4308f_97b430Ev
// family 0x097b480 _ZN3per9at_97b4808C_97b4808f_97b480Ev
// family 0x097b4c0 _ZN3per9at_97b4c08C_97b4c08f_97b4c0Ev
// family 0x097c440 _ZN3per9at_97c4408C_97c4408f_97c440Ev
// family 0x097c500 _ZN3per9at_97c5008C_97c5008f_97c500Ev
// family 0x097cd00 _ZN3per9at_97cd008C_97cd008f_97cd00EPv
// family 0x097d830 _ZN3per9at_97d8308C_97d8308f_97d830EPNS0_10C_97d830_2E
// family 0x097dc40 _ZN3per9at_97dc408C_97dc408f_97dc40EPvS2_
// family 0x097e300 _ZN3per9at_97e3008C_97e3008f_97e300EPv
