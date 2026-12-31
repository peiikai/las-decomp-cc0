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
namespace at_bf08c0 {
struct C_bf08c0_1;
struct C_bf08c0;
struct C_bf08c0_1 {
    void sub_0bf08d0(unsigned);
};
struct C_bf08c0 {
    void f_bf08c0();
    char _0[0x3c0];
    C_bf08c0_1 m3c0;
};
void C_bf08c0::f_bf08c0() {
    m3c0.sub_0bf08d0(0);
}
}

namespace at_bf1960 {
struct C_bf1960_13;
struct C_bf1960;
struct C_bf1960_1;
struct C_bf1960_2;
struct C_bf1960_3;
struct C_bf1960_4;
struct C_bf1960_5;
struct C_bf1960_6;
struct C_bf1960_14;
struct C_bf1960_7;
struct C_bf1960_8;
struct C_bf1960_9;
struct C_bf1960_10;
struct C_bf1960_11;
struct C_bf1960_12;
struct C_bf1960_13 {
};
struct C_bf1960 {
    void sub_0fa85e0(void*, void*, unsigned);
    void f_bf1960();
    char _0[0x260];
    C_bf1960_13 m260;
    char _261[0xaf];
    C_bf1960_5* m310;
    Owner* m318;
    char _320[0x10];
    C_bf1960_7* m330;
    Owner* m338;
    C_bf1960_1* m340;
    Owner* m348;
    char _350[0x10];
    C_bf1960_8* m360;
    Owner* m368;
    char _370[0x10];
    unsigned char m380;
    unsigned char m381;
    char _382[0x6];
    C_bf1960_2* m388;
    char _390[0x8];
    C_bf1960_3* m398;
    char _3a0[0x8];
    C_bf1960_4* m3a8;
    char _3b0[0xe4];
    unsigned char m494;
};
struct C_bf1960_1 {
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
    char _8[0x3b];
    unsigned char m43;
};
struct C_bf1960_2 {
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
    virtual void v16(unsigned);
};
struct C_bf1960_3 {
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
    virtual void v16(unsigned);
};
struct C_bf1960_4 {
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
    virtual void v16(unsigned);
};
struct C_bf1960_5 {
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
    char _8[0x3b];
    unsigned char m43;
};
struct C_bf1960_6 {
    unsigned sub_08e8840(void*);
    void sub_08e8bf0(void*);
};
struct C_bf1960_14 {
};
struct C_bf1960_7 {
    char _0[0x18];
    C_bf1960_14 m18;
    char _19[0x1f];
    void* m38;
    char _40[0x3];
    unsigned char m43;
};
struct C_bf1960_8 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x8c];
    unsigned char md0;
};
struct C_bf1960_9 {
    char _0[0x208];
    C_bf1960_10* m208;
};
struct C_bf1960_10 {
    char _0[0x228];
    C_bf1960_6* m228;
};
struct C_bf1960_11 {
    void sub_001b730(void*);
    C_bf1960_9* m0;
    Owner* m8;
};
struct C_bf1960_12 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_bf1960::f_bf1960() {
    C_bf1960_1* x0_1;
    C_bf1960_2* x0_2;
    C_bf1960_3* x0_3;
    C_bf1960_4* x0_4;
    C_bf1960_5* x0_5;
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    C_bf1960_6* x20_7;
    Owner* x20_8;
    bool x21_1;
    bool x21_2;
    bool x21_3;
    bool x21_4;
    C_bf1960_1* x8_1;
    C_bf1960_7* x8_12;
    C_bf1960_8* x8_15;
    C_bf1960_5* x8_19;
    C_bf1960_9* x8_24;
    C_bf1960_10* x8_25;
    C_bf1960_7* x8_37;
    C_bf1960_11 fr0;
    x8_1 = m340;
    x20_1 = m348;
    if (x20_1) {
        x20_1->__add_shared();
    }
    x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        x0_1 = m340;
        x0_1->v21(1);
    }
    x0_2 = m388;
    m380 = 0;
    m494 = 0;
    x0_2->v16(1);
    x0_3 = m398;
    x0_3->v16(0);
    x0_4 = m3a8;
    x0_4->v16(0);
    x8_12 = m330;
    x20_2 = m338;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_2 = x8_12 && (x8_12->m43 & 64) == 0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x21_2) {
        x8_37 = m330;
        x20_8 = m338;
        if (x20_8) {
            x20_8->__add_shared();
        }
        if (x8_37) {
            {
            auto c19_ = [&]() INLINE {
                if (x20_8) {
                    x20_8->__release_shared();
                }
            };
            Guard<decltype(c19_)> c19{c19_, true};
            sub_0fa85e0(&x8_37->m18, x8_37->m38, 0);
            c19.on = false;
            }
        }
        if (x20_8) {
            x20_8->__release_shared();
        }
    }
    m330 = nullptr;
    x20_3 = m338;
    m338 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x8_15 = m360;
    x20_4 = m368;
    if (x20_4) {
        x20_4->__add_shared();
    }
    x21_3 = x8_15 && (x8_15->m43 & 64) == 0;
    if (x20_4) {
        x20_4->__release_shared();
    }
    if (x21_3) {
        m360->md0 = 1;
    }
    x8_19 = m310;
    x20_5 = m318;
    if (x20_5) {
        x20_5->__add_shared();
    }
    x21_4 = x8_19 && (x8_19->m43 & 64) == 0;
    if (x20_5) {
        x20_5->__release_shared();
    }
    if (x21_4) {
        x0_5 = m310;
        x0_5->v21(1);
    }
    fr0.sub_001b730(((C_bf1960_12*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_24 = fr0.m0;
    if (x8_24) {
        x8_25 = x8_24->m208;
        if (x8_25) {
            x20_7 = x8_25->m228;
            if (x20_7) {
                {
                auto c18_ = [&]() INLINE {
                    Owner* x20_8e = fr0.m8;
                    if (x20_8e) {
                        x20_8e->__release_shared();
                    }
                };
                Guard<decltype(c18_)> c18{c18_, true};
                m381 = x20_7->sub_08e8840(&m260) & 1;
                x20_7->sub_08e8bf0(&m260);
                c18.on = false;
                }
            }
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_bf2830 {
struct C_bf2830;
struct C_bf2830_1;
struct C_bf2830_7;
struct C_bf2830_2;
struct C_bf2830_3;
struct C_bf2830_4;
struct C_bf2830_5;
struct C_bf2830_6;
struct C_bf2830 {
    void sub_0fac040();
    void f_bf2830();
    char _0[0x80];
    C_bf2830_2* m80;
};
struct C_bf2830_1 {
    bool sub_08e8dd0(void*);
};
struct C_bf2830_7 {
};
struct C_bf2830_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bf2830_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_bf2830_3 {
    char _0[0x208];
    C_bf2830_4* m208;
};
struct C_bf2830_4 {
    char _0[0x228];
    C_bf2830_1* m228;
};
struct C_bf2830_5 {
    void sub_001b730(void*);
    C_bf2830_3* m0;
    Owner* m8;
};
struct C_bf2830_6 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern char data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_bf2830::f_bf2830() {
    bool x0_3;
    Owner* x19_2;
    void* x1_2;
    C_bf2830_1* x20_2;
    C_bf2830_2* x21_2;
    C_bf2830_3* x8_1;
    C_bf2830_4* x8_2;
    C_bf2830_5 fr0;
    fr0.sub_001b730(((C_bf2830_6*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_1 = fr0.m0;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        x8_2 = x8_1->m208;
        if (x8_2) {
            x20_2 = x8_2->m228;
            if (x20_2) {
                x21_2 = m80;
                if (x21_2) {
                    if (x21_2->me0 != 0) {
                        [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
                    }
                    x1_2 = &x21_2->mb0;
                } else {
                    x1_2 = &data_1cc6e10;
                }
                cw.on = true;
                x0_3 = x20_2->sub_08e8dd0(x1_2);
                cw.on = false;
                if (x0_3) {
                    cw.on = true;
                    sub_0fac040();
                    cw.on = false;
                }
            }
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_bf4040 {
struct C_bf4040_4;
struct C_bf4040_5;
struct C_bf4040;
struct C_bf4040_1;
struct C_bf4040_2;
struct C_bf4040_3;
struct C_bf4040_4 {
};
struct C_bf4040_5 {
};
struct C_bf4040 {
    void* f_bf4040();
    char _0[0x1b0];
    C_bf4040_4 m1b0;
    char _1b1[0x19f];
    C_bf4040_1* m350;
    Owner* m358;
    char _360[0x60];
    C_bf4040_5 m3c0;
};
struct C_bf4040_1 {
    void sub_0e3de50(void*);
};
struct C_bf4040_2 {
    void sub_0e24ae0(void*, void*, void*);
    C_bf4040_1* m0;
    Owner* m8;
};
struct C_bf4040_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16cb8a9;
void* C_bf4040::f_bf4040() {
    Owner* x20_1;
    C_bf4040_1* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    void* x21_2;
    void* x3_1;
    C_bf4040_1* x8_1;
    Owner* x8_7;
    C_bf4040_2 fr10;
    C_bf4040_3 fr0;
    x8_1 = m350;
    x20_1 = m358;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x3_1 = &m1b0;
        fr0.m0 = &data_16cb8a9;
        fr0.m8 = 12;
        x21_2 = &m3c0;
        fr10.sub_0e24ae0(this, &fr0, x3_1);
        x20_2 = fr10.m0;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_5e = fr10.m8;
            if (x20_5e) {
                x20_5e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x20_2->sub_0e3de50(x21_2);
        c4.on = false;
        }
        x8_7 = fr10.m8;
        fr10.m0 = nullptr;
        fr10.m8 = nullptr;
        m350 = x20_2;
        x20_3 = m358;
        m358 = x8_7;
        if (x20_3) {
            x20_3->__release_shared();
        }
        x20_4 = fr10.m8;
        if (x20_4) {
            x20_4->__release_shared();
        }
    }
    return &m350;
}
}

namespace at_bf5b90 {
struct C_bf5b90_0;
struct C_bf5b90_1;
struct C_bf5b90_2;
struct C_bf5b90_3;
struct C_bf5b90_4;
struct C_bf5b90_0 {
    Owner* m0;
    void* m8;
};
struct C_bf5b90_1 {
    char _0[0x70];
    void* m70;
    Owner* m78;
};
struct C_bf5b90_2 {
    char _0[0x70];
    void* m70;
    Owner* m78;
};
struct C_bf5b90_3 {
    char _0[0xb0];
    unsigned long mb0;
};
struct C_bf5b90_4 {
    void* m0;
};
void f_bf5b90(C_bf5b90_3* x0, C_bf5b90_4* x1) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    C_bf5b90_0* x20_2;
    unsigned long x22_1;
    C_bf5b90_1* x23_1;
    void* x23_2;
    void* x24_1;
    unsigned long x8_3;
    unsigned long x8_4;
    C_bf5b90_2* x8_5;
    Owner* x8_7;
    void* x9_2;
    if (x0->mb0 != 0) {
        x22_1 = 0;
        do {
            x23_1 = (C_bf5b90_1*)((char*)x0 + (x22_1 << 4));
            x0_1 = x23_1->m78;
            if (x0_1) {
                x0_2 = x0_1->lock();
                if (x0_2) {
                    x23_2 = x23_1->m70;
                    x24_1 = x1->m0;
                    x0_2->__release_shared();
                    x22_1 = x22_1 + 1;
                    if (x23_2 == x24_1) {
                        break;
                    }
Lbf5ca8:;
                    if (x22_1 >= x0->mb0) {
                        return;
                    }
                    continue;
                }
Lbf5c9c:;
                x22_1 = x22_1 + 1;
                if (x1->m0) {
                    goto Lbf5ca8;
                }
                break;
            }
            goto Lbf5c9c;
        } while (1);
        x8_3 = x0->mb0;
        x20_2 = (C_bf5b90_0*)((unsigned long)((char*)x0 + (x22_1 << 4)) + 120);
        while (x22_1 < x8_3) {
            x8_7 = x20_2->m0;
            x9_2 = x20_2[-1].m8;
            x0_4 = x20_2[-1].m0;
            x20_2[-1].m8 = nullptr;
            x20_2->m0 = nullptr;
            x20_2[-2].m8 = x9_2;
            x20_2[-1].m0 = x8_7;
            if (x0_4) {
                x0_4->__release_weak();
            }
            x8_3 = x0->mb0;
            x22_1 = x22_1 + 1;
            x20_2 = x20_2 + 1;
        }
        x8_4 = x8_3 - 1;
        x0->mb0 = x8_4;
        x8_5 = (C_bf5b90_2*)((char*)x0 + (x8_4 << 4));
        x8_5->m70 = nullptr;
        x0_3 = x8_5->m78;
        x8_5->m78 = nullptr;
        if (!x0_3) {
            return;
        }
        x0_3->__release_weak();
        return;
    }
}
}

namespace at_bf7db0 {
struct C_bf7db0;
struct C_bf7db0_1;
struct C_bf7db0 {
    void sub_001de40();
    void sub_0bf8d40();
    void f_bf7db0();
    char _0[0x3b0];
    void* m3b0;
    C_bf7db0_1* m3b8;
    void* m3c0;
    Owner* m3c8;
    char _3d0[0x40];
    void* m410;
    Owner* m418;
};
struct C_bf7db0_1 {
    void sub_0bf8dd0();
};
void sub_0bf8dd0(void*);
LOCAL void C_bf7db0::f_bf7db0() {
    sub_0bf8d40();
    Owner* x20_1 = m418;
    m410 = nullptr;
    m418 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3c8;
    m3c0 = nullptr;
    m3c8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_bf7db0_1* x0_1 = m3b8;
    m3b0 = nullptr;
    m3b8 = nullptr;
    x0_1->sub_0bf8dd0();
    sub_0bf8dd0(nullptr);
    sub_001de40();
}
}

namespace at_bf7e80 {
struct C_bf7e80_1;
struct C_bf7e80_2;
struct C_bf7e80;
struct C_bf7e80_1 {
    float sub_0bf8c30(float);
};
struct C_bf7e80_2 {
    void sub_0bf8c30(float);
};
struct C_bf7e80 {
    void f_bf7e80();
    char _0[0x420];
    C_bf7e80_1 m420;
    char _421[0xf];
    C_bf7e80_2 m430;
};
void C_bf7e80::f_bf7e80() {
    V4 q8_1 = vOne(0.0f);
    m420.sub_0bf8c30(vGet(q8_1, 0));
    m430.sub_0bf8c30(vGet(q8_1, 0));
}
}

namespace at_bf84a0 {
struct C_bf84a0_4;
struct C_bf84a0_3;
struct C_bf84a0;
struct C_bf84a0_1;
struct C_bf84a0_2;
struct C_bf84a0_4 {
    void sub_0bf8540(unsigned);
};
struct C_bf84a0_3 {
};
struct C_bf84a0 {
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
    void f_bf84a0();
    char _8[0x78];
    C_bf84a0_2* m80;
    char _88[0x1a];
    unsigned char ma2;
    char _a3[0x1ad];
    C_bf84a0_1* m250;
    char _258[0x8];
    C_bf84a0_3 m260;
    char _261[0x4f];
    C_bf84a0_4 m2b0;
    char _2b1[0x13f];
    unsigned char m3f0;
};
struct C_bf84a0_1 {
    void sub_00231b0(void*, unsigned);
    char _0[0x78];
    unsigned char m78;
    unsigned char m79;
};
struct C_bf84a0_2 {
    void sub_0fb6e00(void*);
};
void sub_00231b0();
void C_bf84a0::f_bf84a0() {
    C_bf84a0_1* x0_2;
    C_bf84a0_2* x0_3;
    m2b0.sub_0bf8540(0);
    x0_2 = m250;
    if (!x0_2) {
        goto Lbf84fc;
    }
n1:;
    if (x0_2->m78 == 4) {
        goto Lbf84e4;
    }
n2:;
    x0_2->sub_00231b0(nullptr, 0);
    x0_2 = m250;
    if (!x0_2) {
        goto Lbf84fc;
    }
Lbf84e4:;
    if (x0_2->m79 == 4) {
        goto Lbf84fc;
    }
n4:;
    ((void (*)(unsigned long, unsigned, unsigned))sub_00231b0)((unsigned long)x0_2, 1, 0);
Lbf84fc:;
    x0_3 = m80;
    m3f0 = 0;
    if (!x0_3) {
        goto Lbf8510;
    }
n5:;
    x0_3->sub_0fb6e00(&m260);
Lbf8510:;
    if (ma2 >> 4 & 1) {
        goto Lbf8524;
    }
n6:;
    return;
Lbf8524:;
    v19();
}
}

namespace at_bf8c30 {
struct C_bf8c30;
struct C_bf8c30_1;
struct C_bf8c30_2;
struct C_bf8c30 {
    void f_bf8c30(float s0);
    C_bf8c30_1* m0;
    unsigned m8;
};
struct C_bf8c30_1 {
    char _0[0x8];
    C_bf8c30_2* m8;
    char _10[0x120];
    unsigned m130;
    char _134[0x14];
    float m148;
};
struct C_bf8c30_2 {
    void sub_10ea990(unsigned, float);
};
void C_bf8c30::f_bf8c30(float s0) {
    C_bf8c30_1* x8_1 = m0;
    if (!x8_1 || m8 != x8_1->m130) {
        return;
    }
    x8_1->m148 = s0;
    C_bf8c30_2* x0_1 = m0->m8;
    if (x0_1) {
        x0_1->sub_10ea990(0, s0);
        return;
    }
}
}

namespace at_bf8d40 {
struct C_bf8d40;
struct C_bf8d40_1;
struct C_bf8d40_2;
struct C_bf8d40_3;
struct C_bf8d40_4;
struct C_bf8d40 {
    void f_bf8d40();
    char _0[0x420];
    C_bf8d40_1* m420;
    unsigned m428;
    char _42c[0x4];
    C_bf8d40_3* m430;
    unsigned m438;
};
struct C_bf8d40_1 {
    char _0[0x8];
    C_bf8d40_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_bf8d40_2 {
    void sub_10e98c0(unsigned);
};
struct C_bf8d40_3 {
    char _0[0x8];
    C_bf8d40_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_bf8d40_4 {
    void sub_10e98c0(unsigned);
};
void C_bf8d40::f_bf8d40() {
    C_bf8d40_1* x8_1 = m420;
    if (x8_1 && m428 == x8_1->m130) {
        x8_1->m58 = 8;
        C_bf8d40_1* x8_2 = m420;
        C_bf8d40_2* x0_1 = x8_2->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_2->m58);
        }
    }
    C_bf8d40_3* x8_3 = m430;
    if (!x8_3 || m438 != x8_3->m130) {
        return;
    }
    x8_3->m58 = 8;
    C_bf8d40_3* x8_4 = m430;
    C_bf8d40_4* x0_2 = x8_4->m8;
    if (x0_2) {
        x0_2->sub_10e98c0(x8_4->m58);
        return;
    }
}
}

namespace at_bf8e30 {
struct C_bf8e30_4;
struct C_bf8e30_5;
struct C_bf8e30;
struct C_bf8e30_1;
struct C_bf8e30_2;
struct C_bf8e30_3;
struct C_bf8e30_4 {
    void sub_0bf8c30(float) noexcept;
};
struct C_bf8e30_5 {
    void sub_0bf8c30(float) noexcept;
};
struct C_bf8e30 {
    void f_bf8e30();
    char _0[0xb0];
    unsigned mb0;
    char _b4[0x19c];
    C_bf8e30_1* m250;
    char _258[0x8];
    V4 m260;
    char _270[0x180];
    unsigned char m3f0;
    char _3f1[0xf];
    V4 m400;
    char _410[0x10];
    C_bf8e30_4 m420;
    char _421[0xf];
    C_bf8e30_5 m430;
};
struct C_bf8e30_1 {
    void sub_00231b0(void*, unsigned) noexcept;
    char _0[0x78];
    unsigned char m78;
    unsigned char m79;
};
struct C_bf8e30_2 {
    char _0[0x4b8];
    C_bf8e30_3* m4b8;
    Owner* m4c0;
};
struct C_bf8e30_3 {
    char _0[0xb0];
    unsigned mb0;
};
void sub_0007370();
void sub_001bcf0();
void sub_00231b0() noexcept;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_bf8e30::f_bf8e30() {
    V4 q0_3;
    V4 q0_4;
    V4 q0_5;
    C_bf8e30_1* x0_1;
    C_bf8e30_2* x20_1;
    Owner* x20_2;
    C_bf8e30_3* x8_5;
    x0_1 = m250;
    if (!x0_1) {
        goto Lbf8e80;
    }
n1:;
    if (x0_1->m78 == 4) {
        goto Lbf8e68;
    }
n2:;
    x0_1->sub_00231b0(nullptr, 0);
    x0_1 = m250;
    if (!x0_1) {
        goto Lbf8e80;
    }
Lbf8e68:;
    if (x0_1->m79 == 4) {
        goto Lbf8e80;
    }
n4:;
    ((void (*)(unsigned long, unsigned, unsigned))sub_00231b0)((unsigned long)x0_1, 1, 0);
Lbf8e80:;
    m3f0 = 0;
    m420.sub_0bf8c30(0.0f);
    q0_3 = vSub(m400, m260);
    q0_4 = vMul(q0_3, q0_3);
    q0_5 = vMix2(q0_4, q0_4, 0, 2);
    if (!(vGet(vPair2(q0_5, q0_5), 0) > 9.999999747378752e-06f)) {
        goto Lbf8f24;
    }
n5:;
    x20_1 = (C_bf8e30_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_5 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (!x20_2) {
        goto Lbf8ee8;
    }
n7:;
    x20_2->__add_shared();
Lbf8ee8:;
    if (!x8_5 || x8_5->mb0 != mb0) {
        goto Lbf8f08;
    }
n9:;
    m430.sub_0bf8c30(1.0f);
Lbf8f08:;
    if (x20_2) {
        goto Lbf8f30;
    }
Lbf8f24:;
    return;
Lbf8f30:;
    x20_2->__release_shared();
    goto Lbf8f24;
}
}

namespace at_bf8fc0 {
struct C_bf8fc0_6;
struct C_bf8fc0_5;
struct C_bf8fc0_4;
struct C_bf8fc0;
struct C_bf8fc0_1;
struct C_bf8fc0_2;
struct C_bf8fc0_3;
struct C_bf8fc0_6 {
    void sub_0bf8c30(float);
    C_bf8fc0_2* m0;
};
struct C_bf8fc0_5 {
};
struct C_bf8fc0_4 {
};
struct C_bf8fc0 {
    unsigned sub_0bfa900(void*, void*, V4, float);
    void f_bf8fc0();
    char _0[0x260];
    C_bf8fc0_4 m260;
    char _261[0x16f];
    V4 m3d0;
    C_bf8fc0_5 m3e0;
    char _3e1[0x2f];
    C_bf8fc0_3* m410;
    char _418[0x18];
    C_bf8fc0_6 m430;
    unsigned m438;
};
struct C_bf8fc0_1 {
    void* m0;
    unsigned long m8;
};
struct C_bf8fc0_2 {
    char _0[0x130];
    unsigned m130;
    char _134[0x14];
    float m148;
};
struct C_bf8fc0_3 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c9e51;
void C_bf8fc0::f_bf8fc0() {
    C_bf8fc0_1 fr0;
    auto v_2_ = m3d0;
    if (sub_0bfa900(&m3e0, &m260, vNeg(v_2_), 0.8100000023841858f) >> 0 & 1) {
        C_bf8fc0_2* x8_2 = m430.m0;
        float s0_3 = 0.0f;
        if (x8_2 && m438 == x8_2->m130) {
            s0_3 = x8_2->m148;
        }
        if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
            C_bf8fc0_3* x0_2 = m410;
            fr0.m0 = &data_16c9e51;
            fr0.m8 = 17;
            x0_2->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
        }
        m430.sub_0bf8c30(0.0f);
    }
}
}

namespace at_bf9080 {
struct C_bf9080;
struct C_bf9080_1;
struct C_bf9080 {
    void f_bf9080();
    char _0[0x250];
    C_bf9080_1* m250;
    char _258[0x198];
    unsigned char m3f0;
};
struct C_bf9080_1 {
    void sub_00231b0(void*, unsigned);
    char _0[0x78];
    unsigned char m78;
    unsigned char m79;
};
void sub_00231b0();
void C_bf9080::f_bf9080() {
    C_bf9080_1* x0_1;
    x0_1 = m250;
    if (!x0_1) {
        goto Lbf90d0;
    }
n1:;
    if (x0_1->m78 == 4) {
        goto Lbf90b8;
    }
n2:;
    x0_1->sub_00231b0(nullptr, 1);
    x0_1 = m250;
    if (!x0_1) {
        goto Lbf90d0;
    }
Lbf90b8:;
    if (x0_1->m79 == 4) {
        goto Lbf90d0;
    }
n4:;
    ((void (*)(unsigned long, unsigned, unsigned))sub_00231b0)((unsigned long)x0_1, 1, 0);
Lbf90d0:;
    m3f0 = 0;
}
}

namespace at_bf90f0 {
struct C_bf90f0_2;
struct C_bf90f0;
struct C_bf90f0_1;
struct C_bf90f0_2 {
    void sub_0bf8c30(float);
};
struct C_bf90f0 {
    void f_bf90f0();
    char _0[0x250];
    C_bf90f0_1* m250;
    char _258[0x198];
    unsigned char m3f0;
    char _3f1[0x2f];
    C_bf90f0_2 m420;
};
struct C_bf90f0_1 {
    void sub_00231b0(void*, unsigned);
    char _0[0x78];
    unsigned char m78;
    unsigned char m79;
};
void sub_00231b0();
void C_bf90f0::f_bf90f0() {
    C_bf90f0_1* x0_1;
    x0_1 = m250;
    if (!x0_1) {
        goto Lbf9140;
    }
n1:;
    if (x0_1->m78 == 4) {
        goto Lbf9128;
    }
n2:;
    x0_1->sub_00231b0(nullptr, 1);
    x0_1 = m250;
    if (!x0_1) {
        goto Lbf9140;
    }
Lbf9128:;
    if (x0_1->m79 == 4) {
        goto Lbf9140;
    }
n4:;
    ((float (*)(unsigned long, unsigned, unsigned))sub_00231b0)((unsigned long)x0_1, 1, 1);
Lbf9140:;
    m3f0 = 0;
    m420.sub_0bf8c30(1.0f);
}
}

namespace at_bf9160 {
struct C_bf9160_1;
struct C_bf9160_2;
struct C_bf9160;
struct C_bf9160_1 {
};
struct C_bf9160_2 {
};
struct C_bf9160 {
    unsigned sub_0bfa900(void*, void*, V4, float);
    void f_bf9160();
    char _0[0x260];
    C_bf9160_1 m260;
    char _261[0x16f];
    V4 m3d0;
    C_bf9160_2 m3e0;
    char _3e1[0xf];
    unsigned char m3f0;
};
void C_bf9160::f_bf9160() {
    m3f0 = sub_0bfa900(&m260, &m3e0, m3d0, 0.8999999761581421f) & 1;
}
}

namespace at_bf9a30 {
struct C_bf9a30;
struct C_bf9a30_1;
struct C_bf9a30_2;
struct C_bf9a30 {
    void sub_0943e90(void*, void*, void*);
    void f_bf9a30(void* x1);
    void* m0;
};
struct C_bf9a30_1 {
    void* m0;
    unsigned long m8;
};
struct C_bf9a30_2 {
    void* m0;
    void* m8;
};
extern char data_16d0c4d;
extern char data_1c06a38;
void C_bf9a30::f_bf9a30(void* x1) {
    C_bf9a30_1 fr10;
    C_bf9a30_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d0c4d;
    fr10.m8 = 8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c06a38;
}
}

namespace at_bfaa80 {
struct C_bfaa80_0;
struct C_bfaa80_1;
struct C_bfaa80_0 {
    V4 m0;
};
struct C_bfaa80_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bfaa80_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_bfaa80_0 data_1cc6e10;
V4 f_bfaa80(C_bfaa80_1* x0) noexcept {
    C_bfaa80_0* x8_2;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x8_2 = &x0->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return vAdd(x8_2->m0, vMake(0.0f, 0.0f, 0.5f, 0.0f));
}
}

namespace at_bfb280 {
struct C_bfb280 {
    void sub_001bdb0(void*);
    void f_bfb280(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x60];
    void* m358;
    unsigned char m360;
    char _361[0x7];
    void* m368;
    void* m370;
    char _378[0x8];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    unsigned char m3a0;
    char _3a1[0x3];
    unsigned m3a4;
    unsigned char m3a8;
};
extern char data_1b53ce8;
extern char data_1c06e10;
extern char data_1c06f48;
void C_bfb280::f_bfb280(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c06e10;
    m2b0 = &data_1c06f48;
    m358 = &data_1b53ce8;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m360 = 0;
    m368 = nullptr;
    m370 = nullptr;
    m2be = 255;
    m380 = nullptr;
    m388 = nullptr;
    m390 = nullptr;
    m398 = nullptr;
    m3a0 = 0;
    m3a4 = 0;
    m3a8 = 0;
    ma4 = x8_7 | 4097;
}
}

namespace at_bfb9f0 {
struct C_bfb9f0;
struct C_bfb9f0_1;
struct C_bfb9f0 {
    void sub_001de40();
    void f_bfb9f0();
    char _0[0x380];
    void* m380;
    C_bfb9f0_1* m388;
    void* m390;
    Owner* m398;
};
struct C_bfb9f0_1 {
    void sub_0bfc790();
};
void sub_0bfc790(void*);
LOCAL void C_bfb9f0::f_bfb9f0() {
    Owner* x20_1 = m398;
    m390 = nullptr;
    m398 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_bfb9f0_1* x0_1 = m388;
    m380 = nullptr;
    m388 = nullptr;
    x0_1->sub_0bfc790();
    sub_0bfc790(nullptr);
    sub_001de40();
}
}

namespace at_bfc010 {
struct C_bfc010_2;
struct C_bfc010;
struct C_bfc010_1;
struct C_bfc010_2 {
    void sub_0bfc070(unsigned);
};
struct C_bfc010 {
    void sub_0fac040();
    void f_bfc010();
    char _0[0x250];
    C_bfc010_1* m250;
    char _258[0x58];
    C_bfc010_2 m2b0;
};
struct C_bfc010_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_bfc010::f_bfc010() {
    C_bfc010_1* x0_1 = m250;
    if (!x0_1 || x0_1->m78 == 4 || x0_1->sub_0023490(nullptr) >> 0 & 1) {
        sub_0fac040();
        return;
    }
    m2b0.sub_0bfc070(0);
}
}

namespace at_bfc620 {
struct C_bfc620_2;
struct C_bfc620;
struct C_bfc620_1;
struct C_bfc620_2 {
    void sub_0bfc670();
};
struct C_bfc620 {
    void f_bfc620();
    char _0[0x2b0];
    C_bfc620_2 m2b0;
    char _2b1[0xf3];
    float m3a4;
    unsigned char m3a8;
};
struct C_bfc620_1 {
    float m0;
};
extern C_bfc620_1 data_1cc6e88;
void C_bfc620::f_bfc620() {
    m2b0.sub_0bfc670();
    if (m3a8 != 0) {
        float s0_2 = m3a4 - data_1cc6e88.m0;
        m3a4 = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
}
}

namespace at_bfca40 {
struct C_bfca40 {
    void f_bfca40();
    char _0[0x3a4];
    float m3a4;
    unsigned char m3a8;
};
void C_bfca40::f_bfca40() {
    m3a4 = 0.25f;
    m3a8 = 1;
}
}

namespace at_bfd430 {
struct C_bfd430;
struct C_bfd430_1;
struct C_bfd430_2;
struct C_bfd430 {
    void sub_0943e90(void*, void*, void*);
    void f_bfd430(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_bfd430_1 {
    void* m0;
    unsigned long m8;
};
struct C_bfd430_2 {
    void* m0;
    void* m8;
};
extern char data_16ec063;
extern char data_1c07040;
void C_bfd430::f_bfd430(void* x1) {
    C_bfd430_1 fr10;
    C_bfd430_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ec063;
    fr10.m8 = 12;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c07040;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_bfd900 {
struct C_bfd900_8;
struct C_bfd900;
struct C_bfd900_1;
struct C_bfd900_2;
struct C_bfd900_3;
struct C_bfd900_4;
struct C_bfd900_5;
struct C_bfd900_6;
struct C_bfd900_7;
struct C_bfd900_9;
struct C_bfd900_10;
struct C_bfd900_8 {
};
struct C_bfd900 {
    C_bfd900_3 f_bfd900(unsigned long x1, void* x2);
    char _0[0x2ac];
    C_bfd900_8 m2ac;
    char _2ad[0x33];
    C_bfd900_2* m2e0;
    Owner* m2e8;
};
struct C_bfd900_1 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_bfd900_2 {
    void sub_10bd500(unsigned);
};
struct C_bfd900_3 {
    C_bfd900_3() {}
    C_bfd900_3(const C_bfd900_3&);
    char _0[0x8];
    Owner* m8;
};
struct C_bfd900_4 {
    void sub_0bfe2f0(void*, void*, void*);
    C_bfd900_2* m0;
    Owner* m8;
};
struct C_bfd900_5 {
    void sub_0bfdcc0(void*);
    char _0[0x8];
    C_bfd900_9* m8;
};
struct C_bfd900_6 {
    void* m0;
    Owner* m8;
};
struct C_bfd900_7 {
    void sub_0bfdcc0(void*);
    C_bfd900_1* m0;
    C_bfd900_10* m8;
};
struct C_bfd900_9 {
    void sub_0bfb050() noexcept;
};
struct C_bfd900_10 {
    void sub_0bfb050() noexcept;
};
void sub_094b350();
void lib_placed_sub_094b350(void*, void*, unsigned, void*) __asm__("placed:sub_094b350");
C_bfd900_3 C_bfd900::f_bfd900(unsigned long x1, void* x2) {
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x21_1;
    C_bfd900_1* x8_1;
    C_bfd900_2* x8_3;
    void* x8_803;
    Owner* x9_4;
    C_bfd900_3 result;
    C_bfd900_4 fr30;
    C_bfd900_5 fr20;
    C_bfd900_6 fr10;
    C_bfd900_7 fr0;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned, unsigned long))sub_094b350)((unsigned long)this, (unsigned)x1, (unsigned long)x2));
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_5e = result.m8;
        if (x20_5e) {
            x20_5e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr20.sub_0bfdcc0(this);
    {
    auto c02_ = [&]() INLINE {
        fr20.m8->sub_0bfb050();
    };
    Guard<decltype(c02_)> c02{c02_, true};
    fr0.sub_0bfdcc0(this);
    x8_1 = fr0.m0;
    x8_803 = x8_1->m80;
    x21_1 = x8_1->m88;
    fr10.m0 = x8_803;
    fr10.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    {
    auto c18_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
        fr0.m8->sub_0bfb050();
    };
    Guard<decltype(c18_)> c18{c18_, true};
    fr30.sub_0bfe2f0(&fr20, &fr10, &m2ac);
    c18.on = false;
    }
    c02.on = false;
    }
    c01.on = false;
    }
    x8_3 = fr30.m0;
    x9_4 = fr30.m8;
    fr30.m0 = nullptr;
    fr30.m8 = nullptr;
    x20_1 = m2e8;
    m2e0 = x8_3;
    m2e8 = x9_4;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = fr30.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = fr10.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    fr0.m8->sub_0bfb050();
    fr20.m8->sub_0bfb050();
    m2e0->sub_10bd500(1);
    return result;
}
}

namespace at_bff780 {
struct C_bff780;
struct C_bff780_1;
struct C_bff780 {
    void sub_001de40();
    void f_bff780();
    char _0[0x3e0];
    void* m3e0;
    C_bff780_1* m3e8;
    void* m3f0;
    Owner* m3f8;
};
struct C_bff780_1 {
    void sub_0c00490();
};
void sub_0c00490(void*);
LOCAL void C_bff780::f_bff780() {
    Owner* x20_1 = m3f8;
    m3f0 = nullptr;
    m3f8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_bff780_1* x0_1 = m3e8;
    m3e0 = nullptr;
    m3e8 = nullptr;
    x0_1->sub_0c00490();
    sub_0c00490(nullptr);
    sub_001de40();
}
}

}
// family 0x0bf08c0 _ZN3per9at_bf08c08C_bf08c08f_bf08c0Ev
// family 0x0bf1960 _ZN3per9at_bf19608C_bf19608f_bf1960Ev
// family 0x0bf2830 _ZN3per9at_bf28308C_bf28308f_bf2830Ev
// family 0x0bf4040 _ZN3per9at_bf40408C_bf40408f_bf4040Ev
// family 0x0bf5b90 _ZN3per9at_bf5b908f_bf5b90EPNS0_10C_bf5b90_3EPNS0_10C_bf5b90_4E
// family 0x0bf7db0 _ZN3per9at_bf7db08C_bf7db08f_bf7db0Ev
// family 0x0bf7e80 _ZN3per9at_bf7e808C_bf7e808f_bf7e80Ev
// family 0x0bf84a0 _ZN3per9at_bf84a08C_bf84a08f_bf84a0Ev
// family 0x0bf8c30 _ZN3per9at_bf8c308C_bf8c308f_bf8c30Ef
// family 0x0bf8d40 _ZN3per9at_bf8d408C_bf8d408f_bf8d40Ev
// family 0x0bf8e30 _ZN3per9at_bf8e308C_bf8e308f_bf8e30Ev
// family 0x0bf8fc0 _ZN3per9at_bf8fc08C_bf8fc08f_bf8fc0Ev
// family 0x0bf9080 _ZN3per9at_bf90808C_bf90808f_bf9080Ev
// family 0x0bf90f0 _ZN3per9at_bf90f08C_bf90f08f_bf90f0Ev
// family 0x0bf9160 _ZN3per9at_bf91608C_bf91608f_bf9160Ev
// family 0x0bf9a30 _ZN3per9at_bf9a308C_bf9a308f_bf9a30EPv
// family 0x0bfaa80 _ZN3per9at_bfaa808f_bfaa80EPNS0_10C_bfaa80_1E
// family 0x0bfb280 _ZN3per9at_bfb2808C_bfb2808f_bfb280EPv
// family 0x0bfb9f0 _ZN3per9at_bfb9f08C_bfb9f08f_bfb9f0Ev
// family 0x0bfc010 _ZN3per9at_bfc0108C_bfc0108f_bfc010Ev
// family 0x0bfc620 _ZN3per9at_bfc6208C_bfc6208f_bfc620Ev
// family 0x0bfca40 _ZN3per9at_bfca408C_bfca408f_bfca40Ev
// family 0x0bfd430 _ZN3per9at_bfd4308C_bfd4308f_bfd430EPv
// family 0x0bfd900 _ZN3per9at_bfd9008C_bfd9008f_bfd900EmPv
// family 0x0bff780 _ZN3per9at_bff7808C_bff7808f_bff780Ev
