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
namespace nn { namespace os { struct MutexType; }}
namespace nn { namespace os {
IMPORT void FinalizeMutex(nn::os::MutexType*) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { ~mutex(); };
}}

namespace per {
namespace at_10208e0 {
struct C_10208e0;
struct C_10208e0_4;
struct C_10208e0_1;
struct C_10208e0_2;
struct C_10208e0_5;
struct C_10208e0_3;
struct C_10208e0 {
    void f_10208e0(C_10208e0_3* x1);
    char _0[0x20];
    C_10208e0_1* m20;
};
struct C_10208e0_4 {
};
struct C_10208e0_1 {
    void* m0;
    char _8[0x8];
    unsigned m10;
    unsigned char m14;
    char _15[0xb];
    C_10208e0_4 m20;
    char _21[0x1f];
    C_10208e0_2* m40;
};
struct C_10208e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_10208e0_5 {
};
struct C_10208e0_3 {
    unsigned m0;
    unsigned char m4;
    char _5[0xb];
    C_10208e0_5 m10;
    char _11[0x1f];
    C_10208e0_2* m30;
};
extern char data_1c46b68;
void C_10208e0::f_10208e0(C_10208e0_3* x1) {
    m20 = nullptr;
    C_10208e0_1* x0_2 = (C_10208e0_1*)::operator new(96);
    x0_2->m0 = &data_1c46b68;
    unsigned x8_3 = x1->m0;
    x0_2->m14 = x1->m4;
    x0_2->m10 = x8_3;
    C_10208e0_2* x0_3 = x1->m30;
    if (x0_3) {
        if ((void*)&x1->m10 != (void*)x0_3) {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        } else {
            x0_2->m40 = (C_10208e0_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        }
    } else {
        x0_2->m40 = nullptr;
    }
    m20 = x0_2;
}
}

namespace at_1020b20 {
struct C_1020b20;
struct C_1020b20_1;
struct C_1020b20_2;
struct C_1020b20 {
    void f_1020b20();
    char _0[0x40];
    C_1020b20_1* m40;
};
struct C_1020b20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_1020b20_2 {
    void* m0;
};
C_1020b20_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_1020b20::f_1020b20() {
    C_1020b20_1* x0_1 = m40;
    if (x0_1) {
        x0_1->v6();
        return;
    }
    C_1020b20_2* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_1021130 {
struct C_1021130;
struct C_1021130_1;
struct C_1021130_2;
struct C_1021130_3;
struct C_1021130 {
    void f_1021130(C_1021130_3* x1) noexcept;
    C_1021130_2* m0;
    C_1021130_2* m8;
    void* m10;
};
struct C_1021130_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_1021130_2 {
    unsigned m0;
    unsigned char m4;
    char _5[0x2b];
    void* m30;
};
struct C_1021130_3 {
    C_1021130_2* m0;
    C_1021130_2* m8;
    C_1021130_2* m10;
    void* m18;
};
void C_1021130::f_1021130(C_1021130_3* x1) noexcept {
    C_1021130_1* x0_1;
    unsigned x10_1;
    void* x10_2;
    void* x1_1;
    C_1021130_2* x21_1;
    C_1021130_2* x22_1;
    C_1021130_2* x8_1;
    C_1021130_2* x8_2;
    void* x8_3;
    C_1021130_2* x9_1;
    x21_1 = m0;
    x9_1 = m8;
    if (x9_1 == x21_1) {
        x8_1 = x1->m8;
    } else {
        x22_1 = x9_1;
        x8_1 = x1->m8;
        do {
            x22_1 = (C_1021130_2*)((char*)x22_1 - 64);
            x10_1 = x22_1->m0;
            *(unsigned char*)((char*)x8_1 - 60) = x22_1->m4;
            *(unsigned*)((char*)x8_1 - 64) = x10_1;
            x10_2 = x22_1->m30;
            if (x10_2) {
                if ((void*)((char*)x9_1 - 48) != (void*)x10_2) {
                    *(void**)((char*)x8_1 - 16) = x10_2;
                    *(C_1021130_1**)((char*)x9_1 - 16) = nullptr;
                } else {
                    x1_1 = ((char*)x8_1 - 48);
                    *(void**)((char*)x8_1 - 16) = x1_1;
                    x0_1 = *(C_1021130_1**)((char*)x9_1 - 16);
                    x0_1->v3(x1_1);
                }
            } else {
                *(void**)((char*)x8_1 - 16) = nullptr;
            }
            x8_1 = (C_1021130_2*)((char*)x1->m8 - 64);
            x9_1 = x22_1;
            x1->m8 = x8_1;
        } while (x21_1 != x22_1);
        x21_1 = m0;
    }
    m0 = x8_1;
    x1->m8 = x21_1;
    x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_1021530 {
struct C_1021530_1;
struct C_1021530_2;
struct C_1021530;
struct C_1021530_1 {
    void sub_1144ba0();
    void sub_1144bc0(void*, unsigned);
};
struct C_1021530_2 {
};
struct C_1021530 {
    void f_1021530();
    char _0[0x3030];
    C_1021530_1 m3030;
    char _3031[0x2027];
    C_1021530_2 m5058;
    char _5059[0x30d3];
    unsigned m812c;
    unsigned m8130;
};
void C_1021530::f_1021530() {
    if ((int)m8130 >= 1) {
        auto v_2_ = m812c;
        m3030.sub_1144bc0(&m5058, v_2_);
        m3030.sub_1144ba0();
    }
    m8130 = 0;
}
}

namespace at_10240f0 {
struct C_10240f0_1;
struct C_10240f0_2;
struct C_10240f0;
struct C_10240f0_1 {
    void sub_1140300();
};
struct C_10240f0_2 {
};
struct C_10240f0 {
    void sub_1024140();
    void f_10240f0();
    char _0[0x8];
    C_10240f0_1 m8;
    char _9[0x57];
    C_10240f0_2 m60;
    char _61[0x57];
    std::__1::mutex mb8;
    char _b9[0x1f];
    std::__1::mutex md8;
    char _d9[0x1f];
    std::__1::mutex mf8;
    char _f9[0x1f];
    std::__1::mutex m118;
};
void C_10240f0::f_10240f0() {
    sub_1024140();
    m118.~mutex();
    mf8.~mutex();
    md8.~mutex();
    mb8.~mutex();
    nn::os::FinalizeMutex((nn::os::MutexType*)&m60);
    m8.sub_1140300();
}
}

namespace at_1024140 {
struct C_1024140_1;
struct C_1024140_2;
struct C_1024140;
struct C_1024140_1 {
    void sub_1140430(void*);
};
struct C_1024140_2 {
    void sub_11489b0();
};
struct C_1024140 {
    void f_1024140();
    unsigned m0;
    char _4[0x4];
    C_1024140_1 m8;
    char _9[0x3f];
    C_1024140_2 m48;
    char _49[0x57];
    void* ma0;
    char _a8[0x8];
    unsigned char mb0;
};
void C_1024140::f_1024140() {
    if ((int)m0 >= 1 && mb0 != 0) {
        m8.sub_1140430(ma0);
        m48.sub_11489b0();
        mb0 = 0;
    }
    m0 = 0;
}
}

namespace at_1024370 {
struct C_1024370_0;
struct C_1024370_1;
struct C_1024370_0 {
    char _0[0xa8];
    C_1024370_1* ma8;
};
struct C_1024370_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
void f_1024370(void* x0, C_1024370_0* x1) {
    x1->ma8->v2(x0);
}
}

namespace at_1024390 {
struct C_1024390_0;
struct C_1024390_1;
struct C_1024390_0 {
    char _0[0xa8];
    C_1024390_1* ma8;
};
struct C_1024390_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
void f_1024390(void* x0, C_1024390_0* x1) {
    x1->ma8->v6(x0);
}
}

namespace at_1024720 {
struct C_1024720_7;
struct C_1024720_3;
struct C_1024720_13;
struct C_1024720_12;
struct C_1024720_11;
struct C_1024720_10;
struct C_1024720_9;
struct C_1024720_8;
struct C_1024720;
struct C_1024720_1;
struct C_1024720_2;
struct C_1024720_4;
struct C_1024720_5;
struct C_1024720_6;
struct C_1024720_7 {
    void sub_1147ae0() noexcept;
    void sub_1147bd0(void*) noexcept;
};
struct C_1024720_3 {
    void sub_1147ae0() noexcept;
    void sub_1147bd0(void*) noexcept;
    char _0[0x48];
};
struct C_1024720_13 {
    void sub_1147ae0() noexcept;
};
struct C_1024720_12 {
    void sub_1147ae0() noexcept;
};
struct C_1024720_11 {
    void sub_1147ae0() noexcept;
};
struct C_1024720_10 {
    void sub_1147ae0() noexcept;
};
struct C_1024720_9 {
    void sub_1147ae0() noexcept;
};
struct C_1024720_8 {
    void sub_1147ae0() noexcept;
};
struct C_1024720 {
    void f_1024720() noexcept;
    void* m0;
    C_1024720_4* m8;
    C_1024720_7 m10;
    char _11[0x47];
    C_1024720_3 m58;
    C_1024720_8 ma0;
    char _a1[0x47];
    C_1024720_9 me8;
    char _e9[0x47];
    C_1024720_10 m130;
    char _131[0x47];
    C_1024720_11 m178;
    char _179[0x47];
    C_1024720_12 m1c0;
    char _1c1[0x47];
    C_1024720_13 m208;
    char _209[0x47];
    unsigned m250;
};
struct C_1024720_1 {
    void* m0;
    C_1024720_2* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
};
struct C_1024720_2 {
    void* m0;
};
struct C_1024720_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_1024720_5 {
    C_1024720_1* m0;
};
struct C_1024720_6 {
    void* m0;
};
void sub_0fedaf0();
void lib__ZN2nn3mem17StandardAllocatorC1Ev(void*) noexcept __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
extern char data_1c45690;
extern char data_1c46d18;
extern __attribute__((aligned(8))) C_1024720_5 data_1cc8b30;
extern __attribute__((aligned(8))) C_1024720_6 data_1cc8b38;
void C_1024720::f_1024720() noexcept {
    m0 = &data_1c46d18;
    C_1024720_1* x20_1 = data_1cc8b30.m0;
    if (!x20_1) {
        C_1024720_1* x0_13 = (C_1024720_1*)::operator new(200);
        x20_1 = x0_13;
        x0_13->m0 = nullptr;
        x0_13->mc0 = nullptr;
        x0_13->m8 = nullptr;
        x0_13->mb0 = nullptr;
        x0_13->m10 = nullptr;
        x0_13->ma0 = nullptr;
        x0_13->m20 = nullptr;
        x0_13->m90 = nullptr;
        x0_13->m30 = nullptr;
        x0_13->m80 = nullptr;
        x0_13->m40 = nullptr;
        x0_13->m70 = nullptr;
        x0_13->m50 = nullptr;
        x0_13->m58 = nullptr;
        x0_13->m68 = nullptr;
        x0_13->m48 = nullptr;
        x0_13->m78 = nullptr;
        x0_13->m38 = nullptr;
        x0_13->m88 = nullptr;
        x0_13->m28 = nullptr;
        x0_13->m98 = nullptr;
        x0_13->m18 = nullptr;
        x0_13->ma8 = nullptr;
        x0_13->mb8 = nullptr;
        x0_13->m60 = nullptr;
        x20_1->m58 = &data_1c45690;
        lib__ZN2nn3mem17StandardAllocatorC1Ev(&x0_13->m60);
        C_1024720_1* x0_15 = data_1cc8b30.m0;
        x20_1->mb8 = nullptr;
        x20_1->mc0 = nullptr;
        data_1cc8b30.m0 = x20_1;
        if (x0_15) {
            ((void (*)(unsigned long))data_1cc8b38.m0)((unsigned long)x0_15);
            x20_1 = data_1cc8b30.m0;
        }
        data_1cc8b38.m0 = (void*)sub_0fedaf0;
    }
    if ((int)m250 >= 1) {
        void* x21_2 = x20_1->m8->m0;
        m10.sub_1147bd0(x21_2);
        if ((int)m250 > 1) {
            C_1024720_3* x22_1 = &m58;
            unsigned long x23_1 = 1;
            do {
                x22_1->sub_1147bd0(x21_2);
                x23_1 = x23_1 + 1;
                x22_1 = x22_1 + 1;
            } while ((long)x23_1 < (long)(int)m250);
        }
    }
    m208.sub_1147ae0();
    m1c0.sub_1147ae0();
    m178.sub_1147ae0();
    m130.sub_1147ae0();
    me8.sub_1147ae0();
    ma0.sub_1147ae0();
    m58.sub_1147ae0();
    m10.sub_1147ae0();
    C_1024720_4* x0_11 = m8;
    if (x0_11 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_11 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_11->v3();
    }
}
}

namespace at_1025ce0 {
struct C_1025ce0;
struct C_1025ce0_2;
struct C_1025ce0_1;
struct C_1025ce0 {
    void f_1025ce0();
    char _0[0x2d8];
    C_1025ce0_1* m2d8;
    char _2e0[0x8];
    void* m2e8;
    void* m2f0;
};
struct C_1025ce0_2 {
    void sub_0ffcde0();
};
struct C_1025ce0_1 {
    char _0[0x18];
    C_1025ce0_2 m18;
};
void C_1025ce0::f_1025ce0() {
    m2f0 = m2e8;
    m2d8->m18.sub_0ffcde0();
}
}

namespace at_1026b80 {
struct C_1026b80;
struct C_1026b80_1;
struct C_1026b80 {
    void f_1026b80();
    char _0[0x270];
    C_1026b80_1* m270;
    char _278[0x58];
    unsigned m2d0;
};
struct C_1026b80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void C_1026b80::f_1026b80() {
    m270->v5(m2d0);
}
}

namespace at_1026ba0 {
struct C_1026ba0;
struct C_1026ba0_1;
struct C_1026ba0 {
    void f_1026ba0(void* x1, void* x2);
    char _0[0x2d8];
    C_1026ba0_1* m2d8;
    char _2e0[0x50];
    unsigned m330;
    char _334[0x4];
    void* m338;
    void* m340;
};
struct C_1026ba0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*, void*);
};
void C_1026ba0::f_1026ba0(void* x1, void* x2) {
    m338 = x1;
    m340 = x2;
    m330 = 3;
    m2d8->v7(x1, x2);
}
}

namespace at_1027870 {
struct C_1027870_2;
struct C_1027870;
struct C_1027870_1;
struct C_1027870_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_1027870 {
    void sub_10278b0(void*);
    void f_1027870(C_1027870_1* x1);
    char _0[0x18];
    C_1027870_2 m18;
    unsigned char m20;
};
struct C_1027870_1 {
    char _0[0x188];
    unsigned char m188;
};
void C_1027870::f_1027870(C_1027870_1* x1) {
    sub_10278b0(x1);
    x1->m188 = m20;
    itself(m18).v7(x1);
}
}

namespace at_1027f00 {
struct C_1027f00 {
    void* f_1027f00(unsigned p1);
    char _0[0x58];
    unsigned long m58;
};
void* C_1027f00::f_1027f00(unsigned p1) {
    return *(void**)((char*)m58 + ((long)(int)p1 << 3));
}
}

namespace at_1027f20 {
void sub_0fd7630();
extern char data_1cc6ef0;
unsigned long f_1027f20(void* x0, void* x1) {
    sub_0fd7630();
    return (unsigned long)((void*)x1 == (void*)&data_1cc6ef0);
}
}

namespace at_1028110 {
struct C_1028110_0;
struct C_1028110_1;
struct C_1028110_2;
struct C_1028110_3;
struct C_1028110_0 {
    char _0[0x28];
    C_1028110_2* m28;
};
struct C_1028110_1 {
    char _0[0x48];
    int m48;
};
struct C_1028110_2 {
    C_1028110_3* sub_113c050();
};
struct C_1028110_3 {
    void sub_11461c0(void*, void*, void*);
};
void f_1028110(C_1028110_1* x0, void* x1, void* x2, void* x3) {
    (*(C_1028110_0**)((char*)((unsigned long)x0 + ((long)x0->m48 << 5)) + 24))->m28->sub_113c050()->sub_11461c0(x1, x2, x3);
}
}

namespace at_1029b00 {
struct C_1029b00;
struct C_1029b00_1;
struct C_1029b00 {
    void f_1029b00() noexcept;
    char _0[0x18];
    void* m18;
    C_1029b00_1* m20;
};
struct C_1029b00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_1029b00::f_1029b00() noexcept {
    m20->v3(m18);
}
}

namespace at_1029b70 {
struct C_1029b70;
struct C_1029b70_1;
struct C_1029b70 {
    void f_1029b70() noexcept;
    char _0[0x18];
    void* m18;
    C_1029b70_1* m20;
};
struct C_1029b70_1 {
    virtual void v0();
    virtual void v1(void*);
};
void C_1029b70::f_1029b70() noexcept {
    m20->v1(m18);
}
}

namespace at_102a340 {
struct C_102a340 {
    void sub_0ff3790() noexcept;
    void f_102a340() noexcept;
    void* m0;
    char _8[0x78];
    void* m80;
    void* m88;
};
extern char data_1c457c0;
void C_102a340::f_102a340() noexcept {
    m0 = &data_1c457c0;
    void* x0_1 = m80;
    m80 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m88)((unsigned long)x0_1);
    }
    sub_0ff3790();
    ::operator delete(this);
}
}

namespace at_102a390 {
struct C_102a390 {
    void sub_0ff2aa0(unsigned);
    void sub_0ff3ea0(unsigned, unsigned);
    void f_102a390(unsigned long x1);
};
void C_102a390::f_102a390(unsigned long x1) {
    sub_0ff2aa0((unsigned)x1);
    sub_0ff3ea0(1, 0);
    sub_0ff3ea0(2, 0);
    sub_0ff3ea0(3, 0);
    sub_0ff3ea0(4, 0);
    sub_0ff3ea0(5, 0);
    sub_0ff3ea0(7, 1);
    sub_0ff3ea0(6, 0);
}
}

namespace at_102a4b0 {
void sub_0fdf0d0();
void sub_102a550();
extern char data_1cc6f60;
extern char data_1cc8d48;
unsigned long f_102a4b0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_102a550();
    if ((void*)x1 != (void*)&data_1cc8d48) {
        sub_0fdf0d0();
        x0_1 = (void*)x1 == (void*)&data_1cc6f60;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_102a910 {
struct C_102a910 {
    void sub_102a940();
    void f_102a910();
    char _0[0x18];
    void* m18;
    unsigned long m20;
    void* m28;
    unsigned long m30;
    void* m38;
    unsigned long m40;
    void* m48;
    unsigned long m50;
    void* m58;
    unsigned long m60;
    void* m68;
    unsigned long m70;
    void* m78;
    unsigned long m80;
    void* m88;
    unsigned long m90;
    void* m98;
    unsigned long ma0;
};
void C_102a910::f_102a910() {
    m18 = nullptr;
    m20 = 8;
    m28 = nullptr;
    m30 = 8;
    m38 = nullptr;
    m40 = 0xfffffffffffffffful;
    m48 = nullptr;
    m50 = 8;
    m58 = nullptr;
    m60 = 0xfffffffffffffffful;
    m68 = nullptr;
    m70 = 8;
    m78 = nullptr;
    m80 = 0xfffffffffffffffful;
    m88 = nullptr;
    m90 = 8;
    m98 = nullptr;
    ma0 = 0xfffffffffffffffful;
    sub_102a940();
}
}

namespace at_102a940 {
struct C_102a940 {
    void f_102a940();
    unsigned long m0;
    unsigned long m8;
    unsigned short m10;
    char _12[0x6];
    void* m18;
    void* m20;
    void* m28;
    unsigned long m30;
    void* m38;
    unsigned long m40;
    void* m48;
    unsigned long m50;
    void* m58;
    unsigned long m60;
    void* m68;
    unsigned long m70;
    void* m78;
    unsigned long m80;
    void* m88;
    unsigned long m90;
    void* m98;
    unsigned long ma0;
};
void C_102a940::f_102a940() {
    m0 = 0xfffffffffffffffful;
    m8 = 0xfffffffffffffffful;
    m10 = 1;
    m18 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m30 = 8;
    m38 = nullptr;
    m40 = 0xfffffffffffffffful;
    m48 = nullptr;
    m50 = 8;
    m58 = nullptr;
    m60 = 0xfffffffffffffffful;
    m68 = nullptr;
    m70 = 8;
    m78 = nullptr;
    m80 = 0xfffffffffffffffful;
    m88 = nullptr;
    m90 = 8;
    m98 = nullptr;
    ma0 = 0xfffffffffffffffful;
}
}

namespace at_102a9e0 {
struct C_102a9e0;
struct C_102a9e0_1;
struct C_102a9e0_2;
struct C_102a9e0_3;
struct C_102a9e0 {
    void f_102a9e0();
    C_102a9e0_2* m0;
    char _8[0x8];
    C_102a9e0_1* m10;
};
struct C_102a9e0_1 {
    void sub_102a980() noexcept;
};
struct C_102a9e0_2 {
    virtual void v0();
    void sub_0fee220();
    char _8[0x48];
    C_102a9e0_3* m50;
};
struct C_102a9e0_3 {
    void sub_0fee220();
};
void C_102a9e0::f_102a9e0() {
    C_102a9e0_1* x19_2;
    C_102a9e0_2* x20_1;
    auto cw_ = [&]() INLINE {
        m10->sub_102a980();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m0->m50->sub_0fee220();
    cw.on = false;
    x20_1 = m0;
    x20_1->v0();
    cw.on = true;
    x20_1->sub_0fee220();
    cw.on = false;
    m0 = nullptr;
    x19_2 = m10;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_102aac0 {
struct C_102aac0 {
    void f_102aac0() noexcept;
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
void C_102aac0::f_102aac0() noexcept {
    float s1_1 = m4;
    float s2_1 = m8;
    void* x8_1 = m10;
    void* x0_1 = m18;
    m0 = ((float (*)(unsigned long, float, float, float))x8_1)((unsigned long)x0_1, fundef, s1_1, s2_1);
}
}

namespace at_102aaf0 {
struct C_102aaf0_3;
struct C_102aaf0;
struct C_102aaf0_1;
struct C_102aaf0_2;
struct C_102aaf0_3 {
    void sub_102b540() noexcept;
};
struct C_102aaf0 {
    void sub_102b2d0();
    void f_102aaf0() noexcept;
    void* m0;
    char _8[0x8];
    C_102aaf0_2* m10;
    char _18[0x8];
    C_102aaf0_1* m20;
    char _28[0x8];
    C_102aaf0_3 m30;
    char _31[0x17];
    void* m48;
    void* m50;
    char _58[0x18];
    std::__1::mutex m70;
};
struct C_102aaf0_1 {
    void sub_102b620() noexcept;
};
struct C_102aaf0_2 {
    void sub_102b620() noexcept;
};
extern char data_1c47078;
void C_102aaf0::f_102aaf0() noexcept {
    void* x0_2;
    C_102aaf0_1* x0_4;
    C_102aaf0_2* x0_5;
    m0 = &data_1c47078;
    auto cw_ = [&]() INLINE {
        m70.~mutex();
        void* x0_8e = m48;
        m48 = nullptr;
        if (x0_8e) {
            ((void (*)(unsigned long))m50)((unsigned long)x0_8e);
        }
        m30.sub_102b540();
        m20->sub_102b620();
        m10->sub_102b620();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_102b2d0();
    cw.on = false;
    m70.~mutex();
    x0_2 = m48;
    m48 = nullptr;
    if (x0_2) {
        ((void (*)(unsigned long))m50)((unsigned long)x0_2);
    }
    m30.sub_102b540();
    x0_4 = m20;
    if (x0_4) {
        ((Owner*)x0_4)->__release_weak();
    }
    x0_5 = m10;
    if (x0_5) {
        ((Owner*)x0_5)->__release_weak();
        return;
    }
}
}

namespace at_102abe0 {
struct C_102abe0;
struct C_102abe0_1;
struct C_102abe0_2;
struct C_102abe0_3;
struct C_102abe0_4;
struct C_102abe0_5;
struct C_102abe0_6;
struct C_102abe0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void f_102abe0();
    C_102abe0_2* m8;
    Owner* m10;
    char _18[0x10];
    C_102abe0_4* m28;
    char _30[0x31];
    unsigned char m61;
    unsigned char m62;
};
struct C_102abe0_1 {
    void sub_0022240();
};
struct C_102abe0_2 {
    C_102abe0_3* m0;
};
struct C_102abe0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
    char _8[0x60];
    void* m68;
};
struct C_102abe0_4 {
    char _0[0x30];
    unsigned short m30;
    char _32[0xe];
    unsigned long m40;
};
struct C_102abe0_5 {
};
struct C_102abe0_6 {
    char _0[0x8];
    unsigned char m8;
};
void sub_11317b0(void*);
LOCAL void C_102abe0::f_102abe0() {
    C_102abe0_1* x19_1;
    v3();
    Owner* x0_1 = m10;
    m62 = 0;
    if (x0_1) {
        C_102abe0_1* x0_2 = (C_102abe0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_102abe0_2* x21_1 = m8;
            if (x21_1) {
                C_102abe0_3* x0_3 = x21_1->m0;
                if (x0_3 && x0_3->m68) {
                    C_102abe0_4* x8_4 = m28;
                    unsigned long x9_1 = x8_4->m30;
                    if (x9_1 != 0) {
                        C_102abe0_5* x22_1 = nullptr;
                        do {
                            C_102abe0_6* x0_4 = (C_102abe0_6*)(x8_4->m40 + (unsigned long)x22_1);
                            if (x0_4->m8 >> 1 & 1) {
                                sub_11317b0(x0_4);
                            }
                            if (x9_1 * 112 - 112 == (unsigned long)x22_1) {
                                break;
                            }
                            x8_4 = m28;
                            x22_1 = &(*(C_102abe0_5*)((char*)x22_1 + 112));
                        } while (1);
                        x0_3 = x21_1->m0;
                    }
                    x0_3->v3();
                    x21_1->m0->v7(m28);
                    m61 = 1;
                }
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_0022240();
}
}

namespace at_102acd0 {
struct C_102acd0;
struct C_102acd0_1;
struct C_102acd0_2;
struct C_102acd0_3;
struct C_102acd0_4;
struct C_102acd0 {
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
    virtual float v10();
    void f_102acd0();
    C_102acd0_2* m8;
    Owner* m10;
    char _18[0x48];
    unsigned char m60;
    char _61[0x1];
    unsigned char m62;
    char _63[0x1];
    float m64;
    unsigned m68;
};
struct C_102acd0_1 {
    void sub_0022240() noexcept;
};
struct C_102acd0_2 {
    C_102acd0_3* m0;
};
struct C_102acd0_3 {
    char _0[0x8];
    C_102acd0_4* m8;
    char _10[0x58];
    void* m68;
};
struct C_102acd0_4 {
    void sub_102aa80();
};
LOCAL void C_102acd0::f_102acd0() {
    float s0_1;
    float s0_2;
    float s8_1;
    Owner* x0_1;
    C_102acd0_1* x19_1;
    C_102acd0_2* x8_1;
    C_102acd0_3* x8_2;
    x0_1 = m10;
    if (x0_1) {
        x19_1 = (C_102acd0_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m8;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_0022240();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        x8_2 = x8_1->m0;
        if (x8_2 && x8_2->m68 && m60 == 0) {
            if (m62 == 0) {
                x8_2->m8->sub_102aa80();
                m62 = 1;
            }
            s8_1 = m64;
            cw.on = true;
            s0_1 = v10();
            cw.on = false;
            if (s8_1 > s0_1) {
                m68 = m68 + 1;
            }
            cw.on = true;
            s0_2 = v10();
            cw.on = false;
            m64 = s0_2;
        }
    }
    x19_1->sub_0022240();
}
}

namespace at_102adb0 {
struct C_102adb0;
struct C_102adb0_1;
struct C_102adb0_2;
struct C_102adb0_3;
struct C_102adb0_4;
struct C_102adb0 {
    unsigned f_102adb0();
    char _0[0x8];
    C_102adb0_2* m8;
    C_102adb0_1* m10;
};
struct C_102adb0_1 {
    void sub_0022240();
};
struct C_102adb0_2 {
    C_102adb0_3* m0;
};
struct C_102adb0_3 {
    char _0[0x8];
    C_102adb0_4* m8;
    char _10[0x58];
    void* m68;
};
struct C_102adb0_4 {
    char _0[0x10];
    void* m10;
};
void sub_11273c0();
unsigned C_102adb0::f_102adb0() {
    C_102adb0_1* x0_1;
    unsigned x19_2;
    C_102adb0_2* x8_1;
    C_102adb0_3* x8_2;
    x0_1 = m10;
    if (!x0_1) {
        goto L102ae04;
    }
n1:;
    x0_1 = (C_102adb0_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto L102ae04;
    }
n2:;
    x8_1 = m8;
    if (!x8_1) {
        goto L102ae04;
    }
n3:;
    x8_2 = x8_1->m0;
    if (!x8_2 || !x8_2->m68) {
        goto L102ae04;
    }
n5:;
    x19_2 = (void*)x8_2->m8->m10 == (void*)(void*)sub_11273c0;
    goto L102ae08;
L102ae04:;
    x19_2 = 0;
L102ae08:;
    x0_1->sub_0022240();
    return x19_2;
}
}

namespace at_102ae40 {
struct C_102ae40_0;
struct C_102ae40_1;
struct C_102ae40_2;
struct C_102ae40_3;
struct C_102ae40_0 {
    C_102ae40_3* m0;
};
struct C_102ae40_1 {
    float m0;
    char _4[0x4];
    float m8;
};
struct C_102ae40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
    C_102ae40_0* m8;
    Owner* m10;
};
struct C_102ae40_3 {
    char _0[0x8];
    C_102ae40_1* m8;
};
void sub_0022240(void*) noexcept;
unsigned f_102ae40(C_102ae40_2* x0, unsigned char p1) {
    Owner* x0_1;
    Owner* x0_2;
    bool x0_5;
    unsigned x0_7;
    Owner* x19_1;
    unsigned x20_2;
    C_102ae40_0* x22_1;
    C_102ae40_1* x8_8;
    x0_1 = x0->m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            x22_1 = x0->m8;
        } else {
L102ae80:;
            x22_1 = nullptr;
        }
    } else {
        x19_1 = nullptr;
        goto L102ae80;
    }
    if (p1 == 0) {
        {
        auto c7_ = [&]() INLINE {
            sub_0022240(x19_1);
        };
        x0->v5();
        Guard<decltype(c7_)> c7{c7_, true};
        c7.on = false;
        }
    }
    {
    auto c8_ = [&]() INLINE {
        sub_0022240(x19_1);
    };
    Guard<decltype(c8_)> c8{c8_, true};
    x0_5 = (*(bool (***)(void*))x0)[5]((void*)x0);
    c8.on = false;
    }
    if (x0_5) {
        {
        auto c9_ = [&]() INLINE {
            sub_0022240(x19_1);
        };
        x0_7 = x0->v7();
        Guard<decltype(c9_)> c9{c9_, true};
        c9.on = false;
        }
        x20_2 = (int)x0_7 > 0;
    } else {
        x8_8 = x22_1->m0->m8;
        x20_2 = vabds_f32(x8_8->m0, x8_8->m8) < 9.999999747378752e-06f;
    }
    sub_0022240(x19_1);
    return x20_2;
}
}

namespace at_102b050 {
struct C_102b050;
struct C_102b050_1;
struct C_102b050_2;
struct C_102b050_3;
struct C_102b050_4;
struct C_102b050 {
    void f_102b050(float s0);
    char _0[0x8];
    C_102b050_2* m8;
    C_102b050_1* m10;
};
struct C_102b050_1 {
    void sub_0022240();
};
struct C_102b050_2 {
    C_102b050_3* m0;
};
struct C_102b050_3 {
    char _0[0x8];
    C_102b050_4* m8;
    char _10[0x58];
    void* m68;
};
struct C_102b050_4 {
    char _0[0xc];
    float mc;
};
LOCAL void C_102b050::f_102b050(float s0) {
    C_102b050_1* x0_1 = m10;
    if (x0_1) {
        x0_1 = (C_102b050_1*)((Owner*)x0_1)->lock();
        if (x0_1) {
            C_102b050_2* x8_1 = m8;
            if (x8_1) {
                C_102b050_3* x8_2 = x8_1->m0;
                if (x8_2 && x8_2->m68) {
                    x8_2->m8->mc = s0;
                }
            }
        }
    }
    x0_1->sub_0022240();
}
}

namespace at_102b110 {
struct C_102b110_0;
struct C_102b110_1;
struct C_102b110_2;
struct C_102b110_3;
struct C_102b110_4;
struct C_102b110_6;
struct C_102b110_5;
struct C_102b110_0 {
    C_102b110_3* m0;
};
struct C_102b110_1 {
    C_102b110_1() {}
    C_102b110_1(const C_102b110_1&);
    void* m0;
    Owner* m8;
};
struct C_102b110_2 {
    char _0[0x8];
    C_102b110_0* m8;
    Owner* m10;
};
struct C_102b110_3 {
    char _0[0x68];
    C_102b110_4* m68;
};
struct C_102b110_4 {
    char _0[0x8];
    C_102b110_5* m8;
};
struct C_102b110_6 {
};
struct C_102b110_5 {
    char _0[0x2];
    C_102b110_6 m2;
};
void sub_0022240(void*);
Owner* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_1703a6c;
LOCAL C_102b110_1 f_102b110(C_102b110_2* x0) {
    Owner* x0_1;
    Owner* x20_1;
    void* x21_2;
    C_102b110_0* x8_1;
    C_102b110_1 result;
    x0_1 = x0->m10;
    if (!x0_1) {
        goto L102b160;
    }
n1:;
    x0_1 = x0_1->lock();
    x20_1 = x0_1;
    if (!x0_1) {
        goto L102b164;
    }
n2:;
    x8_1 = x0->m8;
    if (!x8_1) {
        goto L102b188;
    }
n3:;
    x21_2 = &x8_1->m0->m68->m8->m2;
    x0_1 = (Owner*)(__builtin_strlen((char*)x21_2));
    goto L102b16c;
L102b160:;
    x20_1 = nullptr;
L102b164:;
    x21_2 = &data_1703a6c;
L102b16c:;
    result.m0 = x21_2;
    result.m8 = x0_1;
    sub_0022240(x20_1);
    return result;
L102b188:;
    x0_1 = nullptr;
    goto L102b164;
}
}

namespace at_102b200 {
struct C_102b200_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_0022240(void*);
unsigned f_102b200(C_102b200_0* x0, void* x1) {
    Owner* x0_1;
    void* x8_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x0_1 = x0_1->lock();
        if (x0_1) {
            x8_1 = x0->m8;
        } else {
L102b22c:;
            x8_1 = nullptr;
        }
    } else {
        goto L102b22c;
    }
    unsigned result = (x8_1 == x1);
    sub_0022240(x0_1);
    return result;
}
}

namespace at_102b630 {
struct C_102b630;
struct C_102b630_1;
struct C_102b630 {
    void f_102b630() noexcept;
    C_102b630_1* m0;
    C_102b630_1* m8;
};
struct C_102b630_1 {
    void* m0;
};
void C_102b630::f_102b630() noexcept {
    C_102b630_1* x20_1 = m0;
    if (x20_1) {
        C_102b630_1* x8_1 = m8;
        C_102b630_1* x21_1 = x8_1;
        while (x21_1 != x20_1) {
            x21_1 = (C_102b630_1*)((char*)x21_1 - 16);
            void* x0_1 = x21_1->m0;
            x21_1->m0 = nullptr;
            if (x0_1) {
                ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_1);
            }
            x8_1 = x21_1;
        }
        C_102b630_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_102d6f0 {
struct C_102d6f0;
struct C_102d6f0_1;
struct C_102d6f0_2;
struct C_102d6f0_3;
struct C_102d6f0_4;
struct C_102d6f0 {
    C_102d6f0_1 f_102d6f0(C_102d6f0_4* x1);
    char _0[0x8];
    C_102d6f0_2* m8;
};
struct C_102d6f0_1 {
    C_102d6f0_1() {}
    C_102d6f0_1(const C_102d6f0_1&);
    void* m0;
};
struct C_102d6f0_2 {
    void sub_102d750(void*, void*);
    char _0[0x30];
    C_102d6f0_3* m30;
    C_102d6f0_3* m38;
};
struct C_102d6f0_3 {
    char _0[0x88];
};
struct C_102d6f0_4 {
    void* m0;
};
C_102d6f0_1 C_102d6f0::f_102d6f0(C_102d6f0_4* x1) {
    C_102d6f0_1 result;
    C_102d6f0_2* x20_1 = m8;
    C_102d6f0_3* x21_1 = x20_1->m30;
    C_102d6f0_3* x23_1 = x20_1->m38;
    void* x22_1 = x1->m0;
    while (x21_1 != x23_1) {
        x20_1->sub_102d750(x22_1, x21_1);
        x21_1 = x21_1 + 1;
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_102e1d0 {
struct C_102e1d0_0 {
    void* m0;
    void* m8;
    void* m10;
};
void sub_102b630(void*) noexcept;
void f_102e1d0(C_102e1d0_0* x0) noexcept {
    void* x20_1 = x0->m8;
    do {
        void* x21_1 = x0->m10;
        if (x21_1 == x20_1) {
            break;
        }
        x0->m10 = ((char*)x21_1 - 136);
        void* x0_2 = *(void**)((char*)x21_1 - 16);
        *(void**)((char*)x21_1 - 16) = nullptr;
        if (x0_2) {
            ((void (*)(unsigned long))*(void**)((char*)x21_1 - 8))((unsigned long)x0_2);
        }
        void* x0_3 = *(void**)((char*)x21_1 - 32);
        *(void**)((char*)x21_1 - 32) = nullptr;
        if (x0_3) {
            ((void (*)(unsigned long))*(void**)((char*)x21_1 - 24))((unsigned long)x0_3);
        }
        sub_102b630(((char*)x21_1 - 56));
        sub_102b630(((char*)x21_1 - 80));
        void* x0_6 = *(void**)((char*)x21_1 - 104);
        if (x0_6) {
            *(void**)((char*)x21_1 - 96) = x0_6;
            ::operator delete(x0_6);
            continue;
        }
    } while (1);
    void* x0_1 = x0->m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_102e400 {
struct C_102e400 {
    void f_102e400() noexcept;
    void* m0;
    void* m8;
    void* m10;
};
void C_102e400::f_102e400() noexcept {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        m10 = ((char*)x8_1 - 16);
        void* x0_2 = *(void**)((char*)x8_1 - 16);
        *(void**)((char*)x8_1 - 16) = nullptr;
        if (x0_2) {
            ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_2);
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_102e4a0 {
struct C_102e4a0;
struct C_102e4a0_1;
struct C_102e4a0 {
    void f_102e4a0(C_102e4a0_1* x1);
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    char _28[0x3c];
    unsigned m64;
    unsigned m68;
};
struct C_102e4a0_1 {
    void* m0;
    Owner* m8;
};
void C_102e4a0::f_102e4a0(C_102e4a0_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_weak();
    }
    Owner* x0_1 = m20;
    m18 = x9_1;
    m20 = x8_1;
    if (x0_1) {
        x0_1->__release_weak();
    }
    void* x9_2 = x1->m0;
    Owner* x8_2 = x1->m8;
    if (x8_2) {
        x8_2->__add_weak();
    }
    Owner* x0_2 = m10;
    m8 = x9_2;
    m10 = x8_2;
    if (x0_2) {
        x0_2->__release_weak();
    }
    m64 = 0;
    m68 = 0;
    *(unsigned short*)((char*)this + 97) = 256;
}
}

}
// family 0x10208e0 _ZN3per10at_10208e09C_10208e09f_10208e0EPNS0_11C_10208e0_3E
// family 0x1020b20 _ZN3per10at_1020b209C_1020b209f_1020b20Ev
// family 0x1021130 _ZN3per10at_10211309C_10211309f_1021130EPNS0_11C_1021130_3E
// family 0x1021530 _ZN3per10at_10215309C_10215309f_1021530Ev
// family 0x10240f0 _ZN3per10at_10240f09C_10240f09f_10240f0Ev
// family 0x1024140 _ZN3per10at_10241409C_10241409f_1024140Ev
// family 0x1024370 _ZN3per10at_10243709f_1024370EPvPNS0_11C_1024370_0E
// family 0x1024390 _ZN3per10at_10243909f_1024390EPvPNS0_11C_1024390_0E
// family 0x1024720 _ZN3per10at_10247209C_10247209f_1024720Ev
// family 0x1025ce0 _ZN3per10at_1025ce09C_1025ce09f_1025ce0Ev
// family 0x1026b80 _ZN3per10at_1026b809C_1026b809f_1026b80Ev
// family 0x1026ba0 _ZN3per10at_1026ba09C_1026ba09f_1026ba0EPvS2_
// family 0x1027870 _ZN3per10at_10278709C_10278709f_1027870EPNS0_11C_1027870_1E
// family 0x1027f00 _ZN3per10at_1027f009C_1027f009f_1027f00Ej
// family 0x1027f20 _ZN3per10at_1027f209f_1027f20EPvS1_
// family 0x1028110 _ZN3per10at_10281109f_1028110EPNS0_11C_1028110_1EPvS3_S3_
// family 0x1029b00 _ZN3per10at_1029b009C_1029b009f_1029b00Ev
// family 0x1029b70 _ZN3per10at_1029b709C_1029b709f_1029b70Ev
// family 0x102a340 _ZN3per10at_102a3409C_102a3409f_102a340Ev
// family 0x102a390 _ZN3per10at_102a3909C_102a3909f_102a390Em
// family 0x102a4b0 _ZN3per10at_102a4b09f_102a4b0EPvS1_
// family 0x102a910 _ZN3per10at_102a9109C_102a9109f_102a910Ev
// family 0x102a940 _ZN3per10at_102a9409C_102a9409f_102a940Ev
// family 0x102a9e0 _ZN3per10at_102a9e09C_102a9e09f_102a9e0Ev
// family 0x102aac0 _ZN3per10at_102aac09C_102aac09f_102aac0Ev
// family 0x102aaf0 _ZN3per10at_102aaf09C_102aaf09f_102aaf0Ev
// family 0x102abe0 _ZN3per10at_102abe09C_102abe09f_102abe0Ev
// family 0x102acd0 _ZN3per10at_102acd09C_102acd09f_102acd0Ev
// family 0x102adb0 _ZN3per10at_102adb09C_102adb09f_102adb0Ev
// family 0x102ae40 _ZN3per10at_102ae409f_102ae40EPNS0_11C_102ae40_2Eh
// family 0x102b050 _ZN3per10at_102b0509C_102b0509f_102b050Ef
// family 0x102b110 _ZN3per10at_102b1109f_102b110EPNS0_11C_102b110_2E
// family 0x102b200 _ZN3per10at_102b2009f_102b200EPNS0_11C_102b200_0EPv
// family 0x102b630 _ZN3per10at_102b6309C_102b6309f_102b630Ev
// family 0x102d6f0 _ZN3per10at_102d6f09C_102d6f09f_102d6f0EPNS0_11C_102d6f0_4E
// family 0x102e1d0 _ZN3per10at_102e1d09f_102e1d0EPNS0_11C_102e1d0_0E
// family 0x102e400 _ZN3per10at_102e4009C_102e4009f_102e400Ev
// family 0x102e4a0 _ZN3per10at_102e4a09C_102e4a09f_102e4a0EPNS0_11C_102e4a0_1E
