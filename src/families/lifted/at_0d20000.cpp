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
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_d21980 {
struct C_d21980;
struct C_d21980_1;
struct C_d21980_2;
struct C_d21980_3;
struct C_d21980_4;
struct C_d21980_5;
struct C_d21980_6;
struct C_d21980_7;
struct C_d21980_8;
struct C_d21980_9;
struct C_d21980_10;
struct C_d21980_11;
struct C_d21980_12;
struct C_d21980_13;
struct C_d21980_14;
struct C_d21980_15;
struct C_d21980_16;
struct C_d21980_17;
struct C_d21980_18;
struct C_d21980 {
    void f_d21980();
    char _0[0x1c0];
    C_d21980_1* m1c0;
    C_d21980_2* m1c8;
    C_d21980_3* m1d0;
    C_d21980_4* m1d8;
    C_d21980_5* m1e0;
    C_d21980_6* m1e8;
    C_d21980_7* m1f0;
    C_d21980_8* m1f8;
    C_d21980_9* m200;
    C_d21980_10* m208;
    C_d21980_11* m210;
    C_d21980_12* m218;
    C_d21980_13* m220;
    C_d21980_14* m228;
    C_d21980_15* m230;
    C_d21980_16* m238;
    C_d21980_17* m240;
    C_d21980_18* m248;
};
struct C_d21980_1 {
    void sub_0d1e780();
};
struct C_d21980_2 {
    void sub_0d1e780();
};
struct C_d21980_3 {
    void sub_0d1e780();
};
struct C_d21980_4 {
    void sub_0d1e780();
};
struct C_d21980_5 {
    void sub_0d1e780();
};
struct C_d21980_6 {
    void sub_0d1e780();
};
struct C_d21980_7 {
    void sub_0d1e780();
};
struct C_d21980_8 {
    void sub_0d1e780();
};
struct C_d21980_9 {
    void sub_0d1e780();
};
struct C_d21980_10 {
    void sub_0d1e780();
};
struct C_d21980_11 {
    void sub_0d1e780();
};
struct C_d21980_12 {
    void sub_0d1e780();
};
struct C_d21980_13 {
    void sub_0d1e780();
};
struct C_d21980_14 {
    void sub_0d1e780();
};
struct C_d21980_15 {
    void sub_0d1e780();
};
struct C_d21980_16 {
    void sub_0d1e780();
};
struct C_d21980_17 {
    void sub_0d1e780();
};
struct C_d21980_18 {
    void sub_0d1e780();
};
void C_d21980::f_d21980() {
    C_d21980_1* x0_1 = m1c0;
    if (x0_1) {
        x0_1->sub_0d1e780();
    }
    C_d21980_2* x0_2 = m1c8;
    if (x0_2) {
        x0_2->sub_0d1e780();
    }
    C_d21980_3* x0_3 = m1d0;
    if (x0_3) {
        x0_3->sub_0d1e780();
    }
    C_d21980_4* x0_4 = m1d8;
    if (x0_4) {
        x0_4->sub_0d1e780();
    }
    C_d21980_5* x0_5 = m1e0;
    if (x0_5) {
        x0_5->sub_0d1e780();
    }
    C_d21980_6* x0_6 = m1e8;
    if (x0_6) {
        x0_6->sub_0d1e780();
    }
    C_d21980_7* x0_7 = m1f0;
    if (x0_7) {
        x0_7->sub_0d1e780();
    }
    C_d21980_8* x0_8 = m1f8;
    if (x0_8) {
        x0_8->sub_0d1e780();
    }
    C_d21980_9* x0_9 = m200;
    if (x0_9) {
        x0_9->sub_0d1e780();
    }
    C_d21980_10* x0_10 = m208;
    if (x0_10) {
        x0_10->sub_0d1e780();
    }
    C_d21980_11* x0_11 = m210;
    if (x0_11) {
        x0_11->sub_0d1e780();
    }
    C_d21980_12* x0_12 = m218;
    if (x0_12) {
        x0_12->sub_0d1e780();
    }
    C_d21980_13* x0_13 = m220;
    if (x0_13) {
        x0_13->sub_0d1e780();
    }
    C_d21980_14* x0_14 = m228;
    if (x0_14) {
        x0_14->sub_0d1e780();
    }
    C_d21980_15* x0_15 = m230;
    if (x0_15) {
        x0_15->sub_0d1e780();
    }
    C_d21980_16* x0_16 = m238;
    if (x0_16) {
        x0_16->sub_0d1e780();
    }
    C_d21980_17* x0_17 = m240;
    if (x0_17) {
        x0_17->sub_0d1e780();
    }
    C_d21980_18* x0_18 = m248;
    if (x0_18) {
        x0_18->sub_0d1e780();
        return;
    }
}
}

namespace at_d21a80 {
struct C_d21a80;
struct C_d21a80_1;
struct C_d21a80_2;
struct C_d21a80_3;
struct C_d21a80_4;
struct C_d21a80_5;
struct C_d21a80_6;
struct C_d21a80_7;
struct C_d21a80_8;
struct C_d21a80_9;
struct C_d21a80_10;
struct C_d21a80_11;
struct C_d21a80 {
    unsigned f_d21a80();
    char _0[0x1c0];
    C_d21a80_1* m1c0;
    C_d21a80_2* m1c8;
    char _1d0[0x8];
    C_d21a80_3* m1d8;
    C_d21a80_4* m1e0;
    C_d21a80_5* m1e8;
    C_d21a80_6* m1f0;
    char _1f8[0x8];
    C_d21a80_7* m200;
    C_d21a80_8* m208;
    C_d21a80_9* m210;
    C_d21a80_10* m218;
    C_d21a80_11* m220;
};
struct C_d21a80_1 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_2 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_3 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_4 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_5 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_6 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_7 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_8 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_9 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_10 {
    char _0[0x91];
    unsigned char m91;
};
struct C_d21a80_11 {
    char _0[0x91];
    unsigned char m91;
};
extern char data_17021b8;
extern char data_17021b9;
extern char data_17021ba;
extern char data_17021bb;
extern char data_17021bc;
extern char data_17021bd;
extern char data_17021be;
extern char data_17021bf;
extern char data_17021c0;
extern char data_17021c1;
extern char data_17021c2;
extern char data_17021c3;
unsigned C_d21a80::f_d21a80() {
    unsigned long x8_4;
    if (m1c0->m91 != 0) {
        x8_4 = (unsigned long)(&data_17021b8);
    } else {
        if (m1c8->m91 != 0) {
            x8_4 = (unsigned long)(&data_17021b9);
        } else {
            if (m1d8->m91 != 0) {
                x8_4 = (unsigned long)(&data_17021ba);
            } else {
                if (m1e0->m91 != 0) {
                    x8_4 = (unsigned long)(&data_17021bb);
                } else {
                    if (m1e8->m91 != 0) {
                        x8_4 = (unsigned long)(&data_17021bc);
                    } else {
                        if (m1f0->m91 != 0) {
                            x8_4 = (unsigned long)(&data_17021bd);
                        } else {
                            if (m200->m91 != 0) {
                                x8_4 = (unsigned long)(&data_17021be);
                            } else {
                                if (m208->m91 != 0) {
                                    x8_4 = (unsigned long)(&data_17021bf);
                                } else {
                                    if (m210->m91 != 0) {
                                        x8_4 = (unsigned long)(&data_17021c0);
                                    } else {
                                        if (m218->m91 != 0) {
                                            x8_4 = (unsigned long)(&data_17021c1);
                                        } else {
                                            x8_4 = (unsigned long)((m220->m91 == 0 ? (char*)((char*)&data_17021c2 + 1) : (char*)&data_17021c2));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return x8_4 != (unsigned long)&data_17021c3;
}
}

namespace at_d22240 {
struct C_d22240_1;
struct C_d22240;
struct C_d22240_1 {
    void* sub_0d22280(void*);
    void sub_0d22390(void*);
};
struct C_d22240 {
    void f_d22240(void* x1);
    char _0[0xe8];
    C_d22240_1 me8;
};
LOCAL void C_d22240::f_d22240(void* x1) {
    void* x0_2 = me8.sub_0d22280(x1);
    if (x0_2) {
        me8.sub_0d22390(x0_2);
    }
}
}

namespace at_d22860 {
struct C_d22860_0;
struct C_d22860_1;
struct C_d22860_0 {
    C_d22860_0* m0;
    C_d22860_0* m8;
    void* m10;
};
struct C_d22860_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0d227d0();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_d22860_0 data_1cbae80;
extern C_d22860_1 data_1cbae98;
void f_d22860() {
    if ((unsigned long)__atomic_load_n(&data_1cbae98.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cbae98) == 0) {
        return;
    }
    data_1cbae80.m0 = &data_1cbae80;
    data_1cbae80.m8 = &data_1cbae80;
    data_1cbae80.m10 = nullptr;
    sub_00001c0((void*)sub_0d227d0, &data_1cbae80, &data_1b50000);
    __cxa_guard_release(&data_1cbae98);
}
}

namespace at_d22cb0 {
struct C_d22cb0;
struct C_d22cb0_1;
struct C_d22cb0_2;
struct C_d22cb0 {
    void f_d22cb0();
    C_d22cb0_2* m0;
    void* m8;
};
struct C_d22cb0_1 {
    C_d22cb0_1* m0;
    C_d22cb0_1* m8;
    C_d22cb0_2* m10;
    void* m18;
};
struct C_d22cb0_2 {
};
C_d22cb0_1* lib_operator_new(unsigned long) __asm__("operator new");
extern C_d22cb0_1 data_1cbae80;
void C_d22cb0::f_d22cb0() {
    C_d22cb0_1* x0_2 = (C_d22cb0_1*)::operator new(32);
    x0_2->m10 = m0;
    x0_2->m18 = m8;
    m0 = nullptr;
    m8 = nullptr;
    C_d22cb0_1* x9_1 = data_1cbae80.m0;
    x0_2->m0 = x9_1;
    x0_2->m8 = &data_1cbae80;
    x9_1->m8 = x0_2;
    C_d22cb0_2* x9_3 = &(*(C_d22cb0_2*)((char*)data_1cbae80.m10 + 1));
    data_1cbae80.m0 = x0_2;
    data_1cbae80.m10 = x9_3;
}
}

namespace at_d22d10 {
struct C_d22d10_0;
struct C_d22d10_1;
struct C_d22d10_2;
struct C_d22d10_3;
struct C_d22d10_4;
struct C_d22d10_0 {
    void sub_0bae080();
};
struct C_d22d10_1 {
    void sub_0d22e20();
    char _0[0x10];
    C_d22d10_2* m10;
    Owner* m18;
};
struct C_d22d10_2 {
    char _0[0x2e8];
    unsigned char m2e8;
};
struct C_d22d10_3 {
    void sub_0d227e0();
    char _0[0x8];
    C_d22d10_1* m8;
};
struct C_d22d10_4 {
    unsigned long m0;
};
extern C_d22d10_3 data_1cbae80;
extern C_d22d10_4 data_1cbae90;
void f_d22d10() {
    Owner* x0_1;
    C_d22d10_0* x20_1;
    C_d22d10_1* x21_1;
    C_d22d10_2* x24_1;
    if (data_1cbae90.m0 < 81) {
        goto Ld22de0;
    }
Ld22d44:;
    x21_1 = data_1cbae80.m8;
    if ((void*)x21_1 == (void*)&data_1cbae80) {
        goto Ld22dcc;
    }
n2:;
    x0_1 = x21_1->m18;
    if (!x0_1) {
        goto lock1z;
    }
n3:;
    x20_1 = (C_d22d10_0*)x0_1->lock();
    goto lock1y;
lock1z:;
    x20_1 = nullptr;
lock1y:;
    if (!x20_1) {
        goto lock1o;
    }
lock1g:;
    x24_1 = x21_1->m10;
    goto n4;
lock1o:;
    x24_1 = nullptr;
n4:;
    if (!isAlive(Copy((const void*)x24_1, (Owner*)x20_1))) {
        goto Ld22db4;
    }
Ld22da8:;
    x24_1->m2e8 = 1;
    x21_1->sub_0d22e20();
Ld22db4:;
    x20_1->sub_0bae080();
Ld22dbc:;
    if (data_1cbae90.m0 > 80) {
        goto Ld22d44;
    }
    goto Ld22de0;
Ld22dcc:;
    data_1cbae80.sub_0d227e0();
    goto Ld22dbc;
    x20_1 = nullptr;
    goto Ld22db4;
Ld22de0:;
}
}

namespace at_d22e20 {
struct C_d22e20;
struct C_d22e20_1;
struct C_d22e20_2;
struct C_d22e20_3;
struct C_d22e20 {
    void f_d22e20();
    C_d22e20_2* m0;
    C_d22e20_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_d22e20_1 {
    C_d22e20_2* m0;
};
struct C_d22e20_2 {
    char _0[0x8];
    C_d22e20_1* m8;
};
struct C_d22e20_3 {
    unsigned long m0;
};
extern C_d22e20_3 data_1cbae90;
void C_d22e20::f_d22e20() {
    m0->m8 = m8;
    m8->m0 = m0;
    data_1cbae90.m0 = data_1cbae90.m0 - 1;
    Owner* x0_1 = m18;
    if (x0_1) {
        x0_1->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_d22f60 {
struct C_d22f60;
struct C_d22f60_1;
struct C_d22f60_2;
struct C_d22f60 {
    unsigned f_d22f60(C_d22f60_2* x1);
    void* m0;
};
struct C_d22f60_1 {
    void sub_0bae080();
};
struct C_d22f60_2 {
    void* m0;
    C_d22f60_1* m8;
};
unsigned C_d22f60::f_d22f60(C_d22f60_2* x1) {
    C_d22f60_1* x0_1;
    unsigned x19_2;
    void* x8_1;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto Ld22f8c;
    }
n1:;
    x0_1 = (C_d22f60_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto Ld22f8c;
    }
n2:;
    x8_1 = x1->m0;
    goto Ld22f90;
Ld22f8c:;
    x8_1 = nullptr;
Ld22f90:;
    x19_2 = x8_1 == m0;
    x0_1->sub_0bae080();
    return x19_2;
}
}

namespace at_d22fb0 {
struct C_d22fb0_0;
struct C_d22fb0_1;
struct C_d22fb0_2;
struct C_d22fb0_3;
struct C_d22fb0_0 {
    void sub_0bae080() noexcept;
};
struct C_d22fb0_1 {
    void sub_0fac040();
};
struct C_d22fb0_2 {
    char _0[0x8];
    C_d22fb0_2* m8;
    C_d22fb0_1* m10;
    Owner* m18;
};
struct C_d22fb0_3 {
    void sub_0d227e0();
    char _0[0x8];
    C_d22fb0_2* m8;
};
extern C_d22fb0_3 data_1cbae80;
LOCAL void f_d22fb0() {
    Owner* x0_2;
    C_d22fb0_0* x19_1;
    C_d22fb0_1* x20_1;
    C_d22fb0_2* x22_1;
    auto cw_ = [&]() INLINE {
        x19_1->sub_0bae080();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x22_1 = data_1cbae80.m8;
    if ((void*)x22_1 != (void*)&data_1cbae80) {
        goto Ld22ff0;
    }
    goto Ld2305c;
Ld22fdc:;
    x22_1 = x22_1->m8;
    x19_1->sub_0bae080();
    if ((void*)x22_1 == (void*)&data_1cbae80) {
        goto Ld2305c;
    }
Ld22ff0:;
    x0_2 = x22_1->m18;
    if (!x0_2) {
        goto lock1z;
    }
n3:;
    x19_1 = (C_d22fb0_0*)x0_2->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x20_1 = x22_1->m10;
    goto n4;
lock1o:;
    x20_1 = nullptr;
n4:;
    if (!isAlive(Copy((const void*)x20_1, (Owner*)x19_1))) {
        goto Ld22fdc;
    }
Ld23048:;
    cw.on = true;
    x20_1->sub_0fac040();
    cw.on = false;
    goto Ld22fdc;
    x19_1 = nullptr;
    goto Ld22fdc;
Ld2305c:;
    data_1cbae80.sub_0d227e0();
}
}

namespace at_d258b0 {
struct C_d258b0;
struct C_d258b0_1;
struct C_d258b0 {
    void f_d258b0() noexcept;
    C_d258b0_1* m0;
    Owner* m8;
};
struct C_d258b0_1 {
    void sub_0fd4470();
};
void C_d258b0::f_d258b0() noexcept {
    C_d258b0* ar0 = this;
    C_d258b0* el0 = ar0;
    do {
        el0->m0->sub_0fd4470();
        el0->m0 = nullptr;
        Owner* x20_1 = el0->m8;
        el0->m8 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
        el0 = el0 + 1;
    } while ((void*)el0 != (void*)(ar0 + 6));
}
}

namespace at_d264d0 {
struct Own;
struct C_d264d0;
struct C_d264d0_1;
struct C_d264d0_2;
struct C_d264d0 {
    void f_d264d0(C_d264d0_2* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    unsigned char m20;
};
struct C_d264d0_1 {
    char _0[0x260];
    void* m260;
    void* m268;
};
struct C_d264d0_2 {
    C_d264d0_1* m0;
    void* m8;
};
void C_d264d0::f_d264d0(C_d264d0_2* x1) {
    C_d264d0_1* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        C_d264d0_1* x8_4 = x1->m0;
        m18 = x8_4->m268;
        m10 = x8_4->m260;
        m20 = 1;
    }
}
}

namespace at_d27af0 {
struct C_d27af0 {
    void f_d27af0();
    void* m0;
    void* m8;
    char _10[0x10];
    void* m20;
    unsigned long m28;
    void* m30;
    unsigned long m38;
    unsigned long m40;
    unsigned long m48;
    unsigned m50;
    unsigned short m54;
    char _56[0x8a];
    unsigned me0;
    char _e4[0xc];
    unsigned char mf0;
};
extern char data_1b693f8;
void C_d27af0::f_d27af0() {
    m0 = nullptr;
    m8 = nullptr;
    m20 = &data_1b693f8;
    m28 = 0x3f3333333f333333ul;
    m30 = nullptr;
    m38 = 0x2aaaaaaa00000000ul;
    m40 = 0xeaaaaaab15555555ul;
    m48 = 0xbf80000000000000ul;
    m50 = 0xffff0000;
    m54 = 120;
    me0 = 0;
    mf0 = 0;
}
}

namespace at_d27c70 {
struct C_d27c70_2;
struct C_d27c70;
struct C_d27c70_1;
struct C_d27c70_2 {
};
struct C_d27c70 {
    void f_d27c70();
    void* m0;
    void* m8;
    C_d27c70* m10;
    void* m18;
    C_d27c70_1* m20;
    void* m28;
    unsigned long m30;
    C_d27c70_2 m38;
};
struct C_d27c70_1 {
    void sub_0d2a270() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1c17e68;
extern char data_1c17eb0;
extern char data_1c17ef8;
LOCAL void C_d27c70::f_d27c70() {
    m8 = &data_1c17ef8;
    m0 = &data_1c17e68;
    m10 = this;
    m20 = nullptr;
    m28 = nullptr;
    m18 = &m20;
    m30 = 1;
    auto cw_ = [&]() INLINE {
        m20->sub_0d2a270();
        m0 = &data_1c17eb0;
        m8 = &data_1c17ef8;
        m10 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m38);
    cw.on = false;
}
}

namespace at_d27d00 {
struct C_d27d00;
struct C_d27d00_1;
struct C_d27d00 {
    void f_d27d00();
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d27d00_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_d27d00_1 {
    void sub_0d2a270();
};
extern char data_1c17e68;
extern char data_1c17eb0;
extern char data_1c17ef8;
void C_d27d00::f_d27d00() {
    m0 = &data_1c17e68;
    m38.~recursive_mutex();
    m20->sub_0d2a270();
    m0 = &data_1c17eb0;
    m8 = &data_1c17ef8;
    m10 = nullptr;
}
}

namespace at_d28030 {
struct C_d28030;
struct C_d28030_1;
struct C_d28030_2;
struct C_d28030_3;
struct C_d28030_4;
struct C_d28030 {
    void f_d28030();
    C_d28030_2* m0;
    C_d28030_1* m8;
    void* m10;
};
struct C_d28030_1 {
    C_d28030_4* m0;
    C_d28030_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_d28030_2 {
    char _0[0x8];
    C_d28030_3* m8;
};
struct C_d28030_3 {
    C_d28030_4* m0;
};
struct C_d28030_4 {
    char _0[0x8];
    C_d28030_3* m8;
};
void C_d28030::f_d28030() {
    C_d28030_1* x21_1;
    if (m10) {
        C_d28030_2* x8_2 = m0;
        C_d28030_1* x20_1 = m8;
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

namespace at_d283f0 {
struct C_d283f0;
struct C_d283f0_1;
struct C_d283f0_2;
struct C_d283f0 {
    void f_d283f0();
    C_d283f0_1* m0;
    C_d283f0_1* m8;
};
struct C_d283f0_1 {
    char _0[0x30];
    C_d283f0_2* m30;
    char _38[0x8];
};
struct C_d283f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d283f0::f_d283f0() {
    C_d283f0_1* x20_1 = m0;
    if (x20_1) {
        C_d283f0_1* x21_1 = m8;
        C_d283f0_1* x0_2 = x20_1;
        if (x21_1 != x20_1) {
            do {
                C_d283f0_2* x0_1 = x21_1[-1].m30;
                C_d283f0_2* x8_2 = (C_d283f0_2*)((char*)x21_1 - 48);
                x21_1 = x21_1 - 1;
                if (x8_2 == x0_1) {
                    x0_1->v4();
                } else {
                    if (x0_1) {
                        x0_1->v5();
                    }
                }
            } while (x20_1 != x21_1);
            x0_2 = m0;
        }
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_d28480 {
struct C_d28480_0;
struct C_d28480_8;
struct C_d28480_7;
struct C_d28480_6;
struct C_d28480_5;
struct C_d28480_4;
struct C_d28480_3;
struct C_d28480_2;
struct C_d28480_1;
struct C_d28480_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d28480_8 {
    void sub_0d285d0();
};
struct C_d28480_7 {
    void sub_0d285d0();
};
struct C_d28480_6 {
    void sub_0d28640();
};
struct C_d28480_5 {
    void sub_0d28640();
};
struct C_d28480_4 {
    void sub_0d28640();
};
struct C_d28480_3 {
    void sub_0d28640();
};
struct C_d28480_2 {
    void sub_0d28640();
};
struct C_d28480_1 {
    char _0[0x20];
    C_d28480_0* m20;
    char _28[0x8];
    void* m30;
    char _38[0x8];
    C_d28480_2 m40;
    char _41[0x17];
    void* m58;
    char _60[0x8];
    C_d28480_3 m68;
    char _69[0x17];
    void* m80;
    char _88[0x8];
    C_d28480_4 m90;
    char _91[0x17];
    void* ma8;
    char _b0[0x8];
    C_d28480_5 mb8;
    char _b9[0x17];
    void* md0;
    char _d8[0x8];
    C_d28480_6 me0;
    char _e1[0x1f];
    C_d28480_7 m100;
    char _101[0x5f];
    C_d28480_8 m160;
};
extern char data_1c1b3d0;
void f_d28480(C_d28480_1* x0) {
    x0->m160.sub_0d285d0();
    x0->m100.sub_0d285d0();
    x0->md0 = &data_1c1b3d0;
    x0->me0.sub_0d28640();
    x0->ma8 = &data_1c1b3d0;
    x0->mb8.sub_0d28640();
    x0->m80 = &data_1c1b3d0;
    x0->m90.sub_0d28640();
    x0->m58 = &data_1c1b3d0;
    x0->m68.sub_0d28640();
    x0->m30 = &data_1c1b3d0;
    x0->m40.sub_0d28640();
    C_d28480_0* x0_8 = x0->m20;
    if ((void*)x0 == (void*)x0_8) {
        x0_8->v4();
        return;
    }
    if (!x0_8) {
        return;
    }
    x0_8->v5();
}
}

namespace at_d28520 {
struct C_d28520 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_d28520();
    void* m0;
};
extern char data_1c17ca8;
void C_d28520::f_d28520() {
    m0 = &data_1c17ca8;
    sub_0d8c980();
    sub_0c99e00();
}
}

namespace at_d28550 {
struct C_d28550;
struct C_d28550_1;
struct C_d28550 {
    void f_d28550();
    C_d28550_1* m0;
    C_d28550_1* m8;
};
struct C_d28550_1 {
    char _0[0x8];
    Owner* m8;
};
void C_d28550::f_d28550() {
    C_d28550_1* x20_1 = m0;
    if (x20_1) {
        C_d28550_1* x8_1 = m8;
        while (x8_1 != x20_1) {
            x8_1 = x8_1 - 1;
            Owner* x0_1 = x8_1->m8;
            if (x0_1) {
                x0_1->__release_weak();
            }
        }
        C_d28550_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_d285d0 {
struct C_d285d0_3;
struct C_d285d0_2;
struct C_d285d0;
struct C_d285d0_1;
struct C_d285d0_3 {
};
struct C_d285d0_2 {
    void sub_0d28640();
};
struct C_d285d0 {
    void f_d285d0();
    void* m0;
    char _8[0x8];
    C_d285d0_2 m10;
    char _11[0x1f];
    C_d285d0_3 m30;
    char _31[0x1f];
    C_d285d0_1* m50;
};
struct C_d285d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c1b3d0;
extern char data_1c1b3f8;
void C_d285d0::f_d285d0() {
    m0 = &data_1c1b3f8;
    void* x8_3 = &m30;
    C_d285d0_1* x0_1p = m50;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m0 = &data_1c1b3d0;
    m10.sub_0d28640();
}
}

namespace at_d286d0 {
struct C_d286d0_0 {
    C_d286d0_0* m0;
    char _8[0x18];
    Owner* m20;
};
void f_d286d0(C_d286d0_0* x0) {
    C_d286d0_0* x20_1;
    if (x0) {
        C_d286d0_0* x19_1 = x0;
        do {
            x20_1 = x19_1->m0;
            Owner* x0_1 = x19_1->m20;
            if (x0_1) {
                x0_1->__release_weak();
            }
            ::operator delete(x19_1);
            x19_1 = x20_1;
        } while (x20_1);
    }
}
}

namespace at_d2a270 {
struct C_d2a270_0;
struct C_d2a270_4;
struct C_d2a270_1;
struct C_d2a270_2;
struct C_d2a270_3;
struct C_d2a270_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d2a270_4 {
};
struct C_d2a270_1 {
    C_d2a270_2* m0;
    C_d2a270_3* m8;
    char _10[0x20];
    C_d2a270_4 m30;
    char _31[0x1f];
    C_d2a270_0* m50;
};
struct C_d2a270_2 {
    void sub_0d2a270();
};
struct C_d2a270_3 {
    void sub_0d2a270();
};
void f_d2a270(C_d2a270_1* x0) {
    if (x0) {
        x0->m0->sub_0d2a270();
        x0->m8->sub_0d2a270();
        C_d2a270_0* x0_3p = x0->m50;
        if ((void*)&x0->m30 != (void*)x0_3p) {
            if (x0_3p) {
                x0_3p->v5();
            }
        } else {
            x0_3p->v4();
        }
        ::operator delete(x0);
        return;
    }
}
}

namespace at_d2abe0 {
struct C_d2abe0;
struct C_d2abe0_1;
struct C_d2abe0_2;
struct C_d2abe0 {
    void f_d2abe0();
    C_d2abe0_1* m0;
    C_d2abe0_1* m8;
};
struct C_d2abe0_1 {
    char _0[0x20];
    C_d2abe0_2* m20;
    char _28[0x8];
};
struct C_d2abe0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d2abe0::f_d2abe0() {
    C_d2abe0_1* x20_1 = m0;
    if (x20_1) {
        C_d2abe0_1* x21_1 = m8;
        C_d2abe0_1* x0_2 = x20_1;
        if (x21_1 != x20_1) {
            do {
                C_d2abe0_2* x0_1 = x21_1[-1].m20;
                x21_1 = x21_1 - 1;
                if ((void*)x21_1 != (void*)x0_1) {
                    if (x0_1) {
                        x0_1->v5();
                    }
                } else {
                    x0_1->v4();
                }
            } while (x20_1 != x21_1);
            x0_2 = m0;
        }
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_d2adf0 {
struct C_d2adf0;
struct C_d2adf0_1;
struct C_d2adf0 {
    void f_d2adf0();
    void* m0;
    void* m8;
    void* m10;
};
struct C_d2adf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d2adf0::f_d2adf0() {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if ((void*)x8_1 == (void*)x20_1) {
            break;
        }
        void* x9_1 = ((char*)x8_1 - 48);
        m10 = x9_1;
        C_d2adf0_1* x0_2 = *(C_d2adf0_1**)((char*)x8_1 - 16);
        if ((void*)x9_1 != (void*)x0_2) {
            if (x0_2) {
                x0_2->v5();
                continue;
            }
            continue;
        }
        x0_2->v4();
    } while (1);
    void* x0_1 = m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_d2afa0 {
struct C_d2afa0_0 {
    virtual void v0();
    virtual void v1();
    virtual unsigned v2(unsigned);
};
void* f_d2afa0(C_d2afa0_0* x0, unsigned p1) {
    void* x0_2;
    unsigned long x1;
    unsigned x19_1;
    x1 = p1;
    if (x1 >> 31 & 1) {
        goto Ld2afdc;
    }
n1:;
    x19_1 = (unsigned)x1;
    if ((int)(x0->v2((unsigned)x1) & 255) <= (int)x19_1) {
        goto Ld2afdc;
    }
n2:;
    x0_2 = *(void**)((char*)((unsigned long)x0 + ((long)(int)x19_1 << 3)) + 3160);
    goto Ld2afe0;
Ld2afdc:;
    x0_2 = nullptr;
Ld2afe0:;
    return x0_2;
}
}

namespace at_d2aff0 {
struct C_d2aff0 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_d2aff0();
    void* m0;
};
extern char data_1c17ca8;
void C_d2aff0::f_d2aff0() {
    m0 = &data_1c17ca8;
    sub_0d8c980();
    sub_0c99e00();
    ::operator delete(this);
}
}

}
// family 0x0d21980 _ZN3per9at_d219808C_d219808f_d21980Ev
// family 0x0d21a80 _ZN3per9at_d21a808C_d21a808f_d21a80Ev
// family 0x0d22240 _ZN3per9at_d222408C_d222408f_d22240EPv
// family 0x0d22860 _ZN3per9at_d228608f_d22860Ev
// family 0x0d22cb0 _ZN3per9at_d22cb08C_d22cb08f_d22cb0Ev
// family 0x0d22d10 _ZN3per9at_d22d108f_d22d10Ev
// family 0x0d22e20 _ZN3per9at_d22e208C_d22e208f_d22e20Ev
// family 0x0d22f60 _ZN3per9at_d22f608C_d22f608f_d22f60EPNS0_10C_d22f60_2E
// family 0x0d22fb0 _ZN3per9at_d22fb08f_d22fb0Ev
// family 0x0d258b0 _ZN3per9at_d258b08C_d258b08f_d258b0Ev
// family 0x0d264d0 _ZN3per9at_d264d08C_d264d08f_d264d0EPNS0_10C_d264d0_2E
// family 0x0d27af0 _ZN3per9at_d27af08C_d27af08f_d27af0Ev
// family 0x0d27c70 _ZN3per9at_d27c708C_d27c708f_d27c70Ev
// family 0x0d27d00 _ZN3per9at_d27d008C_d27d008f_d27d00Ev
// family 0x0d28030 _ZN3per9at_d280308C_d280308f_d28030Ev
// family 0x0d283f0 _ZN3per9at_d283f08C_d283f08f_d283f0Ev
// family 0x0d28480 _ZN3per9at_d284808f_d28480EPNS0_10C_d28480_1E
// family 0x0d28520 _ZN3per9at_d285208C_d285208f_d28520Ev
// family 0x0d28550 _ZN3per9at_d285508C_d285508f_d28550Ev
// family 0x0d285d0 _ZN3per9at_d285d08C_d285d08f_d285d0Ev
// family 0x0d286d0 _ZN3per9at_d286d08f_d286d0EPNS0_10C_d286d0_0E
// family 0x0d2a270 _ZN3per9at_d2a2708f_d2a270EPNS0_10C_d2a270_1E
// family 0x0d2abe0 _ZN3per9at_d2abe08C_d2abe08f_d2abe0Ev
// family 0x0d2adf0 _ZN3per9at_d2adf08C_d2adf08f_d2adf0Ev
// family 0x0d2afa0 _ZN3per9at_d2afa08f_d2afa0EPNS0_10C_d2afa0_0Ej
// family 0x0d2aff0 _ZN3per9at_d2aff08C_d2aff08f_d2aff0Ev
