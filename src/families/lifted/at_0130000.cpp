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
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_130930 {
struct C_130930 {
    void f_130930();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x4];
    short mc4;
    short mc6;
};
void C_130930::f_130930() {
    V4 q0_1;
    if ((int)mc4 >= (int)mc6) {
        q0_1 = vOne(0.7699999809265137f);
    } else {
        q0_1 = vOne(0.949999988079071f);
    }
    mb0 = vMul(mb0, vDup(q0_1, 0));
}
}

namespace at_130ea0 {
struct C_130ea0;
struct C_130ea0_1;
struct C_130ea0_2;
struct C_130ea0 {
    C_130ea0_1 f_130ea0();
    char _0[0x8];
    C_130ea0_2* m8;
};
struct C_130ea0_1 {
    C_130ea0_1() {}
    C_130ea0_1(const C_130ea0_1&);
    void* m0;
};
struct C_130ea0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_130ea0_1 C_130ea0::f_130ea0() {
    C_130ea0_1 result;
    C_130ea0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v28();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_131c20 {
struct C_131c20_0;
struct C_131c20_1;
struct C_131c20_2;
struct C_131c20_3;
struct C_131c20_0 {
    unsigned short m0;
    char _2[0x2];
};
struct C_131c20_1 {
    void* m0;
};
struct C_131c20_2 {
    C_131c20_3* m0;
};
struct C_131c20_3 {
    char _0[0x30];
    void* m30;
};
C_131c20_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_131c20(C_131c20_2* x0, unsigned p1) {
    unsigned short frc_; C_131c20_0& frc = *(C_131c20_0*)&frc_;
    frc.m0 = p1;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc);
    }
    C_131c20_1* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_1328c0 {
struct C_1328c0 {
    void f_1328c0();
    char _0[0x58];
    void* m58;
    Owner* m60;
    void* m68;
    Owner* m70;
    void* m78;
    Owner* m80;
};
void C_1328c0::f_1328c0() {
    Owner* x20_1 = m70;
    m68 = nullptr;
    m70 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m60;
    m58 = nullptr;
    m60 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m80;
    m78 = nullptr;
    m80 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
}
}

namespace at_135170 {
struct C_135170 {
    void sub_0fb6b70();
    void f_135170();
    char _0[0x80];
    void* m80;
    void* m88;
    char _90[0x190];
    void* m220;
    void* m228;
};
void C_135170::f_135170() {
    void* x8_1 = m228;
    m80 = m220;
    m88 = x8_1;
    sub_0fb6b70();
}
}

namespace at_135e40 {
struct C_135e40;
struct C_135e40_1;
struct C_135e40_2;
struct C_135e40 {
    C_135e40_1 f_135e40();
    char _0[0x8];
    C_135e40_2* m8;
};
struct C_135e40_1 {
    C_135e40_1() {}
    C_135e40_1(const C_135e40_1&);
    void* m0;
};
struct C_135e40_2 {
    void sub_0fb6b70();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    void* m88;
    char _90[0x190];
    void* m220;
    void* m228;
};
C_135e40_1 C_135e40::f_135e40() {
    C_135e40_1 result;
    C_135e40_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        void* x8_3 = x0_1->m228;
        x0_1->m80 = x0_1->m220;
        x0_1->m88 = x8_3;
        x0_1->sub_0fb6b70();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_135e90 {
struct C_135e90;
struct C_135e90_1;
struct C_135e90_2;
struct C_135e90_3;
struct C_135e90 {
    void sub_0fb5670(void*);
    void f_135e90(void* x1, C_135e90_1* x2);
    void* m0;
    char _8[0x140];
    void* m148;
    Owner* m150;
    unsigned char m158;
    unsigned char m159;
    char _15a[0x2];
    unsigned m15c;
    V4 m160;
    V4 m170;
    unsigned short m180;
};
struct C_135e90_1 {
    void* m0;
    Owner* m8;
    unsigned char m10;
    unsigned char m11;
    char _12[0x2];
    unsigned m14;
};
struct C_135e90_2 {
    V4 m0;
};
struct C_135e90_3 {
    V4 m0;
};
extern C_135e90_2 data_16ae4e0;
extern C_135e90_3 data_16af4e0;
extern char data_1b5f168;
void C_135e90::f_135e90(void* x1, C_135e90_1* x2) {
    sub_0fb5670(x1);
    m0 = &data_1b5f168;
    void* x8_3 = x2->m0;
    m148 = x8_3;
    Owner* x8_4 = x2->m8;
    m150 = x8_4;
    if (x8_4) {
        x8_4->__add_weak();
    }
    unsigned x8_6 = x2->m10;
    m158 = x8_6;
    unsigned x8_7 = x2->m11;
    V4 q0_1 = data_16ae4e0.m0;
    V4 q1_1 = data_16af4e0.m0;
    m159 = x8_7;
    unsigned x8_8 = x2->m14;
    m160 = q0_1;
    m170 = q1_1;
    m15c = x8_8;
    m180 = 1;
}
}

namespace at_139610 {
struct C_139610;
struct C_139610_1;
struct C_139610_4;
struct C_139610_2;
struct C_139610_3;
struct C_139610 {
    V4 sub_0136590();
    void sub_0fb63e0();
    void sub_0fb6e00(void*);
    void f_139610();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
    char _e1[0xa7];
    C_139610_2* m188;
};
struct C_139610_1 {
    V4 m0;
};
struct C_139610_4 {
};
struct C_139610_2 {
    void sub_0fb63e0();
    void sub_0fb6b70();
    char _0[0x80];
    Wide m80;
    char _90[0x20];
    C_139610_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_139610_3 {
    float m0;
};
void lib_placedv_26(void*, void*, float, float) __asm__("placedv:26");
extern C_139610_3 data_1cc6e80;
void C_139610::f_139610() {
    C_139610_1 fr10;
    C_139610_2* x0_1 = m188;
    float s1_1 = data_1cc6e80.m0;
    put<26, float, float>(&fr10, x0_1, 0.0f, s1_1);
    C_139610_2* x20_1 = m188;
    if (x20_1->me0 != 0) {
        [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    }
    sub_0fb6e00(&x20_1->mb0);
    V4 q0_2 = sub_0136590();
    if (me0 != 0) {
        [&]() INLINE noexcept { sub_0fb63e0(); }();
        q0_2 = q0_2;
    }
    fr10.m0 = vAdd(q0_2, mb0);
    sub_0fb6e00(&fr10);
    C_139610_2* x0_5 = m188;
    put16(x0_5->m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x0_5->sub_0fb6b70();
}
}

namespace at_139d90 {
struct C_139d90;
struct C_139d90_1;
struct C_139d90 {
    void f_139d90();
    void* m0;
    char _8[0x18];
    C_139d90_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_139d90_1 {
    void sub_0139ca0();
};
extern char data_1b5f508;
void C_139d90::f_139d90() {
    m0 = &data_1b5f508;
    m38.~recursive_mutex();
    m20->sub_0139ca0();
    ::operator delete(this);
}
}

namespace at_13a570 {
struct C_13a570;
struct C_13a570_1;
struct C_13a570_2;
struct C_13a570 {
    void f_13a570();
    C_13a570_1* m0;
    C_13a570_1* m8;
};
struct C_13a570_1 {
    char _0[0x20];
    C_13a570_2* m20;
    char _28[0x8];
};
struct C_13a570_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_13a570::f_13a570() {
    C_13a570_1* x20_1 = m0;
    if (x20_1) {
        C_13a570_1* x21_1 = m8;
        C_13a570_1* x0_3 = x20_1;
        if (x21_1 != x20_1) {
            C_13a570_2* x0_1 = x21_1[-1].m20;
            C_13a570_1* x22_1 = x21_1 - 1;
            if ((void*)x22_1 == (void*)x0_1) {
                x0_1->v4();
            } else {
                if (x0_1) {
                    x0_1->v5();
                }
            }
            if (x22_1 != x20_1) {
                C_13a570_2* x0_2 = x21_1[-2].m20;
                C_13a570_1* x22_2 = x21_1 - 2;
                if ((void*)x22_2 == (void*)x0_2) {
                    x0_2->v4();
                } else {
                    if (x0_2) {
                        x0_2->v5();
                    }
                }
                if (x22_2 != x20_1) {
                    do {
                        C_13a570_2* x0_4 = x21_1[-3].m20;
                        if ((void*)(x21_1 - 3) == (void*)x0_4) {
                            x0_4->v4();
                        } else {
                            if (x0_4) {
                                x0_4->v5();
                            }
                        }
                        x21_1 = x21_1 - 1;
                    } while ((void*)(x20_1 + 2) != (void*)x21_1);
                }
            }
            x0_3 = m0;
        }
        m8 = x20_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_13a7e0 {
struct C_13a7e0;
struct C_13a7e0_1;
struct C_13a7e0 {
    void f_13a7e0();
    void* m0;
    void* m8;
    void* m10;
};
struct C_13a7e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_13a7e0::f_13a7e0() {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if ((void*)x8_1 == (void*)x20_1) {
            break;
        }
        void* x9_1 = ((char*)x8_1 - 48);
        m10 = x9_1;
        C_13a7e0_1* x0_2 = *(C_13a7e0_1**)((char*)x8_1 - 16);
        if ((void*)x9_1 == (void*)x0_2) {
            x0_2->v4();
            continue;
        }
        if (x0_2) {
            x0_2->v5();
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_13aa80 {
struct C_13aa80;
struct C_13aa80_1;
struct C_13aa80 {
    void f_13aa80();
    void* m0;
    char _8[0x18];
    C_13aa80_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_13aa80_1 {
    void sub_0139c30();
};
extern char data_1b5f460;
void C_13aa80::f_13aa80() {
    m0 = &data_1b5f460;
    m38.~recursive_mutex();
    m20->sub_0139c30();
    ::operator delete(this);
}
}

namespace at_13b980 {
struct C_13b980;
struct C_13b980_1;
struct C_13b980 {
    void f_13b980();
    char _0[0xb0];
    C_13b980_1* mb0;
    char _b8[0x99];
    unsigned char m151;
};
struct C_13b980_1 {
    char _0[0x30];
    void* m30;
};
void C_13b980::f_13b980() {
    if (m151 == 0) {
        return;
    }
    C_13b980_1* x8_2 = mb0;
    m151 = 0;
    ((void (*)(unsigned long, unsigned))x8_2->m30)((unsigned long)&mb0, 1);
}
}

namespace at_13dbe0 {
struct C_13dbe0 {
    unsigned long f_13dbe0();
    char _0[0x1c1];
    unsigned char m1c1;
};
extern char data_16ed4dc;
extern char data_1b5fe08;
unsigned long C_13dbe0::f_13dbe0() {
    void* x8_2;
    unsigned long x8_1 = m1c1;
    if (x8_1 > 20) {
        x8_2 = nullptr;
    } else {
        x8_2 = *(void**)((char*)&data_1b5fe08 + (x8_1 << 3));
    }
    return (unsigned long)((!x8_2 ? (char*)&data_16ed4dc : (char*)((char*)x8_2 + 12)));
}
}

namespace at_13dc20 {
struct C_13dc20 {
    unsigned long f_13dc20();
    char _0[0x1c1];
    unsigned char m1c1;
};
extern char data_16ed4dc;
extern char data_1b5fe08;
unsigned long C_13dc20::f_13dc20() {
    void* x8_2;
    unsigned long x8_1 = m1c1;
    if (x8_1 > 20) {
        x8_2 = nullptr;
    } else {
        x8_2 = *(void**)((char*)&data_1b5fe08 + (x8_1 << 3));
    }
    return (unsigned long)((!x8_2 ? (char*)&data_16ed4dc : (char*)((char*)x8_2 + 48)));
}
}

namespace at_13dc60 {
struct C_13dc60_0 {
    C_13dc60_0() {}
    C_13dc60_0(const C_13dc60_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16cb353;
C_13dc60_0 f_13dc60() {
    C_13dc60_0 result;
    result.m0 = &data_16cb353;
    result.m8 = 19;
    return result;
}
}

namespace at_13dc80 {
struct C_13dc80_0 {
    C_13dc80_0() {}
    C_13dc80_0(const C_13dc80_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16d70bc;
C_13dc80_0 f_13dc80() {
    C_13dc80_0 result;
    result.m0 = &data_16d70bc;
    result.m8 = 8;
    return result;
}
}

namespace at_13dca0 {
struct C_13dca0 {
    void f_13dca0(void* x1) noexcept;
    char _0[0x1c1];
    unsigned char m1c1;
};
void sub_014b640(unsigned, void*);
void C_13dca0::f_13dca0(void* x1) noexcept {
    sub_014b640(m1c1, x1);
}
}

namespace at_13e220 {
struct C_13e220_2;
struct C_13e220;
struct C_13e220_1;
struct C_13e220_2 {
};
struct C_13e220 {
    void f_13e220();
    void* m0;
    void* m8;
    C_13e220* m10;
    void* m18;
    C_13e220_1* m20;
    void* m28;
    unsigned long m30;
    C_13e220_2 m38;
    char _39[0x1f];
    unsigned char m58;
};
struct C_13e220_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5f898;
void C_13e220::f_13e220() {
    m8 = &data_1b59698;
    m0 = &data_1b59608;
    m10 = this;
    m20 = nullptr;
    m28 = nullptr;
    m18 = &m20;
    m30 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m20->sub_00b0b60();
        m0 = &data_1b59650;
        m8 = &data_1b59698;
        m10 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m38);
    cw.on = false;
    m0 = &data_1b5f898;
    m58 = 0;
}
}

namespace at_13e5d0 {
struct C_13e5d0 {
    void sub_00b0f30();
    void f_13e5d0();
    char _0[0x58];
    unsigned char m58;
};
void C_13e5d0::f_13e5d0() {
    m58 = 1;
    sub_00b0f30();
}
}

namespace at_13e730 {
struct C_13e730_3;
struct C_13e730;
struct C_13e730_4;
struct C_13e730_1;
struct C_13e730_2;
struct C_13e730_3 {
};
struct C_13e730 {
    void* f_13e730();
    char _0[0x10];
    C_13e730_3 m10;
    char _11[0x1f];
    C_13e730_2* m30;
    char _38[0x8];
    void* m40;
};
struct C_13e730_4 {
};
struct C_13e730_1 {
    void* m0;
    char _8[0x8];
    C_13e730_4 m10;
    char _11[0x1f];
    void* m30;
    char _38[0x8];
    void* m40;
};
struct C_13e730_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
extern char data_1b5f8e0;
void* C_13e730::f_13e730() {
    C_13e730_1* x0_2;
    C_13e730_2* x0_3;
    void* x0_5;
    void* x1_2;
    x0_2 = (C_13e730_1*)::operator new(80);
    x0_2->m0 = &data_1b5f8e0;
    x1_2 = &x0_2->m10;
    x0_3 = m30;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        if ((void*)&m10 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            cw.on = true;
            x0_3->v3(x1_2);
            cw.on = false;
        } else {
            cw.on = true;
            x0_5 = x0_3->v2(x1_2);
            cw.on = false;
            x0_2->m30 = x0_5;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    x0_2->m40 = m40;
    return x0_2;
}
}

namespace at_13e7d0 {
struct C_13e7d0_3;
struct C_13e7d0;
struct C_13e7d0_1;
struct C_13e7d0_4;
struct C_13e7d0_2;
struct C_13e7d0_3 {
};
struct C_13e7d0 {
    void f_13e7d0(C_13e7d0_2* x1);
    char _0[0x10];
    C_13e7d0_3 m10;
    char _11[0x1f];
    C_13e7d0_1* m30;
    char _38[0x8];
    void* m40;
};
struct C_13e7d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
struct C_13e7d0_4 {
};
struct C_13e7d0_2 {
    void* m0;
    char _8[0x8];
    C_13e7d0_4 m10;
    char _11[0x1f];
    void* m30;
    char _38[0x8];
    void* m40;
};
extern char data_1b5f8e0;
void C_13e7d0::f_13e7d0(C_13e7d0_2* x1) {
    x1->m0 = &data_1b5f8e0;
    void* x1_1 = &x1->m10;
    C_13e7d0_1* x0_1 = m30;
    if (x0_1) {
        if ((void*)&m10 == (void*)x0_1) {
            x1->m30 = x1_1;
            m30->v3(x1_1);
        } else {
            x1->m30 = x0_1->v2(x1_1);
        }
    } else {
        x1->m30 = nullptr;
    }
    x1->m40 = m40;
}
}

namespace at_13e8e0 {
struct C_13e8e0_0;
struct C_13e8e0_1;
struct C_13e8e0_2;
struct C_13e8e0_3;
struct C_13e8e0_4;
struct C_13e8e0_0 {
    virtual void v0();
    virtual void v1();
    virtual C_13e8e0_1* v2();
    virtual void v3(void*);
};
struct C_13e8e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_13e8e0_2 {
    void sub_013e9c0(void*);
};
struct C_13e8e0_3 {
    char _0[0x20];
    C_13e8e0_1* m20;
    char _28[0x8];
};
struct C_13e8e0_4 {
    char _0[0x20];
    C_13e8e0_0* m20;
    char _28[0x8];
    C_13e8e0_2* m30;
};
void f_13e8e0(C_13e8e0_4* x0) {
    C_13e8e0_0* x0_1;
    C_13e8e0_1* x0_3p;
    C_13e8e0_2* x19_1;
    C_13e8e0_3 fr0;
    x19_1 = x0->m30;
    x0_1 = x0->m20;
    if (x0_1) {
        if ((void*)x0 == (void*)x0_1) {
            fr0.m20 = (C_13e8e0_1*)&fr0;
            x0_1->v3(&fr0);
        } else {
            fr0.m20 = x0_1->v2();
        }
    } else {
        fr0.m20 = nullptr;
    }
    auto cw_ = [&]() INLINE {
        C_13e8e0_1* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x19_1->sub_013e9c0(&fr0);
    cw.on = false;
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_13ec20 {
struct C_13ec20_1;
struct C_13ec20_3;
struct C_13ec20_0;
struct C_13ec20_2;
struct C_13ec20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct C_13ec20_3 {
};
struct C_13ec20_0 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_13ec20_1 m20;
    char _28[0x18];
    C_13ec20_1* m40;
    char _48[0x8];
    C_13ec20_3 m50;
};
struct C_13ec20_2 {
    C_13ec20_1* m0;
    C_13ec20_0* m8;
};
void sub_013f000(void*, void*);
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__17promiseIvEC1Ev(void*) __asm__("_ZNSt3__17promiseIvEC1Ev");
extern char data_1b500c8;
void f_13ec20(C_13ec20_2* x0, void* x1) {
    C_13ec20_0* x0_2;
    C_13ec20_1* x21_1;
    x0_2 = (C_13ec20_0*)::operator new(96);
    x21_1 = &x0_2->m20;
    x0_2->m0 = &data_1b500c8;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    {
    auto c01_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c01_)> c01{c01_, true};
    sub_013f000(x21_1, x1);
    {
    auto c6_ = [&]() INLINE {
        C_13ec20_1* x0_6e = x0_2->m40;
        if (x0_6e == x21_1) {
            x0_6e->v3();
        } else {
            if (x0_6e) {
                x0_6e->v4();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__17promiseIvEC1Ev(&x0_2->m50);
    c6.on = false;
    }
    c01.on = false;
    }
    x0->m0 = x21_1;
    x0->m8 = x0_2;
}
}

namespace at_13f140 {
struct C_13f140_3;
struct C_13f140;
struct C_13f140_1;
struct C_13f140_4;
struct C_13f140_2;
struct C_13f140_3 {
};
struct C_13f140 {
    void f_13f140(C_13f140_2* x1) noexcept;
    char _0[0x10];
    C_13f140_3 m10;
    char _11[0x1f];
    C_13f140_1* m30;
};
struct C_13f140_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
struct C_13f140_4 {
};
struct C_13f140_2 {
    void* m0;
    char _8[0x8];
    C_13f140_4 m10;
    char _11[0x1f];
    void* m30;
};
extern char data_1b5f970;
void C_13f140::f_13f140(C_13f140_2* x1) noexcept {
    x1->m0 = &data_1b5f970;
    void* x1_1 = &x1->m10;
    C_13f140_1* x0_1 = m30;
    if (x0_1) {
        if ((void*)&m10 == (void*)x0_1) {
            x1->m30 = x1_1;
            m30->v3(x1_1);
        } else {
            x1->m30 = x0_1->v2(x1_1);
        }
    } else {
        x1->m30 = nullptr;
    }
}
}

}
// family 0x0130930 _ZN3per9at_1309308C_1309308f_130930Ev
// family 0x0130ea0 _ZN3per9at_130ea08C_130ea08f_130ea0Ev
// family 0x0131c20 _ZN3per9at_131c208f_131c20EPNS0_10C_131c20_2Ej
// family 0x01328c0 _ZN3per9at_1328c08C_1328c08f_1328c0Ev
// family 0x0135170 _ZN3per9at_1351708C_1351708f_135170Ev
// family 0x0135e40 _ZN3per9at_135e408C_135e408f_135e40Ev
// family 0x0135e90 _ZN3per9at_135e908C_135e908f_135e90EPvPNS0_10C_135e90_1E
// family 0x0139610 _ZN3per9at_1396108C_1396108f_139610Ev
// family 0x0139d90 _ZN3per9at_139d908C_139d908f_139d90Ev
// family 0x013a570 _ZN3per9at_13a5708C_13a5708f_13a570Ev
// family 0x013a7e0 _ZN3per9at_13a7e08C_13a7e08f_13a7e0Ev
// family 0x013aa80 _ZN3per9at_13aa808C_13aa808f_13aa80Ev
// family 0x013b980 _ZN3per9at_13b9808C_13b9808f_13b980Ev
// family 0x013dbe0 _ZN3per9at_13dbe08C_13dbe08f_13dbe0Ev
// family 0x013dc20 _ZN3per9at_13dc208C_13dc208f_13dc20Ev
// family 0x013dc60 _ZN3per9at_13dc608f_13dc60Ev
// family 0x013dc80 _ZN3per9at_13dc808f_13dc80Ev
// family 0x013dca0 _ZN3per9at_13dca08C_13dca08f_13dca0EPv
// family 0x013e220 _ZN3per9at_13e2208C_13e2208f_13e220Ev
// family 0x013e5d0 _ZN3per9at_13e5d08C_13e5d08f_13e5d0Ev
// family 0x013e730 _ZN3per9at_13e7308C_13e7308f_13e730Ev
// family 0x013e7d0 _ZN3per9at_13e7d08C_13e7d08f_13e7d0EPNS0_10C_13e7d0_2E
// family 0x013e8e0 _ZN3per9at_13e8e08f_13e8e0EPNS0_10C_13e8e0_4E
// family 0x013ec20 _ZN3per9at_13ec208f_13ec20EPNS0_10C_13ec20_2EPv
// family 0x013f140 _ZN3per9at_13f1408C_13f1408f_13f140EPNS0_10C_13f140_2E
