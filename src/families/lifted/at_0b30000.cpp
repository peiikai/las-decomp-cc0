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
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_b310e0 {
struct C_b310e0;
struct C_b310e0_1;
struct C_b310e0 {
    void f_b310e0(bool p1) noexcept;
    C_b310e0_1* m0;
    void* m8;
};
struct C_b310e0_1 {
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
void C_b310e0::f_b310e0(bool p1) noexcept {
    C_b310e0_1* x8_1 = m0;
    void* x21_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        C_b310e0_1* x0_1 = m0;
        bool x8_4 = isActive((const void*)x0_1);
        x0_1->m40 = (p1 == 0 ? x0_1->m40 & 0xfffffffe : x0_1->m40 | 1);
        if (x8_4 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
    }
}
}

namespace at_b311e0 {
struct Own;
struct C_b311e0;
struct C_b311e0_1;
struct C_b311e0_2;
struct C_b311e0_3;
struct C_b311e0_4;
struct C_b311e0 {
    void f_b311e0() noexcept;
    C_b311e0_1* m0;
    void* m8;
    C_b311e0_2* m10;
    void* m18;
    void* m20;
    C_b311e0_3* m28;
};
struct C_b311e0_1 {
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
struct C_b311e0_2 {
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
    virtual void v18(void*, float);
};
struct C_b311e0_3 {
    void sub_0a8e870() noexcept;
};
struct C_b311e0_4 {
    void* m0;
    C_b311e0_3* m8;
};
void C_b311e0::f_b311e0() noexcept {
    C_b311e0_1* x0_1;
    C_b311e0_2* x0_2;
    C_b311e0_3* x19_2;
    void* x20_1;
    void* x20_2;
    C_b311e0_1* x8_1;
    C_b311e0_3* x8_12;
    bool x8_4;
    C_b311e0_2* x8_8;
    C_b311e0_4 fr0;
    x8_1 = m0;
    x20_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        x0_1 = m0;
        x8_4 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_4 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
    }
    x8_8 = m10;
    x20_2 = m18;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0a8e870();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive<Own, 1>(ItemCopy<Own, 1>((const void*)x8_8, (Owner*)x20_2))) {
        x0_2 = m10;
        fr0.m0 = m20;
        x8_12 = m28;
        fr0.m8 = x8_12;
        if (x8_12) {
            ((Owner*)x8_12)->__add_shared();
        }
        cw.on = true;
        x0_2->v18(&fr0, 0.0f);
        cw.on = false;
        x19_2 = fr0.m8;
        if (x19_2) {
            ((Owner*)x19_2)->__release_shared();
        }
    }
}
}

namespace at_b313e0 {
struct Own;
struct C_b313e0;
struct C_b313e0_1;
struct C_b313e0_2;
struct C_b313e0_3;
struct C_b313e0 {
    void f_b313e0() noexcept;
    char _0[0x10];
    C_b313e0_1* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    C_b313e0_2* m38;
};
struct C_b313e0_1 {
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
    virtual void v18(void*, float);
};
struct C_b313e0_2 {
    void sub_0a8e870() noexcept;
};
struct C_b313e0_3 {
    void* m0;
    C_b313e0_2* m8;
};
void C_b313e0::f_b313e0() noexcept {
    C_b313e0_1* x0_1;
    C_b313e0_2* x19_2;
    void* x20_1;
    C_b313e0_1* x8_1;
    C_b313e0_2* x8_5;
    C_b313e0_3 fr0;
    x8_1 = m10;
    x20_1 = m18;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0a8e870();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        x0_1 = m10;
        fr0.m0 = m30;
        x8_5 = m38;
        fr0.m8 = x8_5;
        if (x8_5) {
            ((Owner*)x8_5)->__add_shared();
        }
        cw.on = true;
        x0_1->v18(&fr0, 0.0f);
        cw.on = false;
        x19_2 = fr0.m8;
        if (x19_2) {
            ((Owner*)x19_2)->__release_shared();
        }
    }
}
}

namespace at_b31940 {
struct C_b31940;
struct C_b31940_1;
struct C_b31940_2;
struct C_b31940 {
    void f_b31940();
    C_b31940_1* m0;
    void* m8;
    C_b31940_2* m10;
};
struct C_b31940_1 {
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
};
struct C_b31940_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_b31940::f_b31940() {
    C_b31940_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_b31940_1* x0_1 = m0;
        x0_1->v37();
        m10->m58 = 1;
    }
}
}

namespace at_b32460 {
struct C_b32460_1;
struct C_b32460_2;
struct C_b32460_3;
struct C_b32460;
struct C_b32460_1 {
    void sub_0b310e0(unsigned);
    void sub_0b311e0();
};
struct C_b32460_2 {
    void sub_0b310e0(unsigned);
    void sub_0b311e0();
};
struct C_b32460_3 {
    void sub_0b310e0(unsigned);
    void sub_0b311e0();
};
struct C_b32460 {
    void sub_0b2f9f0(void*);
    void f_b32460(void* x1);
    char _0[0xd4];
    unsigned md4;
    unsigned char md8;
    char _d9[0x3];
    unsigned mdc;
    unsigned char me0;
    char _e1[0x3];
    unsigned me4;
    unsigned char me8;
    char _e9[0x25f];
    C_b32460_1 m348;
    char _349[0x3f];
    C_b32460_2 m388;
    char _389[0x3f];
    C_b32460_3 m3c8;
};
void C_b32460::f_b32460(void* x1) {
    C_b32460_1* x0_1 = &m348;
    unsigned t1 = md8;
    if (x1) {
        if (t1 == 3 && md4 != 0) {
            x0_1->sub_0b311e0();
        }
        if (me0 == 3 && mdc != 0) {
            m388.sub_0b311e0();
        }
        if (me8 == 3 && me4 != 0) {
            m3c8.sub_0b311e0();
        }
    } else {
        if (t1 == 3 && md4 != 0) {
            x0_1->sub_0b310e0(1);
        }
        if (me0 == 3 && mdc != 0) {
            m388.sub_0b310e0(1);
        }
        if (me8 == 3 && me4 != 0) {
            m3c8.sub_0b310e0(1);
        }
    }
    sub_0b2f9f0(x1);
}
}

namespace at_b32540 {
struct C_b32540_1;
struct C_b32540_2;
struct C_b32540_3;
struct C_b32540;
struct C_b32540_1 {
    void sub_0b310e0(unsigned);
    void sub_0b313e0();
};
struct C_b32540_2 {
    void sub_0b310e0(unsigned);
    void sub_0b313e0();
};
struct C_b32540_3 {
    void sub_0b310e0(unsigned);
    void sub_0b313e0();
};
struct C_b32540 {
    void sub_0b2fa40(void*);
    void f_b32540(void* x1);
    char _0[0xd4];
    unsigned md4;
    unsigned char md8;
    char _d9[0x3];
    unsigned mdc;
    unsigned char me0;
    char _e1[0x3];
    unsigned me4;
    unsigned char me8;
    char _e9[0x25f];
    C_b32540_1 m348;
    char _349[0x3f];
    C_b32540_2 m388;
    char _389[0x3f];
    C_b32540_3 m3c8;
};
void C_b32540::f_b32540(void* x1) {
    C_b32540_1* x0_1 = &m348;
    unsigned t1 = md8;
    if (x1) {
        if (t1 == 3 && md4 != 0) {
            x0_1->sub_0b313e0();
        }
        if (me0 == 3 && mdc != 0) {
            m388.sub_0b313e0();
        }
        if (me8 == 3 && me4 != 0) {
            m3c8.sub_0b313e0();
        }
    } else {
        if (t1 == 3 && md4 != 0) {
            x0_1->sub_0b310e0(0);
        }
        if (me0 == 3 && mdc != 0) {
            m388.sub_0b310e0(0);
        }
        if (me8 == 3 && me4 != 0) {
            m3c8.sub_0b310e0(0);
        }
    }
    sub_0b2fa40(x1);
}
}

namespace at_b32620 {
struct C_b32620_1;
struct C_b32620_2;
struct C_b32620_3;
struct C_b32620_4;
struct C_b32620;
struct C_b32620_1 {
    void sub_0b310e0(unsigned);
};
struct C_b32620_2 {
    void sub_0b310e0(unsigned);
};
struct C_b32620_3 {
    void sub_0b310e0(unsigned);
};
struct C_b32620_4 {
    void sub_0b310e0(unsigned);
};
struct C_b32620 {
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
    void f_b32620();
    char _8[0x9a];
    unsigned char ma2;
    char _a3[0x31];
    unsigned md4;
    unsigned char md8;
    char _d9[0x3];
    unsigned mdc;
    unsigned char me0;
    char _e1[0x3];
    unsigned me4;
    unsigned char me8;
    char _e9[0x1ff];
    C_b32620_1 m2e8;
    char _2e9[0x5f];
    C_b32620_2 m348;
    char _349[0x3f];
    C_b32620_3 m388;
    char _389[0x3f];
    C_b32620_4 m3c8;
};
void C_b32620::f_b32620() {
    if (ma2 >> 4 & 1) {
        v19();
    }
    m2e8.sub_0b310e0(0);
    if (md8 == 3 && md4 != 0) {
        m348.sub_0b310e0(0);
    }
    if (me0 == 3 && mdc != 0) {
        m388.sub_0b310e0(0);
    }
    if (me8 != 3 || me4 == 0) {
        return;
    }
    m3c8.sub_0b310e0(0);
}
}

namespace at_b326d0 {
struct C_b326d0_2;
struct C_b326d0_3;
struct C_b326d0_4;
struct C_b326d0_1;
struct C_b326d0;
struct C_b326d0_2 {
    void sub_0b2fd70(void*, void*, unsigned, void*, void*, void*);
};
struct C_b326d0_3 {
    void sub_0b2fd70(void*, void*, unsigned, void*, void*, void*);
};
struct C_b326d0_4 {
    void sub_0b2fd70(void*, void*, unsigned, void*, void*, void*);
};
struct C_b326d0_1 {
};
struct C_b326d0 {
    void sub_0b2faf0();
    void f_b326d0();
    char _0[0xd4];
    unsigned md4;
    unsigned char md8;
    char _d9[0x3];
    unsigned mdc;
    unsigned char me0;
    char _e1[0x3];
    unsigned me4;
    unsigned char me8;
    char _e9[0x57];
    C_b326d0_1 m140;
    char _141[0x207];
    C_b326d0_2 m348;
    char _349[0x3f];
    C_b326d0_3 m388;
    char _389[0x3f];
    C_b326d0_4 m3c8;
};
extern char data_16b6c92;
extern char data_16c819d;
extern char data_16c9da7;
extern char data_16d8fb2;
extern char data_16dacbe;
void C_b326d0::f_b326d0() {
    sub_0b2faf0();
    if (md8 == 3 && md4 != 0) {
        m348.sub_0b2fd70(this, &m140, 2, &data_16d8fb2, &data_16b6c92, &data_16dacbe);
    }
    if (me0 == 3 && mdc != 0) {
        m388.sub_0b2fd70(this, &m140, 3, &data_16c819d, &data_16b6c92, &data_16dacbe);
    }
    if (me8 != 3 || me4 == 0) {
        return;
    }
    m3c8.sub_0b2fd70(this, &m140, 4, &data_16c9da7, &data_16b6c92, &data_16dacbe);
}
}

namespace at_b35d10 {
struct C_b35d10;
struct C_b35d10_1;
struct C_b35d10 {
    void sub_001de40();
    void f_b35d10();
    char _0[0x4e0];
    void* m4e0;
    C_b35d10_1* m4e8;
    char _4f0[0x10];
    void* m500;
    Owner* m508;
    void* m510;
    Owner* m518;
    void* m520;
    Owner* m528;
    void* m530;
    void* m538;
    Owner* m540;
};
struct C_b35d10_1 {
    void sub_012c210();
};
void sub_012c210(void*);
LOCAL void C_b35d10::f_b35d10() {
    Owner* x20_1 = m508;
    m500 = nullptr;
    m508 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m540;
    m538 = nullptr;
    m540 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m528;
    m520 = nullptr;
    m528 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m518;
    m510 = nullptr;
    m518 = nullptr;
    m530 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    C_b35d10_1* x0_1 = m4e8;
    m4e0 = nullptr;
    m4e8 = nullptr;
    x0_1->sub_012c210();
    sub_012c210(nullptr);
    sub_001de40();
}
}

namespace at_b36b90 {
struct C_b36b90_0;
struct C_b36b90_2;
struct C_b36b90_1;
struct C_b36b90_0 {
    void* m0;
};
struct C_b36b90_2 {
    void sub_0b36bf0();
};
struct C_b36b90_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_b36b90_2 m2b0;
    char _2b1[0x223];
    short m4d4;
    short m4d6;
};
void f_b36b90(C_b36b90_0* __restrict x0, C_b36b90_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->m2b0.sub_0b36bf0();
        unsigned x8_3 = (unsigned)x1->m4d4;
        if ((int)x8_3 < (int)x1->m4d6) {
            x1->m4d4 = x8_3 + 1;
        }
    }
    x0->m0 = nullptr;
}
}

namespace at_b36d10 {
struct C_b36d10;
struct C_b36d10_1;
struct C_b36d10_2;
struct C_b36d10 {
    void f_b36d10(C_b36d10_2* x1);
    char _0[0x20];
    C_b36d10_1* m20;
};
struct C_b36d10_1 {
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
struct C_b36d10_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1bfde78;
void C_b36d10::f_b36d10(C_b36d10_2* x1) {
    m20 = nullptr;
    C_b36d10_1* x0_2 = (C_b36d10_1*)::operator new(72);
    x0_2->m0 = &data_1bfde78;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    x0_2->m38 = x1->m30;
    x0_2->m40 = x1->m38;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m20 = x0_2;
}
}

namespace at_b37190 {
struct C_b37190_2;
struct C_b37190;
struct C_b37190_1;
struct C_b37190_2 {
    void sub_0b36610(unsigned);
};
struct C_b37190 {
    void f_b37190();
    char _0[0x250];
    C_b37190_1* m250;
    char _258[0x58];
    C_b37190_2 m2b0;
};
struct C_b37190_1 {
    unsigned sub_0023490(void*);
};
void C_b37190::f_b37190() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        m2b0.sub_0b36610(2);
        return;
    }
}
}

namespace at_b371d0 {
struct C_b371d0;
struct C_b371d0_1;
struct C_b371d0_2;
struct C_b371d0_3;
struct C_b371d0_4;
struct C_b371d0 {
    void f_b371d0();
    char _0[0x4f0];
    C_b371d0_3* m4f0;
};
struct C_b371d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b371d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b371d0_3 {
    char _0[0x58];
    C_b371d0_4* m58;
};
struct C_b371d0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16d7904;
extern char data_16dc7b9;
void C_b371d0::f_b371d0() {
    C_b371d0_1 fr10;
    C_b371d0_2 fr0;
    C_b371d0_3* x20_1 = m4f0;
    fr0.m0 = &data_16d7904;
    fr0.m8 = 4;
    C_b371d0_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_b371d0_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_b371d0_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_b375f0 {
struct C_b375f0 {
    void f_b375f0();
    char _0[0x4d0];
    unsigned long m4d0;
};
void C_b375f0::f_b375f0() {
    m4d0 = 0x1e00003d088889ul;
}
}

namespace at_b37d00 {
struct C_b37d00;
struct C_b37d00_1;
struct C_b37d00_2;
struct C_b37d00_3;
struct C_b37d00_4;
struct C_b37d00 {
    void f_b37d00();
    char _0[0x4f0];
    C_b37d00_3* m4f0;
};
struct C_b37d00_1 {
    void* m0;
    unsigned long m8;
};
struct C_b37d00_2 {
    void* m0;
    unsigned long m8;
};
struct C_b37d00_3 {
    char _0[0x58];
    C_b37d00_4* m58;
};
struct C_b37d00_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c4f2a;
extern char data_16dc7b9;
void C_b37d00::f_b37d00() {
    C_b37d00_1 fr10;
    C_b37d00_2 fr0;
    C_b37d00_3* x19_1 = m4f0;
    fr0.m0 = &data_16c4f2a;
    fr0.m8 = 4;
    C_b37d00_4* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b37d00_4* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_b37d80 {
struct C_b37d80_4;
struct C_b37d80;
struct C_b37d80_1;
struct C_b37d80_2;
struct C_b37d80_3;
struct C_b37d80_4 {
    void sub_0b36610(unsigned);
};
struct C_b37d80 {
    void f_b37d80();
    char _0[0x2b0];
    C_b37d80_4 m2b0;
    char _2b1[0x23f];
    C_b37d80_2* m4f0;
};
struct C_b37d80_1 {
    void* m0;
    unsigned long m8;
};
struct C_b37d80_2 {
    char _0[0x58];
    C_b37d80_3* m58;
};
struct C_b37d80_3 {
    unsigned sub_10d5400(void*, void*);
};
extern char data_16ba2ce;
extern char data_16ea8b1;
void C_b37d80::f_b37d80() {
    C_b37d80_1 fr0;
    C_b37d80_2* x8_1 = m4f0;
    fr0.m0 = &data_16ba2ce;
    fr0.m8 = 4;
    C_b37d80_3* x0_1 = x8_1->m58;
    if (!x0_1 || !(x0_1->sub_10d5400(&data_16ea8b1, &fr0) >> 0 & 1)) {
        m2b0.sub_0b36610(6);
    }
}
}

namespace at_b37df0 {
struct C_b37df0;
struct C_b37df0_1;
struct C_b37df0_2;
struct C_b37df0_3;
struct C_b37df0_4;
struct C_b37df0 {
    void f_b37df0();
    char _0[0x4f0];
    C_b37df0_3* m4f0;
};
struct C_b37df0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b37df0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b37df0_3 {
    char _0[0x58];
    C_b37df0_4* m58;
};
struct C_b37df0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c4f2a;
extern char data_16dc7b9;
void C_b37df0::f_b37df0() {
    C_b37df0_1 fr10;
    C_b37df0_2 fr0;
    C_b37df0_3* x8_1 = m4f0;
    fr0.m0 = &data_16c4f2a;
    fr0.m8 = 4;
    C_b37df0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_b37e50 {
struct C_b37e50_4;
struct C_b37e50;
struct C_b37e50_1;
struct C_b37e50_2;
struct C_b37e50_3;
struct C_b37e50_4 {
    void sub_0b36610(unsigned);
};
struct C_b37e50 {
    void f_b37e50();
    char _0[0x2b0];
    C_b37e50_4 m2b0;
    char _2b1[0x23f];
    C_b37e50_2* m4f0;
};
struct C_b37e50_1 {
    void* m0;
    unsigned long m8;
};
struct C_b37e50_2 {
    char _0[0x58];
    C_b37e50_3* m58;
};
struct C_b37e50_3 {
    unsigned sub_10d5400(void*, void*);
};
extern char data_16c4f2a;
extern char data_16dc7b9;
void C_b37e50::f_b37e50() {
    C_b37e50_1 fr0;
    C_b37e50_2* x8_1 = m4f0;
    fr0.m0 = &data_16c4f2a;
    fr0.m8 = 4;
    C_b37e50_3* x0_1 = x8_1->m58;
    if (!x0_1 || !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        m2b0.sub_0b36610(1);
    }
}
}

namespace at_b37ec0 {
struct C_b37ec0;
struct C_b37ec0_1;
struct C_b37ec0_2;
struct C_b37ec0_3;
struct C_b37ec0_4;
struct C_b37ec0 {
    void f_b37ec0();
    char _0[0x4f0];
    C_b37ec0_3* m4f0;
};
struct C_b37ec0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b37ec0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b37ec0_3 {
    char _0[0x58];
    C_b37ec0_4* m58;
};
struct C_b37ec0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16c4f2a;
extern char data_16dc7b9;
void C_b37ec0::f_b37ec0() {
    C_b37ec0_1 fr10;
    C_b37ec0_2 fr0;
    C_b37ec0_3* x20_1 = m4f0;
    fr0.m0 = &data_16c4f2a;
    fr0.m8 = 4;
    C_b37ec0_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_b37ec0_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_b37ec0_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_b37f50 {
struct C_b37f50_1;
struct C_b37f50;
struct C_b37f50_1 {
    void sub_0b36610(unsigned);
};
struct C_b37f50 {
    void f_b37f50();
    char _0[0x2b0];
    C_b37f50_1 m2b0;
    char _2b1[0x227];
    unsigned char m4d8;
};
void C_b37f50::f_b37f50() {
    if (m4d8 != 0) {
        return;
    }
    m2b0.sub_0b36610(1);
}
}

namespace at_b38870 {
struct C_b38870_5;
struct C_b38870;
struct C_b38870_1;
struct C_b38870_2;
struct C_b38870_3;
struct C_b38870_4;
struct C_b38870_5 {
};
struct C_b38870 {
    void f_b38870();
    C_b38870_2* m0;
    C_b38870_5 m8;
};
struct C_b38870_1 {
    void* m0;
    unsigned long m8;
};
struct C_b38870_2 {
    char _0[0x4f0];
    C_b38870_3* m4f0;
    void* m4f8;
};
struct C_b38870_3 {
    char _0[0x58];
    C_b38870_4* m58;
};
struct C_b38870_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_b38870::f_b38870() {
    C_b38870_1 fr0;
    C_b38870_2* x21_1 = m0;
    C_b38870_3* x8_1 = x21_1->m4f0;
    void* x20_1 = x21_1->m4f8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_b38870_4* x0_1 = x21_1->m4f0->m58;
        if (x0_1) {
            void* x2_1 = &m8;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x2_1);
        }
    }
}
}

namespace at_b39160 {
struct C_b39160_0;
struct C_b39160_1;
struct C_b39160_0 {
    char _0[0x4b8];
    C_b39160_1* m4b8;
    Owner* m4c0;
};
struct C_b39160_1 {
    unsigned sub_0d58f80() noexcept;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_b39160() {
    C_b39160_0* x19_1;
    Owner* x19_2;
    C_b39160_1* x20_2;
    unsigned x20_3;
    bool x21_1;
    x19_1 = (C_b39160_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x20_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (!x19_2) {
        goto Lb391ac;
    }
n2:;
    x19_2->__add_shared();
    x19_2->__add_shared();
Lb391ac:;
    x21_1 = isAlive((const void*)x20_2);
    if (x19_2) {
        goto Lb391fc;
    }
Lb391d8:;
    if (!x21_1) {
        goto Lb39218;
    }
Lb391dc:;
    x20_3 = x20_2->sub_0d58f80();
    if (x19_2) {
        goto Lb39220;
    }
    goto Lb39238;
Lb391fc:;
    x19_2->__release_shared();
    goto Lb391d8;
Lb39218:;
    x20_3 = 0;
    if (!x19_2) {
        goto Lb39238;
    }
Lb39220:;
    x19_2->__release_shared();
Lb39238:;
    return (unsigned long)(x20_3 & 1);
}
}

namespace at_b39360 {
struct C_b39360;
struct C_b39360_1;
struct C_b39360 {
    void f_b39360();
    char _0[0x8];
    C_b39360_1* m8;
};
struct C_b39360_1 {
    char _0[0x4d8];
    unsigned char m4d8;
};
void C_b39360::f_b39360() {
    m8->m4d8 = 0;
}
}

namespace at_b39400 {
struct C_b39400;
struct C_b39400_1;
struct C_b39400 {
    void f_b39400();
    char _0[0x8];
    C_b39400_1* m8;
};
struct C_b39400_1 {
    char _0[0x4d8];
    unsigned char m4d8;
};
void C_b39400::f_b39400() {
    m8->m4d8 = 1;
}
}

namespace at_b3bef0 {
struct C_b3bef0;
struct C_b3bef0_1;
struct C_b3bef0_2;
struct C_b3bef0 {
    void sub_0943e90(void*, void*, void*);
    void f_b3bef0(void* x1);
    void* m0;
};
struct C_b3bef0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b3bef0_2 {
    void* m0;
    void* m8;
};
extern char data_16e6e85;
extern char data_1bfe0b0;
void C_b3bef0::f_b3bef0(void* x1) {
    C_b3bef0_1 fr10;
    C_b3bef0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e6e85;
    fr10.m8 = 8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bfe0b0;
}
}

namespace at_b3c790 {
struct C_b3c790;
struct C_b3c790_1;
struct C_b3c790_2;
struct C_b3c790_3;
struct C_b3c790_4;
struct C_b3c790_5;
struct C_b3c790_6;
struct C_b3c790 {
    unsigned f_b3c790(C_b3c790_5* x1, C_b3c790_6* x2);
    void* m0;
    C_b3c790_4* m8;
};
struct C_b3c790_1 {
    void* m0;
    C_b3c790_4* m8;
};
struct C_b3c790_2 {
    unsigned char m0;
};
struct C_b3c790_3 {
    unsigned char m0;
};
struct C_b3c790_4 {
    void sub_0b3b600();
};
struct C_b3c790_5 {
    void sub_0b3c840(void*);
};
struct C_b3c790_6 {
    C_b3c790_2* m0;
    void* m8;
};
extern C_b3c790_3 data_16ba3a1;
extern char data_16ba3ac;
unsigned C_b3c790::f_b3c790(C_b3c790_5* x1, C_b3c790_6* x2) {
    C_b3c790_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 11) {
        return 0;
    }
    C_b3c790_3* x10_3 = &data_16ba3a1;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16ba3ac) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_3->m0;
            x10_3 = x10_3 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    C_b3c790_1 fr0;
    fr0.m0 = m0;
    C_b3c790_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_0b3c840(&fr0);
    fr0.m8->sub_0b3b600();
    return 1;
}
}

namespace at_b3d190 {
struct C_b3d190_0;
struct C_b3d190_1;
struct C_b3d190_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_b3d190_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_b3d190_0 data_1c971c0;
extern C_b3d190_1 data_1cab1d8;
void f_b3d190() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(23);
}
}

namespace at_b3d670 {
struct C_b3d670_3;
struct C_b3d670;
struct C_b3d670_1;
struct C_b3d670_2;
struct C_b3d670_3 {
    void sub_07e57e0(void*);
};
struct C_b3d670 {
    void f_b3d670(void* x1);
    char _0[0x18];
    C_b3d670_3 m18;
};
struct C_b3d670_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_b3d670_2 {
    void* m0;
    char _8[0x18];
    C_b3d670_1* m20;
    char _28[0x8];
};
extern char data_1bfe5b8;
void C_b3d670::f_b3d670(void* x1) {
    C_b3d670_1* x0_3p;
    C_b3d670_2 fr0;
    m18.sub_07e57e0(x1);
    fr0.m0 = &data_1bfe5b8;
    fr0.m20 = (C_b3d670_1*)&fr0;
    {
    auto c5_ = [&]() INLINE {
        C_b3d670_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    m18.sub_07e57e0(&fr0);
    c5.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_b3daf0 {
struct C_b3daf0_0;
struct C_b3daf0_5;
struct C_b3daf0_1;
struct C_b3daf0_2;
struct C_b3daf0_3;
struct C_b3daf0_4;
struct C_b3daf0_0 {
    void sub_0990250();
};
struct C_b3daf0_5 {
    void sub_0f7b130(unsigned);
};
struct C_b3daf0_1 {
    char _0[0x680];
    C_b3daf0_5 m680;
};
struct C_b3daf0_2 {
    void sub_098ff90(unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_b3daf0_1* m18;
    C_b3daf0_0* m20;
};
struct C_b3daf0_3 {
    void sub_0ecc6e0();
};
struct C_b3daf0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern char data_1be0b68;
extern C_b3daf0_3 data_1c971c0;
extern C_b3daf0_4 data_1cab1d8;
void f_b3daf0() {
    C_b3daf0_0* x19_1;
    C_b3daf0_1* x8_4;
    C_b3daf0_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1c971c0.sub_0ecc6e0();
        c5.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_098ff90(23);
    x8_4 = fr8.m18;
    x19_1 = fr8.m20;
    if (x8_4) {
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        x8_4->m680.sub_0f7b130(3);
        x19_1->sub_0990250();
    }
    fr8.m0 = &data_1be0b68;
    x19_1->sub_0990250();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_b3e530 {
struct C_b3e530 {
    void* sub_001bdb0(void*);
    void* f_b3e530(void* x1);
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
    void* m3e0;
    void* m3e8;
    void* m3f0;
    void* m3f8;
    void* m400;
    void* m408;
};
extern char data_1b537d0;
extern char data_1bfe680;
extern char data_1bfe7b8;
void* C_b3e530::f_b3e530(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1bfe680;
    m2e8 = 0;
    m2ec = 0;
    m2d0 = nullptr;
    m2c8 = nullptr;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    *(unsigned short*)((char*)this + 749) = 65535;
    m2e0 = &data_1bfe7b8;
    m3b8 = &data_1b537d0;
    unsigned x8_9 = ma4 | 4097;
    m310 = nullptr;
    m320 = nullptr;
    m3c0 = 0;
    m408 = nullptr;
    m400 = nullptr;
    m3f8 = nullptr;
    m3f0 = nullptr;
    m3e8 = nullptr;
    m3e0 = nullptr;
    m3d8 = nullptr;
    m3d0 = nullptr;
    m3c8 = nullptr;
    ma4 = x8_9;
    return x0_1;
}
}

namespace at_b3f380 {
struct C_b3f380 {
    void sub_001de40();
    void f_b3f380();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
};
void C_b3f380::f_b3f380() {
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
    Owner* x20_3 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001de40();
}
}

namespace at_b3fa60 {
struct C_b3fa60;
struct C_b3fa60_1;
struct C_b3fa60_3;
struct C_b3fa60_2;
struct C_b3fa60 {
    C_b3fa60_1 f_b3fa60();
    char _0[0x8];
    C_b3fa60_2* m8;
};
struct C_b3fa60_1 {
    C_b3fa60_1() {}
    C_b3fa60_1(const C_b3fa60_1&);
    void* m0;
};
struct C_b3fa60_3 {
    void sub_0b3fab0();
};
struct C_b3fa60_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x29c];
    C_b3fa60_3 m2e0;
};
C_b3fa60_1 C_b3fa60::f_b3fa60() {
    C_b3fa60_1 result;
    C_b3fa60_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m2e0.sub_0b3fab0();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_b3fe80 {
struct C_b3fe80_2;
struct C_b3fe80;
struct C_b3fe80_1;
struct C_b3fe80_2 {
    void sub_0b3fb00(unsigned);
};
struct C_b3fe80 {
    void f_b3fe80();
    char _0[0x250];
    C_b3fe80_1* m250;
    char _258[0x88];
    C_b3fe80_2 m2e0;
};
struct C_b3fe80_1 {
    unsigned sub_0023490(void*);
};
void C_b3fe80::f_b3fe80() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        m2e0.sub_0b3fb00(1);
        return;
    }
}
}

namespace at_b3ffb0 {
struct C_b3ffb0_2;
struct C_b3ffb0;
struct C_b3ffb0_1;
struct C_b3ffb0_2 {
    void sub_0b3fb00(unsigned);
};
struct C_b3ffb0 {
    void f_b3ffb0();
    char _0[0x2b8];
    C_b3ffb0_1* m2b8;
    char _2c0[0x20];
    C_b3ffb0_2 m2e0;
};
struct C_b3ffb0_1 {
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
    virtual unsigned v23(unsigned);
};
void C_b3ffb0::f_b3ffb0() {
    if (m2b8->v23(0) >> 0 & 1) {
        m2e0.sub_0b3fb00(2);
        return;
    }
}
}

}
// family 0x0b310e0 _ZN3per9at_b310e08C_b310e08f_b310e0Eb
// family 0x0b311e0 _ZN3per9at_b311e08C_b311e08f_b311e0Ev
// family 0x0b313e0 _ZN3per9at_b313e08C_b313e08f_b313e0Ev
// family 0x0b31940 _ZN3per9at_b319408C_b319408f_b31940Ev
// family 0x0b32460 _ZN3per9at_b324608C_b324608f_b32460EPv
// family 0x0b32540 _ZN3per9at_b325408C_b325408f_b32540EPv
// family 0x0b32620 _ZN3per9at_b326208C_b326208f_b32620Ev
// family 0x0b326d0 _ZN3per9at_b326d08C_b326d08f_b326d0Ev
// family 0x0b35d10 _ZN3per9at_b35d108C_b35d108f_b35d10Ev
// family 0x0b36b90 _ZN3per9at_b36b908f_b36b90EPNS0_10C_b36b90_0EPNS0_10C_b36b90_1E
// family 0x0b36d10 _ZN3per9at_b36d108C_b36d108f_b36d10EPNS0_10C_b36d10_2E
// family 0x0b37190 _ZN3per9at_b371908C_b371908f_b37190Ev
// family 0x0b371d0 _ZN3per9at_b371d08C_b371d08f_b371d0Ev
// family 0x0b375f0 _ZN3per9at_b375f08C_b375f08f_b375f0Ev
// family 0x0b37d00 _ZN3per9at_b37d008C_b37d008f_b37d00Ev
// family 0x0b37d80 _ZN3per9at_b37d808C_b37d808f_b37d80Ev
// family 0x0b37df0 _ZN3per9at_b37df08C_b37df08f_b37df0Ev
// family 0x0b37e50 _ZN3per9at_b37e508C_b37e508f_b37e50Ev
// family 0x0b37ec0 _ZN3per9at_b37ec08C_b37ec08f_b37ec0Ev
// family 0x0b37f50 _ZN3per9at_b37f508C_b37f508f_b37f50Ev
// family 0x0b38870 _ZN3per9at_b388708C_b388708f_b38870Ev
// family 0x0b39160 _ZN3per9at_b391608f_b39160Ev
// family 0x0b39360 _ZN3per9at_b393608C_b393608f_b39360Ev
// family 0x0b39400 _ZN3per9at_b394008C_b394008f_b39400Ev
// family 0x0b3bef0 _ZN3per9at_b3bef08C_b3bef08f_b3bef0EPv
// family 0x0b3c790 _ZN3per9at_b3c7908C_b3c7908f_b3c790EPNS0_10C_b3c790_5EPNS0_10C_b3c790_6E
// family 0x0b3d190 _ZN3per9at_b3d1908f_b3d190Ev
// family 0x0b3d670 _ZN3per9at_b3d6708C_b3d6708f_b3d670EPv
// family 0x0b3daf0 _ZN3per9at_b3daf08f_b3daf0Ev
// family 0x0b3e530 _ZN3per9at_b3e5308C_b3e5308f_b3e530EPv
// family 0x0b3f380 _ZN3per9at_b3f3808C_b3f3808f_b3f380Ev
// family 0x0b3fa60 _ZN3per9at_b3fa608C_b3fa608f_b3fa60Ev
// family 0x0b3fe80 _ZN3per9at_b3fe808C_b3fe808f_b3fe80Ev
// family 0x0b3ffb0 _ZN3per9at_b3ffb08C_b3ffb08f_b3ffb0Ev
