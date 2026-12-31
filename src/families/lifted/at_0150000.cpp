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

namespace per {
namespace at_152850 {
struct C_152850;
struct C_152850_3;
struct C_152850_1;
struct C_152850_2;
struct C_152850 {
    void f_152850();
    C_152850_1* m0;
    void* m8;
    char _10[0x8];
    C_152850_2* m18;
    char _20[0x18];
    Owner* m38;
    char _40[0x8];
    void* m48;
};
struct C_152850_3 {
};
struct C_152850_1 {
    char _0[0x58];
    C_152850_3 m58;
};
struct C_152850_2 {
    void sub_014fb00();
};
extern C_152850_1 data_1b600a0;
void C_152850::f_152850() {
    Owner* x20_1 = m38;
    m0 = &data_1b600a0;
    m48 = &data_1b600a0.m58;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m18->sub_014fb00();
    void* x0_2 = m8;
    m8 = nullptr;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_1528e0 {
struct C_1528e0;
struct C_1528e0_3;
struct C_1528e0_1;
struct C_1528e0_2;
struct C_1528e0 {
    void f_1528e0();
    C_1528e0_1* m0;
    void* m8;
    char _10[0x8];
    C_1528e0_2* m18;
    char _20[0x18];
    Owner* m38;
    char _40[0x8];
    void* m48;
};
struct C_1528e0_3 {
};
struct C_1528e0_1 {
    char _0[0x58];
    C_1528e0_3 m58;
};
struct C_1528e0_2 {
    void sub_014fb00();
};
extern C_1528e0_1 data_1b600a0;
void C_1528e0::f_1528e0() {
    Owner* x20_1 = m38;
    m0 = &data_1b600a0;
    m48 = &data_1b600a0.m58;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m18->sub_014fb00();
    void* x0_2 = m8;
    m8 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    ::operator delete(this);
}
}

namespace at_152970 {
struct C_152970;
struct C_152970_1;
struct C_152970 {
    void f_152970();
    char _0[0x30];
    C_152970_1* m30;
};
struct C_152970_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
LOCAL void C_152970::f_152970() {
    m30->v2();
}
}

namespace at_1529a0 {
struct C_1529a0_1;
struct C_1529a0;
struct C_1529a0_2;
struct C_1529a0_1 {
    void sub_0152b70();
};
struct C_1529a0 {
    void f_1529a0();
    char _0[0x8];
    C_1529a0_1 m8;
    char _9[0x27];
    C_1529a0_2* m30;
    char _38[0x8];
    unsigned char m40;
};
struct C_1529a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
};
void C_1529a0::f_1529a0() {
    if (!(m30->v3() >> 0 & 1) && !(__atomic_load_n(&m40, __ATOMIC_ACQUIRE) >> 0 & 1)) {
        m8.sub_0152b70();
        __atomic_store_n(&m40, 1, __ATOMIC_RELEASE);
    }
}
}

namespace at_1529f0 {
struct C_1529f0 {
    unsigned f_1529f0();
    char _0[0x40];
    unsigned char m40;
};
unsigned C_1529f0::f_1529f0() {
    return __atomic_load_n(&m40, __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_152a00 {
struct C_152a00_0;
struct C_152a00_1;
struct C_152a00_2;
struct C_152a00_0 {
    void* m0;
    void* m8;
    char _10[0x8];
    C_152a00_2* m18;
    char _20[0x18];
    Owner* m38;
    char _40[0x8];
    void* m48;
};
struct C_152a00_1 {
    void* m0;
};
struct C_152a00_2 {
    void sub_014fb00();
};
extern char data_1b600a0;
void f_152a00(C_152a00_1* x0) {
    C_152a00_0* x20_1 = (C_152a00_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x19_1 = x20_1->m38;
    x20_1->m0 = &data_1b600a0;
    x20_1->m48 = ((char*)&data_1b600a0 + 88);
    if (x19_1) {
        x19_1->__release_shared();
    }
    x20_1->m18->sub_014fb00();
    void* x0_2 = x20_1->m8;
    x20_1->m8 = nullptr;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_152aa0 {
struct C_152aa0_0;
struct C_152aa0_1;
struct C_152aa0_2;
struct C_152aa0_0 {
    void* m0;
    void* m8;
    char _10[0x8];
    C_152aa0_2* m18;
    char _20[0x18];
    Owner* m38;
    char _40[0x8];
    void* m48;
};
struct C_152aa0_1 {
    void* m0;
};
struct C_152aa0_2 {
    void sub_014fb00();
};
extern char data_1b600a0;
void f_152aa0(C_152aa0_1* x0) {
    C_152aa0_0* x19_1 = (C_152aa0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x20_1 = x19_1->m38;
    x19_1->m0 = &data_1b600a0;
    x19_1->m48 = ((char*)&data_1b600a0 + 88);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->m18->sub_014fb00();
    void* x0_2 = x19_1->m8;
    x19_1->m8 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    ::operator delete(x19_1);
}
}

namespace at_152b50 {
struct C_152b50_0 {
    void* m0;
};
unsigned f_152b50(C_152b50_0* x0) {
    return __atomic_load_n((unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 64), __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_152c30 {
struct C_152c30;
struct C_152c30_1;
struct C_152c30 {
    void f_152c30();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    char _28[0x8];
    C_152c30_1* m30;
    char _38[0x18];
    Owner* m50;
    char _58[0x8];
    void* m60;
};
struct C_152c30_1 {
    void sub_014fb00();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1b60040;
extern char data_1b600a0;
void C_152c30::f_152c30() {
    Owner* x20_1 = m50;
    m0 = &data_1b60040;
    m18 = &data_1b600a0;
    m60 = ((char*)&data_1b600a0 + 88);
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_152c30_1* x0_1 = m30;
    x0_1->sub_014fb00();
    void* x0_2 = m20;
    m20 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_152cd0 {
struct C_152cd0;
struct C_152cd0_1;
struct C_152cd0 {
    void f_152cd0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    char _28[0x8];
    C_152cd0_1* m30;
    char _38[0x18];
    Owner* m50;
    char _58[0x8];
    void* m60;
};
struct C_152cd0_1 {
    void sub_014fb00();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1b60040;
extern char data_1b600a0;
void C_152cd0::f_152cd0() {
    Owner* x20_1 = m50;
    m0 = &data_1b60040;
    m18 = &data_1b600a0;
    m60 = ((char*)&data_1b600a0 + 88);
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_152cd0_1* x0_1 = m30;
    x0_1->sub_014fb00();
    void* x0_2 = m20;
    m20 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_152d70 {
struct C_152d70;
struct C_152d70_3;
struct C_152d70_1;
struct C_152d70_2;
struct C_152d70 {
    void f_152d70();
    char _0[0x18];
    C_152d70_1* m18;
    void* m20;
    char _28[0x8];
    C_152d70_2* m30;
    char _38[0x18];
    Owner* m50;
    char _58[0x8];
    void* m60;
};
struct C_152d70_3 {
};
struct C_152d70_1 {
    char _0[0x58];
    C_152d70_3 m58;
};
struct C_152d70_2 {
    void sub_014fb00();
};
extern C_152d70_1 data_1b600a0;
void C_152d70::f_152d70() {
    Owner* x20_1 = m50;
    m18 = &data_1b600a0;
    m60 = &data_1b600a0.m58;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m30->sub_014fb00();
    void* x0_2 = m20;
    m20 = nullptr;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_1583a0 {
struct C_1583a0;
struct C_1583a0_1;
struct C_1583a0_2;
struct C_1583a0_3;
struct C_1583a0_4;
struct C_1583a0_5;
struct C_1583a0_6;
struct C_1583a0_7;
struct C_1583a0_8;
struct C_1583a0_9;
struct C_1583a0_10;
struct C_1583a0 {
    unsigned sub_0157b20(unsigned);
    void sub_01580b0(unsigned, unsigned);
    void f_1583a0(unsigned p1);
    char _0[0x18];
    C_1583a0_1* m18;
    char _20[0x8];
    C_1583a0_5* m28;
    char _30[0x8];
    C_1583a0_7* m38;
    char _40[0x8];
    C_1583a0_9* m48;
    char _50[0x8];
    unsigned m58;
    unsigned m5c;
};
struct C_1583a0_1 {
    C_1583a0_4* sub_1188d80();
    C_1583a0_3* sub_1188db0();
    C_1583a0_2* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
};
struct C_1583a0_2 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_1583a0_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_1583a0_4 {
    void sub_1188be0();
};
struct C_1583a0_5 {
    C_1583a0_4* sub_1188d80();
    C_1583a0_3* sub_1188db0();
    C_1583a0_6* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
};
struct C_1583a0_6 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_1583a0_7 {
    C_1583a0_4* sub_1188d80();
    C_1583a0_3* sub_1188db0();
    C_1583a0_8* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
};
struct C_1583a0_8 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_1583a0_9 {
    C_1583a0_4* sub_1188d80();
    C_1583a0_3* sub_1188db0();
    C_1583a0_10* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
};
struct C_1583a0_10 {
    char _0[0x2c];
    unsigned m2c;
};
extern char data_1b601e8;
void C_1583a0::f_1583a0(unsigned p1) {
    if (m58 == p1) {
        return;
    }
    C_1583a0_1* x0_1 = m18;
    m58 = p1;
    m5c = 0;
    if (x0_1) {
        C_1583a0_2* x8_2 = x0_1->m0;
        if (x8_2 && x0_1->m8 == x8_2->m2c) {
            C_1583a0_3* x0_2 = x0_1->sub_1188db0();
            if (x0_2 && (int)x0_2->m17c >= 1 && x0_2->mc != 0) {
                C_1583a0_4* x0_4 = m18->sub_1188d80();
                if (x0_4) {
                    x0_4->sub_1188be0();
                }
            }
        }
        C_1583a0_1* x8_6 = m18;
        if (x8_6) {
            x8_6->m10 = nullptr;
            m18 = nullptr;
        }
    }
    if ((int)*(unsigned*)((char*)((char*)&data_1b601e8 + (long)(int)m58 * 136) + 128) <= (int)m5c) {
        sub_01580b0(0, sub_0157b20(0) & 1);
    }
    C_1583a0_5* x0_8 = m28;
    if (x0_8) {
        C_1583a0_6* x8_10 = x0_8->m0;
        if (x8_10 && x0_8->m8 == x8_10->m2c) {
            C_1583a0_3* x0_9 = x0_8->sub_1188db0();
            if (x0_9 && (int)x0_9->m17c >= 1 && x0_9->mc != 0) {
                C_1583a0_4* x0_11 = m28->sub_1188d80();
                if (x0_11) {
                    x0_11->sub_1188be0();
                }
            }
        }
        C_1583a0_5* x8_14 = m28;
        if (x8_14) {
            x8_14->m10 = nullptr;
            m28 = nullptr;
        }
    }
    if ((int)*(unsigned*)((char*)((char*)&data_1b601e8 + (long)(int)m58 * 136) + 128) <= (int)m5c) {
        sub_01580b0(1, sub_0157b20(1) & 1);
    }
    C_1583a0_7* x0_15 = m38;
    if (x0_15) {
        C_1583a0_8* x8_18 = x0_15->m0;
        if (x8_18 && x0_15->m8 == x8_18->m2c) {
            C_1583a0_3* x0_16 = x0_15->sub_1188db0();
            if (x0_16 && (int)x0_16->m17c >= 1 && x0_16->mc != 0) {
                C_1583a0_4* x0_18 = m38->sub_1188d80();
                if (x0_18) {
                    x0_18->sub_1188be0();
                }
            }
        }
        C_1583a0_7* x8_22 = m38;
        if (x8_22) {
            x8_22->m10 = nullptr;
            m38 = nullptr;
        }
    }
    if ((int)*(unsigned*)((char*)((char*)&data_1b601e8 + (long)(int)m58 * 136) + 128) <= (int)m5c) {
        sub_01580b0(2, sub_0157b20(2) & 1);
    }
    C_1583a0_9* x0_22 = m48;
    if (x0_22) {
        C_1583a0_10* x8_26 = x0_22->m0;
        if (x8_26 && x0_22->m8 == x8_26->m2c) {
            C_1583a0_3* x0_23 = x0_22->sub_1188db0();
            if (x0_23 && (int)x0_23->m17c >= 1 && x0_23->mc != 0) {
                C_1583a0_4* x0_25 = m48->sub_1188d80();
                if (x0_25) {
                    x0_25->sub_1188be0();
                }
            }
        }
        C_1583a0_9* x8_30 = m48;
        if (x8_30) {
            x8_30->m10 = nullptr;
            m48 = nullptr;
        }
    }
    if ((int)*(unsigned*)((char*)((char*)&data_1b601e8 + (long)(int)m58 * 136) + 128) <= (int)m5c) {
        sub_01580b0(3, sub_0157b20(3) & 1);
        return;
    }
}
}

namespace at_158bd0 {
struct C_158bd0;
struct C_158bd0_1;
struct C_158bd0 {
    void f_158bd0(float s0, float s1);
    char _0[0x8];
    float m8;
    char _c[0x24];
    C_158bd0_1* m30;
};
struct C_158bd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(float, float, float);
};
void C_158bd0::f_158bd0(float s0, float s1) {
    float s2_1 = m8;
    float s1_1 = s2_1 + s1;
    if (!(s2_1 <= s0) || !(s1_1 > s0)) {
        return;
    }
    C_158bd0_1* x0_1 = m30;
    if (x0_1) {
        x0_1->v6(s0, s1_1, s2_1);
        return;
    }
}
}

namespace at_159df0 {
struct C_159df0;
struct C_159df0_2;
struct C_159df0_1;
struct C_159df0 {
    void f_159df0();
    C_159df0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_159df0_2 {
};
struct C_159df0_1 {
    char _0[0x48];
    C_159df0_2 m48;
};
extern C_159df0_1 data_1b607e0;
void C_159df0::f_159df0() {
    m40 = nullptr;
    m0 = &data_1b607e0;
    m8 = &data_1b607e0.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_15b340 {
struct C_15b340;
struct C_15b340_1;
struct C_15b340_2;
struct C_15b340 {
    void f_15b340();
    void* m0;
    C_15b340_1* m8;
    C_15b340_1* m10;
};
struct C_15b340_1 {
    C_15b340_2* m0;
};
struct C_15b340_2 {
    char _0[0x8];
    Owner* m8;
};
extern char data_1b609e8;
void C_15b340::f_15b340() {
    C_15b340_1* x21_1 = m8;
    m0 = &data_1b609e8;
    if (x21_1) {
        C_15b340_1* x22_1 = m10;
        while ((unsigned long)x22_1 != (unsigned long)x21_1) {
            x22_1 = (C_15b340_1*)((char*)x22_1 - 8);
            C_15b340_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                Owner* x0_2 = x20_1->m8;
                if (x0_2) {
                    x0_2->__release_weak();
                }
                ::operator delete(x20_1);
            }
        }
        C_15b340_1* x0_1 = m8;
        m10 = x21_1;
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_15b3e0 {
struct C_15b3e0;
struct C_15b3e0_1;
struct C_15b3e0_2;
struct C_15b3e0 {
    void f_15b3e0();
    void* m0;
    C_15b3e0_1* m8;
    C_15b3e0_1* m10;
};
struct C_15b3e0_1 {
    C_15b3e0_2* m0;
};
struct C_15b3e0_2 {
    char _0[0x8];
    Owner* m8;
};
extern char data_1b609e8;
void C_15b3e0::f_15b3e0() {
    C_15b3e0_1* x21_1 = m8;
    m0 = &data_1b609e8;
    if (x21_1) {
        C_15b3e0_1* x22_1 = m10;
        while ((unsigned long)x22_1 != (unsigned long)x21_1) {
            x22_1 = (C_15b3e0_1*)((char*)x22_1 - 8);
            C_15b3e0_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                Owner* x0_1 = x20_1->m8;
                if (x0_1) {
                    x0_1->__release_weak();
                }
                ::operator delete(x20_1);
            }
        }
        C_15b3e0_1* x0_3 = m8;
        m10 = x21_1;
        ::operator delete(x0_3);
    }
    ::operator delete(this);
}
}

namespace at_15f660 {
struct C_15f660;
struct C_15f660_1;
struct C_15f660_2;
struct C_15f660_3;
struct C_15f660_4;
struct C_15f660 {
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
    void sub_0164830();
    void sub_01648d0();
    void sub_0164ba0();
    void sub_0164f10();
    void sub_0165180();
    void sub_0165330(void*);
    void sub_0166100(void*);
    void sub_0166b30();
    void sub_0166df0();
    void sub_0167030(void*);
    void sub_01676e0(void*);
    void sub_0167990(void*);
    void sub_01681b0();
    void sub_0fac040();
    void f_15f660();
    void* m8;
    void* m10;
    char _18[0x238];
    C_15f660_4* m250;
    char _258[0x13cc];
    unsigned m1624;
    unsigned m1628;
    unsigned m162c;
};
struct C_15f660_1 {
    void sub_0159170();
};
struct C_15f660_2 {
    void sub_0160a00(void*, void*);
    void* m0;
    C_15f660_1* m8;
};
struct C_15f660_3 {
    void* m0;
    C_15f660_1* m8;
};
struct C_15f660_4 {
    unsigned sub_0023490(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_15f660::f_15f660() {
    void* x1_2;
    C_15f660_1* x20_1;
    C_15f660_1* x21_1;
    void* x2_1;
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        sub_0164830();
        sub_0fac040();
        return;
    }
    x1_2 = m8;
    x2_1 = m10;
    C_15f660_2 fr10;
    C_15f660_3 fr0;
    fr10.sub_0160a00(x1_2, x2_1);
    x20_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_weak();
    }
    x20_1->sub_0159170();
    sub_01648d0();
    sub_0164ba0();
    sub_0164f10();
    sub_0165180();
    sub_0165330(&fr0);
    sub_0166100(&fr0);
    sub_0166b30();
    sub_0166df0();
    sub_0167030(&fr0);
    sub_01676e0(&fr0);
    sub_0167990(&fr0);
    sub_01681b0();
    m1624 = 262404;
    m1628 = 65793;
    m162c = 131330;
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            ((Owner*)x20_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x20_1) {
        ((Owner*)x20_1)->__release_weak();
    }
}
}

namespace at_15fac0 {
struct C_15fac0;
struct C_15fac0_1;
struct C_15fac0_2;
struct C_15fac0_3;
struct C_15fac0_4;
struct C_15fac0 {
    void sub_001de40();
    void f_15fac0();
    char _0[0x14d8];
    C_15fac0_3* m14d8;
    C_15fac0_4* m14e0;
    char _14e8[0x118];
    C_15fac0_1* m1600;
    C_15fac0_2* m1608;
};
struct C_15fac0_1 {
    void sub_0fac040();
};
struct C_15fac0_2 {
    void sub_0031000();
};
struct C_15fac0_3 {
    void sub_0162410();
};
struct C_15fac0_4 {
    void sub_0159e50();
};
LOCAL void C_15fac0::f_15fac0() {
    C_15fac0_1* x0_1 = m1600;
    if (x0_1) {
        x0_1->sub_0fac040();
        m1600 = nullptr;
        C_15fac0_2* x0_2 = m1608;
        m1608 = nullptr;
        [&]() INLINE noexcept { x0_2->sub_0031000(); }();
    }
    C_15fac0_3* x0_3 = m14d8;
    if (x0_3) {
        x0_3->sub_0162410();
        m14d8 = nullptr;
        C_15fac0_4* x0_4 = m14e0;
        m14e0 = nullptr;
        x0_4->sub_0159e50();
    }
    sub_001de40();
}
}

}
// family 0x0152850 _ZN3per9at_1528508C_1528508f_152850Ev
// family 0x01528e0 _ZN3per9at_1528e08C_1528e08f_1528e0Ev
// family 0x0152970 _ZN3per9at_1529708C_1529708f_152970Ev
// family 0x01529a0 _ZN3per9at_1529a08C_1529a08f_1529a0Ev
// family 0x01529f0 _ZN3per9at_1529f08C_1529f08f_1529f0Ev
// family 0x0152a00 _ZN3per9at_152a008f_152a00EPNS0_10C_152a00_1E
// family 0x0152aa0 _ZN3per9at_152aa08f_152aa0EPNS0_10C_152aa0_1E
// family 0x0152b50 _ZN3per9at_152b508f_152b50EPNS0_10C_152b50_0E
// family 0x0152c30 _ZN3per9at_152c308C_152c308f_152c30Ev
// family 0x0152cd0 _ZN3per9at_152cd08C_152cd08f_152cd0Ev
// family 0x0152d70 _ZN3per9at_152d708C_152d708f_152d70Ev
// family 0x01583a0 _ZN3per9at_1583a08C_1583a08f_1583a0Ej
// family 0x0158bd0 _ZN3per9at_158bd08C_158bd08f_158bd0Eff
// family 0x0159df0 _ZN3per9at_159df08C_159df08f_159df0Ev
// family 0x015b340 _ZN3per9at_15b3408C_15b3408f_15b340Ev
// family 0x015b3e0 _ZN3per9at_15b3e08C_15b3e08f_15b3e0Ev
// family 0x015f660 _ZN3per9at_15f6608C_15f6608f_15f660Ev
// family 0x015fac0 _ZN3per9at_15fac08C_15fac08f_15fac0Ev
