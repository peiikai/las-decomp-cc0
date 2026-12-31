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

namespace per {
namespace at_40950 {
struct C_40950;
struct C_40950_1;
struct C_40950_2;
struct C_40950 {
    void f_40950(C_40950_2* x1);
    C_40950* m0;
    C_40950* m8;
    C_40950_1* m10;
    void* m18;
};
struct C_40950_1 {
};
struct C_40950_2 {
    C_40950_1* m0;
    void* m8;
};
C_40950* lib_operator_new(unsigned long) __asm__("operator new");
void C_40950::f_40950(C_40950_2* x1) {
    C_40950* x0_2 = (C_40950*)::operator new(32);
    C_40950_1* x8_1 = x1->m0;
    x0_2->m8 = this;
    x0_2->m10 = x8_1;
    x0_2->m18 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_40950* x8_3 = m0;
    x0_2->m0 = x8_3;
    x8_3->m8 = x0_2;
    C_40950_1* x8_5 = &(*(C_40950_1*)((char*)m10 + 1));
    m0 = x0_2;
    m10 = x8_5;
}
}

namespace at_44190 {
struct C_44190;
struct C_44190_1;
struct C_44190_2;
struct C_44190_3;
struct C_44190_4;
struct C_44190_5;
struct C_44190_6;
struct C_44190_7;
struct C_44190_8;
struct C_44190_9;
struct C_44190_10;
struct C_44190_11;
struct C_44190_12;
struct C_44190_13;
struct C_44190_14;
struct C_44190_15;
struct C_44190_16;
struct C_44190_17;
struct C_44190_18;
struct C_44190_19;
struct C_44190_20;
struct C_44190_21;
struct C_44190_22;
struct C_44190_23;
struct C_44190_24;
struct C_44190_25;
struct C_44190_26;
struct C_44190_27;
struct C_44190_28;
struct C_44190_29;
struct C_44190_30;
struct C_44190_31;
struct C_44190_32;
struct C_44190_33;
struct C_44190_34;
struct C_44190_35;
struct C_44190_36;
struct C_44190_37;
struct C_44190_38;
struct C_44190_39;
struct C_44190_40;
struct C_44190_41;
struct C_44190_42;
struct C_44190_43;
struct C_44190_44;
struct C_44190_45;
struct C_44190_46;
struct C_44190_47;
struct C_44190 {
    void sub_001da50();
    void f_44190();
    void* m0;
    char _8[0x2a8];
    Owner* m2b0;
    char _2b8[0x28];
    C_44190_45* m2e0;
    C_44190_3* m2e8;
    void* m2f0;
    C_44190_42* m2f8;
    C_44190_2* m300;
    void* m308;
    C_44190_39* m310;
    C_44190_11* m318;
    void* m320;
    C_44190_36* m328;
    C_44190_10* m330;
    void* m338;
    C_44190_33* m340;
    C_44190_9* m348;
    void* m350;
    C_44190_30* m358;
    C_44190_8* m360;
    void* m368;
    C_44190_27* m370;
    C_44190_7* m378;
    void* m380;
    C_44190_24* m388;
    C_44190_6* m390;
    void* m398;
    C_44190_21* m3a0;
    C_44190_5* m3a8;
    void* m3b0;
    C_44190_18* m3b8;
    C_44190_4* m3c0;
    void* m3c8;
    C_44190_13* m3d0;
    C_44190_12* m3d8;
    void* m3e0;
};
struct C_44190_1 {
    char _0[0x8];
    C_44190_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_2 {
    C_44190_44* m0;
    C_44190_2* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_3 {
    C_44190_47* m0;
    C_44190_3* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_4 {
    C_44190_20* m0;
    C_44190_4* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_5 {
    C_44190_23* m0;
    C_44190_5* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_6 {
    C_44190_26* m0;
    C_44190_6* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_7 {
    C_44190_29* m0;
    C_44190_7* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_8 {
    C_44190_32* m0;
    C_44190_8* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_9 {
    C_44190_35* m0;
    C_44190_9* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_10 {
    C_44190_38* m0;
    C_44190_10* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_11 {
    C_44190_41* m0;
    C_44190_11* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_12 {
    C_44190_15* m0;
    C_44190_16* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_13 {
    char _0[0x8];
    C_44190_14* m8;
};
struct C_44190_14 {
    C_44190_15* m0;
};
struct C_44190_15 {
    char _0[0x8];
    C_44190_14* m8;
};
struct C_44190_16 {
    char _0[0x8];
    C_44190_17* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_17 {
    char _0[0x8];
    C_44190_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_44190_18 {
    char _0[0x8];
    C_44190_19* m8;
};
struct C_44190_19 {
    C_44190_20* m0;
};
struct C_44190_20 {
    char _0[0x8];
    C_44190_19* m8;
};
struct C_44190_21 {
    char _0[0x8];
    C_44190_22* m8;
};
struct C_44190_22 {
    C_44190_23* m0;
};
struct C_44190_23 {
    char _0[0x8];
    C_44190_22* m8;
};
struct C_44190_24 {
    char _0[0x8];
    C_44190_25* m8;
};
struct C_44190_25 {
    C_44190_26* m0;
};
struct C_44190_26 {
    char _0[0x8];
    C_44190_25* m8;
};
struct C_44190_27 {
    char _0[0x8];
    C_44190_28* m8;
};
struct C_44190_28 {
    C_44190_29* m0;
};
struct C_44190_29 {
    char _0[0x8];
    C_44190_28* m8;
};
struct C_44190_30 {
    char _0[0x8];
    C_44190_31* m8;
};
struct C_44190_31 {
    C_44190_32* m0;
};
struct C_44190_32 {
    char _0[0x8];
    C_44190_31* m8;
};
struct C_44190_33 {
    char _0[0x8];
    C_44190_34* m8;
};
struct C_44190_34 {
    C_44190_35* m0;
};
struct C_44190_35 {
    char _0[0x8];
    C_44190_34* m8;
};
struct C_44190_36 {
    char _0[0x8];
    C_44190_37* m8;
};
struct C_44190_37 {
    C_44190_38* m0;
};
struct C_44190_38 {
    char _0[0x8];
    C_44190_37* m8;
};
struct C_44190_39 {
    char _0[0x8];
    C_44190_40* m8;
};
struct C_44190_40 {
    C_44190_41* m0;
};
struct C_44190_41 {
    char _0[0x8];
    C_44190_40* m8;
};
struct C_44190_42 {
    char _0[0x8];
    C_44190_43* m8;
};
struct C_44190_43 {
    C_44190_44* m0;
};
struct C_44190_44 {
    char _0[0x8];
    C_44190_43* m8;
};
struct C_44190_45 {
    char _0[0x8];
    C_44190_46* m8;
};
struct C_44190_46 {
    C_44190_47* m0;
};
struct C_44190_47 {
    char _0[0x8];
    C_44190_46* m8;
};
extern char data_1b52900;
void C_44190::f_44190() {
    C_44190_1* x21_3;
    C_44190_2* x22_10;
    C_44190_3* x22_11;
    C_44190_4* x22_2;
    C_44190_5* x22_3;
    C_44190_6* x22_4;
    C_44190_7* x22_5;
    C_44190_8* x22_6;
    C_44190_9* x22_7;
    C_44190_10* x22_8;
    C_44190_11* x22_9;
    m0 = &data_1b52900;
    if (m3e0) {
        C_44190_12* x21_1p = m3d8;
        C_44190_13* x8_4 = m3d0;
        C_44190_14* x9_1 = x8_4->m8;
        C_44190_15* x10_1 = x21_1p->m0;
        x10_1->m8 = x9_1;
        C_44190_15* x9_2 = x21_1p->m0;
        C_44190_14* x8_5 = x8_4->m8;
        x8_5->m0 = x9_2;
        m3e0 = nullptr;
        if ((void*)x21_1p != (void*)&m3d0) {
            C_44190_16* x20_1 = x21_1p->m8;
            Owner* x0_1 = x21_1p->m18;
            if (x0_1) {
                x0_1->__release_weak();
            }
            ::operator delete(x21_1p);
            if ((void*)x20_1 != (void*)&m3d0) {
                C_44190_17* x21_2 = x20_1->m8;
                Owner* x0_3 = x20_1->m18;
                if (x0_3) {
                    x0_3->__release_weak();
                }
                ::operator delete(x20_1);
                if ((void*)x21_2 != (void*)&m3d0) {
                    C_44190_1* x20_2 = x21_2->m8;
                    Owner* x0_5 = x21_2->m18;
                    if (x0_5) {
                        x0_5->__release_weak();
                    }
                    ::operator delete(x21_2);
                    if ((void*)x20_2 != (void*)&m3d0) {
                        do {
                            x21_3 = x20_2->m8;
                            Owner* x0_8 = x20_2->m18;
                            if (x0_8) {
                                x0_8->__release_weak();
                            }
                            ::operator delete(x20_2);
                            x20_2 = x21_3;
                        } while ((void*)x21_3 != (void*)&m3d0);
                    }
                }
            }
        }
    }
    if (m3c8) {
        C_44190_4* x20_4p = m3c0;
        C_44190_4* x20_4 = x20_4p;
        C_44190_18* x8_19 = m3b8;
        C_44190_19* x9_4 = x8_19->m8;
        C_44190_20* x10_3 = x20_4->m0;
        x10_3->m8 = x9_4;
        C_44190_20* x9_5 = x20_4->m0;
        C_44190_19* x8_20 = x8_19->m8;
        x8_20->m0 = x9_5;
        m3c8 = nullptr;
        if ((void*)x20_4p != (void*)&m3b8) {
            do {
                x22_2 = x20_4->m8;
                Owner* x0_12 = x20_4->m18;
                if (x0_12) {
                    x0_12->__release_weak();
                }
                ::operator delete(x20_4);
                x20_4 = x22_2;
            } while ((void*)x22_2 != (void*)&m3b8);
        }
    }
    if (m3b0) {
        C_44190_5* x20_5p = m3a8;
        C_44190_5* x20_5 = x20_5p;
        C_44190_21* x8_21 = m3a0;
        C_44190_22* x9_6 = x8_21->m8;
        C_44190_23* x10_4 = x20_5->m0;
        x10_4->m8 = x9_6;
        C_44190_23* x9_7 = x20_5->m0;
        C_44190_22* x8_22 = x8_21->m8;
        x8_22->m0 = x9_7;
        m3b0 = nullptr;
        if ((void*)x20_5p != (void*)&m3a0) {
            do {
                x22_3 = x20_5->m8;
                Owner* x0_14 = x20_5->m18;
                if (x0_14) {
                    x0_14->__release_weak();
                }
                ::operator delete(x20_5);
                x20_5 = x22_3;
            } while ((void*)x22_3 != (void*)&m3a0);
        }
    }
    if (m398) {
        C_44190_6* x20_6p = m390;
        C_44190_6* x20_6 = x20_6p;
        C_44190_24* x8_23 = m388;
        C_44190_25* x9_8 = x8_23->m8;
        C_44190_26* x10_5 = x20_6->m0;
        x10_5->m8 = x9_8;
        C_44190_26* x9_9 = x20_6->m0;
        C_44190_25* x8_24 = x8_23->m8;
        x8_24->m0 = x9_9;
        m398 = nullptr;
        if ((void*)x20_6p != (void*)&m388) {
            do {
                x22_4 = x20_6->m8;
                Owner* x0_16 = x20_6->m18;
                if (x0_16) {
                    x0_16->__release_weak();
                }
                ::operator delete(x20_6);
                x20_6 = x22_4;
            } while ((void*)x22_4 != (void*)&m388);
        }
    }
    if (m380) {
        C_44190_7* x20_7p = m378;
        C_44190_7* x20_7 = x20_7p;
        C_44190_27* x8_25 = m370;
        C_44190_28* x9_10 = x8_25->m8;
        C_44190_29* x10_6 = x20_7->m0;
        x10_6->m8 = x9_10;
        C_44190_29* x9_11 = x20_7->m0;
        C_44190_28* x8_26 = x8_25->m8;
        x8_26->m0 = x9_11;
        m380 = nullptr;
        if ((void*)x20_7p != (void*)&m370) {
            do {
                x22_5 = x20_7->m8;
                Owner* x0_18 = x20_7->m18;
                if (x0_18) {
                    x0_18->__release_weak();
                }
                ::operator delete(x20_7);
                x20_7 = x22_5;
            } while ((void*)x22_5 != (void*)&m370);
        }
    }
    if (m368) {
        C_44190_8* x20_8p = m360;
        C_44190_8* x20_8 = x20_8p;
        C_44190_30* x8_27 = m358;
        C_44190_31* x9_12 = x8_27->m8;
        C_44190_32* x10_7 = x20_8->m0;
        x10_7->m8 = x9_12;
        C_44190_32* x9_13 = x20_8->m0;
        C_44190_31* x8_28 = x8_27->m8;
        x8_28->m0 = x9_13;
        m368 = nullptr;
        if ((void*)x20_8p != (void*)&m358) {
            do {
                x22_6 = x20_8->m8;
                Owner* x0_20 = x20_8->m18;
                if (x0_20) {
                    x0_20->__release_weak();
                }
                ::operator delete(x20_8);
                x20_8 = x22_6;
            } while ((void*)x22_6 != (void*)&m358);
        }
    }
    if (m350) {
        C_44190_9* x20_9p = m348;
        C_44190_9* x20_9 = x20_9p;
        C_44190_33* x8_29 = m340;
        C_44190_34* x9_14 = x8_29->m8;
        C_44190_35* x10_8 = x20_9->m0;
        x10_8->m8 = x9_14;
        C_44190_35* x9_15 = x20_9->m0;
        C_44190_34* x8_30 = x8_29->m8;
        x8_30->m0 = x9_15;
        m350 = nullptr;
        if ((void*)x20_9p != (void*)&m340) {
            do {
                x22_7 = x20_9->m8;
                Owner* x0_22 = x20_9->m18;
                if (x0_22) {
                    x0_22->__release_weak();
                }
                ::operator delete(x20_9);
                x20_9 = x22_7;
            } while ((void*)x22_7 != (void*)&m340);
        }
    }
    if (m338) {
        C_44190_10* x20_10p = m330;
        C_44190_10* x20_10 = x20_10p;
        C_44190_36* x8_31 = m328;
        C_44190_37* x9_16 = x8_31->m8;
        C_44190_38* x10_9 = x20_10->m0;
        x10_9->m8 = x9_16;
        C_44190_38* x9_17 = x20_10->m0;
        C_44190_37* x8_32 = x8_31->m8;
        x8_32->m0 = x9_17;
        m338 = nullptr;
        if ((void*)x20_10p != (void*)&m328) {
            do {
                x22_8 = x20_10->m8;
                Owner* x0_24 = x20_10->m18;
                if (x0_24) {
                    x0_24->__release_weak();
                }
                ::operator delete(x20_10);
                x20_10 = x22_8;
            } while ((void*)x22_8 != (void*)&m328);
        }
    }
    if (m320) {
        C_44190_11* x20_11p = m318;
        C_44190_11* x20_11 = x20_11p;
        C_44190_39* x8_33 = m310;
        C_44190_40* x9_18 = x8_33->m8;
        C_44190_41* x10_10 = x20_11->m0;
        x10_10->m8 = x9_18;
        C_44190_41* x9_19 = x20_11->m0;
        C_44190_40* x8_34 = x8_33->m8;
        x8_34->m0 = x9_19;
        m320 = nullptr;
        if ((void*)x20_11p != (void*)&m310) {
            do {
                x22_9 = x20_11->m8;
                Owner* x0_26 = x20_11->m18;
                if (x0_26) {
                    x0_26->__release_weak();
                }
                ::operator delete(x20_11);
                x20_11 = x22_9;
            } while ((void*)x22_9 != (void*)&m310);
        }
    }
    if (m308) {
        C_44190_2* x20_12p = m300;
        C_44190_2* x20_12 = x20_12p;
        C_44190_42* x8_35 = m2f8;
        C_44190_43* x9_20 = x8_35->m8;
        C_44190_44* x10_11 = x20_12->m0;
        x10_11->m8 = x9_20;
        C_44190_44* x9_21 = x20_12->m0;
        C_44190_43* x8_36 = x8_35->m8;
        x8_36->m0 = x9_21;
        m308 = nullptr;
        if ((void*)x20_12p != (void*)&m2f8) {
            do {
                x22_10 = x20_12->m8;
                Owner* x0_28 = x20_12->m18;
                if (x0_28) {
                    x0_28->__release_weak();
                }
                ::operator delete(x20_12);
                x20_12 = x22_10;
            } while ((void*)x22_10 != (void*)&m2f8);
        }
    }
    if (m2f0) {
        C_44190_3* x20_13p = m2e8;
        C_44190_3* x20_13 = x20_13p;
        C_44190_45* x8_37 = m2e0;
        C_44190_46* x9_22 = x8_37->m8;
        C_44190_47* x10_12 = x20_13->m0;
        x10_12->m8 = x9_22;
        C_44190_47* x9_23 = x20_13->m0;
        C_44190_46* x8_38 = x8_37->m8;
        x8_38->m0 = x9_23;
        m2f0 = nullptr;
        if ((void*)x20_13p != (void*)&m2e0) {
            do {
                x22_11 = x20_13->m8;
                Owner* x0_30 = x20_13->m18;
                if (x0_30) {
                    x0_30->__release_weak();
                }
                ::operator delete(x20_13);
                x20_13 = x22_11;
            } while ((void*)x22_11 != (void*)&m2e0);
        }
    }
    Owner* x20_3 = m2b0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001da50();
}
}

namespace at_47670 {
struct Own;
struct C_47670;
struct C_47670_3;
struct C_47670_1;
struct C_47670_2;
struct C_47670_4;
struct C_47670 {
    unsigned f_47670(C_47670_4* x1) noexcept;
    void* m0;
    void* m8;
};
struct C_47670_3 {
    void* m0;
    void* m8;
};
struct C_47670_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_47670_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_47670_2 {
    char _0[0x80];
    C_47670_1* m80;
};
struct C_47670_4 {
    C_47670_2* m0;
    void* m8;
};
extern C_47670_3 data_1cc6e10;
unsigned C_47670::f_47670(C_47670_4* x1) noexcept {
    unsigned x0_4;
    C_47670_1* x20_2;
    void* x21_1;
    C_47670_2* x8_1;
    C_47670_3* x8_6;
    x8_1 = x1->m0;
    x21_1 = x1->m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        x20_2 = x1->m0->m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                x20_2->sub_0fb63e0();
            }
            x8_6 = &x20_2->mb0;
        } else {
            x8_6 = &data_1cc6e10;
        }
        m8 = x8_6->m8;
        x0_4 = 1;
        m0 = x8_6->m0;
    } else {
        x0_4 = 0;
    }
    return x0_4;
}
}

namespace at_47aa0 {
struct C_47aa0;
struct C_47aa0_1;
struct C_47aa0 {
    void f_47aa0(void* x1);
    C_47aa0_1* m0;
    void* m8;
};
struct C_47aa0_1 {
    void sub_0a7f630(void*);
};
void C_47aa0::f_47aa0(void* x1) {
    C_47aa0_1* x8_1 = m0;
    void* x21_1 = m8;
    if (!isAlive(RareCopy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    m0->sub_0a7f630(x1);
}
}

namespace at_47b60 {
struct C_47b60;
struct C_47b60_1;
struct C_47b60 {
    unsigned f_47b60(C_47b60_1* x1);
    void* m0;
};
struct C_47b60_1 {
    void* m0;
    Owner* m8;
};
unsigned C_47b60::f_47b60(C_47b60_1* x1) {
    void* t2;
    Owner* x0_1;
    Owner* x0_2;
    unsigned x19_2;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto L47bd0;
    }
n1:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto L47bd0;
    }
n2:;
    t2 = x1->m0;
    x19_2 = m0 == t2;
    x0_2->__release_shared();
    goto L47bdc;
L47bd0:;
    x19_2 = (m0 == nullptr);
L47bdc:;
    return x19_2;
}
}

namespace at_483e0 {
struct C_483e0;
struct C_483e0_1;
struct C_483e0 {
    unsigned f_483e0(C_483e0_1* x1);
    void* m0;
};
struct C_483e0_1 {
    void* m0;
    Owner* m8;
};
unsigned C_483e0::f_483e0(C_483e0_1* x1) {
    void* t2;
    Owner* x0_1;
    Owner* x0_2;
    unsigned x19_2;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto L48448;
    }
n1:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto L48448;
    }
n2:;
    t2 = x1->m0;
    x19_2 = m0 == t2;
    x0_2->__release_shared();
L48434:;
    return x19_2;
L48448:;
    x19_2 = (m0 == nullptr);
    goto L48434;
}
}

namespace at_48790 {
struct Own;
struct C_48790;
struct C_48790_1;
struct C_48790_2;
struct C_48790_3;
struct C_48790_4;
struct C_48790 {
    unsigned f_48790(C_48790_4* x1) noexcept;
    void* m0;
    void* m8;
};
struct C_48790_1 {
    void* m0;
    void* m8;
};
struct C_48790_2 {
    char _0[0x80];
    C_48790_3* m80;
};
struct C_48790_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_48790_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_48790_4 {
    C_48790_2* m0;
    void* m8;
};
extern C_48790_1 data_1cc6e10;
unsigned C_48790::f_48790(C_48790_4* x1) noexcept {
    unsigned x0_4;
    C_48790_1* x8_6;
    C_48790_2* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        x0_4 = 0;
    } else {
        C_48790_3* x20_2 = x1->m0->m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                x20_2->sub_0fb63e0();
            }
            x8_6 = &x20_2->mb0;
        } else {
            x8_6 = &data_1cc6e10;
        }
        m8 = x8_6->m8;
        x0_4 = 1;
        m0 = x8_6->m0;
    }
    return x0_4;
}
}

namespace at_48b70 {
struct Own;
struct C_48b70;
struct C_48b70_1;
struct C_48b70 {
    void f_48b70(void* x1);
    C_48b70_1* m0;
    void* m8;
};
struct C_48b70_1 {
    void sub_0a908a0(void*);
};
void C_48b70::f_48b70(void* x1) {
    C_48b70_1* x8_1 = m0;
    void* x21_1 = m8;
    if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    m0->sub_0a908a0(x1);
}
}

namespace at_495b0 {
struct C_495b0;
struct C_495b0_1;
struct C_495b0_4;
struct C_495b0_2;
struct C_495b0_3;
struct C_495b0_5;
struct C_495b0 {
    unsigned f_495b0(C_495b0_5* x1) noexcept;
    void* m0;
    void* m8;
};
struct C_495b0_1 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x4];
    C_495b0_3* m48;
    Owner* m50;
};
struct C_495b0_4 {
    void* m0;
    void* m8;
};
struct C_495b0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_495b0_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_495b0_3 {
    char _0[0x80];
    C_495b0_2* m80;
};
struct C_495b0_5 {
    C_495b0_1* m0;
    Owner* m8;
};
extern C_495b0_4 data_1cc6e10;
unsigned C_495b0::f_495b0(C_495b0_5* x1) noexcept {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_4;
    unsigned x0_8;
    Owner* x21_1;
    C_495b0_1* x21_2;
    C_495b0_2* x21_3;
    C_495b0_1* x23_1;
    bool x23_2;
    C_495b0_1* x8_1;
    C_495b0_3* x8_3;
    C_495b0_4* x8_9;
    x8_1 = x1->m0;
    x21_1 = x1->m8;
    if (x21_1) {
        x21_1->__add_shared();
    }
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
L496a0:;
        x23_2 = 0;
    } else {
        x23_1 = x1->m0;
        x0_1 = x23_1->m50;
        if (x0_1) {
            x0_2 = x0_1->lock();
            if (x0_2) {
                x8_3 = x23_1->m48;
                x23_2 = isAlive((const void*)x8_3);
                x0_2->__release_shared();
            } else {
                goto L496a0;
            }
        } else {
            goto L496a0;
        }
    }
    if (x21_1) {
        x21_1->__release_shared();
    }
    if (!x23_2) {
        x0_8 = 0;
    } else {
        x21_2 = x1->m0;
        x0_4 = x21_2->m50->lock();
        x21_3 = x21_2->m48->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                x21_3->sub_0fb63e0();
            }
            x8_9 = &x21_3->mb0;
        } else {
            x8_9 = &data_1cc6e10;
        }
        m8 = x8_9->m8;
        m0 = x8_9->m0;
        if (x0_4) {
            x0_4->__release_shared();
        }
        x0_8 = 1;
    }
    return x0_8;
}
}

namespace at_4c220 {
struct C_4c220;
struct C_4c220_1;
struct C_4c220_2;
struct C_4c220 {
    void sub_004c2a0(void*);
    void f_4c220(C_4c220_2* x1);
};
struct C_4c220_1 {
    void* m0;
    Owner* m8;
};
struct C_4c220_2 {
    void* m0;
    Owner* m8;
};
void C_4c220::f_4c220(C_4c220_2* x1) {
    C_4c220_1 fr0;
    Owner* x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        sub_004c2a0(&fr0);
        x19_1->__release_shared();
    } else {
        sub_004c2a0(&fr0);
    }
}
}

namespace at_4e420 {
struct C_4e420;
struct C_4e420_1;
struct C_4e420 {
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
    void f_4e420();
    char _8[0xb4];
    float mbc;
    char _c0[0x4];
    float mc4;
    char _c8[0x4];
    float mcc;
    char _d0[0x1b0];
    V4 m280;
    char _290[0x20];
    V4 m2b0;
    V4 m2c0;
    V4 m2d0;
};
struct C_4e420_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_4e420::f_4e420() {
    C_4e420_1 fr0;
    V4 q0_2 = vMul(m280, vMake(0.5f, 0.5f, 0.5f, 0.5f));
    V4 q1_2 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    m2b0 = vSub(q1_2, q0_2);
    m2c0 = q0_2;
    m2d0 = vSet(vSet(vSet(q1_2, 0, mbc), 1, mc4), 2, mcc);
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

}
// family 0x0040950 _ZN3per8at_409507C_409507f_40950EPNS0_9C_40950_2E
// family 0x0044190 _ZN3per8at_441907C_441907f_44190Ev
// family 0x0047670 _ZN3per8at_476707C_476707f_47670EPNS0_9C_47670_4E
// family 0x0047aa0 _ZN3per8at_47aa07C_47aa07f_47aa0EPv
// family 0x0047b60 _ZN3per8at_47b607C_47b607f_47b60EPNS0_9C_47b60_1E
// family 0x00483e0 _ZN3per8at_483e07C_483e07f_483e0EPNS0_9C_483e0_1E
// family 0x0048790 _ZN3per8at_487907C_487907f_48790EPNS0_9C_48790_4E
// family 0x0048b70 _ZN3per8at_48b707C_48b707f_48b70EPv
// family 0x00495b0 _ZN3per8at_495b07C_495b07f_495b0EPNS0_9C_495b0_5E
// family 0x004c220 _ZN3per8at_4c2207C_4c2207f_4c220EPNS0_9C_4c220_2E
// family 0x004e420 _ZN3per8at_4e4207C_4e4207f_4e420Ev
