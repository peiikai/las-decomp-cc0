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
namespace nn { namespace util {
struct IMPORT MatrixRowMajor4x3f { static char ConstantIdentity; };
}}

namespace per {
namespace at_ba22a0 {
struct C_ba22a0;
struct C_ba22a0_1;
struct C_ba22a0 {
    void f_ba22a0();
    char _0[0x8];
    C_ba22a0_1* m8;
    void* m10;
};
struct C_ba22a0_1 {
    void sub_0fb6b70();
};
void C_ba22a0::f_ba22a0() {
    C_ba22a0_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m8->sub_0fb6b70();
}
}

namespace at_ba23b0 {
struct C_ba23b0;
struct C_ba23b0_1;
struct C_ba23b0 {
    void f_ba23b0(unsigned p1);
    char _0[0x8];
    C_ba23b0_1* m8;
    char _10[0x40];
    unsigned char m50;
    char _51[0x3];
    unsigned m54;
    unsigned m58;
};
struct C_ba23b0_1 {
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
    virtual void v20(unsigned, unsigned);
};
void C_ba23b0::f_ba23b0(unsigned p1) {
    if (m50 == (unsigned char)p1) {
        return;
    }
    unsigned x8_2 = p1 & 255;
    m50 = p1;
    if (x8_2 == 2) {
        C_ba23b0_1* x0_1 = m8;
        x0_1->v20(m54, 0);
        m8->v20(m58, 1);
        return;
    }
    if (x8_2 != 1) {
        if (x8_2 == 0) {
            C_ba23b0_1* x0_3 = m8;
            x0_3->v20(m54, 0);
            m8->v20(m58, 0);
            return;
        }
        return;
    }
    C_ba23b0_1* x0_3a = m8;
    x0_3a->v20(m54, 1);
    m8->v20(m58, 0);
}
}

namespace at_ba2480 {
struct C_ba2480;
struct C_ba2480_1;
struct C_ba2480 {
    void f_ba2480(C_ba2480_1* x1);
    char _0[0x40];
    void* m40;
    void* m48;
};
struct C_ba2480_1 {
    void* m0;
    void* m8;
};
void C_ba2480::f_ba2480(C_ba2480_1* x1) {
    m48 = x1->m8;
    m40 = x1->m0;
}
}

namespace at_ba2750 {
struct C_ba2750;
struct C_ba2750_1;
struct C_ba2750_2;
struct C_ba2750 {
    void f_ba2750();
    char _0[0x18];
    C_ba2750_1* m18;
    char _20[0x8];
    void* m28;
    Owner* m30;
};
struct C_ba2750_1 {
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
struct C_ba2750_2 {
    void* m0;
    Owner* m8;
};
void C_ba2750::f_ba2750() {
    C_ba2750_1* x0_1;
    Owner* x19_1;
    Owner* x8_2;
    C_ba2750_2 fr0;
    x0_1 = m18;
    if (x0_1) {
        x8_2 = m30;
        fr0.m0 = m28;
        fr0.m8 = x8_2;
        if (x8_2) {
            x8_2->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_1->v18(&fr0, 0.0f);
        c4.on = false;
        }
        x19_1 = fr0.m8;
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_ba2fc0 {
struct C_ba2fc0 {
    void f_ba2fc0();
    char _0[0x530];
    void* m530;
    unsigned m538;
};
void C_ba2fc0::f_ba2fc0() {
    m538 = 0;
    m530 = nullptr;
}
}

namespace at_ba36e0 {
struct C_ba36e0;
struct C_ba36e0_1;
struct C_ba36e0 {
    void f_ba36e0();
    char _0[0x4f0];
    void* m4f0;
    void* m4f8;
    void* m500;
    void* m508;
    void* m510;
    void* m518;
    void* m520;
    void* m528;
    char _530[0x30];
    C_ba36e0_1* m560;
};
struct C_ba36e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_ba36e0::f_ba36e0() {
    void* x9_1 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 8);
    m508 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 24);
    m4f8 = x9_1;
    void* x9_2 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 40);
    m528 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 56);
    m518 = x9_2;
    void* x9_3 = *(void**)&nn::util::MatrixRowMajor4x3f::ConstantIdentity;
    m500 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 16);
    m4f0 = x9_3;
    void* x9_4 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 32);
    m520 = *(void**)((char*)&nn::util::MatrixRowMajor4x3f::ConstantIdentity + 48);
    m510 = x9_4;
    m560->v2();
}
}

namespace at_ba3c40 {
struct C_ba3c40 {
    void sub_0ba63e0(unsigned);
    void sub_0fac040();
    void f_ba3c40();
};
void C_ba3c40::f_ba3c40() {
    sub_0ba63e0(0);
    sub_0fac040();
}
}

namespace at_ba4d30 {
struct C_ba4d30;
struct C_ba4d30_1;
struct C_ba4d30_2;
struct C_ba4d30 {
    unsigned f_ba4d30();
    void* m0;
    Owner* m8;
};
struct C_ba4d30_1 {
    C_ba4d30_2* m0;
};
struct C_ba4d30_2 {
    char _0[0xa8];
    unsigned ma8;
};
extern C_ba4d30_1 data_1cc1368;
unsigned C_ba4d30::f_ba4d30() {
    Owner* x19_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    unsigned x20_1 = data_1cc1368.m0->ma8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1 >> 10 & 1;
}
}

namespace at_ba5a70 {
struct C_ba5a70;
struct C_ba5a70_1;
struct C_ba5a70 {
    void f_ba5a70();
    char _0[0x310];
    void* m310;
    Owner* m318;
    char _320[0x9d];
    unsigned char m3bd;
};
struct C_ba5a70_1 {
    void sub_0a8bae0(unsigned);
    void* m0;
    Owner* m8;
};
void C_ba5a70::f_ba5a70() {
    C_ba5a70_1 fr0;
    if (m3bd == 0) {
        void* x8_2 = m310;
        Owner* x19_1 = m318;
        fr0.m0 = x8_2;
        fr0.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
            fr0.sub_0a8bae0(64);
            x19_1->__release_shared();
        } else {
            fr0.sub_0a8bae0(64);
        }
    }
}
}

namespace at_ba6930 {
struct C_ba6930;
struct C_ba6930_1;
struct C_ba6930 {
    unsigned long f_ba6930();
    char _0[0x10];
    C_ba6930_1* m10;
    Owner* m18;
};
struct C_ba6930_1 {
    char _0[0xa4];
    unsigned short ma4;
};
unsigned long C_ba6930::f_ba6930() {
    Owner* x0_2 = m18->lock();
    unsigned x20_2 = m10->ma4 & 8704;
    if (x0_2) {
        x0_2->__release_shared();
    }
    return (unsigned long)(x20_2 == 0);
}
}

namespace at_ba6b00 {
struct C_ba6b00;
struct C_ba6b00_1;
struct C_ba6b00_2;
struct C_ba6b00_3;
struct C_ba6b00_4;
struct C_ba6b00_5;
struct C_ba6b00_6;
struct C_ba6b00_7;
struct C_ba6b00 {
    void f_ba6b00();
    char _0[0x310];
    C_ba6b00_2* m310;
    Owner* m318;
    char _320[0x9d];
    unsigned char m3bd;
};
struct C_ba6b00_1 {
    unsigned long m0;
    void* m8;
};
struct C_ba6b00_2 {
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
    virtual C_ba6b00_5* v24(unsigned);
};
struct C_ba6b00_3 {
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
struct C_ba6b00_4 {
    C_ba6b00_6* m0;
};
struct C_ba6b00_5 {
    C_ba6b00_7* m0;
};
struct C_ba6b00_6 {
    char _0[0xa9];
    unsigned char ma9;
};
struct C_ba6b00_7 {
    char _0[0x18];
    C_ba6b00_3* m18;
};
extern __attribute__((aligned(8))) C_ba6b00_4 data_1cc1368;
void C_ba6b00::f_ba6b00() {
    C_ba6b00_1 fr0;
    if (m3bd == 0 && (unsigned long)data_1cc1368.m0->ma9 >> 2 & 1) {
        C_ba6b00_2* x20_1 = m310;
        Owner* x19_1 = m318;
        if (x19_1) {
            x19_1->__add_shared();
        }
        if (x20_1 && x20_1->v23() != 0) {
            C_ba6b00_3* x0_7 = x20_1->v24(0)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_7->v23(); }();
            unsigned long x0_8 = pairA(pr1);
            fr0.m0 = x0_8;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = (unsigned)x0_8 & 0xfffff7ff;
            x20_1->v19(0, &fr0);
            if (x20_1->v23() >= 2) {
                unsigned x21_1 = 1;
                do {
                    C_ba6b00_3* x0_14 = x20_1->v24(x21_1)->m0->m18;
                    Pair pr3;
                    [&]() INLINE noexcept { pr3 = x0_14->v23(); }();
                    unsigned long x0_15 = pairA(pr3);
                    fr0.m0 = x0_15;
                    fr0.m8 = (void*)pairB(pr3);
                    *(unsigned*)&fr0 = (unsigned)x0_15 & 0xfffff7ff;
                    x20_1->v19(x21_1, &fr0);
                    x21_1 = x21_1 + 1;
                } while (x21_1 < x20_1->v23());
            }
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_ba88b0 {
struct C_ba88b0;
struct C_ba88b0_2;
struct C_ba88b0_1;
struct C_ba88b0_3;
struct C_ba88b0_4;
struct C_ba88b0 {
    void f_ba88b0(C_ba88b0_4* x1);
    C_ba88b0_2* m0;
    C_ba88b0_1* m8;
};
struct C_ba88b0_2 {
    void sub_0ba8d90(void*);
};
struct C_ba88b0_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_ba88b0_2 m20;
};
struct C_ba88b0_3 {
    void* m0;
    Owner* m8;
};
struct C_ba88b0_4 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c03310;
void C_ba88b0::f_ba88b0(C_ba88b0_4* x1) {
    C_ba88b0_1* x0_2;
    Owner* x20_2;
    C_ba88b0_2* x22_1;
    C_ba88b0_3 fr0;
    x0_2 = (C_ba88b0_1*)::operator new(528);
    x0_2->m0 = &data_1c03310;
    x22_1 = &x0_2->m20;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x20_2 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x22_1->sub_0ba8d90(&fr0);
    c4.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    m0 = x22_1;
    m8 = x0_2;
}
}

namespace at_ba9380 {
struct C_ba9380_3;
struct C_ba9380;
struct C_ba9380_1;
struct C_ba9380_2;
struct C_ba9380_3 {
    C_ba9380_1* sub_0ba96d0(unsigned long);
};
struct C_ba9380 {
    void f_ba9380(unsigned p1, unsigned p2);
    char _0[0x8];
    C_ba9380_2* m8;
    char _10[0x20];
    C_ba9380_3 m30;
};
struct C_ba9380_1 {
    char _0[0x10];
    unsigned char m10;
    char _11[0x3];
    unsigned m14;
    unsigned m18;
};
struct C_ba9380_2 {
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
    virtual void v20(unsigned, unsigned);
};
void C_ba9380::f_ba9380(unsigned p1, unsigned p2) {
    C_ba9380_1* x0_2 = m30.sub_0ba96d0((long)(int)p2);
    if (x0_2->m10 == (unsigned char)p1) {
        return;
    }
    unsigned x8_2 = p1 & 255;
    x0_2->m10 = p1;
    if (x8_2 != 2) {
        if (x8_2 != 1) {
            if (x8_2 == 0) {
                C_ba9380_2* x0_3 = m8;
                x0_3->v20(x0_2->m14, 0);
                m8->v20(x0_2->m18, 0);
                return;
            }
            return;
        }
        C_ba9380_2* x0_3a = m8;
        x0_3a->v20(x0_2->m14, 1);
        m8->v20(x0_2->m18, 0);
        return;
    }
    C_ba9380_2* x0_4 = m8;
    x0_4->v20(x0_2->m14, 0);
    m8->v20(x0_2->m18, 1);
}
}

namespace at_ba9470 {
struct C_ba9470_3;
struct C_ba9470;
struct C_ba9470_1;
struct C_ba9470_2;
struct C_ba9470_3 {
    C_ba9470_1* sub_0ba96d0(unsigned long);
};
struct C_ba9470 {
    void f_ba9470(C_ba9470_2* x1, unsigned p2);
    char _0[0x30];
    C_ba9470_3 m30;
};
struct C_ba9470_1 {
    void* m0;
    void* m8;
};
struct C_ba9470_2 {
    void* m0;
    void* m8;
};
void C_ba9470::f_ba9470(C_ba9470_2* x1, unsigned p2) {
    C_ba9470_1* x0_2 = m30.sub_0ba96d0((long)(int)p2);
    void* x9_1 = x1->m8;
    x0_2->m0 = x1->m0;
    x0_2->m8 = x9_1;
}
}

namespace at_ba94a0 {
struct C_ba94a0_1;
struct C_ba94a0;
struct C_ba94a0_1 {
    void sub_0ba9650(unsigned long);
};
struct C_ba94a0 {
    void f_ba94a0(unsigned long x1);
    char _0[0x30];
    C_ba94a0_1 m30;
};
LOCAL void C_ba94a0::f_ba94a0(unsigned long x1) {
    m30.sub_0ba9650((long)(int)x1);
}
}

namespace at_ba94c0 {
struct C_ba94c0_1;
struct C_ba94c0;
struct C_ba94c0_2;
struct C_ba94c0_1 {
    C_ba94c0_2* sub_0ba9650(unsigned long);
};
struct C_ba94c0 {
    unsigned long f_ba94c0(unsigned long x1) noexcept;
    char _0[0x30];
    C_ba94c0_1 m30;
};
struct C_ba94c0_2 {
    char _0[0x10];
    unsigned char m10;
};
unsigned long C_ba94c0::f_ba94c0(unsigned long x1) noexcept {
    return (unsigned long)m30.sub_0ba9650((long)(int)x1)->m10;
}
}

namespace at_ba94f0 {
struct C_ba94f0_1;
struct C_ba94f0;
struct C_ba94f0_1 {
    void* sub_0ba9650(unsigned long);
};
struct C_ba94f0 {
    void* f_ba94f0(unsigned long x1) noexcept;
    char _0[0x30];
    C_ba94f0_1 m30;
};
void* C_ba94f0::f_ba94f0(unsigned long x1) noexcept {
    return ((char*)m30.sub_0ba9650((long)(int)x1) + 32);
}
}

namespace at_ba9520 {
struct C_ba9520_1;
struct C_ba9520;
struct C_ba9520_1 {
    void* sub_0ba9650(unsigned long);
};
struct C_ba9520 {
    void* f_ba9520(unsigned long x1) noexcept;
    char _0[0x30];
    C_ba9520_1 m30;
};
void* C_ba9520::f_ba9520(unsigned long x1) noexcept {
    return ((char*)m30.sub_0ba9650((long)(int)x1) + 56);
}
}

namespace at_ba9550 {
struct C_ba9550_1;
struct C_ba9550;
struct C_ba9550_1 {
    void* sub_0ba9650(unsigned long);
};
struct C_ba9550 {
    void* f_ba9550(unsigned long x1) noexcept;
    char _0[0x30];
    C_ba9550_1 m30;
};
void* C_ba9550::f_ba9550(unsigned long x1) noexcept {
    return ((char*)m30.sub_0ba9650((long)(int)x1) + 80);
}
}

namespace at_ba9590 {
struct C_ba9590;
struct C_ba9590_1;
struct C_ba9590_2;
struct C_ba9590 {
    void f_ba9590();
    char _0[0x18];
    C_ba9590_1* m18;
};
struct C_ba9590_1 {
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
struct C_ba9590_2 {
    void* m0;
    Owner* m8;
};
void C_ba9590::f_ba9590() {
    C_ba9590_1* x0_1;
    Owner* x19_1;
    C_ba9590_2 fr0;
    x0_1 = m18;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v18(&fr0, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_ba9650 {
struct C_ba9650_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ba9650_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_ba9650(unsigned long x0, unsigned long x1) {
    C_ba9650_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1 * 112));
}
}

namespace at_bab590 {
struct C_bab590;
struct C_bab590_1;
struct C_bab590_2;
struct C_bab590 {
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
    void sub_0bac1e0();
    void f_bab590();
    void* m8;
    void* m10;
    char _18[0x2e8];
    C_bab590* m300;
    void* m308;
    void* m310;
    Method m318;
    void* m328;
    void* m330;
    Method m338;
    Method m348;
    void* m358;
    void* m360;
    char _368[0x8];
    unsigned char m370;
    char _371[0x7];
    void* m378;
    void* m380;
};
struct C_bab590_1 {
    void sub_03d4220();
};
struct C_bab590_2 {
    void sub_0babb10(void*, void*);
    char _0[0x8];
    C_bab590_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
struct At { void sub_0bac430(); void sub_0bac4f0(); void sub_0bac650(); };
extern char data_16c67ca;
extern char data_16d9043;
void C_bab590::f_bab590() {
    C_bab590_1* x19_1;
    C_bab590_1* x21_1;
    C_bab590_2 fr0;
    fr0.sub_0babb10(m8, m10);
    x19_1 = fr0.m8;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_03d4220();
    sub_0bac1e0();
    m300 = this;
    m308 = nullptr;
    m310 = nullptr;
    m318 = (Method)&At::sub_0bac430;
    m328 = nullptr;
    m330 = nullptr;
    m378 = &data_16c67ca;
    m338 = (Method)&At::sub_0bac4f0;
    m348 = (Method)&At::sub_0bac650;
    m358 = nullptr;
    m360 = nullptr;
    m370 = 0;
    m380 = &data_16d9043;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr0, this);
    cw.on = false;
    x21_1 = fr0.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_bab930 {
struct C_bab930_1;
struct C_bab930;
struct C_bab930_1 {
    void sub_0bab950(unsigned);
};
struct C_bab930 {
    void f_bab930();
    char _0[0x2c0];
    C_bab930_1 m2c0;
    char _2c1[0xcf];
    unsigned char m390;
    char _391[0x2f];
    unsigned char m3c0;
};
void C_bab930::f_bab930() {
    m3c0 = 0;
    m390 = 2;
    m2c0.sub_0bab950(0);
}
}

namespace at_babed0 {
struct C_babed0_1;
struct C_babed0;
struct C_babed0_1 {
    void sub_0bab950(unsigned);
    void sub_0babf20();
};
struct C_babed0 {
    void f_babed0();
    char _0[0x2c0];
    C_babed0_1 m2c0;
    char _2c1[0xc];
    unsigned char m2cd;
    char _2ce[0xc2];
    unsigned char m390;
};
void C_babed0::f_babed0() {
    unsigned x1_1 = m390;
    if (x1_1 <= 1) {
        if (m2cd != x1_1) {
            m2c0.sub_0bab950(x1_1);
        }
        m390 = 2;
    }
    m2c0.sub_0babf20();
}
}

namespace at_bac430 {
struct C_bac430;
struct C_bac430_1;
struct C_bac430 {
    void sub_0fac040();
    void f_bac430();
    char _0[0x43];
    unsigned char m43;
    char _44[0x3c];
    C_bac430_1* m80;
    Owner* m88;
};
struct C_bac430_1 {
    char _0[0x140];
    void* m140;
};
void C_bac430::f_bac430() {
    if (!(m43 >> 6 & 1)) {
        C_bac430_1* x8_2 = m80;
        Owner* x20_1 = m88;
        if (x20_1) {
            x20_1->__add_shared();
        }
        bool x21_1 = x8_2 && x8_2->m140;
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (!x21_1) {
            sub_0fac040();
            return;
        }
        return;
    }
}
}

namespace at_bad270 {
struct C_bad270_0;
struct C_bad270_1;
struct C_bad270_0 {
    char _0[0x3c0];
    unsigned char m3c0;
};
struct C_bad270_1 {
    C_bad270_0* m0;
    Owner* m8;
};
void sub_03d4220(void*);
LOCAL void f_bad270(C_bad270_1* x0) {
    Owner* x19_1;
    C_bad270_0* x20_2;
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
        x20_2->m3c0 = 0;
    }
    sub_03d4220(x19_1);
}
}

namespace at_bad5b0 {
struct C_bad5b0;
struct C_bad5b0_4;
struct C_bad5b0_1;
struct C_bad5b0_2;
struct C_bad5b0_3;
struct C_bad5b0_5;
struct C_bad5b0 {
    void f_bad5b0(C_bad5b0_3* x1) noexcept;
    char _0[0x80];
    C_bad5b0_2* m80;
    char _88[0x245];
    unsigned char m2cd;
};
struct C_bad5b0_4 {
};
struct C_bad5b0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bad5b0_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_bad5b0_2 {
    void sub_0fb6e00(void*);
};
struct C_bad5b0_3 {
    C_bad5b0_5* m0;
};
struct C_bad5b0_5 {
    char _0[0x80];
    C_bad5b0_1* m80;
};
extern char data_1cc6e10;
void C_bad5b0::f_bad5b0(C_bad5b0_3* x1) noexcept {
    void* x1_1;
    if (m2cd == 1) {
        C_bad5b0_1* x20_1 = x1->m0->m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x1_1 = &x20_1->mb0;
        } else {
            x1_1 = &data_1cc6e10;
        }
        C_bad5b0_2* x0_1 = m80;
        if (x0_1) {
            x0_1->sub_0fb6e00(x1_1);
        }
    }
}
}

namespace at_bada50 {
struct C_bada50_0;
struct C_bada50_1;
struct C_bada50_0 {
    char _0[0x3c0];
    unsigned char m3c0;
};
struct C_bada50_1 {
    C_bada50_0* m0;
    Owner* m8;
};
void sub_03d4220(void*);
LOCAL void f_bada50(C_bada50_1* x0) {
    Owner* x19_1;
    C_bada50_0* x20_2;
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
        x20_2->m3c0 = 1;
    }
    sub_03d4220(x19_1);
}
}

namespace at_baf400 {
struct C_baf400 {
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
    void f_baf400();
    char _8[0x2e0];
    unsigned char m2e8;
};
void C_baf400::f_baf400() {
    m2e8 = 1;
    v31();
}
}

namespace at_bafc20 {
struct C_bafc20;
struct C_bafc20_1;
struct C_bafc20_2;
struct C_bafc20 {
    void sub_0bafd20(void*, void*);
    void f_bafc20(void* x1);
};
struct C_bafc20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_bafc20_2 {
    void* m0;
    char _8[0x18];
    C_bafc20_1* m20;
    char _28[0x8];
};
extern char data_1c03aa0;
void C_bafc20::f_bafc20(void* x1) {
    C_bafc20_1* x0_1p;
    C_bafc20_2 fr0;
    fr0.m0 = &data_1c03aa0;
    fr0.m20 = (C_bafc20_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_bafc20_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0bafd20(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_baffd0 {
struct C_baffd0_2;
struct C_baffd0_0;
struct C_baffd0_3;
struct C_baffd0_1;
struct C_baffd0_2 {
    void sub_0bafe60(void*);
};
struct C_baffd0_0 {
    void* m0;
    char _8[0x8];
    C_baffd0_2 m10;
};
struct C_baffd0_3 {
};
struct C_baffd0_1 {
    char _0[0x10];
    C_baffd0_3 m10;
};
extern char data_1c03ae8;
void* f_baffd0(C_baffd0_1* x0) {
    C_baffd0_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_baffd0_0*)::operator new(64);
    x0_2->m0 = &data_1c03ae8;
    cw.on = true;
    x0_2->m10.sub_0bafe60(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

}
// family 0x0ba22a0 _ZN3per9at_ba22a08C_ba22a08f_ba22a0Ev
// family 0x0ba23b0 _ZN3per9at_ba23b08C_ba23b08f_ba23b0Ej
// family 0x0ba2480 _ZN3per9at_ba24808C_ba24808f_ba2480EPNS0_10C_ba2480_1E
// family 0x0ba2750 _ZN3per9at_ba27508C_ba27508f_ba2750Ev
// family 0x0ba2fc0 _ZN3per9at_ba2fc08C_ba2fc08f_ba2fc0Ev
// family 0x0ba36e0 _ZN3per9at_ba36e08C_ba36e08f_ba36e0Ev
// family 0x0ba3c40 _ZN3per9at_ba3c408C_ba3c408f_ba3c40Ev
// family 0x0ba4d30 _ZN3per9at_ba4d308C_ba4d308f_ba4d30Ev
// family 0x0ba5a70 _ZN3per9at_ba5a708C_ba5a708f_ba5a70Ev
// family 0x0ba6930 _ZN3per9at_ba69308C_ba69308f_ba6930Ev
// family 0x0ba6b00 _ZN3per9at_ba6b008C_ba6b008f_ba6b00Ev
// family 0x0ba88b0 _ZN3per9at_ba88b08C_ba88b08f_ba88b0EPNS0_10C_ba88b0_4E
// family 0x0ba9380 _ZN3per9at_ba93808C_ba93808f_ba9380Ejj
// family 0x0ba9470 _ZN3per9at_ba94708C_ba94708f_ba9470EPNS0_10C_ba9470_2Ej
// family 0x0ba94a0 _ZN3per9at_ba94a08C_ba94a08f_ba94a0Em
// family 0x0ba94c0 _ZN3per9at_ba94c08C_ba94c08f_ba94c0Em
// family 0x0ba94f0 _ZN3per9at_ba94f08C_ba94f08f_ba94f0Em
// family 0x0ba9520 _ZN3per9at_ba95208C_ba95208f_ba9520Em
// family 0x0ba9550 _ZN3per9at_ba95508C_ba95508f_ba9550Em
// family 0x0ba9590 _ZN3per9at_ba95908C_ba95908f_ba9590Ev
// family 0x0ba9650 _ZN3per9at_ba96508f_ba9650Emm
// family 0x0bab590 _ZN3per9at_bab5908C_bab5908f_bab590Ev
// family 0x0bab930 _ZN3per9at_bab9308C_bab9308f_bab930Ev
// family 0x0babed0 _ZN3per9at_babed08C_babed08f_babed0Ev
// family 0x0bac430 _ZN3per9at_bac4308C_bac4308f_bac430Ev
// family 0x0bad270 _ZN3per9at_bad2708f_bad270EPNS0_10C_bad270_1E
// family 0x0bad5b0 _ZN3per9at_bad5b08C_bad5b08f_bad5b0EPNS0_10C_bad5b0_3E
// family 0x0bada50 _ZN3per9at_bada508f_bada50EPNS0_10C_bada50_1E
// family 0x0baf400 _ZN3per9at_baf4008C_baf4008f_baf400Ev
// family 0x0bafc20 _ZN3per9at_bafc208C_bafc208f_bafc20EPv
// family 0x0baffd0 _ZN3per9at_baffd08f_baffd0EPNS0_10C_baffd0_1E
