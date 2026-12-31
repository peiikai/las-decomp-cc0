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
namespace at_e940a0 {
struct C_e940a0_5;
struct C_e940a0;
struct C_e940a0_1;
struct C_e940a0_2;
struct C_e940a0_3;
struct C_e940a0_4;
struct C_e940a0_5 {
    void sub_0e942a0(unsigned);
};
struct C_e940a0 {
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
    void f_e940a0();
    char _8[0xe8];
    C_e940a0_5 mf0;
    char _f1[0x80c7];
    unsigned char m81b8;
    unsigned char m81b9;
};
struct C_e940a0_1 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_e940a0_2 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_e940a0_3 {
    void sub_0ecc6e0();
};
struct C_e940a0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_e940a0_3 data_1c971c0;
extern C_e940a0_4 data_1cab1d8;
void C_e940a0::f_e940a0() {
    Owner* x20_1;
    Owner* x20_2;
    C_e940a0_1 fr10;
    C_e940a0_2 fr0;
    if (m81b9 == 0) {
        mf0.sub_0e942a0(1);
        if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            {
            auto c11_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab1d8);
            };
            Guard<decltype(c11_)> c11{c11_, true};
            data_1c971c0.sub_0ecc6e0();
            c11.on = false;
            }
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        fr10.sub_0ed9c00(&data_1c971c0, 28);
        x20_1 = fr10.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (m81b8 != 0) {
            if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
                {
                auto c12_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab1d8);
                };
                Guard<decltype(c12_)> c12{c12_, true};
                data_1c971c0.sub_0ecc6e0();
                c12.on = false;
                }
                sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
                __cxa_guard_release(&data_1cab1d8);
            }
            fr0.sub_0ed9c00(&data_1c971c0, 27);
            x20_2 = fr0.m8;
            if (x20_2) {
                x20_2->__release_shared();
            }
        }
    } else {
        mf0.sub_0e942a0(14);
    }
    v13();
}
}

namespace at_e94420 {
struct C_e94420_0;
struct C_e94420_1;
struct C_e94420_2;
struct C_e94420_0 {
    char _0[0x151];
    unsigned char m151;
    char _152[0x6];
};
struct C_e94420_1 {
    char _0[0x151];
    unsigned char m151;
    char _152[0x6];
};
struct C_e94420_2 {
    char _0[0xd38];
    unsigned md38;
    char _d3c[0x743c];
    unsigned char m8178;
};
void sub_0e94a20(void*);
void sub_0e94a80(void*);
void sub_0f3bd40(void*);
void sub_0f3bdb0(void*);
void f_e94420(C_e94420_2* x0, unsigned p1) {
    unsigned long x8_2 = x0->m8178;
    if ((unsigned)x8_2 != 1) {
        if ((unsigned)x8_2 == 0 && !((unsigned long)p1 >> 0 & 1)) {
            sub_0e94a20(x0);
            unsigned t2 = x0->md38;
            unsigned x20_1 = t2 - 1;
            if ((int)(t2 - 1) >= 0) {
                C_e94420_0* x19_2 = (C_e94420_0*)((unsigned long)((char*)x0 + (long)(int)x20_1 * 344) + 3392);
                do {
                    if (x19_2->m151 != 0) {
                        sub_0f3bdb0(x19_2);
                    }
                    x20_1 = x20_1 - 1;
                    x19_2 = x19_2 - 1;
                } while (!(x20_1 >> 31 & 1));
            }
        }
    } else {
        if ((unsigned long)p1 >> 0 & 1) {
            sub_0e94a80(x0);
            unsigned t3 = x0->md38;
            unsigned x20_2 = t3 - 1;
            if ((int)(t3 - 1) >= 0) {
                C_e94420_1* x19_3 = (C_e94420_1*)((unsigned long)((char*)x0 + (long)(int)x20_2 * 344) + 3392);
                do {
                    if (x19_3->m151 != 0) {
                        sub_0f3bd40(x19_3);
                    }
                    x20_2 = x20_2 - 1;
                    x19_3 = x19_3 - 1;
                } while (!(x20_2 >> 31 & 1));
            }
        }
    }
}
}

namespace at_e94a20 {
struct C_e94a20;
struct C_e94a20_1;
struct C_e94a20_2;
struct C_e94a20 {
    void f_e94a20();
    char _0[0x538];
    C_e94a20_1* m538;
    char _540[0x28];
    C_e94a20_2* m568;
};
struct C_e94a20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v25(unsigned, float);
};
struct C_e94a20_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e94a20::f_e94a20() {
    m568->v4(0);
    m538->v4(1);
    m538->v25(0, 1.0f);
}
}

namespace at_e94a80 {
struct C_e94a80;
struct C_e94a80_1;
struct C_e94a80_2;
struct C_e94a80 {
    void f_e94a80();
    char _0[0x538];
    C_e94a80_1* m538;
    char _540[0x28];
    C_e94a80_2* m568;
};
struct C_e94a80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v25(unsigned, float);
};
struct C_e94a80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e94a80::f_e94a80() {
    m568->v4(0);
    m538->v4(1);
    m538->v25(0, -1.0f);
}
}

namespace at_e977c0 {
struct C_e977c0_1;
struct C_e977c0;
struct C_e977c0_1 {
    void sub_0e942a0(unsigned);
};
struct C_e977c0 {
    void f_e977c0();
    char _0[0xf0];
    C_e977c0_1 mf0;
    char _f1[0x3c2f];
    void* m3d20;
    char _3d28[0x4438];
    unsigned char m8160;
};
void C_e977c0::f_e977c0() {
    if (m3d20) {
        m8160 = 0;
        mf0.sub_0e942a0(4);
        return;
    }
}
}

namespace at_e99190 {
struct C_e99190_1;
struct C_e99190;
struct C_e99190_1 {
    void sub_0e942a0(unsigned);
};
struct C_e99190 {
    void f_e99190();
    char _0[0xf0];
    C_e99190_1 mf0;
    char _f1[0x3c2f];
    void* m3d20;
    char _3d28[0x4438];
    unsigned char m8160;
};
void C_e99190::f_e99190() {
    if (m3d20) {
        m8160 = 0;
        mf0.sub_0e942a0(8);
        return;
    }
}
}

namespace at_e991b0 {
struct C_e991b0_1;
struct C_e991b0;
struct C_e991b0_1 {
    void sub_0f481c0(unsigned);
};
struct C_e991b0 {
    void sub_0e977e0();
    void f_e991b0();
    char _0[0x72b8];
    C_e991b0_1 m72b8;
};
void C_e991b0::f_e991b0() {
    sub_0e977e0();
    m72b8.sub_0f481c0(1);
}
}

namespace at_e9a520 {
struct C_e9a520_6;
struct C_e9a520;
struct C_e9a520_1;
struct C_e9a520_2;
struct C_e9a520_3;
struct C_e9a520_4;
struct C_e9a520_5;
struct C_e9a520_6 {
    void sub_0e942a0(unsigned);
};
struct C_e9a520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e9a520_5* v9();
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
    virtual unsigned v20();
    void f_e9a520();
    char _8[0xe8];
    C_e9a520_6 mf0;
    char _f1[0x3c3f];
    C_e9a520_1* m3d30;
    Owner* m3d38;
    char _3d40[0x4479];
    unsigned char m81b9;
};
struct C_e9a520_1 {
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
    virtual unsigned v22();
};
struct C_e9a520_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e9a520_3 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_e9a520_4 {
    unsigned char m0;
};
struct C_e9a520_5 {
    char _0[0x18];
    C_e9a520_2* m18;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_e9a520_3 data_1c971c0;
extern C_e9a520_4 data_1cab1d8;
void C_e9a520::f_e9a520() {
    C_e9a520_1* x0_2;
    Owner* x20_1;
    C_e9a520_2* x8_15;
    if (!(v20() >> 0 & 1)) {
        return;
    }
    x0_2 = m3d30;
    if (!x0_2 || x0_2->v22() >> 0 & 1) {
        if (m81b9 == 0) {
            if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
                auto cw_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab1d8);
                };
                Guard<decltype(cw_)> cw{cw_, false};
                cw.on = true;
                data_1c971c0.sub_0ecc6e0();
                cw.on = false;
                sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
                __cxa_guard_release(&data_1cab1d8);
            }
            data_1c971c0.sub_0eda1b0(26);
            m3d30 = nullptr;
            x20_1 = m3d38;
            m3d38 = nullptr;
            if (x20_1) {
                x20_1->__release_shared();
            }
        } else {
            x8_15 = v9()->m18;
            x8_15->m58 = x8_15->m58 & 254;
        }
        mf0.sub_0e942a0(0);
        return;
    }
}
}

namespace at_e9b110 {
struct C_e9b110_2;
struct C_e9b110;
struct C_e9b110_1;
struct C_e9b110_2 {
    void sub_0e942a0(unsigned);
};
struct C_e9b110 {
    void f_e9b110();
    char _0[0xf0];
    C_e9b110_2 mf0;
    char _f1[0x4a7];
    C_e9b110_1* m598;
    char _5a0[0x7bda];
    unsigned char m817a;
};
struct C_e9b110_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e9b110::f_e9b110() {
    C_e9b110_1* x0_1 = m598;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535) || m817a != 0) {
        return;
    }
    mf0.sub_0e942a0(12);
}
}

namespace at_e9c720 {
struct C_e9c720_1;
struct C_e9c720;
struct C_e9c720_1 {
    void sub_0e942a0(unsigned);
};
struct C_e9c720 {
    void f_e9c720();
    char _0[0xf0];
    C_e9c720_1 mf0;
    char _f1[0x8089];
    unsigned char m817a;
};
void C_e9c720::f_e9c720() {
    if (m817a != 0) {
        return;
    }
    mf0.sub_0e942a0(12);
}
}

namespace at_e9c740 {
struct C_e9c740;
struct C_e9c740_1;
struct C_e9c740_2;
struct C_e9c740_3;
struct C_e9c740_4;
struct C_e9c740 {
    void f_e9c740();
    char _0[0xe0];
    unsigned char me0;
    char _e1[0x49f];
    C_e9c740_4* m580;
};
struct C_e9c740_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_e9c740_2 {
    void sub_009d3b0();
};
struct C_e9c740_3 {
    unsigned char m0;
};
struct C_e9c740_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual float v24(float);
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16cd3cf;
extern char data_1b50000;
extern C_e9c740_2 data_1ca1d70;
extern C_e9c740_3 data_1cab240;
void C_e9c740::f_e9c740() {
    C_e9c740_1 fr0;
    me0 = 0;
    m580->v4(1);
    m580->v24(1.0f);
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
    fr0.m0 = &data_16cd3cf;
    fr0.m8 = 20;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
}
}

namespace at_e9c830 {
struct C_e9c830_2;
struct C_e9c830;
struct C_e9c830_1;
struct C_e9c830_2 {
    void sub_0e942a0(unsigned);
};
struct C_e9c830 {
    void f_e9c830();
    char _0[0xe0];
    unsigned char me0;
    char _e1[0xf];
    C_e9c830_2 mf0;
    char _f1[0x48f];
    C_e9c830_1* m580;
};
struct C_e9c830_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e9c830::f_e9c830() {
    C_e9c830_1* x0_1 = m580;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    me0 = 1;
    mf0.sub_0e942a0(2);
}
}

namespace at_e9db60 {
struct C_e9db60;
struct C_e9db60_1;
struct C_e9db60_2;
struct C_e9db60_3;
struct C_e9db60_4;
struct C_e9db60_5;
struct C_e9db60_6;
struct C_e9db60_7;
struct C_e9db60_8;
struct C_e9db60_9;
struct C_e9db60_10;
struct C_e9db60_11;
struct C_e9db60_12;
struct C_e9db60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e9db60_9* v9();
    void f_e9db60();
    char _8[0x5c0];
    C_e9db60_1* m5c8;
    char _5d0[0x10];
    C_e9db60_1* m5e0;
    char _5e8[0x10];
    C_e9db60_1* m5f8;
    C_e9db60_2* m600;
    C_e9db60_2* m608;
    char _610[0x8];
    C_e9db60_5* m618;
    C_e9db60_5* m620;
    char _628[0x3708];
    C_e9db60_10* m3d30;
};
struct C_e9db60_1 {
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
    virtual float v25(unsigned, float);
};
struct C_e9db60_2 {
    C_e9db60_3* m0;
    char _8[0x8];
};
struct C_e9db60_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e9db60_11* v9();
};
struct C_e9db60_4 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e9db60_5 {
    C_e9db60_6* m0;
    char _8[0x8];
};
struct C_e9db60_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e9db60_12* v9();
};
struct C_e9db60_7 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e9db60_8 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e9db60_9 {
    char _0[0x18];
    C_e9db60_8* m18;
};
struct C_e9db60_10 {
    char _0[0xa1b9];
    unsigned char ma1b9;
};
struct C_e9db60_11 {
    char _0[0x18];
    C_e9db60_4* m18;
};
struct C_e9db60_12 {
    char _0[0x18];
    C_e9db60_7* m18;
};
void C_e9db60::f_e9db60() {
    C_e9db60_1* x0_10;
    if (m3d30) {
        C_e9db60_2* x20_1 = m600;
        C_e9db60_2* x21_1 = m608;
        if (x20_1 != x21_1) {
            do {
                C_e9db60_3* x0_1 = x20_1->m0;
                x20_1 = x20_1 + 1;
                C_e9db60_4* x8_4 = x0_1->v9()->m18;
                x8_4->m58 = x8_4->m58 | 1;
            } while (x21_1 != x20_1);
        }
        C_e9db60_5* x20_2 = m618;
        C_e9db60_5* x21_2 = m620;
        if (x20_2 != x21_2) {
            do {
                C_e9db60_6* x0_3 = x20_2->m0;
                x20_2 = x20_2 + 1;
                C_e9db60_7* x8_7 = x0_3->v9()->m18;
                x8_7->m58 = x8_7->m58 | 1;
            } while (x21_2 != x20_2);
        }
        unsigned x20_3 = m3d30->ma1b9;
        C_e9db60_8* x8_11 = v9()->m18;
        unsigned x9_6 = x8_11->m58;
        if (x20_3 != 3) {
            x8_11->m58 = x9_6 | 1;
            C_e9db60_1* x0_7 = m5c8;
            float s8_1 = -1.0f;
            (*(void (***)(void*, unsigned, float))x0_7)[25]((void*)x0_7, 0, s8_1);
            C_e9db60_1* x0_8 = m5f8;
            (*(void (***)(void*, unsigned, float))x0_8)[25]((void*)x0_8, 0, s8_1);
            C_e9db60_1* x0_9 = m5e0;
            x0_9->v25(0, s8_1);
            if (x20_3 == 0) {
                x0_10 = m5c8;
                (*(void (***)(void*, unsigned, float))x0_10)[25]((void*)x0_10, 0, 1.0f);
                return;
            }
            if (x20_3 == 2) {
                x0_10 = m5f8;
                (*(void (***)(void*, unsigned, float))x0_10)[25]((void*)x0_10, 0, 1.0f);
                return;
            }
            if (x20_3 == 1) {
                x0_10 = m5e0;
                (*(void (***)(void*, unsigned, float))x0_10)[25]((void*)x0_10, 0, 1.0f);
                return;
            }
            return;
        }
        x8_11->m58 = x9_6 & 254;
        return;
    }
}
}

namespace at_e9dce0 {
struct C_e9dce0;
struct C_e9dce0_1;
struct C_e9dce0_2;
struct C_e9dce0 {
    void f_e9dce0();
    char _0[0x598];
    C_e9dce0_1* m598;
    char _5a0[0x10];
    C_e9dce0_2* m5b0;
};
struct C_e9dce0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e9dce0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_e9dce0::f_e9dce0() {
    m598->v4(0);
    m5b0->v4(1);
    m5b0->v24(1.0f);
}
}

namespace at_e9dd40 {
struct C_e9dd40;
struct C_e9dd40_1;
struct C_e9dd40_2;
struct C_e9dd40 {
    void f_e9dd40();
    char _0[0x598];
    C_e9dd40_1* m598;
    char _5a0[0x10];
    C_e9dd40_2* m5b0;
};
struct C_e9dd40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_e9dd40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e9dd40::f_e9dd40() {
    m5b0->v4(0);
    m598->v4(1);
    m598->v24(1.0f);
}
}

namespace at_e9f030 {
struct C_e9f030;
struct C_e9f030_1;
struct C_e9f030_2;
struct C_e9f030 {
    void f_e9f030();
    char _0[0x538];
    C_e9f030_1* m538;
    char _540[0x28];
    C_e9f030_2* m568;
};
struct C_e9f030_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e9f030_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v25(unsigned, float);
};
void C_e9f030::f_e9f030() {
    m538->v4(0);
    m568->v4(1);
    m568->v25(0, -1.0f);
}
}

namespace at_e9f090 {
struct C_e9f090;
struct C_e9f090_1;
struct C_e9f090_2;
struct C_e9f090 {
    void f_e9f090();
    char _0[0x538];
    C_e9f090_1* m538;
    char _540[0x28];
    C_e9f090_2* m568;
};
struct C_e9f090_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e9f090_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v25(unsigned, float);
};
void C_e9f090::f_e9f090() {
    m538->v4(0);
    m568->v4(1);
    m568->v25(0, 1.0f);
}
}

namespace at_e9f3c0 {
struct C_e9f3c0;
struct C_e9f3c0_1;
struct C_e9f3c0 {
    void f_e9f3c0();
    char _0[0x8];
    C_e9f3c0_1* m8;
};
struct C_e9f3c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_e9f3c0::f_e9f3c0() {
    C_e9f3c0* x21_1 = this + 30;
    do {
        C_e9f3c0_1* x20_1 = x21_1[-1].m8;
        x21_1 = x21_1 - 1;
        if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            if (x21_1 == this) {
                break;
            }
            continue;
        }
        x20_1->v2();
        ((Owner*)x20_1)->__release_weak();
        if (x21_1 == this) {
            break;
        }
    } while (1);
}
}

namespace at_e9f440 {
struct C_e9f440;
struct C_e9f440_1;
struct C_e9f440 {
    void f_e9f440();
    char _0[0x8];
    C_e9f440_1* m8;
    char _10[0x8];
};
struct C_e9f440_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_e9f440::f_e9f440() {
    C_e9f440* x21_1 = this + 32;
    do {
        C_e9f440_1* x20_1 = x21_1[-1].m8;
        x21_1 = x21_1 - 1;
        if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            if (x21_1 == this) {
                break;
            }
            continue;
        }
        x20_1->v2();
        ((Owner*)x20_1)->__release_weak();
        if (x21_1 == this) {
            break;
        }
    } while (1);
}
}

namespace at_e9f9c0 {
struct C_e9f9c0;
struct C_e9f9c0_1;
struct C_e9f9c0_2;
struct C_e9f9c0 {
    void f_e9f9c0();
    char _0[0x538];
    C_e9f9c0_1* m538;
    char _540[0x28];
    C_e9f9c0_2* m568;
};
struct C_e9f9c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
struct C_e9f9c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e9f9c0::f_e9f9c0() {
    m568->v4(0);
    m538->v4(1);
    m538->v28();
}
}

}
// family 0x0e940a0 _ZN3per9at_e940a08C_e940a08f_e940a0Ev
// family 0x0e94420 _ZN3per9at_e944208f_e94420EPNS0_10C_e94420_2Ej
// family 0x0e94a20 _ZN3per9at_e94a208C_e94a208f_e94a20Ev
// family 0x0e94a80 _ZN3per9at_e94a808C_e94a808f_e94a80Ev
// family 0x0e977c0 _ZN3per9at_e977c08C_e977c08f_e977c0Ev
// family 0x0e99190 _ZN3per9at_e991908C_e991908f_e99190Ev
// family 0x0e991b0 _ZN3per9at_e991b08C_e991b08f_e991b0Ev
// family 0x0e9a520 _ZN3per9at_e9a5208C_e9a5208f_e9a520Ev
// family 0x0e9b110 _ZN3per9at_e9b1108C_e9b1108f_e9b110Ev
// family 0x0e9c720 _ZN3per9at_e9c7208C_e9c7208f_e9c720Ev
// family 0x0e9c740 _ZN3per9at_e9c7408C_e9c7408f_e9c740Ev
// family 0x0e9c830 _ZN3per9at_e9c8308C_e9c8308f_e9c830Ev
// family 0x0e9db60 _ZN3per9at_e9db608C_e9db608f_e9db60Ev
// family 0x0e9dce0 _ZN3per9at_e9dce08C_e9dce08f_e9dce0Ev
// family 0x0e9dd40 _ZN3per9at_e9dd408C_e9dd408f_e9dd40Ev
// family 0x0e9f030 _ZN3per9at_e9f0308C_e9f0308f_e9f030Ev
// family 0x0e9f090 _ZN3per9at_e9f0908C_e9f0908f_e9f090Ev
// family 0x0e9f3c0 _ZN3per9at_e9f3c08C_e9f3c08f_e9f3c0Ev
// family 0x0e9f440 _ZN3per9at_e9f4408C_e9f4408f_e9f440Ev
// family 0x0e9f9c0 _ZN3per9at_e9f9c08C_e9f9c08f_e9f9c0Ev
