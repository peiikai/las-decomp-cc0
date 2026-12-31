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
namespace nn { namespace os { struct ThreadType; }}
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Finalize() noexcept; void Free(void*) noexcept; void* Allocate(unsigned long, unsigned long) noexcept; };
}}
namespace nn { namespace oe {
IMPORT void SetOperationModeChangedNotificationEnabled(bool) noexcept;
IMPORT void SetPerformanceModeChangedNotificationEnabled(bool) noexcept;
IMPORT void SetResumeNotificationEnabled(bool) noexcept;
}}
namespace nn { namespace os {
IMPORT void WaitThread(nn::os::ThreadType*) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_fa0170 {
struct C_fa0170_0;
struct C_fa0170_1;
struct C_fa0170_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_fa0170_1 {
    C_fa0170_0* m0;
};
extern C_fa0170_1 data_1cc3cf8;
void f_fa0170() {
    C_fa0170_0* x19_1 = data_1cc3cf8.m0;
    data_1cc3cf8.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_fa0270 {
struct C_fa0270_4;
struct C_fa0270_5;
struct C_fa0270_6;
struct C_fa0270;
struct C_fa0270_1;
struct C_fa0270_2;
struct C_fa0270_3;
struct C_fa0270_4 {
};
struct C_fa0270_5 {
};
struct C_fa0270_6 {
};
struct C_fa0270 {
    void f_fa0270();
    unsigned char m0;
    char _1[0x7];
    C_fa0270_4 m8;
    char _9[0x57];
    C_fa0270_5 m60;
    char _61[0x57];
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    C_fa0270_3* md8;
    void* me0;
    unsigned long me8;
    C_fa0270_6 mf0;
    char _f1[0x1f];
    void* m110;
};
struct C_fa0270_1 {
    void sub_0fa0340();
    void sub_0fa04b0() noexcept;
};
struct C_fa0270_2 {
    void sub_0fa03d0();
    void sub_0fa0460() noexcept;
};
struct C_fa0270_3 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
void C_fa0270::f_fa0270() {
    C_fa0270_1* ad0;
    C_fa0270_2* ad1;
    void* ad2;
    ad0 = (C_fa0270_1*)&m8;
    ad1 = (C_fa0270_2*)&m60;
    ad2 = &mf0;
    m0 = 0;
    ad0->sub_0fa0340();
    {
    auto c5_ = [&]() INLINE {
        ad0->sub_0fa04b0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    ad1->sub_0fa03d0();
    c5.on = false;
    }
    mb8 = &data_1b59608;
    mc0 = &data_1b59698;
    mc8 = &mb8;
    md8 = nullptr;
    md0 = &md8;
    me0 = nullptr;
    me8 = 1;
    {
    auto c6_ = [&]() INLINE {
        md8->sub_00b0b60();
        mb8 = &data_1b59650;
        mc0 = &data_1b59698;
        mc8 = nullptr;
        ad1->sub_0fa0460();
        ad0->sub_0fa04b0();
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115recursive_mutexC1Ev(ad2);
    c6.on = false;
    }
    m110 = nullptr;
}
}

namespace at_fa1e50 {
struct C_fa1e50_3;
struct C_fa1e50_2;
struct C_fa1e50;
struct C_fa1e50_1;
struct C_fa1e50_4;
struct C_fa1e50_3 {
    void sub_0fa0460();
};
struct C_fa1e50_2 {
    void sub_0fa04b0();
};
struct C_fa1e50 {
    void sub_0fa1ed0();
    void f_fa1e50();
    char _0[0x8];
    C_fa1e50_2 m8;
    char _9[0x57];
    C_fa1e50_3 m60;
    char _61[0x57];
    void* mb8;
    void* mc0;
    void* mc8;
    char _d0[0x8];
    C_fa1e50_4* md8;
    char _e0[0x10];
    std::__1::recursive_mutex mf0;
    char _f1[0x1f];
    C_fa1e50_1* m110;
};
struct C_fa1e50_1 {
    virtual void v0();
    virtual void v1();
};
struct C_fa1e50_4 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
void C_fa1e50::f_fa1e50() {
    sub_0fa1ed0();
    C_fa1e50_1* x0_1 = m110;
    m110 = nullptr;
    if (x0_1) {
        x0_1->v1();
    }
    mb8 = &data_1b59608;
    mf0.~recursive_mutex();
    md8->sub_00b0b60();
    mb8 = &data_1b59650;
    mc0 = &data_1b59698;
    mc8 = nullptr;
    m60.sub_0fa0460();
    m8.sub_0fa04b0();
}
}

namespace at_fa1ed0 {
struct C_fa1ed0;
struct C_fa1ed0_1;
struct C_fa1ed0_2;
struct C_fa1ed0 {
    void f_fa1ed0();
    unsigned char m0;
    char _1[0x10f];
    C_fa1ed0_1* m110;
};
struct C_fa1ed0_1 {
    C_fa1ed0_2* m0;
    void* m8;
};
struct C_fa1ed0_2 {
    char _0[0x8];
    void* m8;
};
void C_fa1ed0::f_fa1ed0() {
    __atomic_store_n(&m0, 1, __ATOMIC_RELEASE);
    nn::os::WaitThread((nn::os::ThreadType*)m110->m8);
    C_fa1ed0_1* x0_2 = m110;
    m110 = nullptr;
    if (x0_2) {
        ((void (*)(unsigned))x0_2->m0->m8)((unsigned)(unsigned long)x0_2);
    }
    nn::oe::SetOperationModeChangedNotificationEnabled(0);
    nn::oe::SetPerformanceModeChangedNotificationEnabled(0);
    nn::oe::SetResumeNotificationEnabled(0);
}
}

namespace at_fa1f30 {
struct C_fa1f30;
struct C_fa1f30_1;
struct C_fa1f30_2;
struct C_fa1f30 {
    void f_fa1f30();
    unsigned char m0;
    char _1[0x10f];
    C_fa1f30_1* m110;
};
struct C_fa1f30_1 {
    virtual void v0();
    virtual void v1();
};
struct C_fa1f30_2 {
    C_fa1f30* m0;
};
void sub_0fa2080(unsigned, void*);
void lib__ZN2nn2oe20SetFocusHandlingModeENS0_17FocusHandlingModeE(unsigned) __asm__("_ZN2nn2oe20SetFocusHandlingModeENS0_17FocusHandlingModeE");
void lib_operator_delete(void*) __asm__("operator delete");
C_fa1f30_1* lib_operator_new(unsigned long) __asm__("operator new");
void C_fa1f30::f_fa1f30() {
    C_fa1f30_1* x0_6;
    C_fa1f30_1* x0_7;
    C_fa1f30_2 fr8;
    nn::oe::SetPerformanceModeChangedNotificationEnabled(1);
    nn::oe::SetOperationModeChangedNotificationEnabled(1);
    lib__ZN2nn2oe20SetFocusHandlingModeENS0_17FocusHandlingModeE(2);
    nn::oe::SetResumeNotificationEnabled(1);
    __atomic_store_n(&m0, 0, __ATOMIC_RELEASE);
    x0_6 = (C_fa1f30_1*)::operator new(24);
    fr8.m0 = this;
    {
    auto c6_ = [&]() INLINE {
        ::operator delete(x0_6);
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0fa2080((unsigned)(unsigned long)x0_6, &fr8);
    c6.on = false;
    }
    x0_7 = m110;
    m110 = x0_6;
    if (x0_7) {
        x0_7->v1();
    }
}
}

namespace at_fa21b0 {
struct C_fa21b0 {
    void f_fa21b0();
    char _0[0x8];
    void* m8;
    void* m10;
};
void C_fa21b0::f_fa21b0() {
    ((void (*)(unsigned long))m8)((unsigned long)m10);
}
}

namespace at_fa21c0 {
struct C_fa21c0_1;
struct C_fa21c0;
struct C_fa21c0_1 {
    void sub_10e5060();
};
struct C_fa21c0 {
    void f_fa21c0();
    void* m0;
    C_fa21c0_1 m8;
    char _9[0x7];
    unsigned char m10;
    char _11[0xf];
    void* m20;
};
extern char data_1c30a90;
void C_fa21c0::f_fa21c0() {
    m0 = &data_1c30a90;
    if (m10 >> 0 & 1) {
        ::operator delete(m20);
    }
    m8.sub_10e5060();
}
}

namespace at_fa2230 {
struct C_fa2230_1;
struct C_fa2230;
struct C_fa2230_1 {
    void sub_10e0e60();
};
struct C_fa2230 {
    void sub_10e1020();
    void f_fa2230();
    char _0[0x60];
    C_fa2230_1 m60;
    char _61[0x8f];
    void* mf0;
    unsigned char mf8;
};
void C_fa2230::f_fa2230() {
    sub_10e1020();
    m60.sub_10e0e60();
    mf0 = nullptr;
    mf8 = 0;
}
}

namespace at_fa2260 {
struct C_fa2260 {
    void sub_0fa2280();
    void f_fa2260();
};
LOCAL void C_fa2260::f_fa2260() {
    sub_0fa2280();
}
}

namespace at_fa2280 {
struct C_fa2280 {
    void sub_10e1160();
    void f_fa2280();
    char _0[0xf0];
    void* mf0;
    unsigned char mf8;
};
extern nn::mem::StandardAllocator data_1cc3d00;
void C_fa2280::f_fa2280() {
    if (mf8 != 0) {
        sub_10e1160();
        data_1cc3d00.Free(mf0);
        mf8 = 0;
    }
}
}

namespace at_fa22c0 {
struct C_fa22c0_0;
struct C_fa22c0_1;
struct C_fa22c0_2;
struct C_fa22c0_5;
struct C_fa22c0_3;
struct C_fa22c0_4;
struct C_fa22c0_0 {
    char _0[0x8];
    void* m8;
};
struct C_fa22c0_1 {
    void* sub_10e1070(void*);
    void sub_10e10c0(void*, void*, void*);
    void sub_10e1360(unsigned);
    char _0[0x28];
    C_fa22c0_0* m28;
    char _30[0x10];
    unsigned m40;
    char _44[0x4];
    float m48;
    char _4c[0x94];
    C_fa22c0_0* me0;
    char _e8[0x8];
    void* mf0;
    unsigned char mf8;
};
struct C_fa22c0_2 {
    unsigned char m0;
};
struct C_fa22c0_5 {
    void sub_10e4ae0();
};
struct C_fa22c0_3 {
    void sub_10dfde0();
    char _0[0x610];
    C_fa22c0_5 m610;
    char _611[0x23f];
    void* m850;
    void* m858;
    void* m860;
    unsigned char m868;
};
struct C_fa22c0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0fa2590();
extern char data_1b50000;
extern C_fa22c0_1 data_1cab920;
extern C_fa22c0_2 data_1caba18;
extern C_fa22c0_3 data_1caba28;
extern C_fa22c0_4 data_1cac378;
extern nn::mem::StandardAllocator data_1cc3d00;
void f_fa22c0() {
    if (data_1caba18.m0 == 0) {
        if (!((unsigned long)__atomic_load_n(&data_1cac378.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac378) != 0) {
            data_1caba28.sub_10dfde0();
            data_1caba28.m610.sub_10e4ae0();
            data_1caba28.m868 = 0;
            data_1caba28.m860 = nullptr;
            data_1caba28.m858 = nullptr;
            data_1caba28.m850 = nullptr;
            sub_00001c0((void*)sub_0fa2590, &data_1caba28, &data_1b50000);
            __cxa_guard_release(&data_1cac378);
        }
        void* x21_1 = data_1cab920.sub_10e1070(&data_1caba28);
        void* x0_5 = data_1cc3d00.Allocate((unsigned long)x21_1, 4);
        data_1cab920.mf0 = x0_5;
        data_1cab920.sub_10e10c0(&data_1caba28, x0_5, x21_1);
        data_1cab920.sub_10e1360(0);
        C_fa22c0_0* x8_6 = data_1cab920.m28;
        data_1cab920.m40 = 32;
        data_1cab920.m48 = 5.6666665f;
        C_fa22c0_0* x10_3 = data_1cab920.me0;
        data_1cab920.me0 = x8_6;
        x10_3->m8 = &data_1cab920.m28;
        data_1cab920.m28->m8 = &data_1cab920.me0;
        data_1cab920.m28 = x10_3;
        data_1cab920.mf8 = 1;
    }
}
}

namespace at_fa2430 {
struct C_fa2430_0 {
    void sub_10e0700();
};
void f_fa2430(void* x0) {
    C_fa2430_0* x19_1 = (C_fa2430_0*)((char*)x0 - 208);
    x19_1->sub_10e0700();
    ::operator delete(x19_1);
}
}

namespace at_fa2580 {
struct C_fa2580 {
    void f_fa2580();
    unsigned char m0;
};
void C_fa2580::f_fa2580() {
    if (m0 != 0) {
        ((nn::mem::StandardAllocator*)this)->nn::mem::StandardAllocator::Finalize();
        return;
    }
}
}

namespace at_fa2590 {
struct C_fa2590_1;
struct C_fa2590;
struct C_fa2590_1 {
    void sub_10e4b40();
};
struct C_fa2590 {
    void sub_0fa25c0();
    void sub_10dfe40();
    void f_fa2590();
    char _0[0x610];
    C_fa2590_1 m610;
};
void C_fa2590::f_fa2590() {
    sub_0fa25c0();
    m610.sub_10e4b40();
    sub_10dfe40();
}
}

namespace at_fa25c0 {
struct C_fa25c0_1;
struct C_fa25c0;
struct C_fa25c0_1 {
    void sub_10e4ce0();
};
struct C_fa25c0 {
    void sub_10dfee0();
    void f_fa25c0();
    char _0[0x610];
    C_fa25c0_1 m610;
    char _611[0x23f];
    void* m850;
    void* m858;
    void* m860;
    unsigned char m868;
};
extern nn::mem::StandardAllocator data_1cc3d00;
void C_fa25c0::f_fa25c0() {
    if (m868 != 0) {
        m610.sub_10e4ce0();
        data_1cc3d00.Free(m860);
        data_1cc3d00.Free(m858);
        data_1cc3d00.Free(m850);
        sub_10dfee0();
        m868 = 0;
    }
}
}

namespace at_fa2630 {
struct C_fa2630_2;
struct C_fa2630_3;
struct C_fa2630_0;
struct C_fa2630_1;
struct C_fa2630_2 {
    unsigned sub_10ec070();
    unsigned sub_10ec0b0();
};
struct C_fa2630_3 {
    void* sub_10e4bc0(void*);
    void sub_10e4bf0(void*, void*, void*);
};
struct C_fa2630_0 {
    void sub_10dff50(void*);
    void sub_10e0230(void*, unsigned long);
    void sub_10e0300(void*, unsigned long);
    char _0[0x2a0];
    C_fa2630_2 m2a0;
    char _2a1[0x36f];
    C_fa2630_3 m610;
    char _611[0x23f];
    void* m850;
    void* m858;
    void* m860;
    unsigned char m868;
};
struct C_fa2630_1 {
    unsigned char m0;
};
extern C_fa2630_0 data_1caba28;
extern C_fa2630_1 data_1cac290;
extern nn::mem::StandardAllocator data_1cc3d00;
void f_fa2630(void* x0) {
    if (data_1cac290.m0 == 0) {
        data_1caba28.sub_10dff50(x0);
        unsigned long x21_1 = data_1caba28.m2a0.sub_10ec0b0();
        void* x0_5 = data_1cc3d00.Allocate(x21_1, 64);
        data_1caba28.m850 = x0_5;
        data_1caba28.sub_10e0230(x0_5, x21_1);
        unsigned long x20_2 = data_1caba28.m2a0.sub_10ec070();
        void* x0_10 = data_1cc3d00.Allocate(x20_2, 64);
        data_1caba28.m858 = x0_10;
        data_1caba28.sub_10e0300(x0_10, x20_2);
        void* x21_2 = data_1caba28.m610.sub_10e4bc0(&data_1caba28);
        void* x0_15 = data_1cc3d00.Allocate((unsigned long)x21_2, 8);
        data_1caba28.m860 = x0_15;
        data_1caba28.m610.sub_10e4bf0(&data_1caba28, x0_15, x21_2);
        data_1caba28.m868 = 1;
    }
}
}

namespace at_fa2720 {
struct C_fa2720_1;
struct C_fa2720_2;
struct C_fa2720;
struct C_fa2720_1 {
    void sub_1114120();
};
struct C_fa2720_2 {
    void sub_11137c0();
};
struct C_fa2720 {
    void sub_1114dc0();
    void f_fa2720();
    char _0[0x98];
    C_fa2720_1 m98;
    char _99[0xa7];
    C_fa2720_2 m140;
    char _141[0x87];
    void* m1c8;
    void* m1d0;
    void* m1d8;
};
void C_fa2720::f_fa2720() {
    sub_1114dc0();
    m98.sub_1114120();
    m140.sub_11137c0();
    m1c8 = nullptr;
    m1d8 = nullptr;
    m1d0 = nullptr;
}
}

namespace at_fa2760 {
struct C_fa2760;
struct C_fa2760_1;
struct C_fa2760 {
    void f_fa2760();
    signed char m0;
    signed char m1;
    signed char m2;
    signed char m3;
    float m4;
    void* m8;
    void* m10;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
};
struct C_fa2760_1 {
    void sub_1113780(unsigned);
    void* sub_1114eb0();
    void sub_1115330(unsigned);
    void sub_1115440(unsigned);
    void sub_11154b0(void*);
    void sub_1115540(unsigned);
    void sub_11155b0(float);
    void sub_1115620(void*);
    void sub_11156c0(float);
    void sub_1115730(float);
    void sub_11157a0(float);
    void sub_1115810(float);
    void sub_1115880(float);
    void sub_11158f0(unsigned);
    char _0[0x1c8];
    void* m1c8;
};
void sub_10e73f0(unsigned, void*, void*, void*);
extern char data_16af000;
extern char data_16b00f0;
extern char data_1702974;
extern C_fa2760_1 data_1cac798;
extern nn::mem::StandardAllocator data_1cc3d48;
void C_fa2760::f_fa2760() {
    data_1cac798.sub_1115330(*(unsigned*)((char*)&data_16af000 + ((long)m0 << 2)));
    data_1cac798.sub_1113780(*(unsigned*)((char*)&data_16b00f0 + ((long)m1 << 2)));
    data_1cac798.sub_1115440(*(unsigned*)((char*)&data_1702974 + ((long)m2 << 2)));
    data_1cac798.sub_1115540(*(unsigned*)((char*)&data_1702974 + ((long)m3 << 2)));
    data_1cac798.sub_11155b0(m4);
    data_1cac798.sub_1115620(m8);
    data_1cac798.sub_11154b0(m10);
    data_1cac798.sub_11156c0(m18);
    data_1cac798.sub_1115730(m1c);
    data_1cac798.sub_11157a0(m20);
    data_1cac798.sub_1115810(m24);
    data_1cac798.sub_1115880(m28);
    data_1cac798.sub_11158f0(1);
    void* x20_2 = data_1cac798.sub_1114eb0();
    void* x0_18 = data_1cc3d48.Allocate((unsigned long)x20_2, 64);
    data_1cac798.m1c8 = x0_18;
    sub_10e73f0(0, &data_1cac798, x0_18, x20_2);
}
}

namespace at_fa2890 {
struct C_fa2890_0 {
    void* m0;
};
void sub_10e7440(unsigned);
extern C_fa2890_0 data_1cac960;
extern nn::mem::StandardAllocator data_1cc3d48;
void f_fa2890() {
    sub_10e7440(0);
    data_1cc3d48.Free(data_1cac960.m0);
}
}

namespace at_fa28c0 {
struct C_fa28c0;
struct C_fa28c0_1;
struct C_fa28c0 {
    void f_fa28c0();
    signed char m0;
    signed char m1;
    char _2[0x2];
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    float m18;
    float m1c;
    void* m20;
    float m28;
    char _2c[0x4];
    void* m30;
    float m38;
    float m3c;
    float m40;
    float m44;
};
struct C_fa28c0_1 {
    void sub_1113780(unsigned);
    void* sub_1114220();
    void sub_1114690(unsigned);
    void sub_11147a0(float);
    void sub_1114810(float);
    void sub_1114880(void*);
    void sub_1114920(float);
    void sub_1114990(float);
    void sub_1114a00(void*);
    void sub_1114a90(float);
    void sub_1114b00(void*);
    void sub_1114b90(float);
    void sub_1114c00(float);
    void sub_1114c70(float);
    void sub_1114ce0(float);
    void sub_1114d50(unsigned);
    char _0[0x138];
    void* m138;
};
void sub_10e73f0(unsigned, void*, void*, void*);
extern char data_16af000;
extern char data_16b00f0;
extern C_fa28c0_1 data_1cac830;
extern nn::mem::StandardAllocator data_1cc3d48;
void C_fa28c0::f_fa28c0() {
    data_1cac830.sub_1114690(*(unsigned*)((char*)&data_16af000 + ((long)m0 << 2)));
    data_1cac830.sub_1113780(*(unsigned*)((char*)&data_16b00f0 + ((long)m1 << 2)));
    data_1cac830.sub_11147a0(m4);
    data_1cac830.sub_1114810(m8);
    data_1cac830.sub_1114880(m10);
    data_1cac830.sub_1114920(m18);
    data_1cac830.sub_1114990(m1c);
    data_1cac830.sub_1114a00(m20);
    data_1cac830.sub_1114a90(m28);
    data_1cac830.sub_1114b00(m30);
    data_1cac830.sub_1114b90(m38);
    data_1cac830.sub_1114c00(m3c);
    data_1cac830.sub_1114c70(m40);
    data_1cac830.sub_1114ce0(m44);
    data_1cac830.sub_1114d50(1);
    void* x20_2 = data_1cac830.sub_1114220();
    void* x0_20 = data_1cc3d48.Allocate((unsigned long)x20_2, 64);
    data_1cac830.m138 = x0_20;
    sub_10e73f0(0, &data_1cac830, x0_20, x20_2);
}
}

namespace at_fa29f0 {
struct C_fa29f0_0 {
    void* m0;
};
void sub_10e7440(unsigned);
extern C_fa29f0_0 data_1cac968;
extern nn::mem::StandardAllocator data_1cc3d48;
void f_fa29f0() {
    sub_10e7440(0);
    data_1cc3d48.Free(data_1cac968.m0);
}
}

namespace at_fa2a20 {
struct C_fa2a20;
struct C_fa2a20_1;
struct C_fa2a20 {
    void f_fa2a20();
    signed char m0;
    signed char m1;
    char _2[0x6];
    void* m8;
    float m10;
    char _14[0x4];
    void* m18;
    float m20;
    float m24;
    float m28;
    float m2c;
};
struct C_fa2a20_1 {
    void sub_1113780(unsigned);
    void* sub_11138a0();
    void sub_1113cc0(unsigned);
    void sub_1113dd0(void*);
    void sub_1113df0(void*);
    void sub_1113e80(float);
    void sub_1113ef0(float);
    void sub_1113f60(float);
    void sub_1113fd0(float);
    void sub_1114040(float);
    void sub_11140b0(unsigned);
    char _0[0x98];
    void* m98;
};
void sub_10e73f0(unsigned, void*, void*, void*);
extern char data_16af000;
extern char data_16b00f0;
extern C_fa2a20_1 data_1cac8d8;
extern nn::mem::StandardAllocator data_1cc3d48;
void C_fa2a20::f_fa2a20() {
    data_1cac8d8.sub_1113cc0(*(unsigned*)((char*)&data_16af000 + ((long)m0 << 2)));
    data_1cac8d8.sub_1113780(*(unsigned*)((char*)&data_16b00f0 + ((long)m1 << 2)));
    data_1cac8d8.sub_1113dd0(m8);
    data_1cac8d8.sub_1113ef0(m10);
    data_1cac8d8.sub_1113df0(m18);
    data_1cac8d8.sub_1113e80(m20);
    data_1cac8d8.sub_1113f60(m24);
    data_1cac8d8.sub_1113fd0(m28);
    data_1cac8d8.sub_1114040(m2c);
    data_1cac8d8.sub_11140b0(1);
    void* x20_2 = data_1cac8d8.sub_11138a0();
    void* x0_15 = data_1cc3d48.Allocate((unsigned long)x20_2, 64);
    data_1cac8d8.m98 = x0_15;
    sub_10e73f0(1, &data_1cac8d8, x0_15, x20_2);
}
}

namespace at_fa2b10 {
struct C_fa2b10_0 {
    void* m0;
};
void sub_10e7440(unsigned);
extern C_fa2b10_0 data_1cac970;
extern nn::mem::StandardAllocator data_1cc3d48;
void f_fa2b10() {
    sub_10e7440(1);
    data_1cc3d48.Free(data_1cac970.m0);
}
}

namespace at_fa2b40 {
struct C_fa2b40 {
    void sub_10e51c0();
    void f_fa2b40();
    char _0[0x50];
    void* m50;
    unsigned char m58;
};
extern nn::mem::StandardAllocator data_1cc3d00;
void C_fa2b40::f_fa2b40() {
    if (m58 != 0) {
        sub_10e51c0();
        data_1cc3d00.Free(m50);
        m58 = 0;
    }
}
}

namespace at_fa2bb0 {
struct C_fa2bb0 {
    void sub_10e33b0();
    void f_fa2bb0();
    char _0[0x310];
    void* m310;
    void* m318;
    void* m320;
    unsigned char m328;
};
extern nn::mem::StandardAllocator data_1cc3d00;
extern nn::mem::StandardAllocator data_1cc3d48;
void C_fa2bb0::f_fa2bb0() {
    if (m328 != 0) {
        sub_10e33b0();
        data_1cc3d00.Free(m320);
        data_1cc3d48.Free(m318);
        data_1cc3d48.Free(m310);
        m328 = 0;
    }
}
}

namespace at_fa2df0 {
struct C_fa2df0_1;
struct C_fa2df0_96;
struct C_fa2df0_95;
struct C_fa2df0_94;
struct C_fa2df0_93;
struct C_fa2df0_92;
struct C_fa2df0_91;
struct C_fa2df0_90;
struct C_fa2df0_89;
struct C_fa2df0_88;
struct C_fa2df0_87;
struct C_fa2df0_86;
struct C_fa2df0_85;
struct C_fa2df0_84;
struct C_fa2df0_83;
struct C_fa2df0_82;
struct C_fa2df0_81;
struct C_fa2df0_80;
struct C_fa2df0_79;
struct C_fa2df0_78;
struct C_fa2df0_77;
struct C_fa2df0_76;
struct C_fa2df0_75;
struct C_fa2df0_74;
struct C_fa2df0_73;
struct C_fa2df0_72;
struct C_fa2df0_71;
struct C_fa2df0_70;
struct C_fa2df0_69;
struct C_fa2df0_68;
struct C_fa2df0_67;
struct C_fa2df0_66;
struct C_fa2df0_65;
struct C_fa2df0_64;
struct C_fa2df0_63;
struct C_fa2df0_62;
struct C_fa2df0_61;
struct C_fa2df0_60;
struct C_fa2df0_59;
struct C_fa2df0_58;
struct C_fa2df0_57;
struct C_fa2df0_56;
struct C_fa2df0_55;
struct C_fa2df0_54;
struct C_fa2df0_53;
struct C_fa2df0_52;
struct C_fa2df0_51;
struct C_fa2df0_50;
struct C_fa2df0_49;
struct C_fa2df0_48;
struct C_fa2df0_47;
struct C_fa2df0_46;
struct C_fa2df0_45;
struct C_fa2df0_44;
struct C_fa2df0_43;
struct C_fa2df0_42;
struct C_fa2df0_41;
struct C_fa2df0_40;
struct C_fa2df0_39;
struct C_fa2df0_38;
struct C_fa2df0_37;
struct C_fa2df0_36;
struct C_fa2df0_35;
struct C_fa2df0_34;
struct C_fa2df0_33;
struct C_fa2df0_32;
struct C_fa2df0_31;
struct C_fa2df0_30;
struct C_fa2df0_29;
struct C_fa2df0_28;
struct C_fa2df0_27;
struct C_fa2df0_26;
struct C_fa2df0_25;
struct C_fa2df0_24;
struct C_fa2df0_23;
struct C_fa2df0_22;
struct C_fa2df0_21;
struct C_fa2df0_20;
struct C_fa2df0_19;
struct C_fa2df0_18;
struct C_fa2df0_17;
struct C_fa2df0_16;
struct C_fa2df0_15;
struct C_fa2df0_14;
struct C_fa2df0_13;
struct C_fa2df0_12;
struct C_fa2df0_11;
struct C_fa2df0_10;
struct C_fa2df0_9;
struct C_fa2df0_8;
struct C_fa2df0_7;
struct C_fa2df0_6;
struct C_fa2df0_5;
struct C_fa2df0_4;
struct C_fa2df0_3;
struct C_fa2df0_2;
struct C_fa2df0;
struct C_fa2df0_1 {
    void sub_0fa21c0();
};
struct C_fa2df0_96 {
    void sub_0fa21c0();
};
struct C_fa2df0_95 {
    void sub_0fa21c0();
};
struct C_fa2df0_94 {
    void sub_0fa21c0();
};
struct C_fa2df0_93 {
    void sub_0fa21c0();
};
struct C_fa2df0_92 {
    void sub_0fa21c0();
};
struct C_fa2df0_91 {
    void sub_0fa21c0();
};
struct C_fa2df0_90 {
    void sub_0fa21c0();
};
struct C_fa2df0_89 {
    void sub_0fa21c0();
};
struct C_fa2df0_88 {
    void sub_0fa21c0();
};
struct C_fa2df0_87 {
    void sub_0fa21c0();
};
struct C_fa2df0_86 {
    void sub_0fa21c0();
};
struct C_fa2df0_85 {
    void sub_0fa21c0();
};
struct C_fa2df0_84 {
    void sub_0fa21c0();
};
struct C_fa2df0_83 {
    void sub_0fa21c0();
};
struct C_fa2df0_82 {
    void sub_0fa21c0();
};
struct C_fa2df0_81 {
    void sub_0fa21c0();
};
struct C_fa2df0_80 {
    void sub_0fa21c0();
};
struct C_fa2df0_79 {
    void sub_0fa21c0();
};
struct C_fa2df0_78 {
    void sub_0fa21c0();
};
struct C_fa2df0_77 {
    void sub_0fa21c0();
};
struct C_fa2df0_76 {
    void sub_0fa21c0();
};
struct C_fa2df0_75 {
    void sub_0fa21c0();
};
struct C_fa2df0_74 {
    void sub_0fa21c0();
};
struct C_fa2df0_73 {
    void sub_0fa21c0();
};
struct C_fa2df0_72 {
    void sub_0fa21c0();
};
struct C_fa2df0_71 {
    void sub_0fa21c0();
};
struct C_fa2df0_70 {
    void sub_0fa21c0();
};
struct C_fa2df0_69 {
    void sub_0fa21c0();
};
struct C_fa2df0_68 {
    void sub_0fa21c0();
};
struct C_fa2df0_67 {
    void sub_0fa21c0();
};
struct C_fa2df0_66 {
    void sub_0fa21c0();
};
struct C_fa2df0_65 {
    void sub_0fa21c0();
};
struct C_fa2df0_64 {
    void sub_0fa21c0();
};
struct C_fa2df0_63 {
    void sub_0fa21c0();
};
struct C_fa2df0_62 {
    void sub_0fa21c0();
};
struct C_fa2df0_61 {
    void sub_0fa21c0();
};
struct C_fa2df0_60 {
    void sub_0fa21c0();
};
struct C_fa2df0_59 {
    void sub_0fa21c0();
};
struct C_fa2df0_58 {
    void sub_0fa21c0();
};
struct C_fa2df0_57 {
    void sub_0fa21c0();
};
struct C_fa2df0_56 {
    void sub_0fa21c0();
};
struct C_fa2df0_55 {
    void sub_0fa21c0();
};
struct C_fa2df0_54 {
    void sub_0fa21c0();
};
struct C_fa2df0_53 {
    void sub_0fa21c0();
};
struct C_fa2df0_52 {
    void sub_0fa21c0();
};
struct C_fa2df0_51 {
    void sub_0fa21c0();
};
struct C_fa2df0_50 {
    void sub_0fa21c0();
};
struct C_fa2df0_49 {
    void sub_0fa21c0();
};
struct C_fa2df0_48 {
    void sub_0fa21c0();
};
struct C_fa2df0_47 {
    void sub_0fa21c0();
};
struct C_fa2df0_46 {
    void sub_0fa21c0();
};
struct C_fa2df0_45 {
    void sub_0fa21c0();
};
struct C_fa2df0_44 {
    void sub_0fa21c0();
};
struct C_fa2df0_43 {
    void sub_0fa21c0();
};
struct C_fa2df0_42 {
    void sub_0fa21c0();
};
struct C_fa2df0_41 {
    void sub_0fa21c0();
};
struct C_fa2df0_40 {
    void sub_0fa21c0();
};
struct C_fa2df0_39 {
    void sub_0fa21c0();
};
struct C_fa2df0_38 {
    void sub_0fa21c0();
};
struct C_fa2df0_37 {
    void sub_0fa21c0();
};
struct C_fa2df0_36 {
    void sub_0fa21c0();
};
struct C_fa2df0_35 {
    void sub_0fa21c0();
};
struct C_fa2df0_34 {
    void sub_0fa21c0();
};
struct C_fa2df0_33 {
    void sub_0fa21c0();
};
struct C_fa2df0_32 {
    void sub_0fa21c0();
};
struct C_fa2df0_31 {
    void sub_0fa21c0();
};
struct C_fa2df0_30 {
    void sub_0fa21c0();
};
struct C_fa2df0_29 {
    void sub_0fa21c0();
};
struct C_fa2df0_28 {
    void sub_0fa21c0();
};
struct C_fa2df0_27 {
    void sub_0fa21c0();
};
struct C_fa2df0_26 {
    void sub_0fa21c0();
};
struct C_fa2df0_25 {
    void sub_0fa21c0();
};
struct C_fa2df0_24 {
    void sub_0fa21c0();
};
struct C_fa2df0_23 {
    void sub_0fa21c0();
};
struct C_fa2df0_22 {
    void sub_0fa21c0();
};
struct C_fa2df0_21 {
    void sub_0fa21c0();
};
struct C_fa2df0_20 {
    void sub_0fa21c0();
};
struct C_fa2df0_19 {
    void sub_0fa21c0();
};
struct C_fa2df0_18 {
    void sub_0fa21c0();
};
struct C_fa2df0_17 {
    void sub_0fa21c0();
};
struct C_fa2df0_16 {
    void sub_0fa21c0();
};
struct C_fa2df0_15 {
    void sub_0fa21c0();
};
struct C_fa2df0_14 {
    void sub_0fa21c0();
};
struct C_fa2df0_13 {
    void sub_0fa21c0();
};
struct C_fa2df0_12 {
    void sub_0fa21c0();
};
struct C_fa2df0_11 {
    void sub_0fa21c0();
};
struct C_fa2df0_10 {
    void sub_0fa21c0();
};
struct C_fa2df0_9 {
    void sub_0fa21c0();
};
struct C_fa2df0_8 {
    void sub_0fa21c0();
};
struct C_fa2df0_7 {
    void sub_0fa21c0();
};
struct C_fa2df0_6 {
    void sub_0fa21c0();
};
struct C_fa2df0_5 {
    void sub_0fa21c0();
};
struct C_fa2df0_4 {
    void sub_0fa21c0();
};
struct C_fa2df0_3 {
    void sub_0fa21c0();
};
struct C_fa2df0_2 {
    void sub_0fa21c0();
};
struct C_fa2df0 {
    void f_fa2df0();
    char _0[0x8];
    C_fa2df0_1 m8;
    char _9[0x67];
    C_fa2df0_2 m70;
    char _71[0x67];
    C_fa2df0_3 md8;
    char _d9[0x67];
    C_fa2df0_4 m140;
    char _141[0x67];
    C_fa2df0_5 m1a8;
    char _1a9[0x67];
    C_fa2df0_6 m210;
    char _211[0x67];
    C_fa2df0_7 m278;
    char _279[0x67];
    C_fa2df0_8 m2e0;
    char _2e1[0x67];
    C_fa2df0_9 m348;
    char _349[0x67];
    C_fa2df0_10 m3b0;
    char _3b1[0x67];
    C_fa2df0_11 m418;
    char _419[0x67];
    C_fa2df0_12 m480;
    char _481[0x67];
    C_fa2df0_13 m4e8;
    char _4e9[0x67];
    C_fa2df0_14 m550;
    char _551[0x67];
    C_fa2df0_15 m5b8;
    char _5b9[0x67];
    C_fa2df0_16 m620;
    char _621[0x67];
    C_fa2df0_17 m688;
    char _689[0x67];
    C_fa2df0_18 m6f0;
    char _6f1[0x67];
    C_fa2df0_19 m758;
    char _759[0x67];
    C_fa2df0_20 m7c0;
    char _7c1[0x67];
    C_fa2df0_21 m828;
    char _829[0x67];
    C_fa2df0_22 m890;
    char _891[0x67];
    C_fa2df0_23 m8f8;
    char _8f9[0x67];
    C_fa2df0_24 m960;
    char _961[0x67];
    C_fa2df0_25 m9c8;
    char _9c9[0x67];
    C_fa2df0_26 ma30;
    char _a31[0x67];
    C_fa2df0_27 ma98;
    char _a99[0x67];
    C_fa2df0_28 mb00;
    char _b01[0x67];
    C_fa2df0_29 mb68;
    char _b69[0x67];
    C_fa2df0_30 mbd0;
    char _bd1[0x67];
    C_fa2df0_31 mc38;
    char _c39[0x67];
    C_fa2df0_32 mca0;
    char _ca1[0x67];
    C_fa2df0_33 md08;
    char _d09[0x67];
    C_fa2df0_34 md70;
    char _d71[0x67];
    C_fa2df0_35 mdd8;
    char _dd9[0x67];
    C_fa2df0_36 me40;
    char _e41[0x67];
    C_fa2df0_37 mea8;
    char _ea9[0x67];
    C_fa2df0_38 mf10;
    char _f11[0x67];
    C_fa2df0_39 mf78;
    char _f79[0x67];
    C_fa2df0_40 mfe0;
    char _fe1[0x67];
    C_fa2df0_41 m1048;
    char _1049[0x67];
    C_fa2df0_42 m10b0;
    char _10b1[0x67];
    C_fa2df0_43 m1118;
    char _1119[0x67];
    C_fa2df0_44 m1180;
    char _1181[0x67];
    C_fa2df0_45 m11e8;
    char _11e9[0x67];
    C_fa2df0_46 m1250;
    char _1251[0x67];
    C_fa2df0_47 m12b8;
    char _12b9[0x67];
    C_fa2df0_48 m1320;
    char _1321[0x67];
    C_fa2df0_49 m1388;
    char _1389[0x67];
    C_fa2df0_50 m13f0;
    char _13f1[0x67];
    C_fa2df0_51 m1458;
    char _1459[0x67];
    C_fa2df0_52 m14c0;
    char _14c1[0x67];
    C_fa2df0_53 m1528;
    char _1529[0x67];
    C_fa2df0_54 m1590;
    char _1591[0x67];
    C_fa2df0_55 m15f8;
    char _15f9[0x67];
    C_fa2df0_56 m1660;
    char _1661[0x67];
    C_fa2df0_57 m16c8;
    char _16c9[0x67];
    C_fa2df0_58 m1730;
    char _1731[0x67];
    C_fa2df0_59 m1798;
    char _1799[0x67];
    C_fa2df0_60 m1800;
    char _1801[0x67];
    C_fa2df0_61 m1868;
    char _1869[0x67];
    C_fa2df0_62 m18d0;
    char _18d1[0x67];
    C_fa2df0_63 m1938;
    char _1939[0x67];
    C_fa2df0_64 m19a0;
    char _19a1[0x67];
    C_fa2df0_65 m1a08;
    char _1a09[0x67];
    C_fa2df0_66 m1a70;
    char _1a71[0x67];
    C_fa2df0_67 m1ad8;
    char _1ad9[0x67];
    C_fa2df0_68 m1b40;
    char _1b41[0x67];
    C_fa2df0_69 m1ba8;
    char _1ba9[0x67];
    C_fa2df0_70 m1c10;
    char _1c11[0x67];
    C_fa2df0_71 m1c78;
    char _1c79[0x67];
    C_fa2df0_72 m1ce0;
    char _1ce1[0x67];
    C_fa2df0_73 m1d48;
    char _1d49[0x67];
    C_fa2df0_74 m1db0;
    char _1db1[0x67];
    C_fa2df0_75 m1e18;
    char _1e19[0x67];
    C_fa2df0_76 m1e80;
    char _1e81[0x67];
    C_fa2df0_77 m1ee8;
    char _1ee9[0x67];
    C_fa2df0_78 m1f50;
    char _1f51[0x67];
    C_fa2df0_79 m1fb8;
    char _1fb9[0x67];
    C_fa2df0_80 m2020;
    char _2021[0x67];
    C_fa2df0_81 m2088;
    char _2089[0x67];
    C_fa2df0_82 m20f0;
    char _20f1[0x67];
    C_fa2df0_83 m2158;
    char _2159[0x67];
    C_fa2df0_84 m21c0;
    char _21c1[0x67];
    C_fa2df0_85 m2228;
    char _2229[0x67];
    C_fa2df0_86 m2290;
    char _2291[0x67];
    C_fa2df0_87 m22f8;
    char _22f9[0x67];
    C_fa2df0_88 m2360;
    char _2361[0x67];
    C_fa2df0_89 m23c8;
    char _23c9[0x67];
    C_fa2df0_90 m2430;
    char _2431[0x67];
    C_fa2df0_91 m2498;
    char _2499[0x67];
    C_fa2df0_92 m2500;
    char _2501[0x67];
    C_fa2df0_93 m2568;
    char _2569[0x67];
    C_fa2df0_94 m25d0;
    char _25d1[0x67];
    C_fa2df0_95 m2638;
    char _2639[0x67];
    C_fa2df0_96 m26a0;
    char _26a1[0x67];
    void* m2708;
    void* m2710;
    char _2718[0x8];
    void* m2720;
    void* m2728;
    char _2730[0x8];
    void* m2738;
    void* m2740;
};
void C_fa2df0::f_fa2df0() {
    void* x0_1 = m2738;
    if (x0_1) {
        m2740 = x0_1;
        ::operator delete(x0_1);
    }
    void* x0_2 = m2720;
    if (x0_2) {
        m2728 = x0_2;
        ::operator delete(x0_2);
    }
    void* x0_3 = m2708;
    if (x0_3) {
        m2710 = x0_3;
        ::operator delete(x0_3);
    }
    C_fa2df0_1* x20_1 = &m8;
    m26a0.sub_0fa21c0();
    m2638.sub_0fa21c0();
    m25d0.sub_0fa21c0();
    m2568.sub_0fa21c0();
    m2500.sub_0fa21c0();
    m2498.sub_0fa21c0();
    m2430.sub_0fa21c0();
    m23c8.sub_0fa21c0();
    m2360.sub_0fa21c0();
    m22f8.sub_0fa21c0();
    m2290.sub_0fa21c0();
    m2228.sub_0fa21c0();
    m21c0.sub_0fa21c0();
    m2158.sub_0fa21c0();
    m20f0.sub_0fa21c0();
    m2088.sub_0fa21c0();
    m2020.sub_0fa21c0();
    m1fb8.sub_0fa21c0();
    m1f50.sub_0fa21c0();
    m1ee8.sub_0fa21c0();
    m1e80.sub_0fa21c0();
    m1e18.sub_0fa21c0();
    m1db0.sub_0fa21c0();
    m1d48.sub_0fa21c0();
    m1ce0.sub_0fa21c0();
    m1c78.sub_0fa21c0();
    m1c10.sub_0fa21c0();
    m1ba8.sub_0fa21c0();
    m1b40.sub_0fa21c0();
    m1ad8.sub_0fa21c0();
    m1a70.sub_0fa21c0();
    m1a08.sub_0fa21c0();
    m19a0.sub_0fa21c0();
    m1938.sub_0fa21c0();
    m18d0.sub_0fa21c0();
    m1868.sub_0fa21c0();
    m1800.sub_0fa21c0();
    m1798.sub_0fa21c0();
    m1730.sub_0fa21c0();
    m16c8.sub_0fa21c0();
    m1660.sub_0fa21c0();
    m15f8.sub_0fa21c0();
    m1590.sub_0fa21c0();
    m1528.sub_0fa21c0();
    m14c0.sub_0fa21c0();
    m1458.sub_0fa21c0();
    m13f0.sub_0fa21c0();
    m1388.sub_0fa21c0();
    m1320.sub_0fa21c0();
    m12b8.sub_0fa21c0();
    m1250.sub_0fa21c0();
    m11e8.sub_0fa21c0();
    m1180.sub_0fa21c0();
    m1118.sub_0fa21c0();
    m10b0.sub_0fa21c0();
    m1048.sub_0fa21c0();
    mfe0.sub_0fa21c0();
    mf78.sub_0fa21c0();
    mf10.sub_0fa21c0();
    mea8.sub_0fa21c0();
    me40.sub_0fa21c0();
    mdd8.sub_0fa21c0();
    md70.sub_0fa21c0();
    md08.sub_0fa21c0();
    mca0.sub_0fa21c0();
    mc38.sub_0fa21c0();
    mbd0.sub_0fa21c0();
    mb68.sub_0fa21c0();
    mb00.sub_0fa21c0();
    ma98.sub_0fa21c0();
    ma30.sub_0fa21c0();
    m9c8.sub_0fa21c0();
    m960.sub_0fa21c0();
    m8f8.sub_0fa21c0();
    m890.sub_0fa21c0();
    m828.sub_0fa21c0();
    m7c0.sub_0fa21c0();
    m758.sub_0fa21c0();
    m6f0.sub_0fa21c0();
    m688.sub_0fa21c0();
    m620.sub_0fa21c0();
    m5b8.sub_0fa21c0();
    m550.sub_0fa21c0();
    m4e8.sub_0fa21c0();
    m480.sub_0fa21c0();
    m418.sub_0fa21c0();
    m3b0.sub_0fa21c0();
    m348.sub_0fa21c0();
    m2e0.sub_0fa21c0();
    m278.sub_0fa21c0();
    m210.sub_0fa21c0();
    m1a8.sub_0fa21c0();
    m140.sub_0fa21c0();
    md8.sub_0fa21c0();
    m70.sub_0fa21c0();
    x20_1->sub_0fa21c0();
}
}

namespace at_fa3320 {
struct C_fa3320;
struct C_fa3320_1;
struct C_fa3320_2;
struct C_fa3320_12;
struct C_fa3320_3;
struct C_fa3320_4;
struct C_fa3320_5;
struct C_fa3320_6;
struct C_fa3320_7;
struct C_fa3320_8;
struct C_fa3320_9;
struct C_fa3320_10;
struct C_fa3320_11;
struct C_fa3320 {
    void f_fa3320();
    unsigned char m0;
};
struct C_fa3320_1 {
    void sub_0fa2230();
    void sub_0fa2280();
};
struct C_fa3320_2 {
    unsigned char m0;
};
struct C_fa3320_12 {
    void sub_10e4ae0();
};
struct C_fa3320_3 {
    void sub_0fa25c0();
    void sub_10dfde0();
    char _0[0x610];
    C_fa3320_12 m610;
    char _611[0x23f];
    void* m850;
    void* m858;
    void* m860;
    unsigned char m868;
};
struct C_fa3320_4 {
    unsigned char m0;
};
struct C_fa3320_5 {
    void sub_0fa2bb0();
    void sub_10e3130();
    char _0[0x310];
    void* m310;
    void* m318;
    void* m320;
    unsigned char m328;
};
struct C_fa3320_6 {
    unsigned char m0;
};
struct C_fa3320_7 {
    void sub_0fa3890();
};
struct C_fa3320_8 {
    void sub_0fa43b0();
};
struct C_fa3320_9 {
    void sub_0fa3980();
};
struct C_fa3320_10 {
    unsigned char m0;
};
struct C_fa3320_11 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0fa2260();
void sub_0fa2590();
void sub_0fa2b80();
void sub_0fa2df0();
void sub_0fa3220();
void sub_0fa3580();
extern char data_1b50000;
extern C_fa3320_1 data_1cab920;
extern C_fa3320_2 data_1caba20;
extern C_fa3320_3 data_1caba28;
extern C_fa3320_4 data_1cac378;
extern C_fa3320_5 data_1cac460;
extern C_fa3320_6 data_1cac790;
extern nn::mem::StandardAllocator data_1cc3d00;
extern nn::mem::StandardAllocator data_1cc3d48;
extern C_fa3320_7 data_1cc3d90;
extern C_fa3320_8 data_1cc3e38;
extern C_fa3320_9 data_1cc6588;
extern C_fa3320_10 data_1cc6d70;
extern C_fa3320_11 data_1cc6d78;
void C_fa3320::f_fa3320() {
    if (m0 != 0) {
        if (!((unsigned long)__atomic_load_n(&data_1cc6d70.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6d70) != 0) {
            data_1cc6588.sub_0fa3980();
            sub_00001c0((void*)sub_0fa3220, &data_1cc6588, &data_1b50000);
            __cxa_guard_release(&data_1cc6d70);
        }
        if (!((unsigned long)__atomic_load_n(&data_1cc6d78.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6d78) != 0) {
            data_1cc3e38.sub_0fa43b0();
            sub_00001c0((void*)sub_0fa2df0, &data_1cc3e38, &data_1b50000);
            __cxa_guard_release(&data_1cc6d78);
        }
        if (!((unsigned long)__atomic_load_n(&data_1caba20.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1caba20) != 0) {
            data_1cab920.sub_0fa2230();
            sub_00001c0((void*)sub_0fa2260, &data_1cab920, &data_1b50000);
            __cxa_guard_release(&data_1caba20);
        }
        data_1cab920.sub_0fa2280();
        if (!((unsigned long)__atomic_load_n(&data_1cac790.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac790) != 0) {
            data_1cac460.sub_10e3130();
            data_1cac460.m328 = 0;
            data_1cac460.m320 = nullptr;
            data_1cac460.m318 = nullptr;
            data_1cac460.m310 = nullptr;
            sub_00001c0((void*)sub_0fa2b80, &data_1cac460, &data_1b50000);
            __cxa_guard_release(&data_1cac790);
        }
        data_1cac460.sub_0fa2bb0();
        if (!((unsigned long)__atomic_load_n(&data_1cac378.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac378) != 0) {
            data_1caba28.sub_10dfde0();
            data_1caba28.m610.sub_10e4ae0();
            data_1caba28.m868 = 0;
            data_1caba28.m860 = nullptr;
            data_1caba28.m858 = nullptr;
            data_1caba28.m850 = nullptr;
            sub_00001c0((void*)sub_0fa2590, &data_1caba28, &data_1b50000);
            __cxa_guard_release(&data_1cac378);
        }
        data_1caba28.sub_0fa25c0();
        sub_0fa3580();
        data_1cc3d90.sub_0fa3890();
        data_1cc3d00.Finalize();
        data_1cc3d48.Finalize();
        m0 = 0;
    }
}
}

namespace at_fa3580 {
struct C_fa3580_0;
struct C_fa3580_1;
struct C_fa3580_0 {
    void sub_10e65a0();
    char _0[0xa0];
    void* ma0;
};
struct C_fa3580_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0fa3870();
extern char data_1b50000;
extern C_fa3580_0 data_1cc3d90;
extern C_fa3580_1 data_1cc6d80;
void f_fa3580() {
    if ((unsigned long)__atomic_load_n(&data_1cc6d80.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cc6d80) == 0) {
        return;
    }
    data_1cc3d90.sub_10e65a0();
    data_1cc3d90.ma0 = nullptr;
    sub_00001c0((void*)sub_0fa3870, &data_1cc3d90, &data_1b50000);
    __cxa_guard_release(&data_1cc6d80);
}
}

namespace at_fa3890 {
struct C_fa3890_1;
struct C_fa3890;
struct C_fa3890_1 {
    void sub_10e7390();
};
struct C_fa3890 {
    void f_fa3890();
    char _0[0x98];
    C_fa3890_1 m98;
    char _99[0x7];
    void* ma0;
};
void sub_10e71c0();
unsigned sub_10e7340();
extern nn::mem::StandardAllocator data_1cc3d00;
void C_fa3890::f_fa3890() {
    if (sub_10e7340() >> 0 & 1) {
        m98.sub_10e7390();
        sub_10e71c0();
        data_1cc3d00.Free(ma0);
        return;
    }
}
}

namespace at_fa38e0 {
struct C_fa38e0_1;
struct C_fa38e0_0;
struct C_fa38e0_1 {
    void sub_10e7350(void*, void*);
};
struct C_fa38e0_0 {
    void* sub_10e6630();
    void sub_10e6fb0(void*, void*);
    char _0[0x68];
    unsigned m68;
    unsigned m6c;
    char _70[0x28];
    C_fa38e0_1 m98;
    char _99[0x7];
    void* ma0;
};
unsigned sub_10e7340();
extern nn::mem::StandardAllocator data_1cc3d00;
extern C_fa38e0_0 data_1cc3d90;
void f_fa38e0(void* x0, void* x1, unsigned p2, unsigned p3) {
    if (!(sub_10e7340() >> 0 & 1)) {
        data_1cc3d90.m68 = p3;
        data_1cc3d90.m6c = p2;
        void* x21_2 = data_1cc3d90.sub_10e6630();
        void* x0_6 = data_1cc3d00.Allocate((unsigned long)x21_2, 4);
        data_1cc3d90.ma0 = x0_6;
        data_1cc3d90.sub_10e6fb0(x0_6, x21_2);
        data_1cc3d90.m98.sub_10e7350(x0, x1);
        return;
    }
}
}

namespace at_fa3f90 {
struct C_fa3f90_0;
struct C_fa3f90_1;
struct C_fa3f90_6;
struct C_fa3f90_2;
struct C_fa3f90_3;
struct C_fa3f90_4;
struct C_fa3f90_5;
struct C_fa3f90_0 {
    C_fa3f90_1* m0;
};
struct C_fa3f90_1 {
    C_fa3f90_2* m0;
    C_fa3f90_2* m8;
    char _10[0x8];
    void* m18;
    void* m20;
    char _28[0x8];
    void* m30;
    void* m38;
    char _40[0x8];
    void* m48;
    void* m50;
    char _58[0x20];
};
struct C_fa3f90_6 {
};
struct C_fa3f90_2 {
    C_fa3f90_1* m0;
    C_fa3f90_6 m8;
};
struct C_fa3f90_3 {
    void sub_0fa4040(void*);
};
struct C_fa3f90_4 {
    C_fa3f90_2* m0;
};
struct C_fa3f90_5 {
    C_fa3f90_2* m0;
};
extern C_fa3f90_1 data_1cc6590;
extern C_fa3f90_3 data_1cc6d10;
extern __attribute__((aligned(8))) C_fa3f90_4 data_1cc6d18;
extern __attribute__((aligned(8))) C_fa3f90_5 data_1cc6d20;
void f_fa3f90() {
    C_fa3f90_0 fr8;
    C_fa3f90_1* x20_2 = &data_1cc6590;
    C_fa3f90_2* x8_1 = x20_2[16].m0;
    void* x9_1 = x20_2[16].m18;
    void* x10_1 = x20_2[16].m30;
    void* x11_1 = x20_2[16].m48;
    fr8.m0 = x20_2;
    x20_2[16].m8 = x8_1;
    x20_2[16].m20 = x9_1;
    x20_2[16].m38 = x10_1;
    x20_2[16].m50 = x11_1;
    do {
        if (x8_1 != data_1cc6d20.m0) {
            x8_1->m0 = x20_2;
            C_fa3f90_2* x8_2 = data_1cc6d18.m0;
            x20_2 = fr8.m0;
            data_1cc6d18.m0 = (C_fa3f90_2*)&x8_2->m8;
        } else {
            data_1cc6d10.sub_0fa4040(&fr8);
        }
        x20_2 = x20_2 + 1;
        fr8.m0 = x20_2;
        if ((void*)x20_2 == (void*)&data_1cc6d10) {
            break;
        }
        x8_1 = data_1cc6d18.m0;
    } while (1);
}
}

namespace at_fa4490 {
struct C_fa4490_0;
struct C_fa4490_1;
struct C_fa4490_6;
struct C_fa4490_2;
struct C_fa4490_3;
struct C_fa4490_4;
struct C_fa4490_5;
struct C_fa4490_0 {
    C_fa4490_1* m0;
};
struct C_fa4490_1 {
    C_fa4490_2* m0;
    C_fa4490_2* m8;
    char _10[0x8];
    void* m18;
    void* m20;
    char _28[0x8];
    void* m30;
    void* m38;
    char _40[0x28];
};
struct C_fa4490_6 {
};
struct C_fa4490_2 {
    C_fa4490_1* m0;
    C_fa4490_6 m8;
};
struct C_fa4490_3 {
    void sub_0fa4540(void*);
};
struct C_fa4490_4 {
    C_fa4490_2* m0;
};
struct C_fa4490_5 {
    C_fa4490_2* m0;
};
extern C_fa4490_1 data_1cc3e40;
extern C_fa4490_3 data_1cc6540;
extern __attribute__((aligned(8))) C_fa4490_4 data_1cc6548;
extern __attribute__((aligned(8))) C_fa4490_5 data_1cc6550;
void f_fa4490() {
    C_fa4490_0 fr8;
    C_fa4490_1* x20_2 = &data_1cc3e40;
    C_fa4490_2* x8_1 = x20_2[96].m0;
    void* x9_1 = x20_2[96].m18;
    void* x10_1 = x20_2[96].m30;
    fr8.m0 = x20_2;
    x20_2[96].m8 = x8_1;
    x20_2[96].m20 = x9_1;
    x20_2[96].m38 = x10_1;
    do {
        if (x8_1 != data_1cc6550.m0) {
            x8_1->m0 = x20_2;
            C_fa4490_2* x8_2 = data_1cc6548.m0;
            x20_2 = fr8.m0;
            data_1cc6548.m0 = (C_fa4490_2*)&x8_2->m8;
        } else {
            data_1cc6540.sub_0fa4540(&fr8);
        }
        x20_2 = x20_2 + 1;
        fr8.m0 = x20_2;
        if ((void*)x20_2 == (void*)&data_1cc6540) {
            break;
        }
        x8_1 = data_1cc6548.m0;
    } while (1);
}
}

namespace at_fa5a60 {
struct C_fa5a60_0;
struct C_fa5a60_1;
struct C_fa5a60_0 {
    C_fa5a60_0* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    C_fa5a60_1* m28;
};
struct C_fa5a60_1 {
    C_fa5a60_1* m0;
};
void f_fa5a60(C_fa5a60_0* x0) {
    C_fa5a60_0* x20_1;
    C_fa5a60_1* x21_1;
    if (x0) {
        C_fa5a60_0* x19_1 = x0;
        do {
            x20_1 = x19_1->m0;
            C_fa5a60_1* x0_1 = x19_1->m28;
            if (x0_1) {
                do {
                    x21_1 = x0_1->m0;
                    ::operator delete(x0_1);
                    x0_1 = x21_1;
                } while (x21_1);
            }
            void* x0_2 = x19_1->m18;
            x19_1->m18 = nullptr;
            if (x0_2) {
                ::operator delete(x0_2);
            }
            ::operator delete(x19_1);
            x19_1 = x20_1;
        } while (x20_1);
    }
}
}

namespace at_fa5f20 {
struct C_fa5f20_3;
struct C_fa5f20_2;
struct C_fa5f20;
struct C_fa5f20_1;
struct C_fa5f20_3 {
    void sub_0fa59d0();
};
struct C_fa5f20_2 {
    void sub_0fa5a20();
};
struct C_fa5f20 {
    void sub_0fb9120(void*);
    void f_fa5f20();
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    C_fa5f20_2 m88;
    char _89[0x27];
    C_fa5f20_3 mb0;
    char _b1[0x27];
    void* md8;
    char _e0[0x8];
    C_fa5f20_1* me8;
    char _f0[0x10];
    void* m100;
    void* m108;
};
struct C_fa5f20_1 {
    C_fa5f20_1* m0;
};
extern char data_1c30c58;
extern char data_1c30d40;
void C_fa5f20::f_fa5f20() {
    C_fa5f20_1* x20_2;
    m0 = &data_1c30d40;
    m100 = ((char*)&data_1c30d40 + 136);
    m108 = ((char*)&data_1c30d40 + 208);
    C_fa5f20_1* x0_1 = me8;
    if (x0_1) {
        do {
            x20_2 = x0_1->m0;
            ::operator delete(x0_1);
            x0_1 = x20_2;
        } while (x20_2);
    }
    void* x0_2 = md8;
    md8 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    mb0.sub_0fa59d0();
    m88.sub_0fa5a20();
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1c30c58);
}
}

namespace at_fa6440 {
struct C_fa6440_6;
struct C_fa6440;
struct C_fa6440_1;
struct C_fa6440_2;
struct C_fa6440_3;
struct C_fa6440_4;
struct C_fa6440_5;
struct C_fa6440_6 {
    C_fa6440_1* sub_0824eb0(void*, void*);
};
struct C_fa6440 {
    unsigned long f_fa6440(C_fa6440_4* x1, unsigned long x2);
    char _0[0x70];
    C_fa6440_5* m70;
    char _78[0x8];
    unsigned m80;
    char _84[0x54];
    C_fa6440_6 md8;
};
struct C_fa6440_1 {
    char _0[0x20];
    unsigned m20;
};
struct C_fa6440_2 {
    char _0[0x70];
    unsigned long m70;
};
struct C_fa6440_3 {
    void sub_0fa5fe0(void*, unsigned);
    C_fa6440_2* m0;
    Owner* m8;
    unsigned m10;
    char _14[0x4];
};
struct C_fa6440_4 {
    void* m0;
    void* m8;
};
struct C_fa6440_5 {
    char _0[0x20];
    unsigned long m20;
};
void lib__ZNSt13runtime_errorC1EPKc(unsigned, void*) __asm__("_ZNSt13runtime_errorC1EPKc");
unsigned long lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(unsigned long) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(unsigned long, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt13runtime_errorD1Ev __asm__("_ZNSt13runtime_errorD1Ev");
extern char data_16e554f;
extern char data_1b50130;
unsigned long C_fa6440::f_fa6440(C_fa6440_4* x1, unsigned long x2) {
    C_fa6440_1* x0_3;
    unsigned long x0_8;
    unsigned long x19_2;
    void* x1_2;
    Owner* x20_2;
    unsigned x2_1;
    void* x2_2;
    C_fa6440_2* x8_1;
    unsigned long x8_2;
    unsigned long x8_5;
    unsigned long x9_1;
    unsigned long x9_3;
    C_fa6440_3 fr8;
    x2_1 = m80;
    if (x2_1 == 0xffffffff) {
        goto Lfa6520;
    }
n1:;
    fr8.sub_0fa5fe0(this, x2_1);
    x8_1 = fr8.m0;
    if (!x8_1) {
        goto Lfa6528;
    }
n2:;
    x9_1 = fr8.m10;
    x8_2 = x8_1->m70;
    if (*(unsigned char*)((char*)((char*)(x9_1 * 48) + x8_2) + 64) != 4) {
        goto Lfa6528;
    }
n3:;
    x1_2 = x1->m0;
    x2_2 = x1->m8;
    x0_3 = md8.sub_0824eb0(x1_2, x2_2);
    if (!x0_3) {
        goto Lfa6510;
    }
n4:;
    x8_5 = x0_3->m20;
    x9_3 = m70->m20;
    x19_2 = x8_5 * x2 + x9_3;
    goto tail2;
Lfa64dc:;
    return x19_2;
Lfa64f4:;
    x20_2->__release_shared();
    goto Lfa64dc;
Lfa6510:;
    x19_2 = 0;
tail2:;
    x20_2 = fr8.m8;
    if (x20_2) {
        goto Lfa64f4;
    }
    goto Lfa64dc;
Lfa6520:;
    fr8.m10 = 0;
    fr8.m0 = nullptr;
    fr8.m8 = nullptr;
Lfa6528:;
    x0_8 = lib___cxa_allocate_exception(16);
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_4e = fr8.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    {
    auto c11_ = [&]() INLINE {
        lib___cxa_free_exception(x0_8);
    };
    Guard<decltype(c11_)> c11{c11_, true};
    lib__ZNSt13runtime_errorC1EPKc((unsigned)x0_8, &data_16e554f);
    c11.on = false;
    }
    lib___cxa_throw(x0_8, &data_1b50130, &lib__ZNSt13runtime_errorD1Ev);
    c01.on = false;
    }
}
}

namespace at_fa7740 {
struct C_fa7740_0 {
    C_fa7740_0() {}
    C_fa7740_0(const C_fa7740_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16d45e8;
C_fa7740_0 f_fa7740() {
    C_fa7740_0 result;
    result.m0 = &data_16d45e8;
    result.m8 = 7;
    return result;
}
}

namespace at_fa7760 {
struct C_fa7760;
struct C_fa7760_1;
struct C_fa7760_2;
struct C_fa7760_6;
struct C_fa7760_3;
struct C_fa7760_4;
struct C_fa7760_5;
struct C_fa7760 {
    void sub_0fa7e50() noexcept;
    void f_fa7760() noexcept;
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x28];
    unsigned m40;
    char _44[0x4];
    C_fa7760_2* m48;
    Owner* m50;
};
struct C_fa7760_1 {
    void sub_08e5d00() noexcept;
};
struct C_fa7760_2 {
    void sub_0fb0190(void*, void*, unsigned);
    bool sub_0fb1fc0(void*) noexcept;
};
struct C_fa7760_6 {
};
struct C_fa7760_3 {
    char _0[0x18];
    C_fa7760_6 m18;
    char _19[0x1f];
    void* m38;
    unsigned m40;
};
struct C_fa7760_4 {
    void sub_0021470(void*, void*);
    C_fa7760_3* m0;
    Owner* m8;
};
struct C_fa7760_5 {
    void sub_0021470(void*, void*);
    C_fa7760_3* m0;
    Owner* m8;
};
void C_fa7760::f_fa7760() noexcept {
    Owner* x0_1;
    C_fa7760_1* x0_2;
    C_fa7760_2* x20_1;
    Owner* x20_2;
    bool x22_1;
    Owner* x23_1;
    Owner* x23_2;
    C_fa7760_3* x8_5;
    C_fa7760_4 fr10;
    C_fa7760_5 fr0;
    auto cw_ = [&]() INLINE {
        x0_2->sub_08e5d00();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!(m40 >> 31 & 1)) {
        x0_1 = m50;
        if (x0_1) {
            x0_2 = (C_fa7760_1*)x0_1->lock();
        } else {
            x0_2 = nullptr;
        }
        if (!x0_2) {
            x20_1 = nullptr;
        } else {
            x20_1 = m48;
        }
        if (x20_1) {
            cw.on = true;
            fr0.sub_0021470(m8, m10);
            cw.on = false;
            x23_1 = fr0.m8;
            fr10.m0 = fr0.m0;
            fr10.m8 = x23_1;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            x22_1 = x20_1->sub_0fb1fc0(&fr10);
            if (x23_1) {
                x23_1->__release_shared();
            }
            x23_2 = fr0.m8;
            if (x23_2) {
                x23_2->__release_shared();
            }
            if (x22_1) {
                {
                auto c13_ = [&]() INLINE {
                    x0_2->sub_08e5d00();
                };
                Guard<decltype(c13_)> c13{c13_, true};
                fr10.sub_0021470(m8, m10);
                c13.on = false;
                }
                x8_5 = fr10.m0;
                if (x8_5 && !(x8_5->m40 >> 31 & 1)) {
                    {
                    auto c14_ = [&]() INLINE {
                        Owner* x21_2e = fr10.m8;
                        if (x21_2e) {
                            x21_2e->__release_shared();
                        }
                        x0_2->sub_08e5d00();
                    };
                    Guard<decltype(c14_)> c14{c14_, true};
                    x20_1->sub_0fb0190(&x8_5->m18, x8_5->m38, 1);
                    c14.on = false;
                    }
                }
                x20_2 = fr10.m8;
                if (x20_2) {
                    x20_2->__release_shared();
                }
            } else {
Lfa78e4:;
                sub_0fa7e50();
            }
        } else {
            goto Lfa78e4;
        }
        if (x0_2) {
            ((Owner*)x0_2)->__release_shared();
        }
    }
}
}

namespace at_fa7e10 {
struct C_fa7e10 {
    void sub_0fa84e0(unsigned);
    void sub_0fabb30(unsigned);
    void f_fa7e10(unsigned p1);
    char _0[0x43];
    unsigned char m43;
};
void C_fa7e10::f_fa7e10(unsigned p1) {
    if (!(m43 >> 6 & 1)) {
        unsigned x20_1 = p1 & 1;
        sub_0fa84e0(x20_1);
        sub_0fabb30(x20_1);
        return;
    }
}
}

namespace at_fa84e0 {
struct C_fa84e0;
struct C_fa84e0_1;
struct C_fa84e0_2;
struct C_fa84e0_3;
struct C_fa84e0 {
    void f_fa84e0(bool p1);
    char _0[0x68];
    C_fa84e0_3* m68;
    char _70[0x10];
    C_fa84e0_1* m80;
};
struct C_fa84e0_1 {
    void sub_0fb5ce0(bool);
};
struct C_fa84e0_2 {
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
    virtual void v11(bool);
};
struct C_fa84e0_3 {
    C_fa84e0_3* m0;
    char _8[0x18];
    C_fa84e0_2* m20;
    Owner* m28;
};
void C_fa84e0::f_fa84e0(bool p1) {
    C_fa84e0_1* x0_1;
    C_fa84e0_2* x0_2;
    Owner* x20_2;
    C_fa84e0_3* x21_1;
    x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb5ce0(p1);
    }
    x21_1 = m68;
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    while (x21_1) {
        x0_2 = x21_1->m20;
        x20_2 = x21_1->m28;
        if (x20_2) {
            x20_2->__add_shared();
        }
        cw.on = true;
        x0_2->v11(p1);
        cw.on = false;
        if (x20_2) {
            x20_2->__release_shared();
        }
        x21_1 = x21_1->m0;
    }
}
}

namespace at_fa9150 {
struct C_fa9150;
struct C_fa9150_1;
struct C_fa9150 {
    void f_fa9150();
    char _0[0x8];
    C_fa9150_1* m8;
};
struct C_fa9150_1 {
    char _0[0x90];
    unsigned m90;
};
void C_fa9150::f_fa9150() {
    C_fa9150_1* x8_1 = m8;
    x8_1->m90 = x8_1->m90 - 1;
}
}

namespace at_fa94b0 {
struct C_fa94b0;
struct C_fa94b0_1;
struct C_fa94b0_2;
struct C_fa94b0_3;
struct C_fa94b0 {
    void f_fa94b0(C_fa94b0_2* x1, C_fa94b0_3* x2);
    void* m0;
    Owner* m8;
};
struct C_fa94b0_1 {
    char _0[0x10];
    void* m10;
    Owner* m18;
};
struct C_fa94b0_2 {
    char _0[0x140];
    C_fa94b0_1* m140;
};
struct C_fa94b0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_fa94b0::f_fa94b0(C_fa94b0_2* x1, C_fa94b0_3* x2) {
    C_fa94b0_1* x8_2;
    Owner* x8_3;
    if (!x2) {
        goto Lfa94d8;
    }
n1:;
    ((Owner*)x2)->__add_shared();
Lfa94d8:;
    if (!x1) {
        goto Lfa950c;
    }
n2:;
    x8_2 = x1->m140;
    if (!x8_2) {
        goto Lfa950c;
    }
n3:;
    x8_3 = x8_2->m18;
    m0 = x8_2->m10;
    m8 = x8_3;
    if (!x8_3) {
        goto Lfa9504;
    }
n4:;
    x8_3->__add_shared();
Lfa9504:;
    if (x2) {
        goto Lfa9514;
    }
    goto Lfa952c;
Lfa950c:;
    m0 = nullptr;
    m8 = nullptr;
    if (!x2) {
        goto Lfa952c;
    }
Lfa9514:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lfa9538;
    }
Lfa952c:;
    return;
Lfa9538:;
    x2->v2();
    ((Owner*)x2)->__release_weak();
}
}

namespace at_fa9e40 {
struct C_fa9e40;
struct C_fa9e40_1;
struct C_fa9e40_2;
struct C_fa9e40_3;
struct C_fa9e40_4;
struct C_fa9e40 {
    unsigned f_fa9e40(C_fa9e40_4* x1);
    char _0[0x30];
    C_fa9e40_1* m30;
    char _38[0x8];
    C_fa9e40_2* m40;
};
struct C_fa9e40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(void*);
};
struct C_fa9e40_2 {
    void* m0;
    Owner* m8;
};
struct C_fa9e40_3 {
    void* m0;
};
struct C_fa9e40_4 {
    void* m0;
    Owner* m8;
};
C_fa9e40_3* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned C_fa9e40::f_fa9e40(C_fa9e40_4* x1) {
    unsigned x0_3;
    C_fa9e40_1* x0_1 = m30;
    if (x0_1) {
        if (!(x0_1->v6(x1) >> 0 & 1)) {
            x0_3 = 1;
        } else {
            C_fa9e40_2* x8_3 = m40;
            void* x10_1 = x1->m0;
            Owner* x9_1 = x1->m8;
            if (x9_1) {
                x9_1->__add_shared();
            }
            Owner* x19_2 = x8_3->m8;
            x8_3->m0 = x10_1;
            x8_3->m8 = x9_1;
            if (x19_2) {
                x19_2->__release_shared();
            }
            x0_3 = 0;
        }
        return x0_3;
    }
    C_fa9e40_3* x0_7 = lib___cxa_allocate_exception(8);
    x0_7->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_fab460 {
struct C_fab460_0;
struct C_fab460_3;
struct C_fab460_1;
struct C_fab460_2;
struct C_fab460_0 {
    void* m0;
};
struct C_fab460_3 {
};
struct C_fab460_1 {
    char _0[0x18];
    C_fab460_3 m18;
    char _19[0x1f];
    unsigned long m38;
};
struct C_fab460_2 {
    void* m0;
    unsigned long m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_fab460_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt16invalid_argumentD1Ev __asm__("_ZNSt16invalid_argumentD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
extern char data_16ec4ea;
extern char data_1b50ec0;
void f_fab460(C_fab460_1* x0, C_fab460_2* x1) {
    C_fab460_0* x0_3;
    C_fab460_1* x19_1;
    unsigned long x2_1;
    unsigned long x8_1;
    x2_1 = x1->m8;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16ec4ea);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
        lib___cxa_throw(x0_3, &data_1b50ec0, &lib__ZNSt16invalid_argumentD1Ev);
    }
    x19_1 = x0;
    x0->m38 = x2_1;
    if (x2_1 != 0) {
        x0 = (C_fab460_1*)(unsigned long)__builtin_memcpy(&x19_1->m18, x1->m0, x2_1);
        x8_1 = x19_1->m38;
    } else {
        x8_1 = 0;
    }
    *(unsigned char*)((char*)((char*)x19_1 + x8_1) + 24) = 0;
}
}

namespace at_fab7f0 {
struct C_fab7f0 {
    void sub_0fabb30(unsigned);
    void f_fab7f0(unsigned p1);
};
void C_fab7f0::f_fab7f0(unsigned p1) {
    sub_0fabb30(p1 & 1);
}
}

namespace at_fac550 {
struct C_fac550_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_fac550_0() {}
    C_fac550_0(const C_fac550_0&);
};
C_fac550_0 f_fac550(void* x0, void* x1) {
    C_fac550_0 result;
    result.sub_00081b0(4098, 65536, x1);
    return result;
}
}

namespace at_facb40 {
struct C_facb40_0;
struct C_facb40_1;
struct C_facb40_0 {
    void* m0;
};
struct C_facb40_1 {
    void* m0;
};
extern C_facb40_0 data_1cc6d98;
extern C_facb40_1 data_1cc6da0;
void f_facb40() noexcept {
    void* x0_1 = data_1cc6d98.m0;
    data_1cc6d98.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cc6da0.m0)((unsigned long)x0_1);
    }
}
}

namespace at_fae040 {
struct C_fae040;
struct C_fae040_1;
struct C_fae040_4;
struct C_fae040_2;
struct C_fae040_3;
struct C_fae040 {
    void sub_0033240(void*, void*, unsigned);
    void f_fae040(void* x1, unsigned p2);
};
struct C_fae040_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_fae040_4 {
};
struct C_fae040_2 {
    void sub_00e4af0(void*, void*, unsigned);
    char _0[0x20];
    C_fae040_1* m20;
    char _28[0x8];
    C_fae040_4 m30;
    char _31[0xf];
};
struct C_fae040_3 {
    char _0[0x20];
    C_fae040_1* m20;
    char _28[0x8];
};
void lib__ZNSt3__16futureIvED1Ev(void*) noexcept __asm__("_ZNSt3__16futureIvED1Ev");
void C_fae040::f_fae040(void* x1, unsigned p2) {
    C_fae040_1* x0_2;
    C_fae040_1* x0_4p;
    C_fae040_1* x0_6p;
    C_fae040_2 fr30;
    C_fae040_3 fr0;
    fr30.sub_00e4af0(this, x1, 0);
    x0_2 = fr30.m20;
    if (x0_2) {
        if ((void*)&fr30 == (void*)x0_2) {
            fr0.m20 = (C_fae040_1*)&fr0;
            [&]() INLINE noexcept { x0_2->v3(&fr0); }();
        } else {
            fr0.m20 = x0_2;
            fr30.m20 = nullptr;
        }
    } else {
        fr0.m20 = nullptr;
    }
    auto cw_ = [&]() INLINE {
        C_fae040_1* x0_8e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8e) {
            x0_8e->v4();
        } else {
            if (x0_8e) {
                x0_8e->v5();
            }
        }
        lib__ZNSt3__16futureIvED1Ev(&fr30.m30);
        C_fae040_1* x0_10pe = fr30.m20;
        if ((void*)&fr30 == (void*)x0_10pe) {
            x0_10pe->v4();
        } else {
            if (x0_10pe) {
                x0_10pe->v5();
            }
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0033240(x1, &fr0, p2);
    cw.on = false;
    x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    lib__ZNSt3__16futureIvED1Ev(&fr30.m30);
    x0_6p = fr30.m20;
    if ((void*)&fr30 == (void*)x0_6p) {
        x0_6p->v4();
    } else {
        if (x0_6p) {
            x0_6p->v5();
        }
    }
}
}

namespace at_fae390 {
struct C_fae390;
struct C_fae390_1;
struct C_fae390 {
    void f_fae390();
    char _0[0x8];
    C_fae390_1* m8;
};
struct C_fae390_1 {
    char _0[0x6d8];
    unsigned char m6d8;
};
void C_fae390::f_fae390() {
    m8->m6d8 = 0;
}
}

namespace at_fae760 {
struct C_fae760;
struct C_fae760_1;
struct C_fae760_2;
struct C_fae760_3;
struct C_fae760_4;
struct C_fae760_5;
struct C_fae760 {
    C_fae760_1 f_fae760();
    char _0[0x8];
    C_fae760_5* m8;
    C_fae760_4* m10;
};
struct C_fae760_1 {
    C_fae760_1() {}
    C_fae760_1(const C_fae760_1&);
    void* m0;
};
struct C_fae760_2 {
    C_fae760_4* m0;
};
struct C_fae760_3 {
    void sub_00e4670(void*);
};
struct C_fae760_4 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_fae760_5 {
    char _0[0x8];
    C_fae760_3 m8;
};
C_fae760_1 C_fae760::f_fae760() {
    C_fae760_1 result;
    C_fae760_2 frh;
    C_fae760_3* x0_1 = &m8->m8;
    frh.m0 = m10;
    x0_1->sub_00e4670(&frh);
    C_fae760_4* x20_2 = m10;
    if ((x20_2->m40 & 1073741840) == 0) {
        x20_2->v5();
        unsigned x8_6 = x20_2->m40 | 16;
        x20_2->m40 = x8_6;
        if ((x8_6 & 1073741847) == 23) {
            x20_2->v10();
        }
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_faea40 {
struct C_faea40;
struct C_faea40_1;
struct C_faea40_2;
struct C_faea40_3;
struct C_faea40_4;
struct C_faea40_5;
struct C_faea40 {
    C_faea40_1 f_faea40();
    char _0[0x8];
    C_faea40_5* m8;
    C_faea40_4* m10;
};
struct C_faea40_1 {
    C_faea40_1() {}
    C_faea40_1(const C_faea40_1&);
    void* m0;
};
struct C_faea40_2 {
    C_faea40_4* m0;
};
struct C_faea40_3 {
    void sub_00e4670(void*);
};
struct C_faea40_4 {
    virtual void v0();
    virtual void v1();
};
struct C_faea40_5 {
    char _0[0x5d8];
    C_faea40_3 m5d8;
};
C_faea40_1 C_faea40::f_faea40() {
    C_faea40_1 result;
    C_faea40_2 fr8;
    C_faea40_3* x0_1 = &m8->m5d8;
    fr8.m0 = m10;
    x0_1->sub_00e4670(&fr8);
    m10->v1();
    result.m0 = nullptr;
    return result;
}
}

namespace at_faea90 {
struct C_faea90_1;
struct C_faea90;
struct C_faea90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_faea90 {
    void f_faea90() noexcept;
    char _0[0x28];
    C_faea90_1 m28;
    char _30[0x50];
    unsigned char m80;
};
void C_faea90::f_faea90() noexcept {
    if (m80 == 0) {
        m80 = 1;
        itself(m28).v6();
    }
}
}

namespace at_faeb90 {
struct C_faeb90;
struct C_faeb90_1;
struct C_faeb90 {
    void f_faeb90();
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_faeb90_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_faeb90_1 {
    void sub_0faeaf0();
};
extern char data_1c316a8;
extern char data_1c316c0;
extern char data_1c31708;
void C_faeb90::f_faeb90() {
    m0 = &data_1c316c0;
    m38.~recursive_mutex();
    m20->sub_0faeaf0();
    m0 = &data_1c31708;
    m8 = &data_1c316a8;
    m10 = nullptr;
}
}

namespace at_faebe0 {
struct C_faebe0;
struct C_faebe0_1;
struct C_faebe0 {
    void f_faebe0();
    void* m0;
    char _8[0x18];
    C_faebe0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_faebe0_1 {
    void sub_0faeaf0();
};
extern char data_1c316c0;
void C_faebe0::f_faebe0() {
    m0 = &data_1c316c0;
    m38.~recursive_mutex();
    m20->sub_0faeaf0();
    ::operator delete(this);
}
}

}
// family 0x0fa0170 _ZN3per9at_fa01708f_fa0170Ev
// family 0x0fa0270 _ZN3per9at_fa02708C_fa02708f_fa0270Ev
// family 0x0fa1e50 _ZN3per9at_fa1e508C_fa1e508f_fa1e50Ev
// family 0x0fa1ed0 _ZN3per9at_fa1ed08C_fa1ed08f_fa1ed0Ev
// family 0x0fa1f30 _ZN3per9at_fa1f308C_fa1f308f_fa1f30Ev
// family 0x0fa21b0 _ZN3per9at_fa21b08C_fa21b08f_fa21b0Ev
// family 0x0fa21c0 _ZN3per9at_fa21c08C_fa21c08f_fa21c0Ev
// family 0x0fa2230 _ZN3per9at_fa22308C_fa22308f_fa2230Ev
// family 0x0fa2260 _ZN3per9at_fa22608C_fa22608f_fa2260Ev
// family 0x0fa2280 _ZN3per9at_fa22808C_fa22808f_fa2280Ev
// family 0x0fa22c0 _ZN3per9at_fa22c08f_fa22c0Ev
// family 0x0fa2430 _ZN3per9at_fa24308f_fa2430EPv
// family 0x0fa2580 _ZN3per9at_fa25808C_fa25808f_fa2580Ev
// family 0x0fa2590 _ZN3per9at_fa25908C_fa25908f_fa2590Ev
// family 0x0fa25c0 _ZN3per9at_fa25c08C_fa25c08f_fa25c0Ev
// family 0x0fa2630 _ZN3per9at_fa26308f_fa2630EPv
// family 0x0fa2720 _ZN3per9at_fa27208C_fa27208f_fa2720Ev
// family 0x0fa2760 _ZN3per9at_fa27608C_fa27608f_fa2760Ev
// family 0x0fa2890 _ZN3per9at_fa28908f_fa2890Ev
// family 0x0fa28c0 _ZN3per9at_fa28c08C_fa28c08f_fa28c0Ev
// family 0x0fa29f0 _ZN3per9at_fa29f08f_fa29f0Ev
// family 0x0fa2a20 _ZN3per9at_fa2a208C_fa2a208f_fa2a20Ev
// family 0x0fa2b10 _ZN3per9at_fa2b108f_fa2b10Ev
// family 0x0fa2b40 _ZN3per9at_fa2b408C_fa2b408f_fa2b40Ev
// family 0x0fa2bb0 _ZN3per9at_fa2bb08C_fa2bb08f_fa2bb0Ev
// family 0x0fa2df0 _ZN3per9at_fa2df08C_fa2df08f_fa2df0Ev
// family 0x0fa3320 _ZN3per9at_fa33208C_fa33208f_fa3320Ev
// family 0x0fa3580 _ZN3per9at_fa35808f_fa3580Ev
// family 0x0fa3890 _ZN3per9at_fa38908C_fa38908f_fa3890Ev
// family 0x0fa38e0 _ZN3per9at_fa38e08f_fa38e0EPvS1_jj
// family 0x0fa3f90 _ZN3per9at_fa3f908f_fa3f90Ev
// family 0x0fa4490 _ZN3per9at_fa44908f_fa4490Ev
// family 0x0fa5a60 _ZN3per9at_fa5a608f_fa5a60EPNS0_10C_fa5a60_0E
// family 0x0fa5f20 _ZN3per9at_fa5f208C_fa5f208f_fa5f20Ev
// family 0x0fa6440 _ZN3per9at_fa64408C_fa64408f_fa6440EPNS0_10C_fa6440_4Em
// family 0x0fa7740 _ZN3per9at_fa77408f_fa7740Ev
// family 0x0fa7760 _ZN3per9at_fa77608C_fa77608f_fa7760Ev
// family 0x0fa7e10 _ZN3per9at_fa7e108C_fa7e108f_fa7e10Ej
// family 0x0fa84e0 _ZN3per9at_fa84e08C_fa84e08f_fa84e0Eb
// family 0x0fa9150 _ZN3per9at_fa91508C_fa91508f_fa9150Ev
// family 0x0fa94b0 _ZN3per9at_fa94b08C_fa94b08f_fa94b0EPNS0_10C_fa94b0_2EPNS0_10C_fa94b0_3E
// family 0x0fa9e40 _ZN3per9at_fa9e408C_fa9e408f_fa9e40EPNS0_10C_fa9e40_4E
// family 0x0fab460 _ZN3per9at_fab4608f_fab460EPNS0_10C_fab460_1EPNS0_10C_fab460_2E
// family 0x0fab7f0 _ZN3per9at_fab7f08C_fab7f08f_fab7f0Ej
// family 0x0fac550 _ZN3per9at_fac5508f_fac550EPvS1_
// family 0x0facb40 _ZN3per9at_facb408f_facb40Ev
// family 0x0fae040 _ZN3per9at_fae0408C_fae0408f_fae040EPvj
// family 0x0fae390 _ZN3per9at_fae3908C_fae3908f_fae390Ev
// family 0x0fae760 _ZN3per9at_fae7608C_fae7608f_fae760Ev
// family 0x0faea40 _ZN3per9at_faea408C_faea408f_faea40Ev
// family 0x0faea90 _ZN3per9at_faea908C_faea908f_faea90Ev
// family 0x0faeb90 _ZN3per9at_faeb908C_faeb908f_faeb90Ev
// family 0x0faebe0 _ZN3per9at_faebe08C_faebe08f_faebe0Ev
