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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_bd0440 {
struct C_bd0440_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_08316a0(void*);
void sub_0bd0500(void*, void*);
LOCAL void f_bd0440(C_bd0440_0* x0, void* x1, void* x2) {
    Owner* x19_1;
    void* x21_2;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m8;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        sub_0bd0500(x21_2, x2);
    }
    sub_08316a0(x19_1);
}
}

namespace at_bd0500 {
struct C_bd0500;
struct C_bd0500_1;
struct C_bd0500_2;
struct C_bd0500 {
    void f_bd0500(C_bd0500_2* x1);
    char _0[0x468];
    unsigned long m468;
    char _470[0x64];
    unsigned m4d4;
};
struct C_bd0500_1 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_bd0500_2 {
    char _0[0x10];
    C_bd0500_1* m10;
    Owner* m18;
};
void C_bd0500::f_bd0500(C_bd0500_2* x1) {
    Owner* x0_2;
    C_bd0500_1* x22_1;
    Owner* x0_1 = x1->m18;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x22_1 = nullptr;
    } else {
        x22_1 = x1->m10;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_2))) {
        m4d4 = x22_1->ma8;
        m468 = 0x1e00003d088889ul;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_bd0b70 {
struct C_bd0b70;
struct C_bd0b70_1;
struct C_bd0b70_2;
struct C_bd0b70 {
    void sub_0bd0c50(void*, void*, unsigned, void*, void*);
    void f_bd0b70(void* x1, void* x2, unsigned p3);
    char _0[0x494];
    float m494;
    unsigned m498;
    unsigned char m49c;
};
struct C_bd0b70_1 {
    void* m0;
    unsigned long m8;
};
struct C_bd0b70_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16b86ef;
extern char data_16cd137;
extern char data_16d904e;
extern char data_16dad42;
void C_bd0b70::f_bd0b70(void* x1, void* x2, unsigned p3) {
    C_bd0b70_1 fr10;
    C_bd0b70_2 fr0;
    unsigned long x3 = p3;
    unsigned x8_1 = m49c;
    if (x8_1 != 2) {
        if (x8_1 == 1) {
            fr10.m0 = &data_16dad42;
            fr10.m8 = 14;
            fr0.m0 = &data_16cd137;
            fr0.m8 = 12;
            sub_0bd0c50(x1, x2, (unsigned)x3 & 1, &fr10, &fr0);
            m494 = 0.1f;
            m498 = 655360;
            m49c = 2;
        }
    } else {
        if ((int)*(short*)((char*)this + 1176) >= (int)*(short*)((char*)this + 1178)) {
            fr10.m0 = &data_16d904e;
            fr10.m8 = 15;
            fr0.m0 = &data_16b86ef;
            fr0.m8 = 13;
            sub_0bd0c50(x1, x2, (unsigned)x3 & 1, &fr10, &fr0);
            m49c = 0;
        }
    }
}
}

namespace at_bd3710 {
struct C_bd3710;
struct C_bd3710_1;
struct C_bd3710 {
    void sub_001de40();
    void f_bd3710();
    char _0[0x528];
    void* m528;
    C_bd3710_1* m530;
};
struct C_bd3710_1 {
    void sub_0428620();
};
void sub_0428620(void*);
LOCAL void C_bd3710::f_bd3710() {
    m528 = nullptr;
    C_bd3710_1* x0_1 = m530;
    m530 = nullptr;
    x0_1->sub_0428620();
    sub_0428620(nullptr);
    sub_001de40();
}
}

namespace at_bd3970 {
struct C_bd3970 {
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
    void f_bd3970();
    char _8[0x517];
    unsigned char m51f;
};
void C_bd3970::f_bd3970() {
    if (m51f != 0) {
        return;
    }
    v24();
}
}

namespace at_bd3990 {
struct C_bd3990 {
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
    void f_bd3990();
    char _8[0x517];
    unsigned char m51f;
};
void C_bd3990::f_bd3990() {
    if (m51f == 0) {
        v25();
    }
    m51f = 0;
}
}

namespace at_bd3fd0 {
struct C_bd3fd0_3;
struct C_bd3fd0;
struct C_bd3fd0_1;
struct C_bd3fd0_2;
struct C_bd3fd0_3 {
    void sub_0bd4090() noexcept;
};
struct C_bd3fd0 {
    void sub_0bd40e0() noexcept;
    void f_bd3fd0() noexcept;
    char _0[0x80];
    C_bd3fd0_2* m80;
    char _88[0x2a8];
    C_bd3fd0_3 m330;
    char _331[0x1b3];
    short m4e4;
    short m4e6;
    char _4e8[0x4];
    short m4ec;
    short m4ee;
    char _4f0[0x10];
    void* m500;
    void* m508;
    char _510[0x8];
    short m518;
    short m51a;
};
struct C_bd3fd0_1 {
    void* m0;
    void* m8;
};
struct C_bd3fd0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bd3fd0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_bd3fd0_1 data_1cc6e10;
void C_bd3fd0::f_bd3fd0() noexcept {
    C_bd3fd0_1* x8_5;
    m330.sub_0bd4090();
    unsigned x8_1 = (unsigned)m4e4;
    if ((int)x8_1 < (int)m4e6) {
        m4e4 = x8_1 + 1;
    }
    unsigned x8_2 = (unsigned)m4ec;
    if ((int)x8_2 < (int)m4ee) {
        m4ec = x8_2 + 1;
    }
    unsigned x8_3 = (unsigned)m518;
    if ((int)x8_3 < (int)m51a) {
        m518 = x8_3 + 1;
    }
    sub_0bd40e0();
    C_bd3fd0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_5 = &x20_1->mb0;
    } else {
        x8_5 = &data_1cc6e10;
    }
    m508 = x8_5->m8;
    m500 = x8_5->m0;
}
}

namespace at_bd48f0 {
struct C_bd48f0;
struct C_bd48f0_1;
struct C_bd48f0_2;
struct C_bd48f0_3;
struct C_bd48f0_4;
struct C_bd48f0 {
    void f_bd48f0();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x20c];
    C_bd48f0_2* m2b8;
    Owner* m2c0;
    C_bd48f0_3* m2c8;
    char _2d0[0x8];
    C_bd48f0_4* m2d8;
    char _2e0[0x233];
    unsigned char m513;
    char _514[0x8];
    unsigned char m51c;
};
struct C_bd48f0_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_bd48f0_2 {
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
    virtual void v18(void*);
    void sub_10bd500(unsigned);
};
struct C_bd48f0_3 {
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
struct C_bd48f0_4 {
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
void C_bd48f0::f_bd48f0() {
    C_bd48f0_1 fr0;
    m2b8->sub_10bd500(1);
    m2c8->v21(0);
    m2d8->v21(0);
    C_bd48f0_2* x0_4 = m2b8;
    Owner* x20_1 = m2c0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x0_4) {
        unsigned x8_6 = ma8;
        fr0.m0 = 0x81803cc2;
        fr0.m4 = x8_6;
        fr0.m8 = nullptr;
        x0_4->v18(&fr0);
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    *(unsigned short*)((char*)this + 1297) = 257;
    m513 = 2;
    m51c = 0;
}
}

namespace at_bd4a00 {
struct C_bd4a00;
struct C_bd4a00_1;
struct C_bd4a00 {
    void f_bd4a00();
    char _0[0x2b8];
    C_bd4a00_1* m2b8;
};
struct C_bd4a00_1 {
    void sub_10bd500(unsigned);
};
void C_bd4a00::f_bd4a00() {
    m2b8->sub_10bd500(1);
    *(unsigned short*)((char*)this + 1297) = 0;
}
}

namespace at_bd4a80 {
struct C_bd4a80;
struct C_bd4a80_1;
struct C_bd4a80_2;
struct C_bd4a80_3;
struct C_bd4a80_4;
struct C_bd4a80 {
    void f_bd4a80();
    char _0[0x318];
    C_bd4a80_3* m318;
    char _320[0x1c0];
    unsigned long m4e0;
    char _4e8[0x2a];
    unsigned char m512;
    unsigned char m513;
    char _514[0x8];
    unsigned char m51c;
    char _51d[0x1];
    unsigned char m51e;
    char _51f[0x1];
    unsigned long m520;
};
struct C_bd4a80_1 {
    void* m0;
    unsigned long m8;
};
struct C_bd4a80_2 {
    void* m0;
    unsigned long m8;
};
struct C_bd4a80_3 {
    char _0[0x58];
    C_bd4a80_4* m58;
};
struct C_bd4a80_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16ba4da;
extern char data_16dc7b9;
void C_bd4a80::f_bd4a80() {
    C_bd4a80_1 fr10;
    C_bd4a80_2 fr0;
    m4e0 = 0xf00003d888889ul;
    *(unsigned short*)((char*)this + 1297) = 0;
    unsigned x8_5 = m513;
    if (x8_5 == 1) {
        m512 = x8_5;
    }
    C_bd4a80_3* x20_1 = m318;
    fr0.m0 = &data_16ba4da;
    fr0.m8 = 5;
    C_bd4a80_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_bd4a80_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m51c = 1;
    m520 = 0x25800003ada740eul;
    m51e = 0;
}
}

namespace at_bd4b60 {
struct C_bd4b60;
struct C_bd4b60_1;
struct C_bd4b60_2;
struct C_bd4b60_3;
struct C_bd4b60_4;
struct C_bd4b60 {
    void f_bd4b60();
    char _0[0x2b8];
    C_bd4b60_2* m2b8;
    char _2c0[0x8];
    C_bd4b60_3* m2c8;
    char _2d0[0x8];
    C_bd4b60_4* m2d8;
    char _2e0[0x18];
    C_bd4b60_1* m2f8;
};
struct C_bd4b60_1 {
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
struct C_bd4b60_2 {
    void sub_10bd500(unsigned);
};
struct C_bd4b60_3 {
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
struct C_bd4b60_4 {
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
void C_bd4b60::f_bd4b60() {
    m2b8->sub_10bd500(1);
    m2c8->v21(0);
    m2d8->v21(0);
    C_bd4b60_1* x0_4 = m2f8;
    bool x8_5 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_5 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
}
}

namespace at_bd4c10 {
struct C_bd4c10;
struct C_bd4c10_1;
struct C_bd4c10_2;
struct C_bd4c10_3;
struct C_bd4c10_4;
struct C_bd4c10_5;
struct C_bd4c10_6;
struct C_bd4c10_7;
struct C_bd4c10_8;
struct C_bd4c10 {
    void f_bd4c10();
    char _0[0x2b8];
    C_bd4c10_8* m2b8;
    char _2c0[0x8];
    C_bd4c10_3* m2c8;
    char _2d0[0x8];
    C_bd4c10_4* m2d8;
    char _2e0[0x18];
    C_bd4c10_5* m2f8;
    char _300[0x18];
    C_bd4c10_6* m318;
};
struct C_bd4c10_1 {
    void* m0;
    unsigned long m8;
};
struct C_bd4c10_2 {
    void* m0;
    unsigned long m8;
};
struct C_bd4c10_3 {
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
struct C_bd4c10_4 {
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
struct C_bd4c10_5 {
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
struct C_bd4c10_6 {
    char _0[0x58];
    C_bd4c10_7* m58;
};
struct C_bd4c10_7 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_bd4c10_8 {
    void sub_10bd500(unsigned);
};
extern char data_16dc7b9;
extern char data_16ea4f7;
void C_bd4c10::f_bd4c10() {
    C_bd4c10_1 fr10;
    C_bd4c10_2 fr0;
    m2b8->sub_10bd500(1);
    C_bd4c10_3* x0_2 = m2c8;
    x0_2->v21(0);
    C_bd4c10_4* x0_3 = m2d8;
    x0_3->v21(0);
    C_bd4c10_5* x0_4 = m2f8;
    bool x8_5 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_5 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
    C_bd4c10_6* x19_2 = m318;
    fr0.m0 = &data_16ea4f7;
    fr0.m8 = 5;
    C_bd4c10_7* x0_5 = x19_2->m58;
    if (x0_5) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_5->sub_10d4ee0(&fr10, &fr0);
        C_bd4c10_7* x0_6 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_6->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_bd62f0 {
struct C_bd62f0;
struct C_bd62f0_3;
struct C_bd62f0_1;
struct C_bd62f0_2;
struct C_bd62f0 {
    void f_bd62f0(C_bd62f0_2* x1);
    C_bd62f0_1* m0;
};
struct C_bd62f0_3 {
    void sub_0bd3a50(unsigned);
};
struct C_bd62f0_1 {
    char _0[0x330];
    C_bd62f0_3 m330;
};
struct C_bd62f0_2 {
    void* m0;
    Owner* m8;
};
void C_bd62f0::f_bd62f0(C_bd62f0_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_bd62f0_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m330.sub_0bd3a50(2);
        x19_1->__release_shared();
        x19_1->__release_shared();
        return;
    }
    x8_1->m330.sub_0bd3a50(2);
}
}

namespace at_bd6520 {
struct C_bd6520_4;
struct C_bd6520;
struct C_bd6520_1;
struct C_bd6520_2;
struct C_bd6520_3;
struct C_bd6520_5;
struct C_bd6520_4 {
    void sub_0bd3a50(unsigned) noexcept;
};
struct C_bd6520 {
    void f_bd6520(C_bd6520_3* x1) noexcept;
    char _0[0x2b8];
    C_bd6520_1* m2b8;
    char _2c0[0x38];
    C_bd6520_2* m2f8;
    char _300[0x30];
    C_bd6520_4 m330;
    char _331[0x1e0];
    unsigned char m511;
    unsigned char m512;
    unsigned char m513;
};
struct C_bd6520_1 {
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
    void sub_10bd500(unsigned) noexcept;
};
struct C_bd6520_2 {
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
struct C_bd6520_3 {
    C_bd6520_5* m0;
};
struct C_bd6520_5 {
    char _0[0xa0];
    unsigned short ma0;
};
void C_bd6520::f_bd6520(C_bd6520_3* x1) noexcept {
    C_bd6520_1* x0_1;
    C_bd6520_2* x0_3;
    unsigned long x8_4;
    bool x8_5;
    x0_1 = m2b8;
    x0_1->v21(0);
    m2b8->sub_10bd500(1);
    x8_4 = x1->m0->ma0;
    if ((unsigned)x8_4 != 0) {
        x0_3 = m2f8;
        m511 = 0;
        x8_5 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 & 0xfffffffe;
        if (x8_5 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
        x8_4 = 1;
    } else {
        m512 = 0;
    }
    m513 = (unsigned)x8_4;
    m330.sub_0bd3a50(1);
}
}

namespace at_bd6940 {
struct C_bd6940_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_0429200(void*) noexcept;
void sub_0bd6a10(void*);
LOCAL void f_bd6940(C_bd6940_0* x0) {
    Owner* x0_1;
    Owner* x19_1;
    void* x20_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_0429200(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0bd6a10(x20_2);
        cw.on = false;
    }
    sub_0429200(x19_1);
}
}

namespace at_bd6a10 {
struct C_bd6a10;
struct C_bd6a10_1;
struct C_bd6a10_3;
struct C_bd6a10_2;
struct C_bd6a10 {
    void sub_0bd6b00(void*, float) noexcept;
    void f_bd6a10() noexcept;
    char _0[0x528];
    C_bd6a10_1* m528;
    void* m530;
};
struct C_bd6a10_1 {
    char _0[0x80];
    C_bd6a10_2* m80;
};
struct C_bd6a10_3 {
};
struct C_bd6a10_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bd6a10_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_bd6a10::f_bd6a10() noexcept {
    void* x1_1;
    C_bd6a10_1* x8_1 = m528;
    void* x20_1 = m530;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    C_bd6a10_2* x20_2 = m528->m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x1_1 = &x20_2->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    sub_0bd6b00(x1_1, 0.44999998807907104f);
}
}

namespace at_bd76d0 {
struct C_bd76d0;
struct C_bd76d0_1;
struct C_bd76d0_2;
struct C_bd76d0 {
    void sub_0bd77b0(void*, void*, unsigned, void*, void*);
    void f_bd76d0(void* x1, void* x2, unsigned p3);
    char _0[0x514];
    float m514;
    unsigned m518;
    unsigned char m51c;
};
struct C_bd76d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_bd76d0_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16b86ef;
extern char data_16cd137;
extern char data_16d904e;
extern char data_16dad42;
void C_bd76d0::f_bd76d0(void* x1, void* x2, unsigned p3) {
    C_bd76d0_1 fr10;
    C_bd76d0_2 fr0;
    unsigned long x3 = p3;
    unsigned x8_1 = m51c;
    if (x8_1 != 2) {
        if (x8_1 == 1) {
            fr10.m0 = &data_16dad42;
            fr10.m8 = 14;
            fr0.m0 = &data_16cd137;
            fr0.m8 = 12;
            sub_0bd77b0(x1, x2, (unsigned)x3 & 1, &fr10, &fr0);
            m514 = 0.1f;
            m518 = 655360;
            m51c = 2;
        }
    } else {
        if ((int)*(short*)((char*)this + 1304) >= (int)*(short*)((char*)this + 1306)) {
            fr10.m0 = &data_16d904e;
            fr10.m8 = 15;
            fr0.m0 = &data_16b86ef;
            fr0.m8 = 13;
            sub_0bd77b0(x1, x2, (unsigned)x3 & 1, &fr10, &fr0);
            m51c = 0;
        }
    }
}
}

namespace at_bda3d0 {
struct C_bda3d0 {
    void sub_001de40();
    void f_bda3d0();
    char _0[0x3e0];
    void* m3e0;
    Owner* m3e8;
    void* m3f0;
    Owner* m3f8;
    void* m400;
    Owner* m408;
    void* m410;
    Owner* m418;
    void* m420;
    Owner* m428;
};
void C_bda3d0::f_bda3d0() {
    Owner* x20_1 = m3e8;
    m3e0 = nullptr;
    m3e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3f8;
    m3f0 = nullptr;
    m3f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m408;
    m400 = nullptr;
    m408 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m418;
    m410 = nullptr;
    m418 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m428;
    m420 = nullptr;
    m428 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    sub_001de40();
}
}

namespace at_bdaae0 {
struct C_bdaae0_4;
struct C_bdaae0_3;
struct C_bdaae0;
struct C_bdaae0_1;
struct C_bdaae0_2;
struct C_bdaae0_4 {
    void sub_0bdab30(unsigned);
};
struct C_bdaae0_3 {
};
struct C_bdaae0 {
    void f_bdaae0();
    char _0[0x80];
    C_bdaae0_1* m80;
    char _88[0x1c8];
    C_bdaae0_2* m250;
    char _258[0x8];
    C_bdaae0_3 m260;
    char _261[0x4f];
    C_bdaae0_4 m2b0;
};
struct C_bdaae0_1 {
    void sub_0fb68e0(void*);
};
struct C_bdaae0_2 {
    unsigned sub_0023660(void*);
};
void C_bdaae0::f_bdaae0() {
    C_bdaae0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m2b0.sub_0bdab30(m250->sub_0023660(nullptr) & 1);
}
}

namespace at_bdafd0 {
struct C_bdafd0;
struct C_bdafd0_1;
struct C_bdafd0_2;
struct C_bdafd0_3;
struct C_bdafd0_4;
struct C_bdafd0_5;
struct C_bdafd0 {
    void f_bdafd0();
    char _0[0x80];
    C_bdafd0_3* m80;
    char _88[0x328];
    void* m3b0;
    Owner* m3b8;
    char _3c0[0x30];
    C_bdafd0_1* m3f0;
    char _3f8[0x28];
    C_bdafd0_5* m420;
};
struct C_bdafd0_1 {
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
struct C_bdafd0_2 {
    void sub_002c1c0(void*, unsigned);
};
struct C_bdafd0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bdafd0_2 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_bdafd0_4 {
    void* m0;
    Owner* m8;
};
struct C_bdafd0_5 {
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
extern char data_1702158;
extern C_bdafd0_2 data_1cc6e10;
void C_bdafd0::f_bdafd0() {
    C_bdafd0_1* x0_2;
    C_bdafd0_2* x0_3;
    C_bdafd0_3* x19_2;
    Owner* x20_1;
    Owner* x8_4;
    C_bdafd0_4 fr0;
    m420->v21(0);
    x0_2 = m3f0;
    fr0.m0 = m3b0;
    x8_4 = m3b8;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_2 = m80;
    if (!x19_2) {
        x0_3 = &data_1cc6e10;
    } else {
        if (x19_2->me0 != 0) {
            [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
        }
        x0_3 = &x19_2->mb0;
    }
    x0_3->sub_002c1c0(&data_1702158, 0);
}
}

namespace at_bdb120 {
struct C_bdb120;
struct C_bdb120_1;
struct C_bdb120_2;
struct C_bdb120_3;
struct C_bdb120_4;
struct C_bdb120_5;
struct C_bdb120 {
    void f_bdb120();
    char _0[0x80];
    C_bdb120_3* m80;
    char _88[0x338];
    void* m3c0;
    Owner* m3c8;
    char _3d0[0x20];
    C_bdb120_1* m3f0;
    char _3f8[0x28];
    C_bdb120_5* m420;
};
struct C_bdb120_1 {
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
struct C_bdb120_2 {
    void sub_002c1c0(void*, unsigned);
};
struct C_bdb120_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bdb120_2 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_bdb120_4 {
    void* m0;
    Owner* m8;
};
struct C_bdb120_5 {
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
extern char data_1702158;
extern C_bdb120_2 data_1cc6e10;
void C_bdb120::f_bdb120() {
    C_bdb120_1* x0_2;
    C_bdb120_2* x0_3;
    C_bdb120_3* x19_2;
    Owner* x20_1;
    Owner* x8_4;
    C_bdb120_4 fr0;
    m420->v21(1);
    x0_2 = m3f0;
    fr0.m0 = m3c0;
    x8_4 = m3c8;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_2 = m80;
    if (!x19_2) {
        x0_3 = &data_1cc6e10;
    } else {
        if (x19_2->me0 != 0) {
            [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
        }
        x0_3 = &x19_2->mb0;
    }
    x0_3->sub_002c1c0(&data_1702158, 2);
}
}

namespace at_bdb260 {
struct C_bdb260_2;
struct C_bdb260;
struct C_bdb260_1;
struct C_bdb260_2 {
    void sub_0bdab30(unsigned);
};
struct C_bdb260 {
    void f_bdb260();
    char _0[0x250];
    C_bdb260_1* m250;
    char _258[0x58];
    C_bdb260_2 m2b0;
};
struct C_bdb260_1 {
    unsigned sub_0023490(void*);
};
void C_bdb260::f_bdb260() {
    if (!(m250->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    m2b0.sub_0bdab30(2);
}
}

namespace at_bdb2a0 {
struct C_bdb2a0;
struct C_bdb2a0_1;
struct C_bdb2a0_2;
struct C_bdb2a0_3;
struct C_bdb2a0 {
    void f_bdb2a0();
    char _0[0x3d0];
    void* m3d0;
    Owner* m3d8;
    char _3e0[0x10];
    C_bdb2a0_1* m3f0;
    char _3f8[0x28];
    C_bdb2a0_3* m420;
};
struct C_bdb2a0_1 {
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
struct C_bdb2a0_2 {
    void* m0;
    Owner* m8;
};
struct C_bdb2a0_3 {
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
void C_bdb2a0::f_bdb2a0() {
    C_bdb2a0_1* x0_2;
    Owner* x19_2;
    Owner* x8_4;
    C_bdb2a0_2 fr0;
    m420->v21(1);
    x0_2 = m3f0;
    fr0.m0 = m3d0;
    x8_4 = m3d8;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_bdb3a0 {
struct C_bdb3a0_1;
struct C_bdb3a0;
struct C_bdb3a0_2;
struct C_bdb3a0_1 {
    void sub_0bdab30(unsigned);
};
struct C_bdb3a0 {
    void f_bdb3a0();
    char _0[0x2b0];
    C_bdb3a0_1 m2b0;
    char _2b1[0x13f];
    C_bdb3a0_2* m3f0;
};
struct C_bdb3a0_2 {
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
void C_bdb3a0::f_bdb3a0() {
    if (m3f0->v23(0) >> 0 & 1) {
        m2b0.sub_0bdab30(0);
        return;
    }
}
}

namespace at_bdc480 {
struct C_bdc480_5;
struct C_bdc480;
struct C_bdc480_1;
struct C_bdc480_2;
struct C_bdc480_3;
struct C_bdc480_4;
struct C_bdc480_5 {
    void sub_0bdd110() noexcept;
};
struct C_bdc480 {
    void sub_001de40() noexcept;
    void f_bdc480() noexcept;
    char _0[0x470];
    C_bdc480_5 m470;
    char _471[0x57];
    unsigned char m4c8;
    char _4c9[0xf];
    C_bdc480_3* m4d8;
    unsigned m4e0;
};
struct C_bdc480_1 {
    char _0[0x4b8];
    C_bdc480_2* m4b8;
    Owner* m4c0;
};
struct C_bdc480_2 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_bdc480_3 {
    char _0[0x8];
    C_bdc480_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_bdc480_4 {
    void sub_10e98c0(unsigned) noexcept;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_bdc480::f_bdc480() noexcept {
    if (m4c8 != 0) {
        m4c8 = 0;
        C_bdc480_1* x20_1 = (C_bdc480_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_bdc480_2* x21_2 = x20_1->m4b8;
        Owner* x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x22_1) {
            x21_2->m1b8c = x21_2->m1b8c & 0xffffffef;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    m470.sub_0bdd110();
    C_bdc480_3* x8_8 = m4d8;
    if (x8_8 && m4e0 == x8_8->m130) {
        C_bdc480_4* x0_2 = x8_8->m8;
        if (x0_2) {
            x0_2->sub_10e98c0(x8_8->m58);
        }
    }
    sub_001de40();
}
}

namespace at_bdc840 {
struct C_bdc840_4;
struct C_bdc840_3;
struct C_bdc840;
struct C_bdc840_2;
struct C_bdc840_1;
struct C_bdc840_4 {
    void sub_0bdca30(unsigned);
};
struct C_bdc840_3 {
};
struct C_bdc840 {
    void f_bdc840();
    char _0[0x80];
    C_bdc840_1* m80;
    char _88[0x1d8];
    C_bdc840_3 m260;
    char _261[0x4f];
    C_bdc840_4 m2b0;
    char _2b1[0x1df];
    void* m490;
    void* m498;
    char _4a0[0x34];
    unsigned m4d4;
};
struct C_bdc840_2 {
    void* m0;
    void* m8;
    V4 m10;
};
struct C_bdc840_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*);
    char _0[0xb0];
    C_bdc840_2 mb0;
    char _d0[0x10];
    unsigned char me0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_bdc840_2 data_1cc6e10;
void C_bdc840::f_bdc840() {
    V4 q0_12;
    C_bdc840_1* x0_1;
    C_bdc840_1* x20_1;
    C_bdc840_1* x20_2;
    unsigned long x8_14;
    C_bdc840_2* x8_16;
    C_bdc840_2* x8_2;
    x0_1 = m80;
    if (!x0_1) {
        goto Lbdca0c;
    }
n1:;
    x0_1->sub_0fb68e0(&m260);
    x20_1 = m80;
    if (!x20_1) {
        goto Lbdca0c;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto Lbdc9f4;
    }
Lbdc870:;
    x8_2 = &x20_1->mb0;
Lbdc874:;
    q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    x8_14 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    x20_2 = m80;
    m4d4 = (unsigned)x8_14;
    if (!x20_2) {
        goto Lbdca18;
    }
n4:;
    if (x20_2->me0 != 0) {
        goto Lbdca00;
    }
Lbdc9cc:;
    x8_16 = &x20_2->mb0;
Lbdc9d0:;
    m498 = x8_16->m8;
    m490 = x8_16->m0;
    m2b0.sub_0bdca30(0);
    return;
Lbdc9f4:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    goto Lbdc870;
Lbdca00:;
    [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
    goto Lbdc9cc;
Lbdca0c:;
    x8_2 = &data_1cc6e10;
    goto Lbdc874;
Lbdca18:;
    x8_16 = &data_1cc6e10;
    goto Lbdc9d0;
}
}

namespace at_bdcfa0 {
struct C_bdcfa0;
struct C_bdcfa0_1;
struct C_bdcfa0_3;
struct C_bdcfa0_2;
struct C_bdcfa0 {
    C_bdcfa0_1 f_bdcfa0();
    char _0[0x8];
    C_bdcfa0_2* m8;
};
struct C_bdcfa0_1 {
    C_bdcfa0_1() {}
    C_bdcfa0_1(const C_bdcfa0_1&);
    void* m0;
};
struct C_bdcfa0_3 {
    void sub_0bdcff0();
};
struct C_bdcfa0_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_bdcfa0_3 m2b0;
};
C_bdcfa0_1 C_bdcfa0::f_bdcfa0() {
    C_bdcfa0_1 result;
    C_bdcfa0_2* x8_1 = m8;
    if ((x8_1->m40 & 0xc0000117) == 279) {
        x8_1->m2b0.sub_0bdcff0();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_bdd110 {
struct C_bdd110;
struct C_bdd110_1;
struct C_bdd110_2;
struct C_bdd110_3;
struct C_bdd110_4;
struct C_bdd110 {
    void f_bdd110();
    C_bdd110_2* m0;
    C_bdd110_1* m8;
    void* m10;
};
struct C_bdd110_1 {
    C_bdd110_4* m0;
    C_bdd110_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_bdd110_2 {
    char _0[0x8];
    C_bdd110_3* m8;
};
struct C_bdd110_3 {
    C_bdd110_4* m0;
};
struct C_bdd110_4 {
    char _0[0x8];
    C_bdd110_3* m8;
};
void C_bdd110::f_bdd110() {
    C_bdd110_1* x21_1;
    if (m10) {
        C_bdd110_2* x8_2 = m0;
        C_bdd110_1* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if ((void*)x20_1 != (void*)this) {
            do {
                x21_1 = x20_1->m8;
                Owner* x0_1 = x20_1->m18;
                if (x0_1) {
                    x0_1->__release_weak();
                }
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while ((void*)x21_1 != (void*)this);
        }
    }
}
}

namespace at_bde110 {
struct C_bde110_4;
struct C_bde110_5;
struct C_bde110;
struct C_bde110_1;
struct C_bde110_2;
struct C_bde110_3;
struct C_bde110_4 {
};
struct C_bde110_5 {
};
struct C_bde110 {
    void f_bde110();
    char _0[0x1b0];
    C_bde110_4 m1b0;
    char _1b1[0xff];
    C_bde110_5 m2b0;
    char _2b1[0x16f];
    void* m420;
    Owner* m428;
    char _430[0x20];
    void* m450;
    Owner* m458;
};
struct C_bde110_1 {
    void sub_0e3ea00(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_bde110_2 {
    void* m0;
    Owner* m8;
};
struct C_bde110_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16cedd5;
void C_bde110::f_bde110() {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x2_1;
    void* x4_1;
    void* x8_1;
    void* x8_6;
    Owner* x9_3;
    C_bde110_1 fr20;
    C_bde110_2 fr10;
    C_bde110_3 fr0;
    x8_1 = m420;
    x19_1 = m428;
    x2_1 = &m1b0;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr0.m0 = &data_16cedd5;
    x4_1 = &m2b0;
    fr0.m8 = 17;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr20.sub_0e3ea00(this, x2_1, &fr10, x4_1, &fr0);
    c4.on = false;
    }
    x8_6 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x19_2 = m458;
    m450 = x8_6;
    m458 = x9_3;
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

namespace at_bde710 {
struct C_bde710;
struct C_bde710_1;
struct C_bde710_2;
struct C_bde710_3;
struct C_bde710 {
    void sub_0be04a0(unsigned);
    void f_bde710();
    char _0[0x410];
    C_bde710_1* m410;
    char _418[0x8];
    C_bde710_2* m420;
    char _428[0x8];
    C_bde710_3* m430;
};
struct C_bde710_1 {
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
struct C_bde710_2 {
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
struct C_bde710_3 {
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
void C_bde710::f_bde710() {
    C_bde710_1* x0_1 = m410;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_bde710_2* x0_2 = m420;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_bde710_3* x0_3 = m430;
    x0_3->v21(1);
    sub_0be04a0(0);
}
}

namespace at_bde7f0 {
struct C_bde7f0_6;
struct C_bde7f0;
struct C_bde7f0_1;
struct C_bde7f0_2;
struct C_bde7f0_3;
struct C_bde7f0_4;
struct C_bde7f0_5;
struct C_bde7f0_6 {
};
struct C_bde7f0 {
    float sub_0be04a0(unsigned);
    void f_bde7f0();
    char _0[0x80];
    C_bde7f0_2* m80;
    char _88[0x418];
    void* m4a0;
    void* m4a8;
    char _4b0[0x10];
    float m4c0;
    char _4c4[0x14];
    C_bde7f0_6 m4d8;
};
struct C_bde7f0_1 {
    void* m0;
    void* m8;
};
struct C_bde7f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bde7f0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_bde7f0_3 {
    void sub_00a5a20(void*, void*, void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_bde7f0_4 {
    void sub_009d3b0();
};
struct C_bde7f0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_0fb63e0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c820a;
extern char data_1b50000;
extern C_bde7f0_4 data_1ca1d70;
extern C_bde7f0_5 data_1cab240;
extern C_bde7f0_1 data_1cc6e10;
void C_bde7f0::f_bde7f0() {
    C_bde7f0_1* x1_2;
    C_bde7f0_2* x20_1;
    C_bde7f0_2* x20_2;
    C_bde7f0_1* x8_2;
    C_bde7f0_3 fr0;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    m4a8 = x8_2->m8;
    m4a0 = x8_2->m0;
    m4c0 = 0.55f;
    sub_0be04a0(1);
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
    fr0.m0 = &data_16c820a;
    fr0.m8 = 20;
    x20_2 = m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            [&]() INLINE noexcept { ((float (*)(unsigned long))sub_0fb63e0)((unsigned long)x20_2); }();
        }
        x1_2 = &x20_2->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    fr0.sub_00a5a20(x1_2, nullptr, &m4d8, 1.0f, 1.0f);
}
}

namespace at_bdf040 {
struct C_bdf040_1;
struct C_bdf040;
struct C_bdf040_1 {
    void sub_0bdca30(unsigned);
};
struct C_bdf040 {
    void f_bdf040();
    char _0[0x2b0];
    C_bdf040_1 m2b0;
};
void C_bdf040::f_bdf040() {
    m2b0.sub_0bdca30(3);
}
}

namespace at_bdf050 {
struct C_bdf050_5;
struct C_bdf050;
struct C_bdf050_1;
struct C_bdf050_2;
struct C_bdf050_3;
struct C_bdf050_4;
struct C_bdf050_5 {
    void sub_0bdd110();
};
struct C_bdf050 {
    void f_bdf050();
    char _0[0x250];
    C_bdf050_4* m250;
    char _258[0x1b8];
    C_bdf050_1* m410;
    char _418[0x8];
    C_bdf050_2* m420;
    char _428[0x8];
    C_bdf050_3* m430;
    char _438[0x38];
    C_bdf050_5 m470;
    char _471[0xf];
    unsigned long m480;
    char _488[0x3c];
    float m4c4;
    char _4c8[0x4];
    int m4cc;
};
struct C_bdf050_1 {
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
struct C_bdf050_2 {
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
struct C_bdf050_3 {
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
struct C_bdf050_4 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_bdf050::f_bdf050() {
    C_bdf050_1* x0_1 = m410;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_bdf050_2* x0_2 = m420;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_bdf050_3* x0_3 = m430;
    x0_3->v21(0);
    m4c4 = 9.0f;
    unsigned long x8_8 = (long)m4cc;
    if ((int)x8_8 >= 1 && m480 >= x8_8) {
        C_bdf050_4* x0_4 = m250;
        if (x0_4 && x0_4->m78 != 4) {
            x0_4->sub_0022df0(nullptr);
        }
    }
    m470.sub_0bdd110();
}
}

namespace at_bdf130 {
struct C_bdf130_9;
struct C_bdf130_8;
struct C_bdf130;
struct C_bdf130_4;
struct C_bdf130_1;
struct C_bdf130_2;
struct C_bdf130_3;
struct C_bdf130_5;
struct C_bdf130_6;
struct C_bdf130_7;
struct C_bdf130_9 {
    void sub_0bdca30(unsigned);
};
struct C_bdf130_8 {
};
struct C_bdf130 {
    void f_bdf130();
    char _0[0x80];
    C_bdf130_1* m80;
    char _88[0x18];
    unsigned short ma0;
    char _a2[0x1be];
    C_bdf130_8 m260;
    char _261[0x4f];
    C_bdf130_9 m2b0;
    char _2b1[0x19f];
    C_bdf130_3* m450;
    char _458[0x38];
    void* m490;
    void* m498;
    char _4a0[0x24];
    float m4c4;
    char _4c8[0xc];
    unsigned m4d4;
};
struct C_bdf130_4 {
    void* m0;
    void* m8;
    V4 m10;
};
struct C_bdf130_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*);
    char _0[0xb0];
    C_bdf130_4 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_bdf130_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_bdf130_3 {
    char _0[0x58];
    C_bdf130_2* m58;
};
struct C_bdf130_5 {
    void* m0;
    unsigned long m8;
};
struct C_bdf130_6 {
    void* m0;
    unsigned long m8;
};
struct C_bdf130_7 {
    float m0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern char data_16dc7b9;
extern char data_16dfeba;
extern C_bdf130_4 data_1cc6e10;
extern C_bdf130_7 data_1cc6e88;
void C_bdf130::f_bdf130() {
    V4 q0_15;
    float s0_2;
    float s0_3;
    C_bdf130_1* x0_1;
    C_bdf130_2* x0_3;
    C_bdf130_2* x0_4;
    C_bdf130_3* x19_2;
    C_bdf130_1* x20_1;
    C_bdf130_1* x20_2;
    unsigned long x8_18;
    C_bdf130_4* x8_20;
    C_bdf130_4* x8_6;
    C_bdf130_5 fr10;
    C_bdf130_6 fr0;
    if (ma0 != 564) {
        goto Lbdf37c;
    }
n1:;
    s0_2 = m4c4 - data_1cc6e88.m0;
    s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m4c4 = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        goto Lbdf37c;
    }
n3:;
    x0_1 = m80;
    if (!x0_1) {
        goto Lbdf3a8;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
    x20_1 = m80;
    if (!x20_1) {
        goto Lbdf3a8;
    }
n5:;
    if (x20_1->me0 != 0) {
        goto Lbdf390;
    }
Lbdf1b0:;
    x8_6 = &x20_1->mb0;
Lbdf1b4:;
    q0_15 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_6->m10);
    x8_18 = (long)(atan2f(vGet(q0_15, 0), vGet(q0_15, 2)) * 2147483648.0f / 3.1415927410125732f);
    x20_2 = m80;
    m4d4 = (unsigned)x8_18;
    if (!x20_2) {
        goto Lbdf3b4;
    }
n7:;
    if (x20_2->me0 != 0) {
        goto Lbdf39c;
    }
Lbdf30c:;
    x8_20 = &x20_2->mb0;
Lbdf310:;
    m498 = x8_20->m8;
    m490 = x8_20->m0;
    m2b0.sub_0bdca30(0);
    x19_2 = m450;
    fr0.m0 = &data_16dfeba;
    fr0.m8 = 5;
    x0_3 = x19_2->m58;
    if (!x0_3) {
        goto Lbdf37c;
    }
n9:;
    fr10.m0 = &data_16dc7b9;
    fr10.m8 = 5;
    x0_3->sub_10d4ee0(&fr10, &fr0);
    x0_4 = x19_2->m58;
    fr10.m0 = &data_16dc7b9;
    fr10.m8 = 5;
    x0_4->sub_10d4410(&fr10, &fr0);
Lbdf37c:;
    return;
Lbdf390:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    goto Lbdf1b0;
Lbdf39c:;
    [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
    goto Lbdf30c;
Lbdf3a8:;
    x8_6 = &data_1cc6e10;
    goto Lbdf1b4;
Lbdf3b4:;
    x8_20 = &data_1cc6e10;
    goto Lbdf310;
}
}

namespace at_bdf3d0 {
struct C_bdf3d0_0;
struct C_bdf3d0_1;
struct C_bdf3d0_0 {
    char _0[0x415];
    unsigned char m415;
};
struct C_bdf3d0_1 {
    C_bdf3d0_0* m0;
    Owner* m8;
};
void sub_0bdf490(void*);
LOCAL void f_bdf3d0(C_bdf3d0_1* x0) {
    Owner* x19_1;
    C_bdf3d0_0* x20_2;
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
        x20_2->m415 = 1;
    }
    sub_0bdf490(x19_1);
}
}

}
// family 0x0bd0440 _ZN3per9at_bd04408f_bd0440EPNS0_10C_bd0440_0EPvS3_
// family 0x0bd0500 _ZN3per9at_bd05008C_bd05008f_bd0500EPNS0_10C_bd0500_2E
// family 0x0bd0b70 _ZN3per9at_bd0b708C_bd0b708f_bd0b70EPvS2_j
// family 0x0bd3710 _ZN3per9at_bd37108C_bd37108f_bd3710Ev
// family 0x0bd3970 _ZN3per9at_bd39708C_bd39708f_bd3970Ev
// family 0x0bd3990 _ZN3per9at_bd39908C_bd39908f_bd3990Ev
// family 0x0bd3fd0 _ZN3per9at_bd3fd08C_bd3fd08f_bd3fd0Ev
// family 0x0bd48f0 _ZN3per9at_bd48f08C_bd48f08f_bd48f0Ev
// family 0x0bd4a00 _ZN3per9at_bd4a008C_bd4a008f_bd4a00Ev
// family 0x0bd4a80 _ZN3per9at_bd4a808C_bd4a808f_bd4a80Ev
// family 0x0bd4b60 _ZN3per9at_bd4b608C_bd4b608f_bd4b60Ev
// family 0x0bd4c10 _ZN3per9at_bd4c108C_bd4c108f_bd4c10Ev
// family 0x0bd62f0 _ZN3per9at_bd62f08C_bd62f08f_bd62f0EPNS0_10C_bd62f0_2E
// family 0x0bd6520 _ZN3per9at_bd65208C_bd65208f_bd6520EPNS0_10C_bd6520_3E
// family 0x0bd6940 _ZN3per9at_bd69408f_bd6940EPNS0_10C_bd6940_0E
// family 0x0bd6a10 _ZN3per9at_bd6a108C_bd6a108f_bd6a10Ev
// family 0x0bd76d0 _ZN3per9at_bd76d08C_bd76d08f_bd76d0EPvS2_j
// family 0x0bda3d0 _ZN3per9at_bda3d08C_bda3d08f_bda3d0Ev
// family 0x0bdaae0 _ZN3per9at_bdaae08C_bdaae08f_bdaae0Ev
// family 0x0bdafd0 _ZN3per9at_bdafd08C_bdafd08f_bdafd0Ev
// family 0x0bdb120 _ZN3per9at_bdb1208C_bdb1208f_bdb120Ev
// family 0x0bdb260 _ZN3per9at_bdb2608C_bdb2608f_bdb260Ev
// family 0x0bdb2a0 _ZN3per9at_bdb2a08C_bdb2a08f_bdb2a0Ev
// family 0x0bdb3a0 _ZN3per9at_bdb3a08C_bdb3a08f_bdb3a0Ev
// family 0x0bdc480 _ZN3per9at_bdc4808C_bdc4808f_bdc480Ev
// family 0x0bdc840 _ZN3per9at_bdc8408C_bdc8408f_bdc840Ev
// family 0x0bdcfa0 _ZN3per9at_bdcfa08C_bdcfa08f_bdcfa0Ev
// family 0x0bdd110 _ZN3per9at_bdd1108C_bdd1108f_bdd110Ev
// family 0x0bde110 _ZN3per9at_bde1108C_bde1108f_bde110Ev
// family 0x0bde710 _ZN3per9at_bde7108C_bde7108f_bde710Ev
// family 0x0bde7f0 _ZN3per9at_bde7f08C_bde7f08f_bde7f0Ev
// family 0x0bdf040 _ZN3per9at_bdf0408C_bdf0408f_bdf040Ev
// family 0x0bdf050 _ZN3per9at_bdf0508C_bdf0508f_bdf050Ev
// family 0x0bdf130 _ZN3per9at_bdf1308C_bdf1308f_bdf130Ev
// family 0x0bdf3d0 _ZN3per9at_bdf3d08f_bdf3d0EPNS0_10C_bdf3d0_1E
