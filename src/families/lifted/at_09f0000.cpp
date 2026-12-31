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
#include "actor/length.h"

namespace per {
namespace at_9f0ea0 {
struct C_9f0ea0;
struct C_9f0ea0_1;
struct C_9f0ea0 {
    unsigned f_9f0ea0();
    char _0[0x88];
    C_9f0ea0_1* m88;
};
struct C_9f0ea0_1 {
    char _0[0x1c0];
    unsigned m1c0;
};
extern char data_1702080;
unsigned C_9f0ea0::f_9f0ea0() {
    unsigned x8_3 = m88->m1c0 - 1;
    if (x8_3 <= 6) {
        return *(unsigned*)((char*)&data_1702080 + ((long)(int)x8_3 << 2)) | 4194304;
    }
    return 0xd767ffe0;
}
}

namespace at_9f1b00 {
struct Own;
struct C_9f1b00_0;
struct C_9f1b00_1;
struct C_9f1b00_2;
struct C_9f1b00_3;
struct C_9f1b00_0 {
    char _0[0x68];
    C_9f1b00_3* m68;
};
struct C_9f1b00_1 {
    C_9f1b00_1() {}
    C_9f1b00_1(const C_9f1b00_1&);
    C_9f1b00_0* m0;
    Owner* m8;
};
struct C_9f1b00_2 {
    C_9f1b00_0* m0;
    Owner* m8;
};
struct C_9f1b00_3 {
    void sub_0e3e8b0(unsigned, void*);
};
void sub_0950e60();
void lib_placed_sub_0950e60(void*, void*, unsigned) __asm__("placed:sub_0950e60");
extern char data_16ec48a;
C_9f1b00_1 f_9f1b00(void* x0, unsigned long x1) {
    Owner* x20_1;
    C_9f1b00_0* x20_2;
    Owner* x20_3;
    C_9f1b00_0* x8_2;
    Owner* x8_5;
    C_9f1b00_1 result;
    C_9f1b00_2 fr0;
    new (&fr0) Ret(((Ret (*)(unsigned long, unsigned))sub_0950e60)((unsigned long)x0, (unsigned)x1));
    x8_2 = fr0.m0;
    x20_1 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x20_1))) {
        x20_2 = fr0.m0;
        {
        auto c6_ = [&]() INLINE {
            Owner* x20_4e = fr0.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        x20_2->m68->sub_0e3e8b0(0, &data_16ec48a);
        c6.on = false;
        }
        x8_5 = fr0.m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        result.m0 = x20_2;
        result.m8 = x8_5;
    } else {
        x20_3 = fr0.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    return result;
}
}

namespace at_9f1e10 {
struct C_9f1e10;
struct C_9f1e10_1;
struct C_9f1e10_2;
struct C_9f1e10_3;
struct C_9f1e10_4;
struct C_9f1e10_5;
struct C_9f1e10_6;
struct C_9f1e10_7;
struct C_9f1e10_8;
struct C_9f1e10 {
    void sub_0954f80(void*);
    void f_9f1e10(C_9f1e10_6* x1);
    char _0[0xe8];
    C_9f1e10_1* me8;
    C_9f1e10_4* mf0;
};
struct C_9f1e10_1 {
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
    virtual C_9f1e10_7* v34();
};
struct C_9f1e10_2 {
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
    virtual unsigned v44();
    char _8[0x678];
    void* m680;
    void* m688;
    void* m690;
    void* m698;
    void* m6a0;
    void* m6a8;
};
struct C_9f1e10_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9f1e10_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9f1e10_5 {
    void sub_09f2f10(void*);
    C_9f1e10_2* m0;
    C_9f1e10_3* m8;
};
struct C_9f1e10_6 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_9f1e10_7 {
    C_9f1e10_8* m0;
};
struct C_9f1e10_8 {
    char _0[0xc0];
    void* mc0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_9f1e10::f_9f1e10(C_9f1e10_6* x1) {
    C_9f1e10_1* x0_1;
    unsigned x0_3;
    C_9f1e10_2* x0_7;
    unsigned x0_8;
    void* x10_4;
    C_9f1e10_3* x19_2;
    C_9f1e10_4* x21_1;
    C_9f1e10_3* x22_2;
    C_9f1e10_2* x8_11;
    void* x9_4;
    C_9f1e10_5 fr0;
    x0_1 = me8;
    x21_1 = mf0;
    if (!x21_1) {
        goto L9f1e4c;
    }
n1:;
    ((Owner*)x21_1)->__add_shared();
L9f1e4c:;
    {
    auto c9_ = [&]() INLINE {
        if (x21_1) {
            ((Owner*)x21_1)->__release_shared();
        }
    };
    Guard<decltype(c9_)> c9{c9_, true};
    x0_3 = ((unsigned (*)())x0_1->v34()->m0->mc0)();
    c9.on = false;
    }
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n4;
    }
L9f1e6c:;
    if (x0_3 >> 0 & 1) {
        goto L9f1eb8;
    }
L9f1e70:;
    return;
n4:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (!(x0_3 >> 0 & 1)) {
        goto L9f1e70;
    }
L9f1eb8:;
    fr0.sub_09f2f10(this);
    x0_7 = fr0.m0;
    {
    auto c10_ = [&]() INLINE {
        C_9f1e10_3* x20_2e = fr0.m8;
        if (x20_2e) {
            ((Owner*)x20_2e)->__release_shared();
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x0_8 = x0_7->v44();
    c10.on = false;
    }
    x22_2 = fr0.m8;
    if (x22_2 && !__atomic_fetch_sub((unsigned long*)((char*)x22_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n10;
    }
L9f1ee0:;
    if (!(x0_8 >> 0 & 1)) {
        goto L9f1f94;
    }
L9f1ee4:;
    fr0.sub_09f2f10(this);
    x8_11 = fr0.m0;
    x9_4 = x1->m18;
    x8_11->m6a8 = x1->m28;
    x10_4 = x1->m10;
    x8_11->m6a0 = x1->m20;
    x8_11->m688 = x1->m8;
    x8_11->m680 = x1->m0;
    x8_11->m698 = x9_4;
    x8_11->m690 = x10_4;
    x19_2 = fr0.m8;
    if (!x19_2) {
        goto L9f1e70;
    }
n9:;
    ((Owner*)x19_2)->__release_shared();
    goto L9f1e70;
n10:;
    x22_2->v2();
    ((Owner*)x22_2)->__release_weak();
    if (x0_8 >> 0 & 1) {
        goto L9f1ee4;
    }
L9f1f94:;
    sub_0954f80(x1);
    goto L9f1e70;
}
}

namespace at_9f2020 {
struct C_9f2020;
struct C_9f2020_1;
struct C_9f2020_2;
struct C_9f2020_3;
struct C_9f2020_4;
struct C_9f2020 {
    unsigned f_9f2020();
    char _0[0x88];
    C_9f2020_3* m88;
};
struct C_9f2020_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9f2020_2 {
    void sub_09f2db0(void*);
    C_9f2020_4* m0;
    C_9f2020_1* m8;
};
struct C_9f2020_3 {
    char _0[0xd8];
    unsigned md8;
};
struct C_9f2020_4 {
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
    virtual unsigned v44();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_9f2020::f_9f2020() {
    unsigned x0_3;
    unsigned x0_4;
    C_9f2020_1* x21_1;
    C_9f2020_2 fr0;
    fr0.sub_09f2db0(this);
    {
    auto c4_ = [&]() INLINE {
        C_9f2020_1* x20_2e = fr0.m8;
        if (x20_2e) {
            ((Owner*)x20_2e)->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_3 = fr0.m0->v44();
    c4.on = false;
    }
    x21_1 = fr0.m8;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L9f2098;
    }
L9f2078:;
    if (x0_3 >> 0 & 1) {
        goto L9f20b4;
    }
L9f207c:;
    x0_4 = m88->md8;
L9f2084:;
    return x0_4;
L9f2098:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (!(x0_3 >> 0 & 1)) {
        goto L9f207c;
    }
L9f20b4:;
    x0_4 = 0;
    goto L9f2084;
}
}

namespace at_9f2be0 {
struct C_9f2be0;
struct C_9f2be0_1;
struct C_9f2be0_2;
struct C_9f2be0 {
    bool sub_0956f60();
    bool f_9f2be0();
};
struct C_9f2be0_1 {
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
    virtual bool v44();
};
struct C_9f2be0_2 {
    void sub_09f2f10(void*);
    C_9f2be0_1* m0;
    Owner* m8;
};
bool C_9f2be0::f_9f2be0() {
    C_9f2be0_1* x0_2;
    bool x0_3;
    bool x0_8;
    Owner* x20_1;
    C_9f2be0_2 fr10;
    fr10.sub_09f2f10(this);
    x0_2 = fr10.m0;
    {
    auto c3_ = [&]() INLINE {
        Owner* x20_2e = fr10.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3 = x0_2->v44();
    c3.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x0_3) {
        x0_8 = 0;
    } else {
        x0_8 = sub_0956f60();
    }
    return x0_8;
}
}

namespace at_9f2cc0 {
struct C_9f2cc0;
struct C_9f2cc0_1;
struct C_9f2cc0_2;
struct C_9f2cc0_3;
struct C_9f2cc0_4;
struct C_9f2cc0 {
    unsigned f_9f2cc0();
    char _0[0x88];
    C_9f2cc0_3* m88;
};
struct C_9f2cc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9f2cc0_2 {
    void sub_09f2db0(void*);
    C_9f2cc0_4* m0;
    C_9f2cc0_1* m8;
};
struct C_9f2cc0_3 {
    char _0[0x158];
    unsigned char m158;
};
struct C_9f2cc0_4 {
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
    virtual unsigned v44();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_9f2cc0::f_9f2cc0() {
    unsigned x0_3;
    unsigned x0_4;
    C_9f2cc0_1* x21_1;
    C_9f2cc0_2 fr0;
    fr0.sub_09f2db0(this);
    {
    auto c4_ = [&]() INLINE {
        C_9f2cc0_1* x20_2e = fr0.m8;
        if (x20_2e) {
            ((Owner*)x20_2e)->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_3 = fr0.m0->v44();
    c4.on = false;
    }
    x21_1 = fr0.m8;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L9f2d40;
    }
L9f2d18:;
    if (x0_3 >> 0 & 1) {
        goto L9f2d5c;
    }
L9f2d1c:;
    x0_4 = m88->m158 != 0;
L9f2d2c:;
    return x0_4;
L9f2d40:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (!(x0_3 >> 0 & 1)) {
        goto L9f2d1c;
    }
L9f2d5c:;
    x0_4 = 0;
    goto L9f2d2c;
}
}

namespace at_9f2f10 {
struct C_9f2f10;
struct C_9f2f10_1;
struct C_9f2f10_2;
struct C_9f2f10_3;
struct C_9f2f10_4;
struct C_9f2f10 {
    void f_9f2f10(C_9f2f10_2* x1);
    C_9f2f10_1* m0;
    Owner* m8;
};
struct C_9f2f10_1 {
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
struct C_9f2f10_2 {
    char _0[0x48];
    C_9f2f10_1* m48;
    Owner* m50;
};
struct C_9f2f10_3 {
    unsigned char m0;
};
struct C_9f2f10_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b518a8;
extern C_9f2f10_3 data_1cab608;
extern __attribute__((aligned(8))) C_9f2f10_4 data_1cab610;
void C_9f2f10::f_9f2f10(C_9f2f10_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    bool x0_4;
    Owner* x19_1;
    C_9f2f10_1* x21_2;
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
    if ((unsigned long)__atomic_load_n(&data_1cab608.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab608) == 0) {
        if (x21_2) {
L9f2f54:;
            cw.on = true;
            x0_4 = x21_2->v13(&data_1cab610);
            cw.on = false;
            if (!x0_4) {
L9f2f70:;
                m0 = nullptr;
                m8 = nullptr;
                if (x19_1) {
L9f2f7c:;
                    x19_1->__release_shared();
                }
            } else {
                m0 = x21_2;
                m8 = x19_1;
                if (x19_1) {
                    x19_1->__add_shared();
                    goto L9f2f7c;
                }
            }
        } else {
            goto L9f2f70;
        }
    } else {
        data_1cab610.m0 = &data_1b518a8;
        __cxa_guard_release(&data_1cab608);
        if (!x21_2) {
            goto L9f2f70;
        }
        goto L9f2f54;
    }
}
}

namespace at_9f3530 {
struct C_9f3530;
struct C_9f3530_1;
struct C_9f3530_2;
struct C_9f3530_3;
struct C_9f3530_4;
struct C_9f3530_5;
struct C_9f3530_6;
struct C_9f3530 {
    void f_9f3530(void* x1);
    char _0[0x300];
    C_9f3530_1* m300;
    char _308[0x18];
    unsigned char m320;
};
struct C_9f3530_1 {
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
    virtual C_9f3530_6* v24(unsigned);
};
struct C_9f3530_2 {
    void sub_10c53b0(void*);
};
struct C_9f3530_3 {
    void sub_009b7b0(unsigned);
    void sub_0146d70(void*);
    void* m0;
    Owner* m8;
};
struct C_9f3530_4 {
    void sub_009d3b0();
};
struct C_9f3530_5 {
    unsigned char m0;
};
struct C_9f3530_6 {
    C_9f3530_2* m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ba1ab;
extern char data_1b50000;
extern C_9f3530_4 data_1ca1d70;
extern C_9f3530_5 data_1cab240;
void C_9f3530::f_9f3530(void* x1) {
    C_9f3530_1* x0_3;
    C_9f3530_2* x0_5;
    Owner* x20_1;
    Owner* x20_2;
    bool x21_1;
    void* x8_1;
    C_9f3530_3 fr0;
    fr0.sub_0146d70(x1);
    x8_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    x21_1 = isAlive((const void*)x8_1);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x21_1) {
        if (m320 != 0) {
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c4_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c4_)> c4{c4_, true};
                data_1ca1d70.sub_009d3b0();
                c4.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16ba1ab;
            fr0.m8 = (Owner*)25;
            fr0.sub_009b7b0(10);
        }
        x0_3 = m300;
        x0_5 = x0_3->v24(0)->m0;
        *(V4*)&fr0 = vMake(1.0f, 1.0f, 1.0f, 0.0f);
        x0_5->sub_10c53b0(&fr0);
        m320 = 0;
    }
}
}

namespace at_9f4070 {
struct C_9f4070;
struct C_9f4070_1;
struct C_9f4070_2;
struct C_9f4070_3;
struct C_9f4070_4;
struct C_9f4070 {
    void f_9f4070(void* x1) noexcept;
    char _0[0x80];
    C_9f4070_4* m80;
};
struct C_9f4070_1 {
    V4 sub_002ef50(void*) noexcept;
};
struct C_9f4070_2 {
    void sub_09e51f0(void*) noexcept;
    C_9f4070_3* m0;
    Owner* m8;
};
struct C_9f4070_3 {
    char _0[0x180];
    V4 m180;
};
struct C_9f4070_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9f4070_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern C_9f4070_1 data_1cc6e10;
void C_9f4070::f_9f4070(void* x1) noexcept {
    C_9f4070_1* x0_2;
    C_9f4070_2 fr0;
    fr0.sub_09e51f0(this);
    C_9f4070_3* x21_1 = fr0.m0;
    C_9f4070_4* x20_2 = m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x0_2 = &x20_2->mb0;
    } else {
        x0_2 = &data_1cc6e10;
    }
    V4 q0_1 = x0_2->sub_002ef50(x1);
    x21_1->m180 = vAdd(q0_1, x21_1->m180);
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9f41d0 {
struct C_9f41d0;
struct C_9f41d0_1;
struct C_9f41d0_2;
struct C_9f41d0 {
    void f_9f41d0(unsigned p1);
    void* m0;
};
struct C_9f41d0_1 {
    void sub_09f2f10(void*);
    C_9f41d0_2* m0;
    Owner* m8;
};
struct C_9f41d0_2 {
    char _0[0x6d2];
    unsigned char m6d2;
};
void C_9f41d0::f_9f41d0(unsigned p1) {
    if ((p1 & 960) == 448) {
        C_9f41d0_1 fr0;
        fr0.sub_09f2f10(m0);
        Owner* x19_1 = fr0.m8;
        fr0.m0->m6d2 = 1;
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_9f5130 {
struct C_9f5130_0;
struct C_9f5130_1;
struct C_9f5130_0 {
    void sub_09f2f10(void*);
    C_9f5130_1* m0;
    Owner* m8;
};
struct C_9f5130_1 {
    void sub_09f51f0();
};
void f_9f5130(void* x0) {
    Owner* x19_1;
    C_9f5130_0 fr0;
    fr0.sub_09f2f10(x0);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.m0->sub_09f51f0();
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9f51f0 {
struct C_9f51f0;
struct C_9f51f0_8;
struct C_9f51f0_1;
struct C_9f51f0_2;
struct C_9f51f0_4;
struct C_9f51f0_3;
struct C_9f51f0_5;
struct C_9f51f0_6;
struct C_9f51f0_7;
struct C_9f51f0 {
    void f_9f51f0();
    char _0[0x80];
    C_9f51f0_1* m80;
    char _88[0x228];
    C_9f51f0_3* m2b0;
};
struct C_9f51f0_8 {
};
struct C_9f51f0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9f51f0_8 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_9f51f0_2 {
    unsigned char m0;
};
struct C_9f51f0_4 {
    unsigned char m0;
};
struct C_9f51f0_3 {
    char _0[0x98];
    C_9f51f0_4 m98;
    char _99[0x1f];
    void* mb8;
};
struct C_9f51f0_5 {
    void sub_00a6b60(void*);
    void* m0;
    unsigned long m8;
};
struct C_9f51f0_6 {
    void sub_009d3b0();
};
struct C_9f51f0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
unsigned sub_0f8c520();
unsigned sub_0f8c6a0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_9f51f0_2 data_16bb9c4;
extern char data_16bb9cf;
extern char data_16ebe06;
extern char data_1b50000;
extern C_9f51f0_6 data_1ca1d70;
extern C_9f51f0_7 data_1cab240;
extern char data_1cc6e10;
void C_9f51f0::f_9f51f0() {
    unsigned x11_1;
    unsigned x12_1;
    C_9f51f0_1* x19_2;
    void* x1_1;
    C_9f51f0_2* x8_10;
    C_9f51f0_3* x9_1;
    C_9f51f0_4* x9_2;
    C_9f51f0_5 fr0;
    x9_1 = m2b0;
    if ((unsigned long)x9_1->mb8 == 11) {
        goto L9f5280;
    }
L9f5214:;
    if (sub_0f8c6a0() >> 0 & 1 || sub_0f8c520() >> 0 & 1) {
        goto L9f5264;
    }
n3:;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        goto n9;
    }
L9f5234:;
    fr0.m0 = &data_16ebe06;
    fr0.m8 = 15;
    x19_2 = m80;
    if (!x19_2) {
        goto L9f52b0;
    }
n5:;
    if (x19_2->me0 != 0) {
        goto L9f5274;
    }
L9f5258:;
    x1_1 = &x19_2->mb0;
L9f525c:;
    fr0.sub_00a6b60(x1_1);
L9f5264:;
    return;
L9f5274:;
    [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
    goto L9f5258;
L9f5280:;
    x8_10 = &data_16bb9c4;
    x9_2 = &x9_1->m98;
L9f5294:;
    if (x8_10 >= (__typeof__(x8_10))&data_16bb9cf) {
        goto L9f5264;
    }
n7:;
    x11_1 = x9_2->m0;
    x9_2 = x9_2 + 1;
    x12_1 = x8_10->m0;
    x8_10 = x8_10 + 1;
    if (x11_1 == x12_1) {
        goto L9f5294;
    }
    goto L9f5214;
L9f52b0:;
    x1_1 = &data_1cc6e10;
    goto L9f525c;
n9:;
    {
    auto c4_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    data_1ca1d70.sub_009d3b0();
    c4.on = false;
    }
    sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
    __cxa_guard_release(&data_1cab240);
    goto L9f5234;
}
}

namespace at_9f53e0 {
struct C_9f53e0_0;
struct C_9f53e0_1;
struct C_9f53e0_0 {
    void sub_09f2f10(void*);
    C_9f53e0_1* m0;
    Owner* m8;
};
struct C_9f53e0_1 {
    char _0[0x6d3];
    unsigned char m6d3;
};
void f_9f53e0(void* x0) {
    C_9f53e0_0 fr0;
    fr0.sub_09f2f10(x0);
    Owner* x19_1 = fr0.m8;
    fr0.m0->m6d3 = 1;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9f55d0 {
struct C_9f55d0;
struct C_9f55d0_1;
struct C_9f55d0_2;
struct C_9f55d0_3;
struct C_9f55d0 {
    void f_9f55d0();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x430];
    C_9f55d0_2* m6e8;
    Owner* m6f0;
};
struct C_9f55d0_1 {
    void sub_09f56f0();
};
struct C_9f55d0_2 {
    char _0[0x43c];
    unsigned short m43c;
    unsigned char m43e;
};
struct C_9f55d0_3 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_27(void*, void*, float) __asm__("placedv:27");
void C_9f55d0::f_9f55d0() {
    C_9f55d0_1* x19_2;
    C_9f55d0_2* x20_2;
    C_9f55d0_3 fr0;
    put<27, float>(&fr0, m2b0, -1.0f);
    Owner* x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x0_2 = m6f0;
    if (!x0_2) {
        x19_2 = nullptr;
    } else {
        x19_2 = (C_9f55d0_1*)x0_2->lock();
    }
    if (!x19_2) {
        x20_2 = nullptr;
    } else {
        x20_2 = m6e8;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_2))) {
        x20_2->m43c = 0;
        x20_2->m43e = 0;
    }
    x19_2->sub_09f56f0();
}
}

namespace at_9f8550 {
struct C_9f8550;
struct C_9f8550_1;
struct C_9f8550_2;
struct C_9f8550 {
    void sub_001de40() noexcept;
    void f_9f8550() noexcept;
    char _0[0x80];
    C_9f8550_1* m80;
    Owner* m88;
    char _90[0x218];
    void* m2a8;
    Owner* m2b0;
};
struct C_9f8550_1 {
    void sub_0fb6b70();
    char _0[0x140];
    C_9f8550_2* m140;
};
struct C_9f8550_2 {
    void sub_0fb8e20() noexcept;
};
void C_9f8550::f_9f8550() noexcept {
    Owner* x20_1;
    Owner* x20_2;
    C_9f8550_1* x21_1;
    C_9f8550_2* x22_1;
    x21_1 = m80;
    x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        x22_1 = x21_1->m140;
        if (x22_1) {
            x21_1->m140 = nullptr;
            x22_1->sub_0fb8e20();
            ::operator delete(x22_1);
            cw.on = true;
            x21_1->sub_0fb6b70();
            cw.on = false;
        }
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_9f8f90 {
struct C_9f8f90_0;
struct C_9f8f90_1;
struct C_9f8f90_0 {
    void* m0;
    Owner* m8;
    C_9f8f90_1* m10;
};
struct C_9f8f90_1 {
    char _0[0x58];
    unsigned char m58;
};
void sub_09f7d60(void*) noexcept;
void sub_09f9070(void*);
LOCAL void f_9f8f90(C_9f8f90_0* x0) {
    Owner* x0_1;
    Owner* x20_1;
    void* x21_1;
    x0_1 = x0->m8;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_09f7d60(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        cw.on = true;
        sub_09f9070(x21_1);
        cw.on = false;
    }
    x0->m10->m58 = 1;
    sub_09f7d60(x20_1);
}
}

namespace at_9f9920 {
struct C_9f9920;
struct C_9f9920_1;
struct C_9f9920_2;
struct C_9f9920 {
    void sub_0943e90(void*, void*, void*);
    void f_9f9920(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_9f9920_1 {
    void* m0;
    unsigned long m8;
};
struct C_9f9920_2 {
    void* m0;
    void* m8;
};
extern char data_16e83fc;
extern char data_1be79a0;
void C_9f9920::f_9f9920(void* x1) {
    C_9f9920_1 fr10;
    C_9f9920_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e83fc;
    fr10.m8 = 22;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be79a0;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_9faef0 {
struct C_9faef0;
struct C_9faef0_1;
struct C_9faef0_2;
struct C_9faef0_3;
struct C_9faef0_4;
struct C_9faef0_5;
struct C_9faef0_6;
struct C_9faef0 {
    unsigned f_9faef0(C_9faef0_5* x1, C_9faef0_6* x2);
    void* m0;
    C_9faef0_4* m8;
};
struct C_9faef0_1 {
    void* m0;
    C_9faef0_4* m8;
};
struct C_9faef0_2 {
    unsigned char m0;
};
struct C_9faef0_3 {
    unsigned char m0;
};
struct C_9faef0_4 {
    void sub_09f8c60();
};
struct C_9faef0_5 {
    void sub_09fafa0(void*);
};
struct C_9faef0_6 {
    C_9faef0_2* m0;
    void* m8;
};
extern C_9faef0_3 data_16cea31;
extern char data_16cea42;
unsigned C_9faef0::f_9faef0(C_9faef0_5* x1, C_9faef0_6* x2) {
    C_9faef0_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 17) {
        return 0;
    }
    C_9faef0_3* x10_3 = &data_16cea31;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16cea42) {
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
    C_9faef0_1 fr0;
    fr0.m0 = m0;
    C_9faef0_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_09fafa0(&fr0);
    fr0.m8->sub_09f8c60();
    return 1;
}
}

namespace at_9fd250 {
struct C_9fd250;
struct C_9fd250_1;
struct C_9fd250_2;
struct C_9fd250_3;
struct C_9fd250_4;
struct C_9fd250_5;
struct C_9fd250 {
    unsigned sub_09fd450();
    void f_9fd250();
    char _0[0x2a8];
    C_9fd250_2* m2a8;
};
struct C_9fd250_1 {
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
    virtual float v16(unsigned);
};
struct C_9fd250_2 {
    char _0[0xd8];
    C_9fd250_1* md8;
    Owner* me0;
    char _e8[0xc0];
    C_9fd250_3* m1a8;
    Owner* m1b0;
};
struct C_9fd250_3 {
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
struct C_9fd250_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_9fd250_5 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_24(void*, void*, void*, unsigned, float) __asm__("placedv:24");
extern char data_16dabdd;
void C_9fd250::f_9fd250() {
    C_9fd250_1* x0_2;
    C_9fd250_2* x0_3;
    C_9fd250_3* x0_4;
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    C_9fd250_2* x8_1;
    bool x9_12;
    C_9fd250_2* x9_5;
    bool x9_8;
    C_9fd250_4 fr10;
    C_9fd250_5 fr0;
    if (sub_09fd450() >> 0 & 1) {
        x8_1 = m2a8;
        x0_2 = x8_1->md8;
        x20_1 = x8_1->me0;
        if (x20_1) {
            x20_1->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            if (x20_1) {
                x20_1->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_2->v16(1);
        c4.on = false;
        }
        if (x20_1) {
            x20_1->__release_shared();
        }
        x0_3 = m2a8;
        fr0.m0 = &data_16dabdd;
        fr0.m8 = 3;
        put<24, unsigned long, unsigned, float>(&fr10, x0_3, (unsigned long)&fr0, 0, -1.0f);
        x20_2 = fr10.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
        x9_5 = m2a8;
        x0_4 = x9_5->m1a8;
        x19_2 = x9_5->m1b0;
        if (x19_2) {
            x19_2->__add_shared();
            x9_8 = isActive((const void*)x0_4);
            x0_4->m40 = x0_4->m40 & 0xfffffffe;
            if (x9_8 != isActive((const void*)x0_4)) {
                [&]() INLINE noexcept { x0_4->v10(); }();
            }
            x19_2->__release_shared();
        } else {
            x9_12 = isActive((const void*)x0_4);
            x0_4->m40 = x0_4->m40 & 0xfffffffe;
            if (x9_12 != isActive((const void*)x0_4)) {
                [&]() INLINE noexcept { x0_4->v10(); }();
            }
        }
    }
}
}

namespace at_9fd450 {
struct C_9fd450;
struct C_9fd450_1;
struct C_9fd450_2;
struct C_9fd450_3;
struct C_9fd450_4;
struct C_9fd450_5;
struct C_9fd450 {
    unsigned f_9fd450();
    char _0[0x80];
    C_9fd450_4* m80;
};
struct C_9fd450_1 {
    V4 m0;
};
struct C_9fd450_2 {
    char _0[0x4b8];
    C_9fd450_3* m4b8;
    Owner* m4c0;
};
struct C_9fd450_3 {
    char _0[0x80];
    C_9fd450_5* m80;
};
struct C_9fd450_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9fd450_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_9fd450_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9fd450_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_9fd450_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_9fd450::f_9fd450() {
    unsigned x20_4;
    C_9fd450_1* x22_2;
    C_9fd450_1* x8_6;
    C_9fd450_2* x19_1 = (C_9fd450_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_9fd450_3* x21_2 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (!x22_1) {
        x20_4 = 0;
    } else {
        C_9fd450_4* x20_2 = m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
            }
            x22_2 = &x20_2->mb0;
        } else {
            x22_2 = &data_1cc6e10;
        }
        C_9fd450_5* x20_3 = x21_2->m80;
        if (!x20_3) {
            x8_6 = &data_1cc6e10;
        } else {
            if (x20_3->me0 != 0) {
                [&]() INLINE noexcept { x20_3->sub_0fb63e0(); }();
            }
            x8_6 = &x20_3->mb0;
        }
        V4 q0_2 = vSub(x22_2->m0, x8_6->m0);
        x20_4 = vGet(vDot(q0_2, q0_2), 0) <= 64.0f;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_4;
}
}

namespace at_9fdd10 {
struct C_9fdd10;
struct C_9fdd10_1;
struct C_9fdd10_2;
struct C_9fdd10_3;
struct C_9fdd10 {
    C_9fdd10_3 f_9fdd10(unsigned long x1, void* x2, void* x3);
    char _0[0x90];
    unsigned m90;
};
struct C_9fdd10_1 {
    C_9fdd10_2* m0;
};
struct C_9fdd10_2 {
    char _0[0x80];
    void* m80;
};
struct C_9fdd10_3 {
    C_9fdd10_3() {}
    C_9fdd10_3(const C_9fdd10_3&);
    C_9fdd10_1* m0;
    Owner* m8;
};
void sub_094b0c0();
void lib_placed_sub_094b0c0(void*, void*, unsigned, void*, void*) __asm__("placed:sub_094b0c0");
LOCAL C_9fdd10_3 C_9fdd10::f_9fdd10(unsigned long x1, void* x2, void* x3) {
    C_9fdd10_1* x0_1;
    C_9fdd10_2* x8_1;
    void* x8_2;
    unsigned x9_1;
    C_9fdd10_3 result;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned, unsigned long, unsigned long))sub_094b0c0)((unsigned long)this, (unsigned)x1, (unsigned long)x2, (unsigned long)x3));
    x0_1 = result.m0;
    x8_1 = x0_1->m0;
    x9_1 = m90;
    x8_2 = x8_1->m80;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = result.m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1 == 0) {
        cw.on = true;
        ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 1);
        cw.on = false;
    } else {
        cw.on = true;
        ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
        cw.on = false;
    }
    return result;
}
}

namespace at_9fdf80 {
struct C_9fdf80;
struct C_9fdf80_1;
struct C_9fdf80_2;
struct C_9fdf80_3;
struct C_9fdf80_4;
struct C_9fdf80_5;
struct C_9fdf80 {
    unsigned f_9fdf80(C_9fdf80_4* x1, C_9fdf80_5* x2);
    void* m0;
};
struct C_9fdf80_1 {
    void* m0;
};
struct C_9fdf80_2 {
    unsigned char m0;
};
struct C_9fdf80_3 {
    unsigned char m0;
};
struct C_9fdf80_4 {
    void sub_09fe010(void*);
};
struct C_9fdf80_5 {
    C_9fdf80_2* m0;
    void* m8;
};
extern C_9fdf80_3 data_16bd825;
extern char data_16bd831;
unsigned C_9fdf80::f_9fdf80(C_9fdf80_4* x1, C_9fdf80_5* x2) {
    C_9fdf80_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 12) {
        return 0;
    }
    void* x10_2 = m0;
    C_9fdf80_3* x11_2 = &data_16bd825;
    C_9fdf80_1 fr8;
    do {
        if (x11_2 < (__typeof__(x11_2))&data_16bd831) {
            unsigned x13_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x14_1 = x11_2->m0;
            x11_2 = x11_2 + 1;
            if (x13_1 != x14_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x10_2;
        x1->sub_09fe010(&fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_9ff9f0 {
struct C_9ff9f0 {
    void sub_001de40();
    void f_9ff9f0();
    char _0[0x2d0];
    void* m2d0;
    Owner* m2d8;
};
void C_9ff9f0::f_9ff9f0() {
    Owner* x20_1 = m2d8;
    m2d0 = nullptr;
    m2d8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001de40();
}
}

}
// family 0x09f0ea0 _ZN3per9at_9f0ea08C_9f0ea08f_9f0ea0Ev
// family 0x09f1b00 _ZN3per9at_9f1b008f_9f1b00EPvm
// family 0x09f1e10 _ZN3per9at_9f1e108C_9f1e108f_9f1e10EPNS0_10C_9f1e10_6E
// family 0x09f2020 _ZN3per9at_9f20208C_9f20208f_9f2020Ev
// family 0x09f2be0 _ZN3per9at_9f2be08C_9f2be08f_9f2be0Ev
// family 0x09f2cc0 _ZN3per9at_9f2cc08C_9f2cc08f_9f2cc0Ev
// family 0x09f2f10 _ZN3per9at_9f2f108C_9f2f108f_9f2f10EPNS0_10C_9f2f10_2E
// family 0x09f3530 _ZN3per9at_9f35308C_9f35308f_9f3530EPv
// family 0x09f4070 _ZN3per9at_9f40708C_9f40708f_9f4070EPv
// family 0x09f41d0 _ZN3per9at_9f41d08C_9f41d08f_9f41d0Ej
// family 0x09f5130 _ZN3per9at_9f51308f_9f5130EPv
// family 0x09f51f0 _ZN3per9at_9f51f08C_9f51f08f_9f51f0Ev
// family 0x09f53e0 _ZN3per9at_9f53e08f_9f53e0EPv
// family 0x09f55d0 _ZN3per9at_9f55d08C_9f55d08f_9f55d0Ev
// family 0x09f8550 _ZN3per9at_9f85508C_9f85508f_9f8550Ev
// family 0x09f8f90 _ZN3per9at_9f8f908f_9f8f90EPNS0_10C_9f8f90_0E
// family 0x09f9920 _ZN3per9at_9f99208C_9f99208f_9f9920EPv
// family 0x09faef0 _ZN3per9at_9faef08C_9faef08f_9faef0EPNS0_10C_9faef0_5EPNS0_10C_9faef0_6E
// family 0x09fd250 _ZN3per9at_9fd2508C_9fd2508f_9fd250Ev
// family 0x09fd450 _ZN3per9at_9fd4508C_9fd4508f_9fd450Ev
// family 0x09fdd10 _ZN3per9at_9fdd108C_9fdd108f_9fdd10EmPvS2_
// family 0x09fdf80 _ZN3per9at_9fdf808C_9fdf808f_9fdf80EPNS0_10C_9fdf80_4EPNS0_10C_9fdf80_5E
// family 0x09ff9f0 _ZN3per9at_9ff9f08C_9ff9f08f_9ff9f0Ev
