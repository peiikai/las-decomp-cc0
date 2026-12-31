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
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Allocate(unsigned long, unsigned long) noexcept; void Finalize() noexcept; void Free(void*) noexcept; void Initialize(void*, unsigned long) noexcept; void* Allocate(unsigned long) noexcept; };
}}
namespace nn { namespace util {
IMPORT void ConvertCharacterUtf8ToUtf32(unsigned int*, char const*) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_10d0520 {
struct C_10d0520_0;
struct C_10d0520_1;
struct C_10d0520_0 {
    void* m0;
};
struct C_10d0520_1 {
    void* m0;
};
extern C_10d0520_0 data_1ccf6e8;
extern C_10d0520_1 data_1ccf6f0;
void f_10d0520() noexcept {
    void* x0_1 = data_1ccf6e8.m0;
    data_1ccf6e8.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1ccf6f0.m0)((unsigned long)x0_1);
    }
}
}

namespace at_10d0560 {
struct C_10d0560_5;
struct C_10d0560_3;
struct C_10d0560_4;
struct C_10d0560;
struct C_10d0560_1;
struct C_10d0560_2;
struct C_10d0560_5 {
};
struct C_10d0560_3 {
};
struct C_10d0560_4 {
};
struct C_10d0560 {
    void f_10d0560(void* x1, C_10d0560_1* x2);
    char _0[0x48];
    void* m48;
    C_10d0560_3 m50;
    char _51[0x8f];
    void* me0;
    C_10d0560_4 me8;
    char _e9[0xef];
    C_10d0560_5 m1d8;
};
struct C_10d0560_1 {
    unsigned m0;
    unsigned m4;
};
struct C_10d0560_2 {
    unsigned long m0;
};
void sub_0fb9660(unsigned);
void sub_0fba110(unsigned long, void*);
void* lib__ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE(void*, unsigned long, unsigned long, unsigned, unsigned, void*) noexcept __asm__("_ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE");
unsigned long lib__ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib(unsigned long, unsigned, unsigned, unsigned) noexcept __asm__("_ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib");
extern C_10d0560_2 data_1cc6db8;
void C_10d0560::f_10d0560(void* x1, C_10d0560_1* x2) {
    unsigned long x0_15;
    std::__1::mutex* x19_2;
    unsigned long x20_3;
    unsigned long x21_2;
    void* x21_4;
    unsigned long x22_1;
    ((nn::mem::StandardAllocator*)this)->nn::mem::StandardAllocator::Initialize(x1, 6291456);
    x22_1 = (unsigned long)lib__ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib(80, x2->m0, 4, 0) & 0xffffffff;
    m48 = lib__ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE(((nn::mem::StandardAllocator*)this)->nn::mem::StandardAllocator::Allocate(x22_1), x22_1, 80, 0, 4, &m50);
    x21_2 = (unsigned long)lib__ZN2nn4lmem23GetRequiredUnitHeapSizeEmiib(72, x2->m4, 4, 0) & 0xffffffff;
    me0 = lib__ZN2nn4lmem14CreateUnitHeapEPvmmiiPNS0_6detail8HeapHeadE(((nn::mem::StandardAllocator*)this)->nn::mem::StandardAllocator::Allocate(x21_2), x21_2, 72, 0, 4, &me8);
    x20_3 = data_1cc6db8.m0;
    if (x20_3 == 0) {
        x0_15 = (unsigned long)::operator new(1208);
        x20_3 = x0_15;
        {
        auto c11_ = [&]() INLINE {
            ::operator delete((void*)x20_3);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_0fb9660((unsigned)x0_15);
        c11.on = false;
        }
        data_1cc6db8.m0 = x20_3;
    }
    x21_4 = &m1d8;
    x19_2 = (std::__1::mutex*)(x20_3 + 1136);
    x19_2->lock();
    {
    auto c10_ = [&]() INLINE {
        x19_2->unlock();
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_0fba110(x20_3, x21_4);
    c10.on = false;
    }
    x19_2->unlock();
}
}

namespace at_10d2be0 {
struct C_10d2be0_0 {
    C_10d2be0_0() {}
    C_10d2be0_0(const C_10d2be0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e1e3a;
C_10d2be0_0 f_10d2be0() {
    C_10d2be0_0 result;
    result.m0 = &data_16e1e3a;
    result.m8 = 5;
    return result;
}
}

namespace at_10d2c00 {
struct C_10d2c00;
struct C_10d2c00_1;
struct C_10d2c00 {
    void f_10d2c00();
    char _0[0x8];
    Owner* m8;
    void* m10;
    Owner* m18;
    char _20[0x8];
    Owner* m28;
    C_10d2c00_1* m30;
    C_10d2c00_1* m38;
};
struct C_10d2c00_1 {
    char _0[0x8];
    Owner* m8;
};
void C_10d2c00::f_10d2c00() {
    C_10d2c00_1* x21_1 = m30;
    C_10d2c00_1* x22_1 = m38;
    if (x21_1 != x22_1) {
        do {
            Owner* x20_1 = x21_1->m8;
            if (x20_1) {
                x20_1->__add_shared();
                x20_1->__release_shared();
            }
            x21_1 = x21_1 + 1;
        } while (x21_1 != x22_1);
        x21_1 = m30;
        C_10d2c00_1* x8_5 = m38;
        if (x8_5 != x21_1) {
            Owner* x20_2 = x8_5[-1].m8;
            C_10d2c00_1* x22_2 = x8_5 - 1;
            do {
                if (x20_2) {
                    x20_2->__release_shared();
                }
                if (x22_2 == x21_1) {
                    break;
                }
                x20_2 = x22_2[-1].m8;
                x22_2 = x22_2 - 1;
            } while (1);
        }
    }
    Owner* x20_3 = m18;
    m38 = x21_1;
    m10 = nullptr;
    m18 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    C_10d2c00_1* x21_2 = m30;
    if (x21_2) {
        C_10d2c00_1* x8_11 = m38;
        if (x8_11 != x21_2) {
            Owner* x20_5 = x8_11[-1].m8;
            C_10d2c00_1* x22_3 = x8_11 - 1;
            do {
                if (x20_5) {
                    x20_5->__release_shared();
                }
                if (x22_3 == x21_2) {
                    break;
                }
                x20_5 = x22_3[-1].m8;
                x22_3 = x22_3 - 1;
            } while (1);
        }
        C_10d2c00_1* x0_5 = m30;
        m38 = x21_2;
        ::operator delete(x0_5);
    }
    Owner* x0_6 = m28;
    if (x0_6) {
        x0_6->__release_weak();
    }
    Owner* x20_4 = m18;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x0_7 = m8;
    if (!x0_7) {
        return;
    }
    x0_7->__release_weak();
}
}

namespace at_10d4c00 {
struct C_10d4c00_0;
struct C_10d4c00_1;
struct C_10d4c00_0 {
    void sub_10d6460();
};
struct C_10d4c00_1 {
    C_10d4c00_0* m0;
    Owner* m8;
};
void f_10d4c00(C_10d4c00_1* x0, C_10d4c00_1* x1) {
    C_10d4c00_0* x0_3;
    Owner* x19_1;
    C_10d4c00_1* x21_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((void*)x0 != (void*)x1) {
        x21_1 = x0;
        do {
            x0_3 = x21_1->m0;
            x19_1 = x21_1->m8;
            if (x19_1) {
                x19_1->__add_shared();
            }
            cw.on = true;
            x0_3->sub_10d6460();
            cw.on = false;
            if (x19_1) {
                x19_1->__release_shared();
            }
            x21_1 = x21_1 + 1;
        } while ((void*)x21_1 != (void*)x1);
    }
}
}

namespace at_10d6460 {
struct C_10d6460;
struct C_10d6460_1;
struct C_10d6460_2;
struct C_10d6460_3;
struct C_10d6460_4;
struct C_10d6460_5;
struct C_10d6460_6;
struct C_10d6460 {
    void f_10d6460();
    char _0[0x10];
    C_10d6460_5* m10;
    C_10d6460_3* m18;
    void* m20;
};
struct C_10d6460_1 {
    void sub_10d18c0();
};
struct C_10d6460_2 {
    char _0[0x8];
    C_10d6460_6* m8;
};
struct C_10d6460_3 {
    C_10d6460_2* m0;
    C_10d6460_3* m8;
    C_10d6460_1* m10;
    C_10d6460_4* m18;
};
struct C_10d6460_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_10d6460_5 {
    char _0[0x8];
    C_10d6460_6* m8;
};
struct C_10d6460_6 {
    C_10d6460_2* m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_10d6460::f_10d6460() {
    C_10d6460_1* x0_7;
    C_10d6460_2* x10_1;
    C_10d6460_3* x19_2;
    C_10d6460_3* x20_1p;
    C_10d6460_4* x20_2;
    C_10d6460_4* x20_3;
    void* x21_1;
    C_10d6460_3* x22_1;
    C_10d6460_3* x22_1p;
    C_10d6460_3* x22_2;
    C_10d6460_5* x8_2;
    C_10d6460_6* x8_3;
    C_10d6460_4* x8_4;
    C_10d6460_6* x9_1;
    C_10d6460_2* x9_2;
    x22_1p = m18;
    x22_1 = x22_1p;
    x21_1 = &m10;
    auto cw_ = [&]() INLINE {
        if (x20_3) {
            ((Owner*)x20_3)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((void*)x21_1 != (void*)x22_1p) {
        do {
            x0_7 = x22_1->m10;
            x20_3 = x22_1->m18;
            if (x20_3) {
                ((Owner*)x20_3)->__add_shared();
            }
            cw.on = true;
            x0_7->sub_10d18c0();
            cw.on = false;
            if (x20_3) {
                ((Owner*)x20_3)->__release_shared();
            }
            x22_1 = x22_1->m8;
        } while ((void*)x21_1 != (void*)x22_1);
    }
    if (m20) {
        x8_2 = m10;
        x20_1p = m18;
        x9_1 = x8_2->m8;
        x10_1 = x20_1p->m0;
        x10_1->m8 = x9_1;
        x9_2 = x20_1p->m0;
        x8_3 = x8_2->m8;
        x8_3->m0 = x9_2;
        m20 = nullptr;
        if ((void*)x20_1p != (void*)x21_1) {
            x19_2 = x20_1p->m8;
            x8_4 = x20_1p->m18;
            if (x8_4 && !__atomic_fetch_sub((unsigned long*)((char*)x8_4 + 8), 1, __ATOMIC_ACQ_REL)) {
                x8_4->v2();
                x21_1 = x21_1;
                ((Owner*)x8_4)->__release_weak();
            }
            ::operator delete(x20_1p);
            if ((void*)x19_2 != (void*)x21_1) {
                do {
                    x22_2 = x19_2->m8;
                    x20_2 = x19_2->m18;
                    if (x20_2) {
                        ((Owner*)x20_2)->__release_shared();
                    }
                    ::operator delete(x19_2);
                    x19_2 = x22_2;
                } while ((void*)x22_2 != (void*)x21_1);
            }
        }
    }
}
}

namespace at_10d7ba0 {
struct C_10d7ba0_3;
struct C_10d7ba0;
struct C_10d7ba0_1;
struct C_10d7ba0_2;
struct C_10d7ba0_3 {
    void sub_1150b00(void*, void*);
};
struct C_10d7ba0 {
    void f_10d7ba0(void* x1, void* x2, void* x3);
    char _0[0x80];
    C_10d7ba0_3 m80;
};
struct C_10d7ba0_1 {
    void* m0;
};
struct C_10d7ba0_2 {
    unsigned char m0;
    char _1[0xff];
    unsigned long m100;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
C_10d7ba0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void C_10d7ba0::f_10d7ba0(void* x1, void* x2, void* x3) {
    C_10d7ba0_1* x0_5;
    C_10d7ba0_2* x22_2;
    unsigned long x2_2;
    C_10d7ba0_2 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 264);
    x2_2 = (unsigned long)((!x1 ? 0 : x2));
    if (x2_2 >= 256) {
        x0_5 = lib___cxa_allocate_exception(16);
        {
        auto c3_ = [&]() INLINE {
            lib___cxa_free_exception(x0_5);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e564e);
        c3.on = false;
        }
        x0_5->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_5, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    }
    x22_2 = &fr8;
    fr8.m100 = x2_2;
    if (x2_2 != 0) {
        (unsigned long)__builtin_memcpy(&fr8, x1, x2_2);
        x22_2 = (C_10d7ba0_2*)((char*)x22_2 + fr8.m100);
    }
    x22_2->m0 = 0;
    m80.sub_1150b00(&fr8, x3);
}
}

namespace at_10d7c90 {
struct C_10d7c90_0;
struct C_10d7c90_1;
struct C_10d7c90_2;
struct C_10d7c90_0 {
    void sub_10d7fa0();
};
struct C_10d7c90_1 {
    void sub_10db7f0();
};
struct C_10d7c90_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_10db210();
extern char data_1b50000;
extern C_10d7c90_1 data_1cad7b0;
extern nn::mem::StandardAllocator data_1cadde0;
extern C_10d7c90_2 data_1cadf78;
void f_10d7c90(C_10d7c90_0* x0) {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cadf78);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0) {
        x0->sub_10d7fa0();
        if (!((unsigned long)__atomic_load_n(&data_1cadf78.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadf78) != 0) {
            cw.on = true;
            data_1cad7b0.sub_10db7f0();
            cw.on = false;
            sub_00001c0((void*)sub_10db210, &data_1cad7b0, &data_1b50000);
            __cxa_guard_release(&data_1cadf78);
        }
        data_1cadde0.Free(x0);
        return;
    }
}
}

namespace at_10d7da0 {
struct C_10d7da0_0;
struct C_10d7da0_1;
struct C_10d7da0_2;
struct C_10d7da0_0 {
    void* sub_1159a70(void*, void*, unsigned long, void*, void*, void*);
};
struct C_10d7da0_1 {
    char _0[0x10];
    void* m10;
    unsigned long m18;
    char _20[0x8];
};
struct TC_10d7da0_2 {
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
    virtual void v28(void*, void*, void*, void*);
};
struct C_10d7da0_2 {
    void sub_116fa70(void*, void*, void*, void*, void*, void*);
    void* m0;
    char _8[0x158];
    void* m160;
    char _168[0x18];
    void* m180;
    char _188[0x8];
    unsigned short m190;
    unsigned char m192;
};
C_10d7da0_2* sub_1156cb0(unsigned, unsigned);
extern char data_1701fc2;
extern char data_1c52940;
extern char data_1c52a98;
void* f_10d7da0(void* x0, void* x1, void* x2, unsigned long p3, void* x4, void* x5, void* x6) {
    C_10d7da0_0* undef;
    unsigned long x8_8;
    if ((unsigned)p3 != 829716596) {
        return undef->sub_1159a70(x1, x2, p3, x4, x5, x6);
    }
    C_10d7da0_2* x0_2 = sub_1156cb0(416, 16);
    C_10d7da0_1 fr8;
    if (x0_2) {
        x0_2->sub_116fa70(x1, x2, &fr8, x4, x5, x6);
        x0_2->m0 = &data_1c52940;
        x0_2->m160 = &data_1c52a98;
        x0_2->m180 = &x0_2->m160;
        x0_2->m190 = 0;
        x0_2->m192 = 1;
        x8_8 = fr8.m18 << 1;
    } else {
        x8_8 = 0;
    }
    fr8.m18 = x8_8;
    fr8.m10 = &data_1701fc2;
    ((TC_10d7da0_2*)x0_2)->v28(x1, x2, x6, &fr8);
    return x0_2;
}
}

namespace at_10d7ed0 {
struct C_10d7ed0;
struct C_10d7ed0_1;
struct C_10d7ed0 {
    void* sub_1159bd0(void*);
    void* f_10d7ed0(void* x1, void* x2, void* x3, void* x4, void* x5);
    char _0[0x40];
    void* m40;
};
struct C_10d7ed0_1 {
    void sub_1156d50();
    void sub_1157e40(void*, void*, void*, void*, void*, void*);
    void* m0;
    char _8[0x58];
    void* m60;
    void* m68;
    unsigned short m70;
};
C_10d7ed0_1* sub_1156cd0(unsigned);
extern char data_1c520c8;
void* C_10d7ed0::f_10d7ed0(void* x1, void* x2, void* x3, void* x4, void* x5) {
    void* x24_1 = sub_1159bd0(x3);
    C_10d7ed0_1* x0_3 = sub_1156cd0(120);
    if (x0_3) {
        x0_3->sub_1156d50();
        x0_3->m0 = &data_1c520c8;
        x0_3->m60 = nullptr;
        x0_3->m68 = nullptr;
        x0_3->m70 = 257;
    }
    x0_3->sub_1157e40(x1, x2, x24_1, m40, x5, x4);
    return x0_3;
}
}

namespace at_10d8180 {
struct C_10d8180_0;
struct C_10d8180_1;
struct C_10d8180_0 {
    unsigned char m0;
};
struct C_10d8180_1 {
    void* m0;
};
extern C_10d8180_0 data_1ccf6f8;
extern C_10d8180_1 data_1ccf700;
void f_10d8180() {
    if ((unsigned long)__atomic_load_n(&data_1ccf6f8.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1ccf6f8) == 0) {
        return;
    }
    data_1ccf700.m0 = nullptr;
    __cxa_guard_release(&data_1ccf6f8);
}
}

namespace at_10d8850 {
void sub_0ecd6f0();
void sub_0ecd790();
extern char data_1cc3140;
extern char data_1cc3150;
unsigned long f_10d8850(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0ecd6f0();
    if ((void*)x1 == (void*)&data_1cc3140) {
        x0_1 = 1;
    } else {
        sub_0ecd790();
        x0_1 = (void*)x1 == (void*)&data_1cc3150;
    }
    return x0_1;
}
}

namespace at_10da7f0 {
struct C_10da7f0;
struct C_10da7f0_1;
struct C_10da7f0_2;
struct C_10da7f0_3;
struct C_10da7f0 {
    unsigned sub_10da450(void*, void*);
    unsigned f_10da7f0(C_10da7f0_1* x1, C_10da7f0_2* x2, C_10da7f0_3* x3);
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10da7f0_1 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10da7f0_2 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10da7f0_3 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
unsigned C_10da7f0::f_10da7f0(C_10da7f0_1* x1, C_10da7f0_2* x2, C_10da7f0_3* x3) {
    unsigned x0_1 = sub_10da450(x1, x2);
    unsigned x8_1 = x3->m10;
    unsigned x25_1 = x2->m10;
    unsigned x19_1 = x0_1;
    if ((int)x8_1 < (int)x25_1) {
        void* x27_1 = x2->m0;
        Owner* x26_1 = x2->m8;
        x2->m0 = nullptr;
        x2->m8 = nullptr;
        void* x8_2 = x3->m0;
        Owner* x9_1 = x3->m8;
        x3->m0 = nullptr;
        x3->m8 = nullptr;
        x2->m0 = x8_2;
        Owner* x24_1 = x2->m8;
        x2->m8 = x9_1;
        if (x24_1) {
            x24_1->__release_shared();
        }
        unsigned x8_3 = x3->m10;
        x2->m10 = x8_3;
        x3->m0 = x27_1;
        Owner* x24_2 = x3->m8;
        x3->m8 = x26_1;
        if (x24_2) {
            x24_2->__release_shared();
        }
        x3->m10 = x25_1;
        unsigned x8_4 = x2->m10;
        unsigned x24_3 = x1->m10;
        if ((int)x8_4 < (int)x24_3) {
            void* x26_2 = x1->m0;
            Owner* x25_2 = x1->m8;
            x1->m0 = nullptr;
            x1->m8 = nullptr;
            void* x8_5 = x2->m0;
            Owner* x9_2 = x2->m8;
            x2->m0 = nullptr;
            x2->m8 = nullptr;
            x1->m0 = x8_5;
            Owner* x23_2 = x1->m8;
            x1->m8 = x9_2;
            if (x23_2) {
                x23_2->__release_shared();
            }
            unsigned x8_6 = x2->m10;
            x1->m10 = x8_6;
            x2->m0 = x26_2;
            Owner* x23_3 = x2->m8;
            x2->m8 = x25_2;
            if (x23_3) {
                x23_3->__release_shared();
            }
            x2->m10 = x24_3;
            unsigned x8_7 = x1->m10;
            unsigned x23_4 = m10;
            if ((int)x8_7 < (int)x23_4) {
                void* x25_3 = m0;
                Owner* x24_4 = m8;
                m0 = nullptr;
                m8 = nullptr;
                void* x8_8 = x1->m0;
                Owner* x9_3 = x1->m8;
                x1->m0 = nullptr;
                x1->m8 = nullptr;
                m0 = x8_8;
                Owner* x22_2 = m8;
                m8 = x9_3;
                if (x22_2) {
                    x22_2->__release_shared();
                }
                unsigned x8_9 = x1->m10;
                m10 = x8_9;
                x1->m0 = x25_3;
                Owner* x21_2 = x1->m8;
                x1->m8 = x24_4;
                if (x21_2) {
                    x21_2->__release_shared();
                }
                x19_1 = x19_1 + 3;
                x1->m10 = x23_4;
            } else {
                x19_1 = x19_1 + 2;
            }
        } else {
            x19_1 = x19_1 + 1;
        }
    }
    return x19_1;
}
}

namespace at_10daa60 {
struct C_10daa60;
struct C_10daa60_1;
struct C_10daa60_2;
struct C_10daa60_3;
struct C_10daa60_4;
struct C_10daa60 {
    unsigned sub_10da7f0(void*, void*, void*);
    unsigned f_10daa60(C_10daa60_1* x1, C_10daa60_2* x2, C_10daa60_3* x3, C_10daa60_4* x4);
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10daa60_1 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10daa60_2 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10daa60_3 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
struct C_10daa60_4 {
    void* m0;
    Owner* m8;
    unsigned m10;
};
unsigned C_10daa60::f_10daa60(C_10daa60_1* x1, C_10daa60_2* x2, C_10daa60_3* x3, C_10daa60_4* x4) {
    unsigned x0_1 = sub_10da7f0(x1, x2, x3);
    unsigned x8_1 = x4->m10;
    unsigned x26_1 = x3->m10;
    unsigned x19_1 = x0_1;
    if ((int)x8_1 < (int)x26_1) {
        void* x28_1 = x3->m0;
        Owner* x27_1 = x3->m8;
        x3->m0 = nullptr;
        x3->m8 = nullptr;
        void* x8_2 = x4->m0;
        Owner* x9_1 = x4->m8;
        x4->m0 = nullptr;
        x4->m8 = nullptr;
        x3->m0 = x8_2;
        Owner* x25_1 = x3->m8;
        x3->m8 = x9_1;
        if (x25_1) {
            x25_1->__release_shared();
        }
        unsigned x8_3 = x4->m10;
        x3->m10 = x8_3;
        x4->m0 = x28_1;
        Owner* x25_2 = x4->m8;
        x4->m8 = x27_1;
        if (x25_2) {
            x25_2->__release_shared();
        }
        x4->m10 = x26_1;
        unsigned x8_4 = x3->m10;
        unsigned x25_3 = x2->m10;
        if ((int)x8_4 < (int)x25_3) {
            void* x27_2 = x2->m0;
            Owner* x26_2 = x2->m8;
            x2->m0 = nullptr;
            x2->m8 = nullptr;
            void* x8_5 = x3->m0;
            Owner* x9_2 = x3->m8;
            x3->m0 = nullptr;
            x3->m8 = nullptr;
            x2->m0 = x8_5;
            Owner* x24_2 = x2->m8;
            x2->m8 = x9_2;
            if (x24_2) {
                x24_2->__release_shared();
            }
            unsigned x8_6 = x3->m10;
            x2->m10 = x8_6;
            x3->m0 = x27_2;
            Owner* x24_3 = x3->m8;
            x3->m8 = x26_2;
            if (x24_3) {
                x24_3->__release_shared();
            }
            x3->m10 = x25_3;
            unsigned x8_7 = x2->m10;
            unsigned x24_4 = x1->m10;
            if ((int)x8_7 >= (int)x24_4) {
                x19_1 = x19_1 + 2;
            } else {
                void* x26_3 = x1->m0;
                Owner* x25_4 = x1->m8;
                x1->m0 = nullptr;
                x1->m8 = nullptr;
                void* x8_20 = x2->m0;
                Owner* x9_7 = x2->m8;
                x2->m0 = nullptr;
                x2->m8 = nullptr;
                x1->m0 = x8_20;
                Owner* x23_2 = x1->m8;
                x1->m8 = x9_7;
                if (x23_2) {
                    x23_2->__release_shared();
                }
                unsigned x8_21 = x2->m10;
                x1->m10 = x8_21;
                x2->m0 = x26_3;
                Owner* x23_3 = x2->m8;
                x2->m8 = x25_4;
                if (x23_3) {
                    x23_3->__release_shared();
                }
                x2->m10 = x24_4;
                unsigned x8_22 = x1->m10;
                unsigned x23_4 = m10;
                if ((int)x8_22 < (int)x23_4) {
                    void* x25_5 = m0;
                    Owner* x24_5 = m8;
                    m0 = nullptr;
                    m8 = nullptr;
                    void* x8_23 = x1->m0;
                    Owner* x9_8 = x1->m8;
                    x1->m0 = nullptr;
                    x1->m8 = nullptr;
                    m0 = x8_23;
                    Owner* x22_2 = m8;
                    m8 = x9_8;
                    if (x22_2) {
                        x22_2->__release_shared();
                    }
                    unsigned x8_24 = x1->m10;
                    m10 = x8_24;
                    x1->m0 = x25_5;
                    Owner* x21_2 = x1->m8;
                    x1->m8 = x24_5;
                    if (x21_2) {
                        x21_2->__release_shared();
                    }
                    x19_1 = x19_1 + 4;
                    x1->m10 = x23_4;
                } else {
                    x19_1 = x19_1 + 3;
                }
            }
        } else {
            x19_1 = x19_1 + 1;
        }
    }
    return x19_1;
}
}

namespace at_10db210 {
struct C_10db210_8;
struct C_10db210_7;
struct C_10db210_6;
struct C_10db210_5;
struct C_10db210_4;
struct C_10db210_3;
struct C_10db210_2;
struct C_10db210_9;
struct C_10db210;
struct C_10db210_1;
struct C_10db210_8 {
    void sub_0007b80() noexcept;
};
struct C_10db210_7 {
    void sub_10db5e0() noexcept;
    void sub_10db7c0() noexcept;
};
struct C_10db210_6 {
    void sub_10db680() noexcept;
    void sub_10db7d0() noexcept;
};
struct C_10db210_5 {
    void sub_10db680() noexcept;
    void sub_10db7d0() noexcept;
};
struct C_10db210_4 {
    void sub_10db720() noexcept;
};
struct C_10db210_3 {
    void sub_1151f70() noexcept;
};
struct C_10db210_2 {
    void sub_1153770() noexcept;
};
struct C_10db210_9 {
};
struct C_10db210 {
    void sub_10db2f0();
    void f_10db210() noexcept;
    void* m0;
    char _8[0x10];
    C_10db210_2 m18;
    char _19[0x417];
    C_10db210_3 m430;
    char _431[0x19f];
    C_10db210_4 m5d0;
    char _5d1[0x17];
    C_10db210_5 m5e8;
    char _5e9[0x17];
    C_10db210_6 m600;
    char _601[0x17];
    C_10db210_7 m618;
    char _619[0x17];
    unsigned char m630;
    char _631[0x47];
    C_10db210_8 m678;
    char _679[0x77];
    C_10db210_9 m6f0;
    char _6f1[0x7];
    std::__1::recursive_mutex m6f8;
};
struct C_10db210_1 {
    void sub_0fa2580() noexcept;
};
void lib__ZNSt3__16futureIvED1Ev(void*) noexcept __asm__("_ZNSt3__16futureIvED1Ev");
extern char data_1c521d8;
void C_10db210::f_10db210() noexcept {
    m0 = &data_1c521d8;
    auto cw_ = [&]() INLINE {
        m6f8.~recursive_mutex();
        lib__ZNSt3__16futureIvED1Ev(&m6f0);
        m678.sub_0007b80();
        (*(C_10db210_1*)((char*)this + 1584)).sub_0fa2580();
        m618.sub_10db7c0();
        m600.sub_10db7d0();
        m5e8.sub_10db7d0();
        m5d0.sub_10db720();
        m430.sub_1151f70();
        m18.sub_1153770();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_10db2f0();
    cw.on = false;
    m6f8.~recursive_mutex();
    lib__ZNSt3__16futureIvED1Ev(&m6f0);
    m678.sub_0007b80();
    if (m630 != 0) {
        ((nn::mem::StandardAllocator*)&(*(C_10db210_1*)((char*)this + 1584)))->nn::mem::StandardAllocator::Finalize();
    }
    m618.sub_10db5e0();
    m600.sub_10db680();
    m5e8.sub_10db680();
    m5d0.sub_10db720();
    m430.sub_1151f70();
    m18.sub_1153770();
}
}

namespace at_10db5e0 {
struct C_10db5e0;
struct C_10db5e0_1;
struct C_10db5e0_2;
struct C_10db5e0_3;
struct C_10db5e0 {
    void f_10db5e0() noexcept;
    C_10db5e0_1* m0;
    C_10db5e0* m8;
    C_10db5e0_3* m10;
};
struct C_10db5e0_1 {
    char _0[0x8];
    C_10db5e0_2* m8;
};
struct C_10db5e0_2 {
    C_10db5e0_1* m0;
};
struct C_10db5e0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_10db5e0::f_10db5e0() noexcept {
    C_10db5e0* x21_1;
    if (m10) {
        C_10db5e0_1* x8_2 = m0;
        C_10db5e0* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if (x20_1 != this) {
            do {
                x21_1 = x20_1->m8;
                C_10db5e0_3* x0_1 = x20_1->m10;
                if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
                    x0_1->v3();
                }
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while (x21_1 != this);
        }
    }
}
}

namespace at_10db720 {
struct C_10db720;
struct C_10db720_1;
struct C_10db720 {
    void f_10db720();
    C_10db720_1* m0;
    C_10db720_1* m8;
};
struct C_10db720_1 {
    char _0[0x8];
    Owner* m8;
};
void C_10db720::f_10db720() {
    Owner* x0_1;
    Owner* x0_2;
    C_10db720_1* x0_3;
    C_10db720_1* x20_1;
    C_10db720_1* x21_1;
    C_10db720_1* x22_1;
    x20_1 = m0;
    if (!x20_1) {
        goto L10db790;
    }
n1:;
    x21_1 = m8;
    x0_3 = x20_1;
    if (x21_1 == x20_1) {
        goto L10db77c;
    }
n2:;
    x0_1 = x21_1[-1].m8;
    x22_1 = x21_1 - 1;
    if (x0_1) {
        goto L10db7a0;
    }
n3:;
    if (x22_1 == x20_1) {
        goto L10db778;
    }
L10db764:;
    x0_2 = x21_1[-2].m8;
    if (x0_2) {
        goto L10db7b0;
    }
L10db76c:;
    x21_1 = x21_1 - 1;
    if ((void*)(x20_1 + 1) != (void*)x21_1) {
        goto L10db764;
    }
L10db778:;
    x0_3 = m0;
L10db77c:;
    m8 = x20_1;
    ::operator delete(x0_3);
    return;
L10db790:;
    return;
L10db7a0:;
    x0_1->__release_weak();
    if (x22_1 != x20_1) {
        goto L10db764;
    }
    goto L10db778;
L10db7b0:;
    x0_2->__release_weak();
    goto L10db76c;
}
}

namespace at_10db9f0 {
void f_10db9f0(void* x0, nn::mem::StandardAllocator* x1) {
    if (x0) {
        x1->Free(x0);
        return;
    }
}
}

namespace at_10dba10 {
struct C_10dba10_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_10dba10_0() {}
    C_10dba10_0(const C_10dba10_0&);
};
C_10dba10_0 f_10dba10(void* x0, void* x1) {
    C_10dba10_0 result;
    result.sub_00081b0(4353, 65536, x1);
    return result;
}
}

namespace at_10dc1a0 {
void f_10dc1a0(void* x0, void* x1, nn::mem::StandardAllocator* x2) {
    x2->Allocate((unsigned long)x0, (unsigned long)x1);
}
}

namespace at_10dcc60 {
struct C_10dcc60;
struct C_10dcc60_1;
struct C_10dcc60 {
    unsigned long f_10dcc60(C_10dcc60_1* x1);
    void* m0;
};
struct C_10dcc60_1 {
    void* sub_107ac50();
};
unsigned long C_10dcc60::f_10dcc60(C_10dcc60_1* x1) {
    m0 = x1->sub_107ac50();
    return 1;
}
}

namespace at_10dd410 {
struct C_10dd410_3;
struct C_10dd410_4;
struct C_10dd410_0;
struct C_10dd410_1;
struct C_10dd410_2;
struct C_10dd410_3 {
    void sub_0fb8f10(void*, void*);
    void sub_0fb9120(void*) noexcept;
    void* m0;
};
struct C_10dd410_4 {
    void sub_1150500();
    void sub_1150590() noexcept;
    void sub_1150730(void*, void*, void*, void*, void*);
    void sub_1150d20(void*, void*);
};
struct C_10dd410_0 {
    void* m0;
    void* m8;
    void* m10;
    C_10dd410_3 m18;
    void* m20;
    C_10dd410_0* m28;
    char _30[0x48];
    void* m78;
    Owner* m80;
    void* m88;
    void* m90;
    C_10dd410_4 m98;
    char _99[0x167];
    void* m200;
    void* m208;
};
struct C_10dd410_1 {
    C_10dd410_1() {}
    C_10dd410_1(const C_10dd410_1&);
    void* m0;
    C_10dd410_0* m8;
};
struct C_10dd410_2 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
void sub_10dd280();
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_16ba81c;
extern char data_1c51b28;
extern char data_1c51be8;
extern char data_1c51cd0;
extern char data_1c52280;
C_10dd410_1 f_10dd410(void* x0, C_10dd410_2* x1) {
    C_10dd410_0* x0_2;
    C_10dd410_0* x0_7;
    Owner* x8_9;
    C_10dd410_1 result;
    x0_2 = (C_10dd410_0*)::operator new(528);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c52280;
    x0_2->m18.m0 = ((char*)&data_1c51b28 + 72);
    x0_2->m200 = &data_1c51b28;
    x0_2->m208 = ((char*)&data_1c51b28 + 144);
    {
    auto c18_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c18_)> c18{c18_, true};
    x0_2->m18.sub_0fb8f10(&data_1c51be8, x1);
    c18.on = false;
    }
    x0_2->m18.m0 = &data_1c51cd0;
    x0_2->m200 = ((char*)&data_1c51cd0 + 136);
    x0_2->m208 = ((char*)&data_1c51cd0 + 208);
    x0_2->m78 = x1->m40;
    x8_9 = x1->m48;
    x0_2->m80 = x8_9;
    if (!x8_9) {
        goto L10dd4cc;
    }
n1:;
    x8_9->__add_shared();
L10dd4cc:;
    x0_2->m88 = x1->m50;
    x0_2->m90 = x1->m58;
    {
    auto c01_ = [&]() INLINE {
        Owner* x22_3e = x0_2->m80;
        if (x22_3e) {
            x22_3e->__release_shared();
        }
        x0_2->m18.sub_0fb9120(&data_1c51be8);
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c01_)> c01{c01_, true};
    x0_2->m98.sub_1150500();
    {
    auto c20_ = [&]() INLINE {
        x0_2->m98.sub_1150590();
    };
    Guard<decltype(c20_)> c20{c20_, true};
    x0_2->m98.sub_1150730(x0_2->m88, &data_16ba81c, nullptr, nullptr, nullptr);
    x0_2->m98.sub_1150d20((void*)sub_10dd280, nullptr);
    c20.on = false;
    }
    c01.on = false;
    }
    x0_7 = x0_2->m28;
    if (x0_7) {
        goto L10dd590;
    }
n2:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
L10dd548:;
    ((Owner*)x0_2)->__release_shared();
L10dd55c:;
    result.m0 = &x0_2->m18;
    result.m8 = x0_2;
    return result;
L10dd590:;
    if ((unsigned long)x0_7->m8 != 0xfffffffffffffffful) {
        goto L10dd55c;
    }
n4:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_7)->__release_weak();
    goto L10dd548;
}
}

namespace at_10dd6f0 {
struct C_10dd6f0_0 {
    C_10dd6f0_0() {}
    C_10dd6f0_0(const C_10dd6f0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e7369;
C_10dd6f0_0 f_10dd6f0() {
    C_10dd6f0_0 result;
    result.m0 = &data_16e7369;
    result.m8 = 4;
    return result;
}
}

namespace at_10ddad0 {
struct C_10ddad0_0 {
    C_10ddad0_0() {}
    C_10ddad0_0(const C_10ddad0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c12d8;
C_10ddad0_0 f_10ddad0() {
    C_10ddad0_0 result;
    result.m0 = &data_16c12d8;
    result.m8 = 6;
    return result;
}
}

namespace at_10ddfd0 {
struct C_10ddfd0_0;
struct C_10ddfd0_1;
struct C_10ddfd0_2;
struct C_10ddfd0_3;
struct C_10ddfd0_0 {
    void* m0;
};
struct C_10ddfd0_1 {
    unsigned char m0;
};
struct C_10ddfd0_2 {
    unsigned char m0;
};
struct C_10ddfd0_3 {
    C_10ddfd0_0* m0;
};
extern C_10ddfd0_1 data_1cc2c58;
extern C_10ddfd0_0 data_1cc2c60;
extern C_10ddfd0_2 data_1cc2c70;
extern C_10ddfd0_3 data_1cc2c78;
void* f_10ddfd0() {
    if (!((unsigned long)__atomic_load_n(&data_1cc2c70.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc2c70) != 0) {
        if (!((unsigned long)__atomic_load_n(&data_1cc2c58.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc2c58) != 0) {
            data_1cc2c60.m0 = nullptr;
            __cxa_guard_release(&data_1cc2c58);
        }
        data_1cc2c78.m0 = &data_1cc2c60;
        __cxa_guard_release(&data_1cc2c70);
    }
    return &data_1cc2c78;
}
}

namespace at_10de170 {
struct C_10de170 {
    void sub_11723f0(void*, void*);
    void f_10de170(void* x1, void* x2);
    char _0[0x192];
    unsigned char m192;
};
void C_10de170::f_10de170(void* x1, void* x2) {
    m192 = 0;
    sub_11723f0(x1, x2);
}
}

namespace at_10de5e0 {
struct C_10de5e0_0;
struct C_10de5e0_1;
struct C_10de5e0_0 {
    unsigned m0;
};
struct C_10de5e0_1 {
    unsigned m0;
};
void lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(void*, void*) __asm__("_ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc");
unsigned f_10de5e0(void* x0) {
    unsigned frc_; C_10de5e0_0& frc = *(C_10de5e0_0*)&frc_;
    unsigned fr8_; C_10de5e0_1& fr8 = *(C_10de5e0_1*)&fr8_;
    frc.m0 = 0;
    lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(&frc, x0);
    fr8.m0 = 0;
    nn::util::ConvertCharacterUtf8ToUtf32((unsigned int*)&fr8, (char const*)&frc);
    return fr8.m0;
}
}

namespace at_10de620 {
struct C_10de620;
struct C_10de620_1;
struct C_10de620_2;
struct C_10de620_3;
struct C_10de620_4;
struct C_10de620_5;
struct C_10de620 {
    C_10de620_5* sub_1172a00();
    unsigned long f_10de620(unsigned p1);
};
struct C_10de620_1 {
    virtual C_10de620_2* v0();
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
    virtual unsigned long v19(unsigned);
};
struct C_10de620_2 {
    C_10de620_2* m0;
};
struct C_10de620_3 {
    unsigned char m0;
};
struct C_10de620_4 {
    void* m0;
};
struct C_10de620_5 {
    C_10de620_1* sub_111eab0(unsigned);
};
void sub_0ecd200();
extern C_10de620_3 data_1cc3118;
extern C_10de620_4 data_1cc3120;
extern char data_1cc3130;
unsigned long C_10de620::f_10de620(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 >= 32) {
        unsigned x19_1 = (unsigned)x1;
        C_10de620_1* x0_2 = sub_1172a00()->sub_111eab0(x19_1);
        if (x0_2) {
            if (!((unsigned long)__atomic_load_n(&data_1cc3118.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc3118) != 0) {
                sub_0ecd200();
                data_1cc3120.m0 = &data_1cc3130;
                __cxa_guard_release(&data_1cc3118);
            }
            C_10de620_2* x0_4 = x0_2->v0();
            if (x0_4) {
                do {
                    if ((void*)x0_4 != (void*)&data_1cc3120) {
                        x0_4 = x0_4->m0;
                        if (!x0_4) {
                            break;
                        }
                        continue;
                    }
                    return x0_2->v19(x19_1);
                } while (1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}

namespace at_10ded20 {
struct C_10ded20;
struct C_10ded20_1;
struct C_10ded20_2;
struct C_10ded20 {
    void sub_111f600();
    void f_10ded20();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_10ded20_1 {
    void sub_10db7f0();
};
struct C_10ded20_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_10db210();
void sub_10dc1a0();
extern char data_1b50000;
extern C_10ded20_1 data_1cad7b0;
extern char data_1cadde0;
extern C_10ded20_2 data_1cadf78;
void C_10ded20::f_10ded20() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cadf78);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    sub_111f600();
    m8 = (void*)sub_10dc1a0;
    if (!((unsigned long)__atomic_load_n(&data_1cadf78.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadf78) != 0) {
        cw.on = true;
        data_1cad7b0.sub_10db7f0();
        cw.on = false;
        sub_00001c0((void*)sub_10db210, &data_1cad7b0, &data_1b50000);
        __cxa_guard_release(&data_1cadf78);
    }
    m10 = &data_1cadde0;
}
}

namespace at_10df390 {
struct C_10df390;
struct C_10df390_1;
struct C_10df390 {
    C_10df390_1 f_10df390();
    char _0[0x10];
    unsigned short m10;
    unsigned short m12;
};
struct C_10df390_1 {
    C_10df390_1() {}
    C_10df390_1(const C_10df390_1&);
    unsigned short m0;
    unsigned short m2;
};
C_10df390_1 C_10df390::f_10df390() {
    C_10df390_1 result;
    result.m0 = m10;
    result.m2 = m12;
    return result;
}
}

namespace at_10df3c0 {
struct C_10df3c0 {
    unsigned long f_10df3c0();
    char _0[0x8];
    void* m8;
};
unsigned long C_10df3c0::f_10df3c0() {
    return (unsigned long)((unsigned long)m8 != 0xfffffffffffffffful);
}
}

namespace at_10df400 {
struct C_10df400_0;
struct C_10df400_1;
struct C_10df400_0 {
    unsigned char m0;
};
struct C_10df400_1 {
    void* m0;
};
void sub_10df460();
extern C_10df400_0 data_1ccf708;
extern C_10df400_1 data_1ccf710;
extern char data_1ccf720;
void f_10df400() {
    if ((unsigned long)__atomic_load_n(&data_1ccf708.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1ccf708) == 0) {
        return;
    }
    sub_10df460();
    data_1ccf710.m0 = &data_1ccf720;
    __cxa_guard_release(&data_1ccf708);
}
}

namespace at_10df460 {
struct C_10df460_0;
struct C_10df460_1;
struct C_10df460_0 {
    unsigned char m0;
};
struct C_10df460_1 {
    void* m0;
};
extern C_10df460_0 data_1ccf718;
extern C_10df460_1 data_1ccf720;
void f_10df460() {
    if ((unsigned long)__atomic_load_n(&data_1ccf718.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1ccf718) == 0) {
        return;
    }
    data_1ccf720.m0 = nullptr;
    __cxa_guard_release(&data_1ccf718);
}
}

namespace at_10dfbb0 {
struct C_10dfbb0_0;
struct C_10dfbb0_1;
struct C_10dfbb0_2;
struct C_10dfbb0_0 {
    virtual void v0();
};
struct C_10dfbb0_1 {
    void sub_10db7f0();
};
struct C_10dfbb0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_10db210();
extern char data_1b50000;
extern C_10dfbb0_1 data_1cad7b0;
extern nn::mem::StandardAllocator data_1cadde0;
extern C_10dfbb0_2 data_1cadf78;
void f_10dfbb0(C_10dfbb0_0* x0) {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cadf78);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0) {
        x0->v0();
        if (!((unsigned long)__atomic_load_n(&data_1cadf78.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadf78) != 0) {
            cw.on = true;
            data_1cad7b0.sub_10db7f0();
            cw.on = false;
            sub_00001c0((void*)sub_10db210, &data_1cad7b0, &data_1b50000);
            __cxa_guard_release(&data_1cadf78);
        }
        data_1cadde0.Free(x0);
        return;
    }
}
}

}
// family 0x10d0520 _ZN3per10at_10d05209f_10d0520Ev
// family 0x10d0560 _ZN3per10at_10d05609C_10d05609f_10d0560EPvPNS0_11C_10d0560_1E
// family 0x10d2be0 _ZN3per10at_10d2be09f_10d2be0Ev
// family 0x10d2c00 _ZN3per10at_10d2c009C_10d2c009f_10d2c00Ev
// family 0x10d4c00 _ZN3per10at_10d4c009f_10d4c00EPNS0_11C_10d4c00_1ES2_
// family 0x10d6460 _ZN3per10at_10d64609C_10d64609f_10d6460Ev
// family 0x10d7ba0 _ZN3per10at_10d7ba09C_10d7ba09f_10d7ba0EPvS2_S2_
// family 0x10d7c90 _ZN3per10at_10d7c909f_10d7c90EPNS0_11C_10d7c90_0E
// family 0x10d7da0 _ZN3per10at_10d7da09f_10d7da0EPvS1_S1_mS1_S1_S1_
// family 0x10d7ed0 _ZN3per10at_10d7ed09C_10d7ed09f_10d7ed0EPvS2_S2_S2_S2_
// family 0x10d8180 _ZN3per10at_10d81809f_10d8180Ev
// family 0x10d8850 _ZN3per10at_10d88509f_10d8850EPvS1_
// family 0x10da7f0 _ZN3per10at_10da7f09C_10da7f09f_10da7f0EPNS0_11C_10da7f0_1EPNS0_11C_10da7f0_2EPNS0_11C_10da7f0_3E
// family 0x10daa60 _ZN3per10at_10daa609C_10daa609f_10daa60EPNS0_11C_10daa60_1EPNS0_11C_10daa60_2EPNS0_11C_10daa60_3EPNS0_11C_10daa60_4E
// family 0x10db210 _ZN3per10at_10db2109C_10db2109f_10db210Ev
// family 0x10db5e0 _ZN3per10at_10db5e09C_10db5e09f_10db5e0Ev
// family 0x10db720 _ZN3per10at_10db7209C_10db7209f_10db720Ev
// family 0x10db9f0 _ZN3per10at_10db9f09f_10db9f0EPvPN2nn3mem17StandardAllocatorE
// family 0x10dba10 _ZN3per10at_10dba109f_10dba10EPvS1_
// family 0x10dc1a0 _ZN3per10at_10dc1a09f_10dc1a0EPvS1_PN2nn3mem17StandardAllocatorE
// family 0x10dcc60 _ZN3per10at_10dcc609C_10dcc609f_10dcc60EPNS0_11C_10dcc60_1E
// family 0x10dd410 _ZN3per10at_10dd4109f_10dd410EPvPNS0_11C_10dd410_2E
// family 0x10dd6f0 _ZN3per10at_10dd6f09f_10dd6f0Ev
// family 0x10ddad0 _ZN3per10at_10ddad09f_10ddad0Ev
// family 0x10ddfd0 _ZN3per10at_10ddfd09f_10ddfd0Ev
// family 0x10de170 _ZN3per10at_10de1709C_10de1709f_10de170EPvS2_
// family 0x10de5e0 _ZN3per10at_10de5e09f_10de5e0EPv
// family 0x10de620 _ZN3per10at_10de6209C_10de6209f_10de620Ej
// family 0x10ded20 _ZN3per10at_10ded209C_10ded209f_10ded20Ev
// family 0x10df390 _ZN3per10at_10df3909C_10df3909f_10df390Ev
// family 0x10df3c0 _ZN3per10at_10df3c09C_10df3c09f_10df3c0Ev
// family 0x10df400 _ZN3per10at_10df4009f_10df400Ev
// family 0x10df460 _ZN3per10at_10df4609f_10df460Ev
// family 0x10dfbb0 _ZN3per10at_10dfbb09f_10dfbb0EPNS0_11C_10dfbb0_0E
