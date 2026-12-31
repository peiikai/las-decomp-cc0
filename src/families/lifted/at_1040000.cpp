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
namespace nn { namespace os { struct LightEventType; struct SystemEventType; struct ThreadType; }}
namespace nn { namespace os {
IMPORT void FinalizeLightEvent(nn::os::LightEventType*) noexcept;
IMPORT void SignalLightEvent(nn::os::LightEventType*) noexcept;
IMPORT void WaitSystemEvent(nn::os::SystemEventType*) noexcept;
IMPORT void WaitThread(nn::os::ThreadType*) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT condition_variable { void notify_one() noexcept; ~condition_variable(); };
struct IMPORT mutex { ~mutex(); };
}}

namespace per {
namespace at_1041150 {
struct C_1041150_1;
struct C_1041150;
struct C_1041150_2;
struct C_1041150_1 {
};
struct C_1041150 {
    void f_1041150();
    unsigned char m0;
    unsigned char m1;
    char _2[0x36];
    C_1041150_1 m38;
    char _39[0xf];
    C_1041150_2* m48;
};
struct C_1041150_2 {
    char _0[0x8];
    void* m8;
};
void C_1041150::f_1041150() {
    if (m1 != 0) {
        m0 = 1;
        nn::os::WaitThread((nn::os::ThreadType*)m48->m8);
        nn::os::FinalizeLightEvent((nn::os::LightEventType*)&m38);
        m1 = 0;
    }
}
}

namespace at_1041350 {
struct C_1041350;
struct C_1041350_2;
struct C_1041350_3;
struct C_1041350_1;
struct C_1041350 {
    void f_1041350();
    char _0[0x8];
    C_1041350_1* m8;
};
struct C_1041350_2 {
};
struct C_1041350_3 {
};
struct C_1041350_1 {
    unsigned char m0;
    char _1[0x7];
    C_1041350_2 m8;
    char _9[0x2f];
    C_1041350_3 m38;
};
void C_1041350::f_1041350() {
    C_1041350_1* x21_1 = m8;
    while (x21_1->m0 == 0) {
        nn::os::WaitSystemEvent((nn::os::SystemEventType*)&x21_1->m8);
        nn::os::SignalLightEvent((nn::os::LightEventType*)&x21_1->m38);
        __atomic_fetch_add((unsigned*)((char*)x21_1 + 68), 1, __ATOMIC_ACQ_REL);
    }
}
}

namespace at_10414f0 {
struct C_10414f0 {
    void sub_0ff3790() noexcept;
    void f_10414f0() noexcept;
    void* m0;
    char _8[0x78];
    void* m80;
    void* m88;
};
extern char data_1c47d00;
void C_10414f0::f_10414f0() noexcept {
    m0 = &data_1c47d00;
    void* x0_1 = m80;
    m80 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m88)((unsigned long)x0_1);
    }
    sub_0ff3790();
}
}

namespace at_1041540 {
struct C_1041540 {
    void sub_0ff3790() noexcept;
    void f_1041540() noexcept;
    void* m0;
    char _8[0x78];
    void* m80;
    void* m88;
};
extern char data_1c47d00;
void C_1041540::f_1041540() noexcept {
    m0 = &data_1c47d00;
    void* x0_1 = m80;
    m80 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m88)((unsigned long)x0_1);
    }
    sub_0ff3790();
    ::operator delete(this);
}
}

namespace at_1041ff0 {
struct C_1041ff0 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_1041ff0(unsigned p1);
};
void C_1041ff0::f_1041ff0(unsigned p1) {
    sub_0ff3ea0(2, p1 & 1);
}
}

namespace at_1042000 {
struct C_1042000 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_1042000(bool p1);
};
void C_1042000::f_1042000(bool p1) {
    sub_0ff3ea0(5, (p1 != 0 ? 4 : 2));
}
}

namespace at_1042020 {
struct C_1042020 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_1042020(unsigned p1);
};
void C_1042020::f_1042020(unsigned p1) {
    sub_0ff3ea0(6, p1);
}
}

namespace at_10422a0 {
void sub_0fdf0d0();
void sub_1042560();
extern char data_1cc6f60;
extern char data_1cc8e90;
unsigned long f_10422a0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_1042560();
    if ((void*)x1 != (void*)&data_1cc8e90) {
        sub_0fdf0d0();
        x0_1 = (void*)x1 == (void*)&data_1cc6f60;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_1043f60 {
struct C_1043f60;
struct C_1043f60_1;
struct C_1043f60_2;
struct C_1043f60_3;
struct C_1043f60 {
    void f_1043f60();
    C_1043f60_1* m0;
    C_1043f60_1* m8;
};
struct C_1043f60_1 {
    C_1043f60_2* m0;
};
struct C_1043f60_2 {
    char _0[0x8];
    C_1043f60_3* m8;
};
struct C_1043f60_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_1043f60::f_1043f60() {
    C_1043f60_1* x21_1 = m0;
    if (x21_1) {
        C_1043f60_1* x23_1 = m8;
        if (x23_1 != x21_1) {
            C_1043f60_1* x22_1 = x23_1;
            do {
                x22_1 = (C_1043f60_1*)((char*)x22_1 - 24);
                C_1043f60_2* x24_1 = x22_1->m0;
                if (x24_1) {
                    C_1043f60_2* x25_1 = *(C_1043f60_2**)((char*)x23_1 - 16);
                    if (x25_1 != x24_1) {
                        do {
                            C_1043f60_3* x20_1 = x25_1[-1].m8;
                            x25_1 = x25_1 - 1;
                            if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                                if (x25_1 == x24_1) {
                                    break;
                                }
                                continue;
                            }
                            x20_1->v2();
                            ((Owner*)x20_1)->__release_weak();
                            if (x25_1 == x24_1) {
                                break;
                            }
                        } while (1);
                    }
                    C_1043f60_2* x0_2 = x22_1->m0;
                    *(C_1043f60_2**)((char*)x23_1 - 16) = x24_1;
                    ::operator delete(x0_2);
                }
                x23_1 = x22_1;
            } while (x22_1 != x21_1);
        }
        C_1043f60_1* x0_1 = m0;
        m8 = x21_1;
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_1044060 {
struct C_1044060;
struct C_1044060_1;
struct C_1044060_2;
struct C_1044060 {
    void f_1044060();
    C_1044060_1* m0;
    C_1044060_1* m8;
};
struct C_1044060_1 {
    char _0[0x8];
    C_1044060_2* m8;
    char _10[0x8];
};
struct C_1044060_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_1044060::f_1044060() {
    C_1044060_1* x21_1 = m0;
    if (!x21_1) {
        return;
    }
    C_1044060_1* x22_1 = m8;
    if (x22_1 != x21_1) {
        do {
            C_1044060_2* x20_1 = x22_1[-1].m8;
            x22_1 = x22_1 - 1;
            if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                if (x22_1 == x21_1) {
                    break;
                }
                continue;
            }
            x20_1->v2();
            ((Owner*)x20_1)->__release_weak();
            if (x22_1 == x21_1) {
                break;
            }
        } while (1);
    }
    C_1044060_1* x0_1 = m0;
    m8 = x21_1;
    ::operator delete(x0_1);
}
}

namespace at_1047430 {
struct C_1047430;
struct C_1047430_1;
struct C_1047430_2;
struct C_1047430_3;
struct C_1047430 {
    void f_1047430(C_1047430_2* x1, unsigned p2);
    void* m0;
    Owner* m8;
    unsigned long m10;
};
struct C_1047430_1 {
    void* m0;
};
struct C_1047430_2 {
    char _0[0x8];
    void* m8;
    Owner* m10;
    char _18[0x68];
    C_1047430_3* m80;
};
struct C_1047430_3 {
    char _0[0x28];
    unsigned long m28;
};
C_1047430_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt3__112bad_weak_ptrD1Ev __asm__("_ZNSt3__112bad_weak_ptrD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVNSt3__112bad_weak_ptrE __asm__("_ZTVNSt3__112bad_weak_ptrE");
extern char data_1b51340;
void C_1047430::f_1047430(C_1047430_2* x1, unsigned p2) {
    Owner* x0_1;
    Owner* x0_2;
    C_1047430_1* x0_6;
    void* x22_1;
    unsigned long x23_1;
    unsigned long x9_1;
    x0_1 = x1->m10;
    if (!x0_1) {
        goto L10474e0;
    }
n1:;
    x23_1 = x1->m80->m28;
    x22_1 = x1->m8;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto L10474e0;
    }
n2:;
    x9_1 = (unsigned long)((unsigned long)((char*)x23_1 + (long)(int)p2 * 120));
    m0 = x22_1;
    m8 = x0_2;
    x0_2->__add_shared();
    m10 = x9_1;
    x0_2->__release_shared();
    return;
L10474e0:;
    x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = ((char*)&lib__ZTVNSt3__112bad_weak_ptrE + 16);
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b51340, &lib__ZNSt3__112bad_weak_ptrD1Ev);
}
}

namespace at_1047510 {
struct C_1047510;
struct C_1047510_1;
struct C_1047510_2;
struct C_1047510_3;
struct C_1047510 {
    void f_1047510(C_1047510_2* x1, unsigned p2);
    void* m0;
    Owner* m8;
    unsigned long m10;
};
struct C_1047510_1 {
    void* m0;
};
struct C_1047510_2 {
    char _0[0x8];
    void* m8;
    Owner* m10;
    char _18[0x68];
    C_1047510_3* m80;
};
struct C_1047510_3 {
    char _0[0x58];
    unsigned long m58;
};
C_1047510_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt3__112bad_weak_ptrD1Ev __asm__("_ZNSt3__112bad_weak_ptrD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVNSt3__112bad_weak_ptrE __asm__("_ZTVNSt3__112bad_weak_ptrE");
extern char data_1b51340;
void C_1047510::f_1047510(C_1047510_2* x1, unsigned p2) {
    Owner* x0_1;
    Owner* x0_2;
    C_1047510_1* x0_6;
    void* x22_1;
    unsigned long x23_1;
    unsigned long x9_1;
    x0_1 = x1->m10;
    if (!x0_1) {
        goto L10475c0;
    }
n1:;
    x23_1 = x1->m80->m58;
    x22_1 = x1->m8;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto L10475c0;
    }
n2:;
    x9_1 = (unsigned long)((unsigned long)((char*)x23_1 + (long)(int)p2 * 80));
    m0 = x22_1;
    m8 = x0_2;
    x0_2->__add_shared();
    m10 = x9_1;
    x0_2->__release_shared();
    return;
L10475c0:;
    x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = ((char*)&lib__ZTVNSt3__112bad_weak_ptrE + 16);
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b51340, &lib__ZNSt3__112bad_weak_ptrD1Ev);
}
}

namespace at_10475f0 {
struct C_10475f0 {
    void f_10475f0();
    void* m0;
    char _8[0x8];
    std::__1::mutex m10;
    char _11[0x1f];
    std::__1::condition_variable m30;
};
extern char data_1c48450;
void C_10475f0::f_10475f0() {
    m0 = &data_1c48450;
    m30.~condition_variable();
    m10.~mutex();
}
}

namespace at_1047630 {
struct C_1047630 {
    void f_1047630();
    void* m0;
    char _8[0x8];
    std::__1::mutex m10;
    char _11[0x1f];
    std::__1::condition_variable m30;
};
extern char data_1c48450;
void C_1047630::f_1047630() {
    m0 = &data_1c48450;
    m30.~condition_variable();
    m10.~mutex();
    ::operator delete(this);
}
}

namespace at_1047690 {
struct C_1047690_0 {
    C_1047690_0() {}
    C_1047690_0(const C_1047690_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16cbd5b;
C_1047690_0 f_1047690() {
    C_1047690_0 result;
    result.m0 = &data_16cbd5b;
    result.m8 = 6;
    return result;
}
}

namespace at_1047f80 {
struct C_1047f80_0 {
    C_1047f80_0() {}
    C_1047f80_0(const C_1047f80_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c2f46;
C_1047f80_0 f_1047f80() {
    C_1047f80_0 result;
    result.m0 = &data_16c2f46;
    result.m8 = 6;
    return result;
}
}

namespace at_1048d00 {
struct C_1048d00 {
    void f_1048d00();
    void* m0;
    char _8[0x10];
    std::__1::mutex m18;
    char _19[0x1f];
    std::__1::condition_variable m38;
};
extern char data_1c490b0;
void C_1048d00::f_1048d00() {
    m0 = &data_1c490b0;
    m38.~condition_variable();
    m18.~mutex();
}
}

namespace at_1048d40 {
struct C_1048d40 {
    void f_1048d40();
    void* m0;
    char _8[0x10];
    std::__1::mutex m18;
    char _19[0x1f];
    std::__1::condition_variable m38;
};
extern char data_1c490b0;
void C_1048d40::f_1048d40() {
    m0 = &data_1c490b0;
    m38.~condition_variable();
    m18.~mutex();
    ::operator delete(this);
}
}

namespace at_1048d90 {
struct C_1048d90_0 {
    C_1048d90_0() {}
    C_1048d90_0(const C_1048d90_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16cd71e;
C_1048d90_0 f_1048d90() {
    C_1048d90_0 result;
    result.m0 = &data_16cd71e;
    result.m8 = 5;
    return result;
}
}

namespace at_10498d0 {
struct C_10498d0;
struct C_10498d0_3;
struct C_10498d0_1;
struct C_10498d0_4;
struct C_10498d0_2;
struct C_10498d0 {
    void f_10498d0(C_10498d0_2* x1);
    char _0[0x20];
    C_10498d0_1* m20;
};
struct C_10498d0_3 {
    void sub_1049930(void*);
};
struct C_10498d0_1 {
    void* m0;
    void* m8;
    C_10498d0_3 m10;
};
struct C_10498d0_4 {
};
struct C_10498d0_2 {
    void* m0;
    C_10498d0_4 m8;
};
extern char data_1c49190;
void C_10498d0::f_10498d0(C_10498d0_2* x1) {
    m20 = nullptr;
    C_10498d0_1* x0_2 = (C_10498d0_1*)::operator new(144);
    x0_2->m0 = &data_1c49190;
    x0_2->m8 = x1->m0;
    x0_2->m10.sub_1049930(&x1->m8);
    m20 = x0_2;
}
}

namespace at_1049930 {
struct C_1049930;
struct C_1049930_1;
struct C_1049930 {
    void f_1049930(C_1049930_1* x1);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
    void* m20;
    Owner* m28;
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
};
struct C_1049930_1 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
    void* m20;
    Owner* m28;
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
};
void C_1049930::f_1049930(C_1049930_1* x1) {
    m0 = x1->m0;
    m8 = x1->m8;
    x1->m8 = nullptr;
    m10 = x1->m10;
    m18 = x1->m18;
    Owner* x21_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    if (x21_1) {
        x21_1->__release_shared();
    }
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    m20 = x1->m20;
    m28 = x1->m28;
    x1->m28 = nullptr;
    m30 = x1->m30;
    m38 = x1->m38;
    Owner* x21_2 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m40 = x1->m40;
    m48 = x1->m48;
    void* x8_13 = x1->m50;
    x1->m40 = nullptr;
    x1->m48 = nullptr;
    m50 = x8_13;
    void* x8_14 = x1->m58;
    x1->m50 = nullptr;
    m58 = x8_14;
    void* x8_15 = x1->m60;
    x1->m58 = nullptr;
    m60 = x8_15;
    m68 = x1->m68;
    void* x8_17 = x1->m70;
    x1->m60 = nullptr;
    x1->m68 = nullptr;
    m70 = x8_17;
    void* x8_18 = x1->m78;
    x1->m70 = nullptr;
    m78 = x8_18;
    x1->m78 = nullptr;
}
}

namespace at_1049d10 {
struct C_1049d10_2;
struct C_1049d10;
struct C_1049d10_3;
struct C_1049d10_1;
struct C_1049d10_2 {
};
struct C_1049d10 {
    void f_1049d10(C_1049d10_1* x1);
    char _0[0x8];
    void* m8;
    C_1049d10_2 m10;
};
struct C_1049d10_3 {
    void sub_1049930(void*);
};
struct C_1049d10_1 {
    void* m0;
    void* m8;
    C_1049d10_3 m10;
};
extern char data_1c49190;
void C_1049d10::f_1049d10(C_1049d10_1* x1) {
    x1->m0 = &data_1c49190;
    x1->m8 = m8;
    x1->m10.sub_1049930(&m10);
}
}

namespace at_1049e70 {
struct C_1049e70 {
    void f_1049e70();
    char _0[0x18];
    Owner* m18;
    char _20[0x18];
    Owner* m38;
    char _40[0x18];
    Owner* m58;
    char _60[0x18];
    Owner* m78;
};
void C_1049e70::f_1049e70() {
    Owner* x20_1 = m78;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m58;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m38;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m18;
    if (x20_4) {
        x20_4->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_1049fa0 {
struct C_1049fa0_2;
struct C_1049fa0;
struct C_1049fa0_1;
struct C_1049fa0_2 {
};
struct C_1049fa0 {
    void f_1049fa0();
    char _0[0x8];
    C_1049fa0_1* m8;
    C_1049fa0_2 m10;
};
struct C_1049fa0_1 {
    char _0[0x10];
    unsigned long m10;
    char _18[0x20];
    std::__1::condition_variable m38;
};
void sub_1047fb0(unsigned, void*);
void C_1049fa0::f_1049fa0() {
    unsigned long x0_2;
    void* x20_1;
    C_1049fa0_1* x21_1;
    x21_1 = m8;
    x20_1 = &m10;
    x0_2 = (unsigned long)::operator new(192);
    {
    auto c3_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_1047fb0((unsigned)x0_2, x20_1);
    c3.on = false;
    }
    x21_1->m10 = x0_2;
    x21_1->m38.notify_one();
}
}

namespace at_104a320 {
struct C_104a320;
struct C_104a320_1;
struct C_104a320_2;
struct C_104a320 {
    bool f_104a320(void* x1, unsigned p2);
    char _0[0x58];
    C_104a320_1* m58;
    Owner* m60;
};
struct C_104a320_1 {
    char _0[0x148];
    C_104a320_2* m148;
};
struct C_104a320_2 {
    bool sub_103d2b0(void*, unsigned);
};
bool C_104a320::f_104a320(void* x1, unsigned p2) {
    Owner* x0_1;
    Owner* x0_2;
    bool x0_4;
    bool x20_2;
    C_104a320_1* x8_1;
    x0_1 = m60;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_1 = nullptr;
    } else {
        x8_1 = m58;
    }
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        cw.on = true;
        x0_4 = x8_1->m148->sub_103d2b0(x1, p2);
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_104c150 {
struct C_104c150 {
    void f_104c150();
    char _0[0x58];
    void* m58;
    Owner* m60;
    void* m68;
    void* m70;
    Owner* m78;
};
void C_104c150::f_104c150() {
    Owner* x20_1 = m78;
    m70 = nullptr;
    m78 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m60;
    m58 = nullptr;
    m60 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m68 = nullptr;
}
}

namespace at_104f000 {
struct C_104f000;
struct C_104f000_1;
struct C_104f000 {
    void f_104f000();
    char _0[0x148];
    void* m148;
    C_104f000_1* m150;
};
struct C_104f000_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_104f000::f_104f000() {
    C_104f000_1* x19_1 = m150;
    m148 = nullptr;
    m150 = nullptr;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_104fb30 {
struct C_104fb30;
struct C_104fb30_1;
struct C_104fb30_2;
struct C_104fb30_3;
struct C_104fb30 {
    unsigned long f_104fb30();
    char _0[0x148];
    C_104fb30_1* m148;
};
struct C_104fb30_1 {
    char _0[0x60];
    C_104fb30_2* m60;
};
struct C_104fb30_2 {
    char _0[0x10];
    C_104fb30_3* m10;
};
struct C_104fb30_3 {
    char _0[0x30];
    unsigned short m30;
};
unsigned long C_104fb30::f_104fb30() {
    return (unsigned long)m148->m60->m10->m30;
}
}

namespace at_104fb50 {
struct C_104fb50;
struct C_104fb50_1;
struct C_104fb50_2;
struct C_104fb50_3;
struct C_104fb50_4;
struct C_104fb50 {
    void f_104fb50(void* x1, unsigned p2);
    char _0[0x148];
    C_104fb50_1* m148;
};
struct C_104fb50_1 {
    char _0[0x60];
    C_104fb50_3* m60;
    char _68[0x310];
    unsigned long m378;
};
struct C_104fb50_2 {
    C_104fb50_4* m0;
    char _8[0x28];
    unsigned short m30;
};
struct C_104fb50_3 {
    char _0[0x10];
    C_104fb50_2* m10;
};
struct C_104fb50_4 {
    unsigned sub_103bcc0(void*);
};
void C_104fb50::f_104fb50(void* x1, unsigned p2) {
    C_104fb50_1* x20_1 = m148;
    C_104fb50_2* x21_1 = x20_1->m60->m10;
    unsigned x0_2 = x21_1->m0->sub_103bcc0(x1);
    if (!(x0_2 >> 31 & 1) && (int)x0_2 < (int)x21_1->m30) {
        *(unsigned char*)((char*)x20_1->m378 + (long)(int)x0_2) = p2 & 1;
    }
}
}

namespace at_104fbb0 {
struct C_104fbb0;
struct C_104fbb0_1;
struct C_104fbb0_2;
struct C_104fbb0_3;
struct C_104fbb0 {
    void f_104fbb0(unsigned p1, unsigned p2);
    char _0[0x148];
    C_104fbb0_1* m148;
};
struct C_104fbb0_1 {
    char _0[0x60];
    C_104fbb0_2* m60;
    char _68[0x310];
    unsigned long m378;
};
struct C_104fbb0_2 {
    char _0[0x10];
    C_104fbb0_3* m10;
};
struct C_104fbb0_3 {
    char _0[0x30];
    unsigned short m30;
};
void C_104fbb0::f_104fbb0(unsigned p1, unsigned p2) {
    unsigned long x1 = p1;
    if (!(x1 >> 31 & 1)) {
        C_104fbb0_1* x8_1 = m148;
        if ((int)x8_1->m60->m10->m30 > (int)x1) {
            *(unsigned char*)((char*)x8_1->m378 + (long)(int)x1) = p2 & 1;
        }
    }
}
}

namespace at_104fc90 {
struct C_104fc90;
struct C_104fc90_1;
struct C_104fc90_2;
struct C_104fc90_3;
struct C_104fc90_4;
struct C_104fc90_5;
struct C_104fc90 {
    unsigned long f_104fc90(unsigned p1);
    char _0[0x148];
    C_104fc90_2* m148;
};
struct C_104fc90_1 {
    char _0[0x18];
    C_104fc90_3* m18;
};
struct C_104fc90_2 {
    char _0[0x60];
    C_104fc90_4* m60;
};
struct C_104fc90_3 {
    char _0[0x34];
    unsigned short m34;
};
struct C_104fc90_4 {
    char _0[0x10];
    C_104fc90_5* m10;
};
struct C_104fc90_5 {
    char _0[0x40];
    unsigned long m40;
};
unsigned long C_104fc90::f_104fc90(unsigned p1) {
    return (unsigned long)((*(C_104fc90_1**)((char*)m148->m60->m10->m40 + (long)(int)p1 * 112))->m18->m34 > 1);
}
}

namespace at_104fcc0 {
struct C_104fcc0;
struct C_104fcc0_1;
struct C_104fcc0_2;
struct C_104fcc0_3;
struct C_104fcc0_4;
struct C_104fcc0 {
    void f_104fcc0(void* x1);
    char _0[0x148];
    C_104fcc0_1* m148;
};
struct C_104fcc0_1 {
    char _0[0x60];
    C_104fcc0_2* m60;
};
struct C_104fcc0_2 {
    char _0[0x10];
    C_104fcc0_3* m10;
};
struct C_104fcc0_3 {
    C_104fcc0_4* m0;
};
struct C_104fcc0_4 {
    void sub_103bcc0(void*);
};
void C_104fcc0::f_104fcc0(void* x1) {
    m148->m60->m10->m0->sub_103bcc0(x1);
}
}

namespace at_104fce0 {
struct C_104fce0;
struct C_104fce0_1;
struct C_104fce0_2;
struct C_104fce0_3;
struct C_104fce0_4;
struct C_104fce0 {
    void* f_104fce0(unsigned p1);
    char _0[0x148];
    C_104fce0_1* m148;
};
struct C_104fce0_1 {
    char _0[0x60];
    C_104fce0_2* m60;
};
struct C_104fce0_2 {
    char _0[0x10];
    C_104fce0_3* m10;
};
struct C_104fce0_3 {
    C_104fce0_4* m0;
};
struct C_104fce0_4 {
    char _0[0x30];
    unsigned long m30;
};
void* C_104fce0::f_104fce0(unsigned p1) {
    unsigned long x8_5 = m148->m60->m10->m0->m30;
    if (x8_5 != 0) {
        return ((char*)*(void**)((char*)(x8_5 + ((long)(int)p1 << 4)) + 32) + 2);
    }
    return nullptr;
}
}

namespace at_104fd10 {
struct C_104fd10;
struct C_104fd10_1;
struct C_104fd10 {
    float f_104fd10();
    char _0[0x148];
    C_104fd10_1* m148;
};
struct C_104fd10_1 {
    char _0[0x274];
    float m274;
};
float C_104fd10::f_104fd10() {
    return m148->m274;
}
}

namespace at_104fd20 {
struct C_104fd20;
struct C_104fd20_1;
struct C_104fd20 {
    void f_104fd20(float s0);
    char _0[0x148];
    C_104fd20_1* m148;
};
struct C_104fd20_1 {
    char _0[0x274];
    float m274;
};
void C_104fd20::f_104fd20(float s0) {
    m148->m274 = s0;
}
}

namespace at_104fd30 {
struct C_104fd30;
struct C_104fd30_1;
struct C_104fd30_2;
struct C_104fd30_3;
struct C_104fd30 {
    void f_104fd30();
    char _0[0x148];
    C_104fd30_1* m148;
};
struct C_104fd30_1 {
    char _0[0x60];
    C_104fd30_2* m60;
};
struct C_104fd30_2 {
    char _0[0x10];
    C_104fd30_3* m10;
};
struct C_104fd30_3 {
    void sub_0fddfd0();
};
void C_104fd30::f_104fd30() {
    m148->m60->m10->sub_0fddfd0();
}
}

namespace at_104fd60 {
struct C_104fd60;
struct C_104fd60_1;
struct C_104fd60 {
    void f_104fd60(unsigned p1);
    char _0[0x148];
    C_104fd60_1* m148;
};
struct C_104fd60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(unsigned);
    virtual void v10(unsigned);
    char _8[0x388];
    unsigned char m390;
};
void C_104fd60::f_104fd60(unsigned p1) {
    C_104fd60_1* x19_1;
    unsigned x20_1;
    x19_1 = m148;
    x20_1 = 5;
    x19_1->v10(x20_1);
    x19_1->v10(6);
    if (p1 != 0) {
        goto L104fdcc;
    }
L104fda8:;
    x19_1->m390 = x20_1;
L104fdac:;
    x19_1->v9(x20_1);
    return;
L104fdcc:;
    if (p1 != 1) {
        goto L104fddc;
    }
n2:;
    x20_1 = 6;
    goto L104fda8;
L104fddc:;
    x20_1 = x19_1->m390;
    goto L104fdac;
}
}

namespace at_104fdf0 {
struct C_104fdf0;
struct C_104fdf0_1;
struct C_104fdf0 {
    void f_104fdf0(unsigned p1);
    char _0[0x148];
    C_104fdf0_1* m148;
};
struct C_104fdf0_1 {
    char _0[0x26c];
    unsigned char m26c;
};
void C_104fdf0::f_104fdf0(unsigned p1) {
    C_104fdf0_1* x8_1 = m148;
    x8_1->m26c = p1 & 1;
}
}

namespace at_104fe20 {
struct C_104fe20;
struct C_104fe20_1;
struct C_104fe20 {
    unsigned long f_104fe20();
    char _0[0x148];
    C_104fe20_1* m148;
};
struct C_104fe20_1 {
    char _0[0x267];
    unsigned char m267;
};
unsigned long C_104fe20::f_104fe20() {
    return (unsigned long)m148->m267;
}
}

namespace at_104fe30 {
struct C_104fe30;
struct C_104fe30_1;
struct C_104fe30 {
    void f_104fe30(unsigned p1);
    char _0[0x148];
    C_104fe30_1* m148;
};
struct C_104fe30_1 {
    char _0[0x267];
    unsigned char m267;
};
void C_104fe30::f_104fe30(unsigned p1) {
    m148->m267 = p1;
}
}

namespace at_104fe50 {
struct C_104fe50;
struct C_104fe50_1;
struct C_104fe50 {
    void f_104fe50();
    char _0[0x148];
    C_104fe50_1* m148;
};
struct C_104fe50_1 {
    char _0[0x278];
    unsigned char m278;
};
void C_104fe50::f_104fe50() {
    m148->m278 = 1;
}
}

namespace at_104fe60 {
struct C_104fe60_0;
struct C_104fe60_1;
struct C_104fe60_2;
struct C_104fe60_0 {
    virtual bool v0(void*);
};
struct C_104fe60_1 {
    unsigned char m0;
};
struct C_104fe60_2 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1c34fe0;
extern C_104fe60_1 data_1cc6f88;
extern __attribute__((aligned(8))) C_104fe60_2 data_1cc6f90;
unsigned long f_104fe60(C_104fe60_0* x0) {
    unsigned long x0_8;
    if (!((unsigned long)__atomic_load_n(&data_1cc6f88.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6f88) != 0) {
        goto n3;
    }
L104fe80:;
    if (!x0) {
        goto L104fed8;
    }
L104fe84:;
    x0_8 = (unsigned long)((unsigned long)(((x0->v0(&data_1cc6f90)) != 0 ? (char*)x0 : (char*)0)));
    goto L104fedc;
n3:;
    data_1cc6f90.m0 = &data_1c34fe0;
    __cxa_guard_release(&data_1cc6f88);
    if (x0) {
        goto L104fe84;
    }
L104fed8:;
    x0_8 = 0;
L104fedc:;
    return x0_8;
}
}

}
// family 0x1041150 _ZN3per10at_10411509C_10411509f_1041150Ev
// family 0x1041350 _ZN3per10at_10413509C_10413509f_1041350Ev
// family 0x10414f0 _ZN3per10at_10414f09C_10414f09f_10414f0Ev
// family 0x1041540 _ZN3per10at_10415409C_10415409f_1041540Ev
// family 0x1041ff0 _ZN3per10at_1041ff09C_1041ff09f_1041ff0Ej
// family 0x1042000 _ZN3per10at_10420009C_10420009f_1042000Eb
// family 0x1042020 _ZN3per10at_10420209C_10420209f_1042020Ej
// family 0x10422a0 _ZN3per10at_10422a09f_10422a0EPvS1_
// family 0x1043f60 _ZN3per10at_1043f609C_1043f609f_1043f60Ev
// family 0x1044060 _ZN3per10at_10440609C_10440609f_1044060Ev
// family 0x1047430 _ZN3per10at_10474309C_10474309f_1047430EPNS0_11C_1047430_2Ej
// family 0x1047510 _ZN3per10at_10475109C_10475109f_1047510EPNS0_11C_1047510_2Ej
// family 0x10475f0 _ZN3per10at_10475f09C_10475f09f_10475f0Ev
// family 0x1047630 _ZN3per10at_10476309C_10476309f_1047630Ev
// family 0x1047690 _ZN3per10at_10476909f_1047690Ev
// family 0x1047f80 _ZN3per10at_1047f809f_1047f80Ev
// family 0x1048d00 _ZN3per10at_1048d009C_1048d009f_1048d00Ev
// family 0x1048d40 _ZN3per10at_1048d409C_1048d409f_1048d40Ev
// family 0x1048d90 _ZN3per10at_1048d909f_1048d90Ev
// family 0x10498d0 _ZN3per10at_10498d09C_10498d09f_10498d0EPNS0_11C_10498d0_2E
// family 0x1049930 _ZN3per10at_10499309C_10499309f_1049930EPNS0_11C_1049930_1E
// family 0x1049d10 _ZN3per10at_1049d109C_1049d109f_1049d10EPNS0_11C_1049d10_1E
// family 0x1049e70 _ZN3per10at_1049e709C_1049e709f_1049e70Ev
// family 0x1049fa0 _ZN3per10at_1049fa09C_1049fa09f_1049fa0Ev
// family 0x104a320 _ZN3per10at_104a3209C_104a3209f_104a320EPvj
// family 0x104c150 _ZN3per10at_104c1509C_104c1509f_104c150Ev
// family 0x104f000 _ZN3per10at_104f0009C_104f0009f_104f000Ev
// family 0x104fb30 _ZN3per10at_104fb309C_104fb309f_104fb30Ev
// family 0x104fb50 _ZN3per10at_104fb509C_104fb509f_104fb50EPvj
// family 0x104fbb0 _ZN3per10at_104fbb09C_104fbb09f_104fbb0Ejj
// family 0x104fc90 _ZN3per10at_104fc909C_104fc909f_104fc90Ej
// family 0x104fcc0 _ZN3per10at_104fcc09C_104fcc09f_104fcc0EPv
// family 0x104fce0 _ZN3per10at_104fce09C_104fce09f_104fce0Ej
// family 0x104fd10 _ZN3per10at_104fd109C_104fd109f_104fd10Ev
// family 0x104fd20 _ZN3per10at_104fd209C_104fd209f_104fd20Ef
// family 0x104fd30 _ZN3per10at_104fd309C_104fd309f_104fd30Ev
// family 0x104fd60 _ZN3per10at_104fd609C_104fd609f_104fd60Ej
// family 0x104fdf0 _ZN3per10at_104fdf09C_104fdf09f_104fdf0Ej
// family 0x104fe20 _ZN3per10at_104fe209C_104fe209f_104fe20Ev
// family 0x104fe30 _ZN3per10at_104fe309C_104fe309f_104fe30Ej
// family 0x104fe50 _ZN3per10at_104fe509C_104fe509f_104fe50Ev
// family 0x104fe60 _ZN3per10at_104fe609f_104fe60EPNS0_11C_104fe60_0E
