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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT ios_base { void init(void*); };
}}

namespace per {
namespace at_828a0 {
struct C_828a0;
struct C_828a0_1;
struct C_828a0 {
    void f_828a0();
    char _0[0x8];
    C_828a0_1* m8;
};
struct C_828a0_1 {
    char _0[0x2e0];
    unsigned char m2e0;
};
void sub_00828b0(unsigned);
void C_828a0::f_828a0() {
    sub_00828b0(m8->m2e0);
}
}

namespace at_828b0 {
struct C_828b0_0 {
    unsigned long m0;
};
void sub_0dee060(unsigned long);
void sub_0dee290(unsigned);
void sub_0df2360(unsigned long);
void sub_0df2840(unsigned long);
extern C_828b0_0 data_1cbb110;
void f_828b0(unsigned char p0) {
    unsigned long x0_12;
    unsigned long x0_4;
    unsigned long x0_8;
    unsigned long x19_1;
    unsigned long x19_1a;
    unsigned long x20_1;
    unsigned long x20_2;
    unsigned long x20_3;
    unsigned x8_1;
    x8_1 = p0;
    if (x8_1 != 2) {
        if (x8_1 != 1) {
            if (x8_1 == 0) {
                x19_1 = data_1cbb110.m0;
                if (x19_1 == 0) {
                    x0_12 = (unsigned long)::operator new(464);
                    x19_1 = x0_12;
                    {
                    auto c15_ = [&]() INLINE {
                        ::operator delete((void*)x19_1);
                    };
                    Guard<decltype(c15_)> c15{c15_, true};
                    sub_0dee290((unsigned)x0_12);
                    c15.on = false;
                    }
                    x20_3 = data_1cbb110.m0;
                    data_1cbb110.m0 = x19_1;
                    if (x20_3 != 0) {
                        sub_0dee060(x20_3);
                        ::operator delete((void*)x20_3);
                        x19_1 = data_1cbb110.m0;
                    }
                }
                sub_0df2360(x19_1);
                return;
            }
            return;
        }
        x19_1a = data_1cbb110.m0;
        if (x19_1a == 0) {
            x0_8 = (unsigned long)::operator new(464);
            x19_1a = x0_8;
            {
            auto c14_ = [&]() INLINE {
                ::operator delete((void*)x19_1a);
            };
            Guard<decltype(c14_)> c14{c14_, true};
            sub_0dee290((unsigned)x0_8);
            c14.on = false;
            }
            x20_2 = data_1cbb110.m0;
            data_1cbb110.m0 = x19_1a;
            if (x20_2 != 0) {
                sub_0dee060(x20_2);
                ::operator delete((void*)x20_2);
                x19_1a = data_1cbb110.m0;
            }
        }
        sub_0df2840(x19_1a);
        return;
    }
    if (data_1cbb110.m0 != 0) {
        return;
    }
    x0_4 = (unsigned long)::operator new(464);
    {
    auto c13_ = [&]() INLINE {
        ::operator delete((void*)x0_4);
    };
    Guard<decltype(c13_)> c13{c13_, true};
    sub_0dee290((unsigned)x0_4);
    c13.on = false;
    }
    x20_1 = data_1cbb110.m0;
    data_1cbb110.m0 = x0_4;
    if (x20_1 != 0) {
        sub_0dee060(x20_1);
        ::operator delete((void*)x20_1);
        return;
    }
}
}

namespace at_84120 {
struct C_84120;
struct C_84120_1;
struct C_84120 {
    void f_84120();
    char _0[0x8];
    C_84120_1* m8;
};
struct C_84120_1 {
    char _0[0x2e0];
    unsigned char m2e0;
};
void C_84120::f_84120() {
    m8->m2e0 = 0;
}
}

namespace at_841c0 {
struct C_841c0;
struct C_841c0_1;
struct C_841c0 {
    void f_841c0();
    char _0[0x8];
    C_841c0_1* m8;
};
struct C_841c0_1 {
    char _0[0x2e0];
    unsigned char m2e0;
};
void C_841c0::f_841c0() {
    m8->m2e0 = 1;
}
}

namespace at_84ff0 {
struct C_84ff0 {
    void sub_001de40();
    void f_84ff0();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
};
void C_84ff0::f_84ff0() {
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
    sub_001de40();
}
}

namespace at_858c0 {
struct C_858c0;
struct C_858c0_1;
struct C_858c0_2;
struct C_858c0 {
    V4 f_858c0() noexcept;
    char _0[0x80];
    C_858c0_2* m80;
};
struct C_858c0_1 {
    V4 m0;
};
struct C_858c0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_858c0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_858c0_1 data_1cc6e10;
V4 C_858c0::f_858c0() noexcept {
    C_858c0_1* x8_2;
    C_858c0_2* x19_1 = m80;
    if (x19_1) {
        if (x19_1->me0 != 0) {
            x19_1->sub_0fb63e0();
        }
        x8_2 = &x19_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return vAdd(x8_2->m0, vMake(0.0f, 2.25f, 0.0f, 0.0f));
}
}

namespace at_85920 {
struct C_85920;
struct C_85920_1;
struct C_85920_2;
struct C_85920_3;
struct C_85920_4;
struct C_85920_5;
struct C_85920_6;
struct C_85920_7;
struct C_85920_8;
struct C_85920 {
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
    virtual V4 v39(void*, unsigned, unsigned, unsigned);
    void f_85920(void* x1, unsigned p2, unsigned p3, unsigned p4);
    char _8[0x78];
    C_85920_5* m80;
    char _88[0x90];
    C_85920_4* m118;
    C_85920_4* m120;
};
struct C_85920_1 {
    Wide m0;
};
struct C_85920_2 {
    Wide m0;
};
struct C_85920_3 {
    void sub_089d880(void*, float);
    V4 m0;
};
struct C_85920_4 {
    C_85920_6* m0;
};
struct C_85920_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_85920_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_85920_6 {
    char _0[0x1c];
    unsigned m1c;
    C_85920_7* m20;
};
struct C_85920_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_85920_8* v9(unsigned);
};
struct C_85920_8 {
    float m0;
    float m4;
    float m8;
};
extern C_85920_1 data_1cc6e10;
void C_85920::f_85920(void* x1, unsigned p2, unsigned p3, unsigned p4) {
    C_85920_1* x8_3;
    C_85920_2 fr10;
    C_85920_3 fr0;
    C_85920_4* x8_1 = m118;
    if (m120 == x8_1) {
        C_85920_5* x24_1 = m80;
        if (x24_1) {
            if (x24_1->me0 != 0) {
                [&]() INLINE noexcept { x24_1->sub_0fb63e0(); }();
            }
            x8_3 = &x24_1->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        put16(fr10.m0, x8_3->m0);
    } else {
        C_85920_6* x8_5 = x8_1->m0;
        C_85920_7* x0_1 = x8_5->m20;
        unsigned x1_1 = x8_5->m1c;
        C_85920_8* x0_2;
        [&]() INLINE noexcept { x0_2 = x0_1->v9(x1_1); }();
        *(V4*)&fr10.m0 = vPut(vPut(vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_2->m0), 1, x0_2->m4), 2, x0_2->m8);
    }
    fr0.m0 = v39(x1, p2, p3, p4);
    fr0.sub_089d880(&fr10, 10.800000190734863f);
}
}

namespace at_85cd0 {
struct C_85cd0;
struct C_85cd0_1;
struct C_85cd0_2;
struct C_85cd0_3;
struct C_85cd0_4;
struct C_85cd0_5;
struct C_85cd0 {
    void f_85cd0(void* x1, C_85cd0_3* x2, C_85cd0_4* x3, C_85cd0_5* x4);
    char _0[0x8];
    C_85cd0_1* m8;
};
struct C_85cd0_1 {
    C_85cd0_2* m0;
};
struct C_85cd0_2 {
    char _0[0x140];
    void* m140;
};
struct C_85cd0_3 {
    unsigned char m0;
};
struct C_85cd0_4 {
    unsigned m0;
};
struct C_85cd0_5 {
    unsigned m0;
};
void C_85cd0::f_85cd0(void* x1, C_85cd0_3* x2, C_85cd0_4* x3, C_85cd0_5* x4) {
    C_85cd0_1* x0_1 = m8;
    C_85cd0_2* x8_1 = x0_1->m0;
    unsigned long x3_1 = x3->m0;
    unsigned long x4_1 = x4->m0;
    void* x5_1 = x8_1->m140;
    ((void (*)(unsigned long, unsigned long, unsigned, unsigned, unsigned))x5_1)((unsigned long)x0_1, (unsigned long)x1, x2->m0, (unsigned)x3_1, (unsigned)x4_1);
}
}

namespace at_85d60 {
struct C_85d60;
struct C_85d60_1;
struct C_85d60_2;
struct C_85d60_3;
struct C_85d60_4;
struct C_85d60_5;
struct C_85d60 {
    void f_85d60(void* x1, C_85d60_3* x2, C_85d60_4* x3, C_85d60_5* x4);
    char _0[0x8];
    C_85d60_1* m8;
};
struct C_85d60_1 {
    C_85d60_2* m0;
};
struct C_85d60_2 {
    char _0[0x138];
    void* m138;
};
struct C_85d60_3 {
    unsigned char m0;
};
struct C_85d60_4 {
    unsigned m0;
};
struct C_85d60_5 {
    unsigned m0;
};
void C_85d60::f_85d60(void* x1, C_85d60_3* x2, C_85d60_4* x3, C_85d60_5* x4) {
    C_85d60_1* x0_1 = m8;
    C_85d60_2* x8_1 = x0_1->m0;
    unsigned long x3_1 = x3->m0;
    unsigned long x4_1 = x4->m0;
    void* x5_1 = x8_1->m138;
    ((void (*)(unsigned long, unsigned long, unsigned, unsigned, unsigned))x5_1)((unsigned long)x0_1, (unsigned long)x1, x2->m0, (unsigned)x3_1, (unsigned)x4_1);
}
}

namespace at_869a0 {
struct C_869a0;
struct C_869a0_1;
struct C_869a0_2;
struct C_869a0 {
    C_869a0_1 f_869a0();
    char _0[0x8];
    C_869a0_2* m8;
};
struct C_869a0_1 {
    C_869a0_1() {}
    C_869a0_1(const C_869a0_1&);
    void* m0;
};
struct C_869a0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_869a0_1 C_869a0::f_869a0() {
    C_869a0_1 result;
    C_869a0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v37();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_87b60 {
struct C_87b60;
struct C_87b60_1;
struct C_87b60 {
    void f_87b60(void* x1);
    C_87b60_1* m0;
    Owner* m8;
};
struct C_87b60_1 {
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
    virtual void v38(void*);
    char _8[0x3b];
    unsigned char m43;
    char _44[0x288];
    unsigned char m2cc;
};
void C_87b60::f_87b60(void* x1) {
    C_87b60_1* x8_1 = m0;
    Owner* x19_1 = m8;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        if (x19_1) {
            x19_1->__release_shared();
        }
        return;
    }
    unsigned x22_1 = m0->m2cc;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x22_1 == 0) {
        m0->v38(x1);
        return;
    }
}
}

namespace at_8b340 {
struct C_8b340;
struct C_8b340_1;
struct C_8b340_2;
struct C_8b340_3;
struct C_8b340_4;
struct C_8b340 {
    void f_8b340() noexcept;
    char _0[0x2b8];
    C_8b340_2* m2b8;
    char _2c0[0x8];
    C_8b340_3* m2c8;
};
struct C_8b340_1 {
    void* m0;
    unsigned long m8;
};
struct C_8b340_2 {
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
struct C_8b340_3 {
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
struct C_8b340_4 {
    bool sub_0dfa920(void*) noexcept;
};
extern char data_16d6b8e;
extern C_8b340_4 data_1cc1120;
void C_8b340::f_8b340() noexcept {
    C_8b340_1 fr0;
    fr0.m0 = &data_16d6b8e;
    fr0.m8 = 21;
    bool x20_1 = data_1cc1120.sub_0dfa920(&fr0);
    C_8b340_2* x0_4 = m2b8;
    bool x8_4 = isActive((const void*)x0_4);
    x0_4->m40 = (x20_1 == 0 ? x0_4->m40 & 0xfffffffe : x0_4->m40 | 1);
    if (x8_4 != isActive((const void*)x0_4)) {
        x0_4->v10();
    }
    C_8b340_3* x0_5 = m2c8;
    bool x8_9 = isActive((const void*)x0_5);
    x0_5->m40 = (x20_1 != 0 ? x0_5->m40 & 0xfffffffe : x0_5->m40 | 1);
    if (x8_9 != isActive((const void*)x0_5)) {
        x0_5->v10();
    }
}
}

namespace at_8b5a0 {
struct C_8b5a0_2;
struct C_8b5a0;
struct C_8b5a0_1;
struct C_8b5a0_2 {
    void sub_008ab00(unsigned);
};
struct C_8b5a0 {
    void f_8b5a0();
    char _0[0x300];
    C_8b5a0_2 m300;
    char _301[0x17c];
    unsigned char m47d;
    char _47e[0x6];
    short m484;
    short m486;
    char _488[0x10];
    unsigned char m498;
};
struct C_8b5a0_1 {
    void sub_008ba60(void*);
    char _0[0x8];
    Owner* m8;
};
void C_8b5a0::f_8b5a0() {
    Owner* x20_1;
    unsigned x8_1;
    unsigned x9_1;
    C_8b5a0_1 fr0;
    x8_1 = (unsigned)m484;
    x9_1 = (unsigned)m486;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m484 = x8_1;
    }
    if (m47d != 0) {
        if ((int)(short)x8_1 >= (int)x9_1) {
            if (m498 == 0) {
                fr0.sub_008ba60(this);
                x20_1 = fr0.m8;
                if (x20_1) {
                    x20_1->__release_shared();
                }
            }
L8b5f4:;
            m300.sub_008ab00(3);
        }
    } else {
        goto L8b5f4;
    }
}
}

namespace at_8b660 {
struct C_8b660;
struct C_8b660_1;
struct C_8b660_2;
struct C_8b660_3;
struct C_8b660_4;
struct C_8b660_5;
struct C_8b660_6;
struct C_8b660 {
    void f_8b660() noexcept;
    char _0[0x2b8];
    C_8b660_3* m2b8;
    char _2c0[0x8];
    C_8b660_4* m2c8;
    char _2d0[0x18];
    C_8b660_5* m2e8;
};
struct C_8b660_1 {
    void* m0;
    unsigned long m8;
};
struct C_8b660_2 {
    void* m0;
    unsigned long m8;
};
struct C_8b660_3 {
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
struct C_8b660_4 {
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
struct C_8b660_5 {
    char _0[0x58];
    C_8b660_6* m58;
};
struct C_8b660_6 {
    void sub_10d4410(void*, void*) noexcept;
    void sub_10d4ee0(void*, void*) noexcept;
};
extern char data_16dc7b9;
extern char data_16e199a;
void C_8b660::f_8b660() noexcept {
    C_8b660_1 fr10;
    C_8b660_2 fr0;
    C_8b660_3* x0_1 = m2b8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_8b660_4* x0_2 = m2c8;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_5 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    C_8b660_5* x19_2 = m2e8;
    fr0.m0 = &data_16e199a;
    fr0.m8 = 7;
    C_8b660_6* x0_3 = x19_2->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4ee0(&fr10, &fr0);
        C_8b660_6* x0_4 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_8be20 {
struct C_8be20;
struct C_8be20_2;
struct C_8be20_1;
struct C_8be20 {
    void f_8be20(void* x1, void* x2);
    unsigned char m0;
    char _1[0x7f];
    void* m80;
};
struct C_8be20_2 {
};
struct C_8be20_1 {
    void sub_008beb0(void*);
    void sub_008bf90() noexcept;
    void sub_0822c20(void*, void*);
    char _0[0x58];
    C_8be20_2 m58;
    char _59[0x97];
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_8be20::f_8be20(void* x1, void* x2) {
    C_8be20_1 fr0;
    m0 = 0;
    m80 = nullptr;
    fr0.sub_008beb0(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.sub_008bf90();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr0.m58);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.sub_0822c20(x1, x2);
    c3.on = false;
    }
    fr0.sub_008bf90();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr0.m58);
}
}

namespace at_8beb0 {
struct C_8beb0_1;
struct C_8beb0_0;
struct C_8beb0_1 {
};
struct C_8beb0_0 {
    void* m0;
    C_8beb0_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void sub_008c0e0(void*, void*);
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1b56138;
extern char data_1b56168;
extern char data_1b561b8;
void f_8beb0(C_8beb0_0* x0, void* x1) {
    x0->m58 = ((char*)&data_1b561b8 + 40);
    x0->m0 = &data_1b561b8;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(nullptr);
    cw.on = false;
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
    x0->m0 = &data_1b56168;
    x0->m58 = ((char*)&data_1b56168 + 40);
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1b56138);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_008c0e0(&x0->m8, x1);
    c6.on = false;
    }
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x0->m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1b56138);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(&x0->m8);
    c7.on = false;
    }
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
}
}

namespace at_8bf90 {
struct C_8bf90_1;
struct C_8bf90;
struct C_8bf90_1 {
};
struct C_8bf90 {
    void f_8bf90() noexcept;
    void* m0;
    C_8bf90_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
extern char data_1b56138;
extern char data_1b56168;
void C_8bf90::f_8bf90() noexcept {
    m0 = &data_1b56168;
    m58 = ((char*)&data_1b56168 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b56138);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b56138);
}
}

namespace at_8c010 {
struct C_8c010_1;
struct C_8c010;
struct C_8c010_1 {
};
struct C_8c010 {
    void sub_008bf90();
    void f_8c010();
    char _0[0x58];
    C_8c010_1 m58;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_8c010::f_8c010() {
    sub_008bf90();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m58);
}
}

namespace at_8c040 {
struct C_8c040_1;
struct C_8c040;
struct C_8c040_1 {
};
struct C_8c040 {
    void sub_008bf90();
    void f_8c040();
    char _0[0x58];
    C_8c040_1 m58;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
void C_8c040::f_8c040() {
    sub_008bf90();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m58);
    ::operator delete(this);
}
}

namespace at_8c070 {
struct C_8c070_0 {
    void* m0;
};
void sub_008bf90(unsigned long);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(unsigned long) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_8c070(C_8c070_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_008bf90(x19_1);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_1 + 88);
}
}

namespace at_8c0a0 {
struct C_8c0a0_0 {
    void* m0;
};
void sub_008bf90(unsigned long);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(unsigned long) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_8c0a0(C_8c0a0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_008bf90(x19_1);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_1 + 88);
    ::operator delete((void*)x19_1);
}
}

namespace at_8c0e0 {
struct C_8c0e0;
struct C_8c0e0_1;
struct C_8c0e0 {
    void f_8c0e0(C_8c0e0_1* x1);
    void* m0;
    char _8[0x8];
    unsigned long m10;
    unsigned long m18;
    void* m20;
    unsigned long m28;
    unsigned long m30;
    void* m38;
    unsigned char m40;
    char _41[0x7];
    C_8c0e0_1* m48;
};
struct C_8c0e0_1 {
    char _0[0x7f];
    unsigned char m7f;
    unsigned long m80;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
extern char data_1b56200;
void C_8c0e0::f_8c0e0(C_8c0e0_1* x1) {
    unsigned long x21_1 = (unsigned long)((unsigned long)((char*)x1 + x1->m80));
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(this);
    m40 = 1;
    x1->m7f = 0;
    m20 = &x1->m7f;
    m28 = x21_1;
    m48 = x1;
    m30 = x21_1;
    m38 = &x1->m7f;
    m0 = &data_1b56200;
    m10 = x21_1;
    m18 = x21_1;
}
}

namespace at_8c170 {
struct C_8c170;
struct C_8c170_1;
struct C_8c170_2;
struct C_8c170 {
    unsigned f_8c170();
    char _0[0x30];
    C_8c170_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_8c170_2* m48;
};
struct C_8c170_1 {
    unsigned char m0;
};
struct C_8c170_2 {
    char _0[0x80];
    void* m80;
};
unsigned C_8c170::f_8c170() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_8c170_1* x8_3 = m30;
    C_8c170_2* x9_1 = m48;
    x9_1->m80 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_8c1a0 {
struct C_8c1a0_0;
struct C_8c1a0_1;
struct C_8c1a0_2;
struct C_8c1a0_0 {
    char _0[0x80];
    void* m80;
};
struct C_8c1a0_1 {
    C_8c1a0_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_8c1a0_0* m48;
};
struct C_8c1a0_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_8c1a0(C_8c1a0_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_8c1a0_0* x9_1 = x0->m48;
    x9_1->m80 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_8c280 {
struct C_8c280;
struct C_8c280_1;
struct C_8c280 {
    void f_8c280();
    char _0[0x8];
    C_8c280_1* m8;
};
struct C_8c280_1 {
    char _0[0x47c];
    unsigned char m47c;
};
void C_8c280::f_8c280() {
    m8->m47c = 0;
}
}

namespace at_8c320 {
struct C_8c320;
struct C_8c320_1;
struct C_8c320 {
    void f_8c320();
    char _0[0x8];
    C_8c320_1* m8;
};
struct C_8c320_1 {
    char _0[0x47c];
    unsigned char m47c;
};
void C_8c320::f_8c320() {
    m8->m47c = 1;
}
}

namespace at_8c3d0 {
struct C_8c3d0;
struct C_8c3d0_1;
struct C_8c3d0 {
    void f_8c3d0(void* x1);
    char _0[0x47d];
    unsigned char m47d;
};
struct C_8c3d0_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_8c3d0::f_8c3d0(void* x1) {
    C_8c3d0_1 fr0;
    fr0.sub_003ed00(x1);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m47d = 0;
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8c550 {
struct C_8c550;
struct C_8c550_1;
struct C_8c550_2;
struct C_8c550 {
    void f_8c550(C_8c550_1* x1);
    char _0[0x8];
    C_8c550_2* m8;
};
struct C_8c550_1 {
    char _0[0x10];
    void* m10;
};
struct C_8c550_2 {
    void sub_008c560(void*, unsigned);
};
void C_8c550::f_8c550(C_8c550_1* x1) {
    m8->sub_008c560(x1->m10, 0);
}
}

namespace at_8c560 {
struct C_8c560_5;
struct C_8c560;
struct C_8c560_1;
struct C_8c560_2;
struct C_8c560_3;
struct C_8c560_4;
struct C_8c560_5 {
};
struct C_8c560 {
    void f_8c560(unsigned long x1, unsigned p2);
    char _0[0x300];
    C_8c560_5 m300;
    char _301[0xc];
    unsigned char m30d;
    char _30e[0x16e];
    unsigned char m47c;
    unsigned char m47d;
};
struct C_8c560_1 {
    void sub_008ab00(unsigned);
};
struct C_8c560_2 {
    char _0[0x43];
    unsigned char m43;
};
struct C_8c560_3 {
    void sub_003ed00(unsigned);
    C_8c560_2* m0;
    Owner* m8;
};
struct C_8c560_4 {
    void sub_008ba60(void*);
    char _0[0x8];
    Owner* m8;
};
void C_8c560::f_8c560(unsigned long x1, unsigned p2) {
    C_8c560_1* ad0;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x21_1;
    bool x22_1;
    C_8c560_2* x8_2;
    unsigned x8_6;
    C_8c560_3 fr10;
    C_8c560_4 fr0;
    ad0 = (C_8c560_1*)&m300;
    if (m47c == 0) {
        fr10.sub_003ed00((unsigned)x1);
        x8_2 = fr10.m0;
        x21_1 = fr10.m8;
        if (x21_1) {
            x21_1->__add_shared();
        }
        x22_1 = x8_2 && (x8_2->m43 & 64) == 0;
        if (x21_1) {
            x21_1->__release_shared();
        }
        if (x22_1) {
            m47d = 1;
            x8_6 = m30d;
            if (p2 >> 0 & 1) {
                if (x8_6 != 0) {
                    {
                    auto c3_ = [&]() INLINE {
                        Owner* x20_2e = fr10.m8;
                        if (x20_2e) {
                            x20_2e->__release_shared();
                        }
                    };
                    Guard<decltype(c3_)> c3{c3_, true};
                    fr0.sub_008ba60(this);
                    c3.on = false;
                    }
                    x19_2 = fr0.m8;
                    if (x19_2) {
                        x19_2->__release_shared();
                    }
                } else {
                    ad0->sub_008ab00(1);
                }
            } else {
                if (x8_6 == 0) {
                    ad0->sub_008ab00(4);
                }
            }
        }
        x19_3 = fr10.m8;
        if (x19_3) {
            x19_3->__release_shared();
        }
    }
}
}

namespace at_8c850 {
struct C_8c850;
struct C_8c850_1;
struct C_8c850_2;
struct C_8c850 {
    void f_8c850(C_8c850_1* x1);
    char _0[0x8];
    C_8c850_2* m8;
};
struct C_8c850_1 {
    char _0[0x10];
    void* m10;
};
struct C_8c850_2 {
    void sub_008c560(void*, unsigned);
};
void C_8c850::f_8c850(C_8c850_1* x1) {
    m8->sub_008c560(x1->m10, 1);
}
}

namespace at_8fb10 {
struct C_8fb10_3;
struct C_8fb10;
struct C_8fb10_1;
struct C_8fb10_2;
struct C_8fb10_3 {
};
struct C_8fb10 {
    void sub_001da50();
    void f_8fb10();
    void* m0;
    char _8[0x2a8];
    void* m2b0;
    char _2b8[0x8];
    C_8fb10_3 m2c0;
    char _2c1[0x1f];
    C_8fb10_2* m2e0;
    char _2e8[0xb0];
    Owner* m398;
    char _3a0[0x10];
    C_8fb10_1* m3b0;
    C_8fb10_1* m3b8;
};
struct C_8fb10_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_8fb10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b53b70;
extern char data_1b56698;
void C_8fb10::f_8fb10() {
    C_8fb10_1* x21_1;
    C_8fb10_1* x20_1 = m3b0;
    m0 = &data_1b56698;
    if (x20_1) {
        C_8fb10_1* x8_3 = m3b8;
        C_8fb10_1* x0_1 = x20_1;
        if (x8_3 != x20_1) {
            do {
                Owner* x0_6 = x8_3[-1].m8;
                x21_1 = x8_3 - 1;
                if (x0_6) {
                    x0_6->__release_weak();
                }
                x8_3 = x21_1;
            } while (x20_1 != x21_1);
            x0_1 = m3b0;
        }
        m3b8 = x20_1;
        ::operator delete(x0_1);
    }
    Owner* x20_2 = m398;
    m0 = &data_1b53b70;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_8fb10_2* x0_2p = m2e0;
    m2b0 = &data_1b52ef0;
    if ((void*)&m2c0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_001da50();
}
}

namespace at_8fc20 {
struct C_8fc20_1;
struct C_8fc20;
struct C_8fc20_1 {
    void sub_00909a0(unsigned long);
};
struct C_8fc20 {
    void sub_00648c0();
    void f_8fc20();
    char _0[0x3a0];
    int m3a0;
    char _3a4[0xc];
    C_8fc20_1 m3b0;
};
void C_8fc20::f_8fc20() {
    sub_00648c0();
    m3b0.sub_00909a0((long)m3a0);
}
}

namespace at_8fc50 {
struct C_8fc50;
struct C_8fc50_1;
struct C_8fc50 {
    void sub_001de40();
    void f_8fc50();
    char _0[0x3b0];
    C_8fc50_1* m3b0;
    C_8fc50_1* m3b8;
};
struct C_8fc50_1 {
    char _0[0x8];
    Owner* m8;
};
void C_8fc50::f_8fc50() {
    C_8fc50_1* x21_1;
    C_8fc50_1* x20_1 = m3b0;
    C_8fc50_1* x8_1 = m3b8;
    if (x8_1 != x20_1) {
        do {
            Owner* x0_2 = x8_1[-1].m8;
            x21_1 = x8_1 - 1;
            if (x0_2) {
                x0_2->__release_weak();
            }
            x8_1 = x21_1;
        } while (x20_1 != x21_1);
    }
    m3b8 = x20_1;
    sub_001de40();
}
}

namespace at_8fdf0 {
struct C_8fdf0 {
    unsigned long f_8fdf0();
    char _0[0x3b0];
    unsigned long m3b0;
    unsigned long m3b8;
    unsigned long m3c0;
};
unsigned long C_8fdf0::f_8fdf0() {
    unsigned long x8_1 = m3b8;
    unsigned long x9_1 = m3b0;
    return (unsigned long)(x8_1 - x9_1 < m3c0 - x9_1);
}
}

namespace at_8fe10 {
struct C_8fe10_5;
struct C_8fe10;
struct C_8fe10_1;
struct C_8fe10_6;
struct C_8fe10_2;
struct C_8fe10_3;
struct C_8fe10_4;
struct C_8fe10_5 {
    void sub_008ff60(void*);
};
struct C_8fe10 {
    unsigned f_8fe10();
    char _0[0x3b0];
    C_8fe10_5 m3b0;
    char _3b1[0x7];
    C_8fe10_2* m3b8;
    unsigned long m3c0;
};
struct C_8fe10_1 {
    void sub_0090100() noexcept;
};
struct C_8fe10_6 {
};
struct C_8fe10_2 {
    void* m0;
    C_8fe10_1* m8;
    C_8fe10_6 m10;
};
struct C_8fe10_3 {
    void* m0;
    C_8fe10_1* m8;
};
struct C_8fe10_4 {
    void* m0;
    C_8fe10_1* m8;
};
void lib_placedv_39(void*, void*) __asm__("placedv:39");
unsigned C_8fe10::f_8fe10() {
    C_8fe10_1* x0_2;
    C_8fe10_2* x10_5;
    unsigned x19_2;
    C_8fe10_1* x20_1;
    void* x8_3;
    void* x8_6;
    C_8fe10_1* x9_4;
    C_8fe10_3 fr10;
    put<39>(&fr10, this);
    x8_3 = fr10.m0;
    x20_1 = fr10.m8;
    if (!isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
        x19_2 = 0;
    } else {
        x8_6 = fr10.m0;
        x9_4 = fr10.m8;
        C_8fe10_4 fr0;
        fr0.m0 = x8_6;
        fr0.m8 = x9_4;
        if (x9_4) {
            ((Owner*)x9_4)->__add_weak();
        }
        x10_5 = m3b8;
        if (x10_5 < *(__typeof__(x10_5)*)&m3c0) {
            x10_5->m0 = x8_6;
            x10_5->m8 = x9_4;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            m3b8 = (C_8fe10_2*)&m3b8->m10;
        } else {
            {
            auto c3_ = [&]() INLINE {
                C_8fe10_1* x0_8e = fr0.m8;
                if (x0_8e) {
                    ((Owner*)x0_8e)->__release_weak();
                }
                fr10.m8->sub_0090100();
            };
            Guard<decltype(c3_)> c3{c3_, true};
            m3b0.sub_008ff60(&fr0);
            c3.on = false;
            }
            x0_2 = fr0.m8;
            if (x0_2) {
                ((Owner*)x0_2)->__release_weak();
            }
        }
        x19_2 = 1;
    }
    fr10.m8->sub_0090100();
    return x19_2;
}
}

}
// family 0x00828a0 _ZN3per8at_828a07C_828a07f_828a0Ev
// family 0x00828b0 _ZN3per8at_828b07f_828b0Eh
// family 0x0084120 _ZN3per8at_841207C_841207f_84120Ev
// family 0x00841c0 _ZN3per8at_841c07C_841c07f_841c0Ev
// family 0x0084ff0 _ZN3per8at_84ff07C_84ff07f_84ff0Ev
// family 0x00858c0 _ZN3per8at_858c07C_858c07f_858c0Ev
// family 0x0085920 _ZN3per8at_859207C_859207f_85920EPvjjj
// family 0x0085cd0 _ZN3per8at_85cd07C_85cd07f_85cd0EPvPNS0_9C_85cd0_3EPNS0_9C_85cd0_4EPNS0_9C_85cd0_5E
// family 0x0085d60 _ZN3per8at_85d607C_85d607f_85d60EPvPNS0_9C_85d60_3EPNS0_9C_85d60_4EPNS0_9C_85d60_5E
// family 0x00869a0 _ZN3per8at_869a07C_869a07f_869a0Ev
// family 0x0087b60 _ZN3per8at_87b607C_87b607f_87b60EPv
// family 0x008b340 _ZN3per8at_8b3407C_8b3407f_8b340Ev
// family 0x008b5a0 _ZN3per8at_8b5a07C_8b5a07f_8b5a0Ev
// family 0x008b660 _ZN3per8at_8b6607C_8b6607f_8b660Ev
// family 0x008be20 _ZN3per8at_8be207C_8be207f_8be20EPvS2_
// family 0x008beb0 _ZN3per8at_8beb07f_8beb0EPNS0_9C_8beb0_0EPv
// family 0x008bf90 _ZN3per8at_8bf907C_8bf907f_8bf90Ev
// family 0x008c010 _ZN3per8at_8c0107C_8c0107f_8c010Ev
// family 0x008c040 _ZN3per8at_8c0407C_8c0407f_8c040Ev
// family 0x008c070 _ZN3per8at_8c0707f_8c070EPNS0_9C_8c070_0E
// family 0x008c0a0 _ZN3per8at_8c0a07f_8c0a0EPNS0_9C_8c0a0_0E
// family 0x008c0e0 _ZN3per8at_8c0e07C_8c0e07f_8c0e0EPNS0_9C_8c0e0_1E
// family 0x008c170 _ZN3per8at_8c1707C_8c1707f_8c170Ev
// family 0x008c1a0 _ZN3per8at_8c1a07f_8c1a0EPNS0_9C_8c1a0_1E
// family 0x008c280 _ZN3per8at_8c2807C_8c2807f_8c280Ev
// family 0x008c320 _ZN3per8at_8c3207C_8c3207f_8c320Ev
// family 0x008c3d0 _ZN3per8at_8c3d07C_8c3d07f_8c3d0EPv
// family 0x008c550 _ZN3per8at_8c5507C_8c5507f_8c550EPNS0_9C_8c550_1E
// family 0x008c560 _ZN3per8at_8c5607C_8c5607f_8c560Emj
// family 0x008c850 _ZN3per8at_8c8507C_8c8507f_8c850EPNS0_9C_8c850_1E
// family 0x008fb10 _ZN3per8at_8fb107C_8fb107f_8fb10Ev
// family 0x008fc20 _ZN3per8at_8fc207C_8fc207f_8fc20Ev
// family 0x008fc50 _ZN3per8at_8fc507C_8fc507f_8fc50Ev
// family 0x008fdf0 _ZN3per8at_8fdf07C_8fdf07f_8fdf0Ev
// family 0x008fe10 _ZN3per8at_8fe107C_8fe107f_8fe10Ev
