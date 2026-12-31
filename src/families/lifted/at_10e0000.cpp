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
namespace nn { namespace os { struct EventType; struct MutexType; struct SystemEventType; }}
namespace nn { namespace os {
IMPORT void DestroySystemEvent(nn::os::SystemEventType*) noexcept;
IMPORT void FinalizeEvent(nn::os::EventType*) noexcept;
IMPORT void FinalizeMutex(nn::os::MutexType*) noexcept;
IMPORT void InitializeMutex(nn::os::MutexType*, bool, int) noexcept;
IMPORT void LockMutex(nn::os::MutexType*) noexcept;
IMPORT void SignalEvent(nn::os::EventType*) noexcept;
IMPORT void UnlockMutex(nn::os::MutexType*) noexcept;
}}

namespace per {
namespace at_10e0110 {
struct C_10e0110_1;
struct C_10e0110;
struct C_10e0110_1 {
};
struct C_10e0110 {
    unsigned long f_10e0110(unsigned long x1, unsigned long x2, void* x3, void* x4);
    char _0[0x2e8];
    C_10e0110_1 m2e8;
    char _2e9[0x7f];
    unsigned char m368;
};
void sub_11168a0(unsigned long, void*, void*, void*);
unsigned long C_10e0110::f_10e0110(unsigned long x1, unsigned long x2, void* x3, void* x4) {
    unsigned long x0_2 = 0;
    if (m368 != 0 && x2 >= 32) {
        sub_11168a0(x1, &m2e8, x3, x4);
        x0_2 = x1;
    }
    return x0_2;
}
}

namespace at_10e0590 {
struct C_10e0590;
struct C_10e0590_1;
struct C_10e0590 {
    void f_10e0590();
    C_10e0590_1* m0;
};
struct C_10e0590_1 {
    char _0[0x220];
    C_10e0590* m220;
};
void C_10e0590::f_10e0590() {
    C_10e0590_1* x8_1;
    x8_1 = m0;
    if (!x8_1) {
        goto L10e05b4;
    }
n1:;
    if (x8_1->m220 != this) {
        goto L10e05b0;
    }
n2:;
    x8_1->m220 = nullptr;
    if (!m0) {
        goto L10e05b4;
    }
L10e05b0:;
    m0 = nullptr;
L10e05b4:;
}
}

namespace at_10e2310 {
struct C_10e2310;
struct C_10e2310_1;
struct C_10e2310 {
    unsigned long f_10e2310(void* x1);
    char _0[0x8];
    C_10e2310_1* m8;
    char _10[0xbc];
    unsigned char mcc;
};
struct C_10e2310_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned long v3(void*);
};
unsigned long C_10e2310::f_10e2310(void* x1) {
    if (mcc != 0) {
        return m8->v3(x1);
    }
    return 0xffffffff;
}
}

namespace at_10e2330 {
struct C_10e2330;
struct C_10e2330_1;
struct C_10e2330 {
    unsigned long f_10e2330(void* x1, void* x2);
    char _0[0x8];
    C_10e2330_1* m8;
    char _10[0xbc];
    unsigned char mcc;
};
struct C_10e2330_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned long v4(void*, void*);
};
unsigned long C_10e2330::f_10e2330(void* x1, void* x2) {
    if (mcc != 0) {
        return m8->v4(x1, x2);
    }
    return 0xffffffff;
}
}

namespace at_10e3210 {
struct C_10e3210_6;
struct C_10e3210_5;
struct C_10e3210_4;
struct C_10e3210_3;
struct C_10e3210_2;
struct C_10e3210;
struct C_10e3210_1;
struct C_10e3210_8;
struct C_10e3210_7;
struct C_10e3210_6 {
    void sub_1105230();
};
struct C_10e3210_5 {
    void sub_10e7680();
};
struct C_10e3210_4 {
    void sub_1111b60();
};
struct C_10e3210_3 {
    void sub_10f7230();
};
struct C_10e3210_2 {
    void sub_10edd90();
};
struct C_10e3210 {
    void f_10e3210();
    void* m0;
    C_10e3210_2 m8;
    char _9[0x47];
    C_10e3210_3 m50;
    char _51[0xe7];
    C_10e3210_4 m138;
    char _139[0x87];
    C_10e3210_5 m1c0;
    char _1c1[0x37];
    C_10e3210_6 m1f8;
};
struct C_10e3210_1 {
    C_10e3210_7* m0;
};
struct C_10e3210_8 {
};
struct C_10e3210_7 {
    char _0[0x10];
    C_10e3210_8 m10;
};
extern C_10e3210_1 data_1c94000;
void C_10e3210::f_10e3210() {
    m0 = &data_1c94000.m0->m10;
    m1f8.sub_1105230();
    m1c0.sub_10e7680();
    m138.sub_1111b60();
    m50.sub_10f7230();
    m8.sub_10edd90();
    ::operator delete(this);
}
}

namespace at_10e34c0 {
struct C_10e34c0 {
    void sub_10e34d0(void*, unsigned);
    void f_10e34c0();
};
void C_10e34c0::f_10e34c0() {
    sub_10e34d0(nullptr, 0);
}
}

namespace at_10e3d60 {
struct C_10e3d60 {
    unsigned long sub_10e3d90(void*, void*, void*, void*, unsigned, void*, void*);
    unsigned long f_10e3d60(void* x1, void* x2, unsigned p3, void* x4, void* x5);
};
unsigned long C_10e3d60::f_10e3d60(void* x1, void* x2, unsigned p3, void* x4, void* x5) {
    return sub_10e3d90(x1, x2, nullptr, nullptr, p3 & 1, x4, x5) & 0xffffffff;
}
}

namespace at_10e4910 {
struct C_10e4910 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*);
    void f_10e4910(void* x1);
};
void C_10e4910::f_10e4910(void* x1) {
    v4(x1, nullptr);
}
}

namespace at_10e4920 {
struct C_10e4920_1;
struct C_10e4920;
struct C_10e4920_2;
struct C_10e4920_1 {
    void sub_10eddf0(void*);
};
struct C_10e4920 {
    void f_10e4920(void* x1, void* x2);
    char _0[0x8];
    C_10e4920_1 m8;
    char _9[0x1f];
    C_10e4920_2* m28;
};
struct C_10e4920_2 {
    void sub_10e24a0(void*);
};
void C_10e4920::f_10e4920(void* x1, void* x2) {
    m8.sub_10eddf0(x2);
    m28->sub_10e24a0(x1);
}
}

namespace at_10e4960 {
struct C_10e4960_0;
struct C_10e4960_1;
struct C_10e4960_2;
struct C_10e4960_0 {
    unsigned char m0;
};
struct C_10e4960_1 {
    void sub_10f0c50();
};
struct C_10e4960_2 {
    void sub_00001c0(void*, void*);
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern __attribute__((visibility("default"))) C_10e4960_0 slot_1c94038;
extern __attribute__((visibility("default"))) C_10e4960_1 slot_1c94040;
extern __attribute__((visibility("default"))) C_10e4960_2 slot_1c94048;
void* f_10e4960() {
    if (!((unsigned long)__atomic_load_n(&slot_1c94038.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&slot_1c94038) != 0) {
        slot_1c94040.sub_10f0c50();
        slot_1c94048.sub_00001c0(&slot_1c94040, &data_1b50000);
        __cxa_guard_release(&slot_1c94038);
    }
    return &slot_1c94040;
}
}

namespace at_10e49e0 {
struct C_10e49e0_19;
struct C_10e49e0_18;
struct C_10e49e0_17;
struct C_10e49e0_16;
struct C_10e49e0_15;
struct C_10e49e0_14;
struct C_10e49e0_13;
struct C_10e49e0_12;
struct C_10e49e0_11;
struct C_10e49e0_10;
struct C_10e49e0_9;
struct C_10e49e0_8;
struct C_10e49e0_7;
struct C_10e49e0_6;
struct C_10e49e0_5;
struct C_10e49e0_4;
struct C_10e49e0_3;
struct C_10e49e0;
struct C_10e49e0_1;
struct C_10e49e0_2;
struct C_10e49e0_22;
struct C_10e49e0_20;
struct C_10e49e0_21;
struct C_10e49e0_19 {
};
struct C_10e49e0_18 {
};
struct C_10e49e0_17 {
};
struct C_10e49e0_16 {
};
struct C_10e49e0_15 {
};
struct C_10e49e0_14 {
};
struct C_10e49e0_13 {
};
struct C_10e49e0_12 {
};
struct C_10e49e0_11 {
};
struct C_10e49e0_10 {
};
struct C_10e49e0_9 {
};
struct C_10e49e0_8 {
};
struct C_10e49e0_7 {
};
struct C_10e49e0_6 {
};
struct C_10e49e0_5 {
};
struct C_10e49e0_4 {
};
struct C_10e49e0_3 {
};
struct C_10e49e0 {
    void f_10e49e0();
    char _0[0x98];
    C_10e49e0_3 m98;
    char _99[0x27];
    unsigned char mc0;
    char _c1[0x49f];
    void* m560;
    C_10e49e0_4 m568;
    char _569[0x47];
    void* m5b0;
    C_10e49e0_5 m5b8;
    char _5b9[0xa7];
    C_10e49e0_6 m660;
    char _661[0x1f];
    C_10e49e0_7 m680;
    char _681[0x27];
    void* m6a8;
    C_10e49e0_8 m6b0;
    char _6b1[0xa7];
    C_10e49e0_9 m758;
    char _759[0x1f];
    C_10e49e0_10 m778;
    char _779[0x27];
    void* m7a0;
    C_10e49e0_11 m7a8;
    char _7a9[0xa7];
    C_10e49e0_12 m850;
    char _851[0x1f];
    C_10e49e0_13 m870;
    char _871[0x37];
    C_10e49e0_14 m8a8;
    char _8a9[0xbf];
    C_10e49e0_15 m968;
    char _969[0x1f];
    C_10e49e0_16 m988;
    char _989[0x1f];
    C_10e49e0_17 m9a8;
    char _9a9[0x1f];
    C_10e49e0_18 m9c8;
    char _9c9[0x1f];
    C_10e49e0_19 m9e8;
};
struct C_10e49e0_1 {
    C_10e49e0_20* m0;
};
struct C_10e49e0_2 {
    C_10e49e0_21* m0;
};
struct C_10e49e0_22 {
};
struct C_10e49e0_20 {
    char _0[0x10];
    C_10e49e0_22 m10;
};
struct C_10e49e0_21 {
    char _0[0x10];
    C_10e49e0_22 m10;
};
extern C_10e49e0_1 data_1c94050;
extern C_10e49e0_2 data_1c94058;
void C_10e49e0::f_10e49e0() {
    nn::os::FinalizeMutex((nn::os::MutexType*)&m9e8);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m9c8);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m9a8);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m988);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m968);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m8a8);
    void* x20_1 = &data_1c94050.m0->m10;
    m7a0 = x20_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m870);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m850);
    void* x21_1 = &data_1c94058.m0->m10;
    m7a0 = x21_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m7a8);
    m6a8 = x20_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m778);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m758);
    m6a8 = x21_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m6b0);
    m5b0 = x20_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m680);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m660);
    m5b0 = x21_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m5b8);
    m560 = x21_1;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m568);
    if (mc0 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m98);
        return;
    }
}
}

namespace at_10e50b0 {
struct C_10e50b0;
struct C_10e50b0_1;
struct C_10e50b0 {
    void f_10e50b0(C_10e50b0_1* x1);
    C_10e50b0_1* m0;
};
struct C_10e50b0_1 {
    unsigned sub_10e9890();
    void sub_10e98a0();
    char _0[0x18];
    C_10e50b0* m18;
};
void C_10e50b0::f_10e50b0(C_10e50b0_1* x1) {
    m0 = x1;
    if (x1->sub_10e9890() >> 0 & 1) {
        m0->sub_10e98a0();
    }
    m0->m18 = this;
}
}

namespace at_10e50f0 {
struct C_10e50f0;
struct C_10e50f0_1;
struct C_10e50f0 {
    void f_10e50f0(C_10e50f0_1* x1);
    C_10e50f0_1* m0;
};
struct C_10e50f0_1 {
    unsigned sub_10e9870();
    void sub_10e9880();
    char _0[0x10];
    C_10e50f0* m10;
};
void C_10e50f0::f_10e50f0(C_10e50f0_1* x1) {
    m0 = x1;
    if (x1->sub_10e9870() >> 0 & 1) {
        m0->sub_10e9880();
    }
    m0->m10 = this;
}
}

namespace at_10e5130 {
struct C_10e5130_3;
struct C_10e5130_2;
struct C_10e5130;
struct C_10e5130_1;
struct C_10e5130_5;
struct C_10e5130_4;
struct C_10e5130_3 {
    void sub_1109ce0();
};
struct C_10e5130_2 {
};
struct C_10e5130 {
    void f_10e5130();
    void* m0;
    C_10e5130_2 m8;
    char _9[0x1f];
    C_10e5130_3 m28;
    char _29[0x1f];
    unsigned char m48;
};
struct C_10e5130_1 {
    C_10e5130_4* m0;
};
struct C_10e5130_5 {
};
struct C_10e5130_4 {
    char _0[0x10];
    C_10e5130_5 m10;
};
extern C_10e5130_1 data_1c94070;
void C_10e5130::f_10e5130() {
    m0 = &data_1c94070.m0->m10;
    nn::os::InitializeMutex((nn::os::MutexType*)&m8, 1, 0);
    m28.sub_1109ce0();
    m48 = 0;
}
}

namespace at_10e5180 {
struct C_10e5180_3;
struct C_10e5180_2;
struct C_10e5180;
struct C_10e5180_1;
struct C_10e5180_5;
struct C_10e5180_4;
struct C_10e5180_3 {
    void sub_1109cf0();
};
struct C_10e5180_2 {
};
struct C_10e5180 {
    void sub_10e51c0();
    void f_10e5180();
    void* m0;
    C_10e5180_2 m8;
    char _9[0x1f];
    C_10e5180_3 m28;
};
struct C_10e5180_1 {
    C_10e5180_4* m0;
};
struct C_10e5180_5 {
};
struct C_10e5180_4 {
    char _0[0x10];
    C_10e5180_5 m10;
};
extern C_10e5180_1 data_1c94070;
void C_10e5180::f_10e5180() {
    m0 = &data_1c94070.m0->m10;
    sub_10e51c0();
    m28.sub_1109cf0();
    nn::os::FinalizeMutex((nn::os::MutexType*)&m8);
}
}

namespace at_10e51c0 {
struct C_10e51c0_3;
struct C_10e51c0_4;
struct C_10e51c0_2;
struct C_10e51c0;
struct C_10e51c0_1;
struct C_10e51c0_3 {
    void sub_1109d30();
    void sub_110a0e0();
    void* m0;
};
struct C_10e51c0_4 {
    void sub_10e7390();
};
struct C_10e51c0_2 {
};
struct C_10e51c0 {
    void f_10e51c0();
    char _0[0x8];
    C_10e51c0_2 m8;
    char _9[0x1f];
    C_10e51c0_3 m28;
    char _30[0x10];
    C_10e51c0_4 m40;
    char _41[0x7];
    unsigned char m48;
};
struct C_10e51c0_1 {
    void sub_1107060(unsigned);
    unsigned sub_1107130(unsigned);
    unsigned char m0;
};
C_10e51c0_1* sub_1107d60();
void C_10e51c0::f_10e51c0() {
    nn::os::LockMutex((nn::os::MutexType*)&m8);
    if (m28.m0) {
        nn::os::LockMutex((nn::os::MutexType*)&m8);
        m28.sub_110a0e0();
        nn::os::UnlockMutex((nn::os::MutexType*)&m8);
        C_10e51c0_1* x0_5 = sub_1107d60();
        if (x0_5->m0 != 0) {
            x0_5->sub_1107060(x0_5->sub_1107130(1));
        }
        if (m48 != 0) {
            m40.sub_10e7390();
            m48 = 0;
        }
        m28.sub_1109d30();
    }
    nn::os::UnlockMutex((nn::os::MutexType*)&m8);
}
}

namespace at_10e5260 {
struct C_10e5260_3;
struct C_10e5260_2;
struct C_10e5260;
struct C_10e5260_1;
struct C_10e5260_5;
struct C_10e5260_4;
struct C_10e5260_3 {
    void sub_1109cf0();
};
struct C_10e5260_2 {
};
struct C_10e5260 {
    void sub_10e51c0();
    void f_10e5260();
    void* m0;
    C_10e5260_2 m8;
    char _9[0x1f];
    C_10e5260_3 m28;
};
struct C_10e5260_1 {
    C_10e5260_4* m0;
};
struct C_10e5260_5 {
};
struct C_10e5260_4 {
    char _0[0x10];
    C_10e5260_5 m10;
};
extern C_10e5260_1 data_1c94070;
void C_10e5260::f_10e5260() {
    m0 = &data_1c94070.m0->m10;
    sub_10e51c0();
    m28.sub_1109cf0();
    nn::os::FinalizeMutex((nn::os::MutexType*)&m8);
    ::operator delete(this);
}
}

namespace at_10e52b0 {
struct C_10e52b0_1;
struct C_10e52b0_2;
struct C_10e52b0_3;
struct C_10e52b0_0;
struct C_10e52b0_1 {
};
struct C_10e52b0_2 {
};
struct C_10e52b0_3 {
};
struct C_10e52b0_0 {
    char _0[0x8];
    C_10e52b0_1 m8;
    char _9[0x1f];
    C_10e52b0_2 m28;
    char _29[0x17];
    C_10e52b0_3 m40;
    char _41[0x7];
    unsigned char m48;
};
void sub_10e7350(void*, unsigned long, unsigned long);
unsigned sub_1109d70(void*, unsigned long, unsigned long);
void sub_110b1d0(unsigned long, unsigned long);
unsigned f_10e52b0(C_10e52b0_0* x0, unsigned long x1, unsigned long x2) {
    unsigned long x21_1;
    unsigned x21_2;
    unsigned long x22_2;
    unsigned long x8_2;
    sub_110b1d0(x1, x2);
    nn::os::LockMutex((nn::os::MutexType*)&x0->m8);
    x21_1 = x1 + 4095 & 0xfffffffffffff000ul;
    x8_2 = x21_1 - x1;
    if (x8_2 > x2) {
        goto L10e5334;
    }
n1:;
    x22_2 = x2 - x8_2 & 0xfffffffffffff000ul;
    if (!(sub_1109d70(&x0->m28, x21_1, x22_2) >> 0 & 1)) {
        goto L10e5334;
    }
n2:;
    sub_10e7350(&x0->m40, x21_1, x22_2);
    x21_2 = 1;
    x0->m48 = x21_2;
    goto L10e5338;
L10e5334:;
    x21_2 = 0;
L10e5338:;
    nn::os::UnlockMutex((nn::os::MutexType*)&x0->m8);
    return x21_2;
}
}

namespace at_10e5360 {
struct C_10e5360_2;
struct C_10e5360_1;
struct C_10e5360;
struct C_10e5360_2 {
    void* sub_110a160(void*, void*, void*, void*, void*);
};
struct C_10e5360_1 {
};
struct C_10e5360 {
    void* f_10e5360(void* x1);
    char _0[0x8];
    C_10e5360_1 m8;
    char _9[0x1f];
    C_10e5360_2 m28;
};
void lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(void*, void*) noexcept __asm__("_ZN2nn2os9LockMutexEPNS0_9MutexTypeE");
extern __attribute__((visibility("default"))) char slot_1c94078;
void* C_10e5360::f_10e5360(void* x1) {
    lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(&m8, x1);
    void* x19_2 = m28.sub_110a160(x1, &slot_1c94078, nullptr, nullptr, nullptr);
    nn::os::UnlockMutex((nn::os::MutexType*)&m8);
    return x19_2;
}
}

namespace at_10e53d0 {
struct C_10e53d0_0;
struct C_10e53d0_1;
struct C_10e53d0_0 {
    C_10e53d0_1* sub_1106b80(unsigned, unsigned);
    void sub_1107100(void*);
    unsigned char m0;
};
struct C_10e53d0_1 {
    char _0[0x8];
    unsigned m8;
    char _c[0xc];
    void* m18;
    void* m20;
};
C_10e53d0_0* sub_1107d60();
void f_10e53d0(void* x0, void* x1) {
    C_10e53d0_0* x0_1 = sub_1107d60();
    if (x0_1->m0 != 0) {
        C_10e53d0_1* x0_2 = x0_1->sub_1106b80(40, 1);
        x0_2->m8 = 66;
        x0_2->m18 = x0;
        x0_2->m20 = x1;
        x0_1->sub_1107100(x0_2);
        return;
    }
}
}

namespace at_10e5440 {
struct C_10e5440_2;
struct C_10e5440_1;
struct C_10e5440;
struct C_10e5440_2 {
    void* sub_110a160(void*, void*, void*, void*, void*);
};
struct C_10e5440_1 {
};
struct C_10e5440 {
    void* f_10e5440(void* x1, void* x2, void* x3);
    char _0[0x8];
    C_10e5440_1 m8;
    char _9[0x1f];
    C_10e5440_2 m28;
};
void lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(void*, void*) noexcept __asm__("_ZN2nn2os9LockMutexEPNS0_9MutexTypeE");
extern __attribute__((visibility("default"))) char slot_1c94078;
void* C_10e5440::f_10e5440(void* x1, void* x2, void* x3) {
    lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(&m8, x1);
    void* x19_2 = m28.sub_110a160(x1, &slot_1c94078, nullptr, x2, x3);
    nn::os::UnlockMutex((nn::os::MutexType*)&m8);
    return x19_2;
}
}

namespace at_10e54d0 {
struct C_10e54d0_2;
struct C_10e54d0_1;
struct C_10e54d0;
struct C_10e54d0_2 {
    unsigned sub_110a1f0();
};
struct C_10e54d0_1 {
};
struct C_10e54d0 {
    unsigned long f_10e54d0();
    char _0[0x8];
    C_10e54d0_1 m8;
    char _9[0x1f];
    C_10e54d0_2 m28;
};
unsigned long C_10e54d0::f_10e54d0() {
    nn::os::LockMutex((nn::os::MutexType*)&m8);
    unsigned x19_2 = m28.sub_110a1f0();
    nn::os::UnlockMutex((nn::os::MutexType*)&m8);
    return (unsigned long)x19_2;
}
}

namespace at_10e5510 {
struct C_10e5510_3;
struct C_10e5510_2;
struct C_10e5510;
struct C_10e5510_1;
struct C_10e5510_3 {
    void sub_110a2e0(unsigned);
};
struct C_10e5510_2 {
};
struct C_10e5510 {
    void f_10e5510(unsigned p1);
    char _0[0x8];
    C_10e5510_2 m8;
    char _9[0x1f];
    C_10e5510_3 m28;
};
struct C_10e5510_1 {
    void sub_1107060(unsigned);
    unsigned sub_1107130(unsigned);
    unsigned char m0;
};
C_10e5510_1* sub_1107d60();
void lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(void*, unsigned) __asm__("_ZN2nn2os9LockMutexEPNS0_9MutexTypeE");
void C_10e5510::f_10e5510(unsigned p1) {
    unsigned long x1 = p1;
    lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(&m8, (unsigned)x1);
    m28.sub_110a2e0((unsigned)x1);
    C_10e5510_1* x0_3 = sub_1107d60();
    if (x0_3->m0 != 0) {
        x0_3->sub_1107060(x0_3->sub_1107130(1));
    }
    nn::os::UnlockMutex((nn::os::MutexType*)&m8);
}
}

namespace at_10e5580 {
struct C_10e5580;
struct C_10e5580_1;
struct C_10e5580 {
    void f_10e5580(C_10e5580_1* x1);
    C_10e5580* m0;
    C_10e5580* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    unsigned long m40;
    unsigned long m48;
    unsigned long m50;
    unsigned long m58;
    unsigned m60;
    unsigned m64;
    unsigned m68;
    unsigned m6c;
    unsigned m70;
    char _74[0x4];
    C_10e5580_1* m78;
    unsigned char m80;
};
struct C_10e5580_1 {
    void sub_10eb800();
};
void C_10e5580::f_10e5580(C_10e5580_1* x1) {
    m10 = &m10;
    m18 = &m10;
    m20 = &m20;
    m28 = &m20;
    m78 = x1;
    m80 = 0;
    m6c = 0;
    m70 = 0;
    m64 = 0;
    m68 = 0;
    m30 = &m30;
    m38 = &m30;
    m40 = 0x7fffffff00000001ul;
    m48 = 0x3f80000000000000ul;
    m50 = 0xffffffff00000000ul;
    m58 = 0x100000000ul;
    m60 = 1065353216;
    m0 = this;
    m8 = this;
    if (x1) {
        x1->sub_10eb800();
        return;
    }
}
}

namespace at_10e5e70 {
struct C_10e5e70_0;
struct C_10e5e70_1;
struct C_10e5e70_0 {
    char _0[0x64];
    float m64;
    char _68[0x10];
    C_10e5e70_1* m78;
};
struct C_10e5e70_1 {
    float sub_10eb8b0(unsigned);
};
float f_10e5e70(C_10e5e70_0* x0, unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 != 0) {
        if ((int)x1 <= 3) {
            return *(float*)((char*)((unsigned long)x0 + ((unsigned long)((unsigned)x1 - 1) << 2)) + 104);
        }
        return x0->m78->sub_10eb8b0((unsigned)x1);
    }
    return x0->m64;
}
}

namespace at_10e63c0 {
struct C_10e63c0;
struct C_10e63c0_1;
struct C_10e63c0_2;
struct C_10e63c0 {
    void f_10e63c0(C_10e63c0_2* x1);
    char _0[0x20];
    C_10e63c0_1* m20;
    char _28[0x20];
    unsigned m48;
};
struct C_10e63c0_1 {
    char _0[0x8];
    void* m8;
};
struct C_10e63c0_2 {
    char _0[0x8];
    C_10e63c0* m8;
    char _10[0x20];
    C_10e63c0_1* m30;
};
void C_10e63c0::f_10e63c0(C_10e63c0_2* x1) {
    C_10e63c0_1* x8_1 = x1->m30;
    x1->m8 = this;
    x1->m30 = m20;
    x8_1->m8 = &m20;
    m20->m8 = &x1->m30;
    m20 = x8_1;
    m48 = m48 + 1;
}
}

namespace at_10e63f0 {
struct C_10e63f0_3;
struct C_10e63f0;
struct C_10e63f0_1;
struct C_10e63f0_2;
struct C_10e63f0_3 {
};
struct C_10e63f0 {
    void* f_10e63f0();
    char _0[0x20];
    C_10e63f0_3 m20;
    char _21[0x7];
    C_10e63f0_1* m28;
};
struct C_10e63f0_1 {
    C_10e63f0_2* m0;
    C_10e63f0_1* m8;
};
struct C_10e63f0_2 {
    char _0[0x8];
    C_10e63f0_1* m8;
};
void* C_10e63f0::f_10e63f0() {
    C_10e63f0_1* x8_1p = m28;
    if (x8_1p == (__typeof__(x8_1p))&m20) {
        return nullptr;
    }
    C_10e63f0_1* x10_1 = x8_1p->m8;
    C_10e63f0_2* x11_1 = x10_1->m0;
    x8_1p->m0->m8 = x10_1;
    x10_1->m0 = x8_1p->m0;
    x11_1->m8 = x8_1p;
    x8_1p->m0 = x11_1;
    return ((char*)x8_1p - 48);
}
}

namespace at_10e73f0 {
unsigned long sub_10e4960();
unsigned long sub_10f2660(unsigned, unsigned);
void sub_1119ad0(unsigned, void*, unsigned, void*, void*);
void f_10e73f0(unsigned p0, void* x1, void* x2, void* x3) {
    sub_1119ad0((unsigned)sub_10f2660((unsigned)sub_10e4960(), 0), x1, p0 + 1, x2, x3);
}
}

namespace at_10e7440 {
unsigned long sub_10e4960();
unsigned long sub_10f2660(unsigned, unsigned);
void sub_1119ae0(unsigned, unsigned);
void f_10e7440(unsigned p0) {
    sub_1119ae0((unsigned)sub_10f2660((unsigned)sub_10e4960(), 0), p0 + 1);
}
}

namespace at_10e75a0 {
struct C_10e75a0 {
    void f_10e75a0();
    C_10e75a0* m0;
    C_10e75a0* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    void* m20;
    char _28[0x40];
    void* m68;
};
void C_10e75a0::f_10e75a0() {
    m0 = this;
    m8 = this;
    m10 = 0;
    m18 = nullptr;
    m68 = nullptr;
    m20 = nullptr;
}
}

namespace at_10e8400 {
struct C_10e8400_3;
struct C_10e8400;
struct C_10e8400_1;
struct C_10e8400_2;
struct C_10e8400_6;
struct C_10e8400_4;
struct C_10e8400_7;
struct C_10e8400_5;
struct C_10e8400_3 {
    void sub_10e87a0();
};
struct C_10e8400 {
    void f_10e8400();
    void* m0;
    char _8[0xf4];
    unsigned mfc;
    char _100[0x130];
    C_10e8400_3 m230;
};
struct C_10e8400_1 {
    C_10e8400_4* m0;
};
struct C_10e8400_2 {
    C_10e8400_5* m0;
};
struct C_10e8400_6 {
};
struct C_10e8400_4 {
    char _0[0x10];
    C_10e8400_6 m10;
};
struct C_10e8400_7 {
};
struct C_10e8400_5 {
    char _0[0x10];
    C_10e8400_7 m10;
};
extern C_10e8400_1 data_1c941e8;
extern C_10e8400_2 data_1c941f0;
void C_10e8400::f_10e8400() {
    m0 = &data_1c941e8.m0->m10;
    m230.sub_10e87a0();
    m0 = &data_1c941f0.m0->m10;
    mfc = 3;
}
}

namespace at_10e8450 {
struct C_10e8450_2;
struct C_10e8450;
struct C_10e8450_1;
struct C_10e8450_4;
struct C_10e8450_3;
struct C_10e8450_2 {
    void sub_10e87a0();
};
struct C_10e8450 {
    void f_10e8450();
    void* m0;
    char _8[0x228];
    C_10e8450_2 m230;
};
struct C_10e8450_1 {
    C_10e8450_3* m0;
};
struct C_10e8450_4 {
};
struct C_10e8450_3 {
    char _0[0x10];
    C_10e8450_4 m10;
};
extern C_10e8450_1 data_1c941e8;
void C_10e8450::f_10e8450() {
    m0 = &data_1c941e8.m0->m10;
    m230.sub_10e87a0();
    ::operator delete(this);
}
}

namespace at_10e8ff0 {
struct C_10e8ff0 {
    void f_10e8ff0(unsigned p1);
    char _0[0x38];
    unsigned char m38;
};
void C_10e8ff0::f_10e8ff0(unsigned p1) {
    m38 = p1 & 1;
}
}

namespace at_10e9200 {
struct C_10e9200;
struct C_10e9200_3;
struct C_10e9200_1;
struct C_10e9200_2;
struct C_10e9200 {
    void f_10e9200(C_10e9200_2* x1);
    void* m0;
};
struct C_10e9200_3 {
};
struct C_10e9200_1 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    char _4[0xc];
    C_10e9200_3 m10;
};
struct C_10e9200_2 {
    C_10e9200_1* sub_10e93f0();
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
    unsigned char m5;
    unsigned char m6;
    unsigned char m7;
    unsigned m8;
    short mc;
};
void C_10e9200::f_10e9200(C_10e9200_2* x1) {
    if (x1->m0 == 66 && x1->m1 == 65 && x1->m2 == 87 && x1->m3 == 83 && x1->m4 == 68 && x1->m5 == 32 && x1->m6 == 32 && x1->m7 == 32 && (unsigned)x1->mc == 0xfffffeff && x1->m8 == 65536) {
        C_10e9200_1* x0_2 = x1->sub_10e93f0();
        if (x0_2 && x0_2->m0 == 73 && x0_2->m1 == 78 && x0_2->m2 == 70 && x0_2->m3 == 79) {
            m0 = &x0_2->m10;
        }
    }
}
}

namespace at_10e92e0 {
struct C_10e92e0;
struct C_10e92e0_1;
struct C_10e92e0_2;
struct C_10e92e0_3;
struct C_10e92e0_4;
struct C_10e92e0_5;
struct C_10e92e0_6;
struct C_10e92e0_7;
struct C_10e92e0_8;
struct C_10e92e0 {
    unsigned f_10e92e0(C_10e92e0_5* x1);
    C_10e92e0_6* m0;
};
struct C_10e92e0_1 {
    unsigned m0;
};
struct C_10e92e0_2 {
    C_10e92e0_7* sub_10e9440();
    C_10e92e0_4* sub_10e9450(unsigned);
};
struct C_10e92e0_3 {
    char _0[0x4];
    unsigned m4;
};
struct C_10e92e0_4 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned char m14;
    unsigned char m15;
};
struct C_10e92e0_5 {
    unsigned m0;
    char _4[0xc];
    C_10e92e0_1 m10;
};
struct C_10e92e0_6 {
    C_10e92e0_8* sub_10e9400();
    C_10e92e0_2* sub_10e9410(unsigned);
};
struct C_10e92e0_7 {
    unsigned m0;
};
struct C_10e92e0_8 {
    unsigned m0;
};
unsigned C_10e92e0::f_10e92e0(C_10e92e0_5* x1) {
    unsigned x8_1 = m0->sub_10e9400()->m0;
    x1->m0 = x8_1;
    if ((int)x8_1 >= 1) {
        unsigned long x21_1 = 0;
        C_10e92e0_1* x24_1 = &x1->m10;
        do {
            C_10e92e0_2* x0_4 = m0->sub_10e9410((unsigned)x21_1);
            C_10e92e0_3* x26_1 = (C_10e92e0_3*)((char*)x1 + x21_1 * 244);
            unsigned x8_2 = x0_4->sub_10e9440()->m0;
            x26_1->m4 = x8_2;
            if ((int)x8_2 >= 1) {
                unsigned long x23_1 = 0;
                C_10e92e0_1* x27_1 = x24_1;
                do {
                    C_10e92e0_4* x0_7 = x0_4->sub_10e9450((unsigned)x23_1);
                    x27_1[-2].m0 = x0_7->m0;
                    x27_1[-1].m0 = x0_7->m4;
                    x27_1->m0 = x0_7->m8;
                    x27_1[1].m0 = x0_7->mc;
                    x27_1[2].m0 = x0_7->m10;
                    *(unsigned char*)((char*)x27_1 + 12) = x0_7->m14;
                    *(unsigned char*)((char*)x27_1 + 13) = x0_7->m15;
                    x23_1 = x23_1 + 1;
                    x27_1 = x27_1 + 6;
                } while ((long)x23_1 < (long)(int)x26_1->m4);
            }
            x21_1 = x21_1 + 1;
            x24_1 = x24_1 + 61;
        } while ((long)x21_1 < (long)(int)x1->m0);
    }
    return 1;
}
}

namespace at_10e9400 {
struct C_10e9400_0 {
    unsigned m0;
};
unsigned long f_10e9400(C_10e9400_0* x0) {
    return (unsigned long)((unsigned long)((char*)x0 + (unsigned long)x0->m0));
}
}

namespace at_10e9410 {
struct C_10e9410_0;
struct C_10e9410_1;
struct C_10e9410_0 {
    unsigned m0;
};
struct C_10e9410_1 {
    unsigned m0;
};
unsigned long f_10e9410(C_10e9410_1* x0, unsigned p1) {
    unsigned long x1 = p1;
    C_10e9410_0* x8_2 = (C_10e9410_0*)((char*)x0 + (unsigned long)x0->m0);
    if ((int)x8_2->m0 > (int)x1) {
        return (unsigned long)((unsigned long)((char*)x8_2 + (unsigned long)*(unsigned*)((char*)((char*)x8_2 + ((long)(int)x1 << 2)) + 4)));
    }
    return 0;
}
}

namespace at_10e9440 {
struct C_10e9440_0 {
    char _0[0x4];
    unsigned m4;
};
unsigned long f_10e9440(C_10e9440_0* x0) {
    return (unsigned long)((unsigned long)((char*)x0 + (unsigned long)x0->m4));
}
}

namespace at_10e9450 {
struct C_10e9450_0;
struct C_10e9450_1;
struct C_10e9450_0 {
    unsigned m0;
};
struct C_10e9450_1 {
    char _0[0x4];
    unsigned m4;
};
unsigned long f_10e9450(C_10e9450_1* x0, unsigned p1) {
    unsigned long x1 = p1;
    C_10e9450_0* x8_2 = (C_10e9450_0*)((char*)x0 + (unsigned long)x0->m4);
    if ((int)x8_2->m0 > (int)x1) {
        return (unsigned long)((unsigned long)((char*)x8_2 + (unsigned long)*(unsigned*)((char*)((char*)x8_2 + ((long)(int)x1 << 2)) + 4)));
    }
    return 0;
}
}

namespace at_10eac30 {
struct C_10eac30;
struct C_10eac30_1;
struct C_10eac30_3;
struct C_10eac30_2;
struct C_10eac30 {
    void f_10eac30();
    void* m0;
    char _8[0xf4];
    unsigned mfc;
};
struct C_10eac30_1 {
    C_10eac30_2* m0;
};
struct C_10eac30_3 {
};
struct C_10eac30_2 {
    char _0[0x10];
    C_10eac30_3 m10;
};
extern C_10eac30_1 data_1c941f0;
void C_10eac30::f_10eac30() {
    m0 = &data_1c941f0.m0->m10;
    mfc = 3;
}
}

namespace at_10eac70 {
struct C_10eac70_2;
struct C_10eac70;
struct C_10eac70_1;
struct C_10eac70_2 {
};
struct C_10eac70 {
    void f_10eac70();
    void* m0;
    C_10eac70_2 m8;
    char _9[0x27];
    void* m30;
    char _38[0x8];
    unsigned long m40;
    void* m48;
    unsigned char m50;
    char _51[0x3];
    unsigned m54;
    unsigned m58;
    unsigned m5c;
    float m60;
    unsigned m64;
    unsigned long m68;
    unsigned long m70;
    unsigned long m78;
    unsigned long m80;
    unsigned long m88;
    unsigned long m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
};
struct C_10eac70_1 {
    void* m0;
};
void lib__ZN2nn2os15InitializeEventEPNS0_9EventTypeEbNS0_14EventClearModeE(void*, unsigned, unsigned) __asm__("_ZN2nn2os15InitializeEventEPNS0_9EventTypeEbNS0_14EventClearModeE");
extern C_10eac70_1 data_1c94200;
void C_10eac70::f_10eac70() {
    m0 = ((char*)data_1c94200.m0 + 16);
    lib__ZN2nn2os15InitializeEventEPNS0_9EventTypeEbNS0_14EventClearModeE(&m8, 0, 0);
    m68 = 0x3f8000003f800000ul;
    m70 = 0x3f8000003f800000ul;
    m88 = 0x3f8000003f800000ul;
    m90 = 0x3f8000003f800000ul;
    *(void**)((char*)this + 53) = nullptr;
    m30 = nullptr;
    m54 = 0;
    m58 = 0;
    m64 = 0;
    m78 = 0x3f8000003f800000ul;
    m80 = 0x3f8000003f800000ul;
    m40 = 0x3f8000003f800000ul;
    m48 = nullptr;
    m50 = 255;
    m5c = 1;
    m60 = 1.0f;
    ma8 = nullptr;
    mb0 = nullptr;
    m98 = nullptr;
    ma0 = nullptr;
    nn::os::SignalEvent((nn::os::EventType*)&m8);
}
}

namespace at_10ead40 {
struct C_10ead40_2;
struct C_10ead40;
struct C_10ead40_1;
struct C_10ead40_2 {
};
struct C_10ead40 {
    void f_10ead40();
    char _0[0x8];
    C_10ead40_2 m8;
    char _9[0x27];
    C_10ead40_1* m30;
};
struct C_10ead40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(unsigned);
};
void C_10ead40::f_10ead40() {
    C_10ead40_1* x0_1 = m30;
    if (x0_1) {
        x0_1->v3(0xffffffff);
        m30 = nullptr;
    }
    nn::os::SignalEvent((nn::os::EventType*)&m8);
}
}

namespace at_10ead80 {
struct C_10ead80 {
    void f_10ead80(unsigned p1, float s0);
    char _0[0x4c];
    float m4c;
    unsigned char m50;
};
void C_10ead80::f_10ead80(unsigned p1, float s0) {
    m50 = p1;
    m4c = s0;
}
}

namespace at_10ead90 {
struct C_10ead90_2;
struct C_10ead90;
struct C_10ead90_1;
struct C_10ead90_4;
struct C_10ead90_3;
struct C_10ead90_2 {
};
struct C_10ead90 {
    void f_10ead90();
    void* m0;
    C_10ead90_2 m8;
};
struct C_10ead90_1 {
    C_10ead90_3* m0;
};
struct C_10ead90_4 {
};
struct C_10ead90_3 {
    char _0[0x10];
    C_10ead90_4 m10;
};
extern C_10ead90_1 data_1c94200;
void C_10ead90::f_10ead90() {
    m0 = &data_1c94200.m0->m10;
    nn::os::FinalizeEvent((nn::os::EventType*)&m8);
}
}

namespace at_10eb390 {
struct C_10eb390;
struct C_10eb390_5;
struct C_10eb390_1;
struct C_10eb390_6;
struct C_10eb390_2;
struct C_10eb390_7;
struct C_10eb390_3;
struct C_10eb390_4;
struct C_10eb390 {
    void f_10eb390(C_10eb390_4* x1);
    void* m0;
    void* m8;
    void* m10;
};
struct C_10eb390_5 {
};
struct C_10eb390_1 {
    unsigned m0;
    char _4[0x4];
    C_10eb390_5 m8;
};
struct C_10eb390_6 {
};
struct C_10eb390_2 {
    unsigned m0;
    char _4[0x4];
    C_10eb390_6 m8;
};
struct C_10eb390_7 {
};
struct C_10eb390_3 {
    unsigned m0;
    char _4[0x4];
    C_10eb390_7 m8;
};
struct C_10eb390_4 {
    C_10eb390_2* sub_10eb550();
    C_10eb390_3* sub_10eb5b0();
    C_10eb390_1* sub_10eb610();
    unsigned m0;
    short m4;
    char _6[0x2];
    unsigned m8;
};
void C_10eb390::f_10eb390(C_10eb390_4* x1) {
    C_10eb390_1* x0_6;
    C_10eb390_2* x20_1;
    C_10eb390_3* x21_1;
    m8 = nullptr;
    m10 = nullptr;
    m0 = nullptr;
    if (x1->m0 != 1347569478 || (unsigned)x1->m4 != 0xfffffeff || x1->m8 != 65536) {
        goto L10eb458;
    }
n3:;
    x20_1 = x1->sub_10eb550();
    x21_1 = x1->sub_10eb5b0();
    x0_6 = x1->sub_10eb610();
    if (!x20_1 || !x21_1 || x20_1->m0 != 1330007625 || x21_1->m0 != 1162627398) {
        goto L10eb458;
    }
n7:;
    if (!x0_6) {
        goto L10eb44c;
    }
n8:;
    if (x0_6->m0 != 1481002569) {
        goto L10eb458;
    }
n9:;
    m10 = &x0_6->m8;
L10eb44c:;
    m0 = &x20_1->m8;
    m8 = &x21_1->m8;
L10eb458:;
}
}

namespace at_10eb8b0 {
struct C_10eb8b0;
struct C_10eb8b0_1;
struct C_10eb8b0 {
    float f_10eb8b0(unsigned p1);
    C_10eb8b0_1* m0;
};
struct C_10eb8b0_1 {
    unsigned long m0;
    unsigned m8;
};
float C_10eb8b0::f_10eb8b0(unsigned p1) {
    float s0_1 = 0.0f;
    unsigned x8_1 = p1 - 4;
    if ((int)p1 >= 4) {
        C_10eb8b0_1* x9_1 = m0;
        if ((int)x9_1->m8 > (int)x8_1) {
            s0_1 = *(float*)((char*)x9_1->m0 + ((long)(int)x8_1 << 2));
        }
    }
    return s0_1;
}
}

namespace at_10eb8e0 {
struct C_10eb8e0 {
    unsigned long f_10eb8e0();
    void* m0;
};
unsigned long C_10eb8e0::f_10eb8e0() {
    return (unsigned long)(m0 != nullptr);
}
}

namespace at_10eb8f0 {
struct C_10eb8f0;
struct C_10eb8f0_1;
struct C_10eb8f0 {
    void f_10eb8f0(unsigned p1, float s0);
    C_10eb8f0_1* m0;
};
struct C_10eb8f0_1 {
    unsigned long m0;
    unsigned m8;
};
void C_10eb8f0::f_10eb8f0(unsigned p1, float s0) {
    unsigned x8_1 = p1 - 4;
    if ((int)p1 >= 4) {
        C_10eb8f0_1* x9_1 = m0;
        if ((int)x9_1->m8 > (int)x8_1) {
            *(float*)((char*)x9_1->m0 + ((long)(int)x8_1 << 2)) = s0;
        }
    }
}
}

namespace at_10eb940 {
struct C_10eb940 {
    float f_10eb940(unsigned p1, unsigned p2);
    char _0[0x8];
    unsigned long m8;
};
float C_10eb940::f_10eb940(unsigned p1, unsigned p2) {
    return *(float*)((char*)((char*)m8 + (long)(int)p1 * 96) + ((long)(int)p2 << 2));
}
}

namespace at_10eb980 {
struct C_10eb980;
struct C_10eb980_1;
struct C_10eb980 {
    unsigned long f_10eb980();
    char _0[0x8];
    C_10eb980_1* m8;
};
struct C_10eb980_1 {
    char _0[0xc0];
    unsigned char mc0;
};
unsigned long C_10eb980::f_10eb980() {
    return (unsigned long)m8->mc0;
}
}

namespace at_10eb990 {
struct C_10eb990;
struct C_10eb990_1;
struct C_10eb990 {
    void f_10eb990(unsigned p1);
    char _0[0x8];
    C_10eb990_1* m8;
};
struct C_10eb990_1 {
    char _0[0xc0];
    unsigned char mc0;
};
void C_10eb990::f_10eb990(unsigned p1) {
    C_10eb990_1* x8_1 = m8;
    x8_1->mc0 = p1 & 1;
}
}

namespace at_10eb9a0 {
struct C_10eb9a0;
struct C_10eb9a0_1;
struct C_10eb9a0 {
    unsigned long f_10eb9a0(unsigned p1);
    char _0[0x8];
    C_10eb9a0_1* m8;
};
struct C_10eb9a0_1 {
    char _0[0xc8];
    unsigned long mc8;
};
unsigned long C_10eb9a0::f_10eb9a0(unsigned p1) {
    return (unsigned long)*(unsigned char*)((char*)m8->mc8 + (long)(int)p1);
}
}

namespace at_10eb9b0 {
struct C_10eb9b0;
struct C_10eb9b0_1;
struct C_10eb9b0 {
    void f_10eb9b0(unsigned p1, unsigned p2);
    char _0[0x8];
    C_10eb9b0_1* m8;
};
struct C_10eb9b0_1 {
    char _0[0xc8];
    unsigned long mc8;
};
void C_10eb9b0::f_10eb9b0(unsigned p1, unsigned p2) {
    unsigned long x8_2 = m8->mc8;
    *(unsigned char*)((char*)x8_2 + (long)(int)p1) = p2 & 1;
}
}

namespace at_10eb9d0 {
struct C_10eb9d0 {
    unsigned long f_10eb9d0();
    char _0[0x8];
    void* m8;
};
unsigned long C_10eb9d0::f_10eb9d0() {
    return (unsigned long)(m8 != nullptr);
}
}

namespace at_10eba00 {
struct C_10eba00;
struct C_10eba00_1;
struct C_10eba00 {
    float f_10eba00();
    char _0[0x10];
    C_10eba00_1* m10;
};
struct C_10eba00_1 {
    char _0[0x14];
    float m14;
};
float C_10eba00::f_10eba00() {
    return m10->m14;
}
}

namespace at_10eba10 {
struct C_10eba10;
struct C_10eba10_1;
struct C_10eba10 {
    void f_10eba10(float s0);
    char _0[0x10];
    C_10eba10_1* m10;
};
struct C_10eba10_1 {
    char _0[0x14];
    float m14;
};
void C_10eba10::f_10eba10(float s0) {
    C_10eba10_1* x8_1 = m10;
    if (x8_1) {
        x8_1->m14 = s0;
    }
}
}

namespace at_10eba20 {
struct C_10eba20;
struct C_10eba20_1;
struct C_10eba20 {
    unsigned f_10eba20(unsigned p1);
    char _0[0x10];
    C_10eba20_1* m10;
};
struct C_10eba20_1 {
    unsigned long m0;
    unsigned m8;
};
unsigned C_10eba20::f_10eba20(unsigned p1) {
    unsigned long x1 = p1;
    if (!(x1 >> 31 & 1)) {
        C_10eba20_1* x8_1 = m10;
        if ((int)x8_1->m8 > (int)x1) {
            return *(unsigned char*)((char*)x8_1->m0 + (long)(int)x1);
        }
        return 0;
    }
    return 0;
}
}

namespace at_10eba50 {
struct C_10eba50 {
    unsigned long f_10eba50();
    char _0[0x10];
    void* m10;
};
unsigned long C_10eba50::f_10eba50() {
    return (unsigned long)(m10 != nullptr);
}
}

namespace at_10eba60 {
struct C_10eba60;
struct C_10eba60_1;
struct C_10eba60 {
    unsigned f_10eba60();
    char _0[0x10];
    C_10eba60_1* m10;
};
struct C_10eba60_1 {
    char _0[0x10];
    unsigned char m10;
};
unsigned C_10eba60::f_10eba60() {
    C_10eba60_1* x8_1 = m10;
    if (x8_1) {
        return x8_1->m10 != 0;
    }
    return 0;
}
}

namespace at_10eba80 {
struct C_10eba80;
struct C_10eba80_1;
struct C_10eba80 {
    void f_10eba80(unsigned p1);
    char _0[0x10];
    C_10eba80_1* m10;
};
struct C_10eba80_1 {
    char _0[0x10];
    unsigned char m10;
};
void C_10eba80::f_10eba80(unsigned p1) {
    C_10eba80_1* x8_1 = m10;
    if (x8_1) {
        x8_1->m10 = p1 & 1;
    }
}
}

namespace at_10ebca0 {
unsigned long f_10ebca0(unsigned p0) {
    return (long)(int)p0 + 7 & 0xfffffffffffffff8ul;
}
}

namespace at_10ebf00 {
struct C_10ebf00_5;
struct C_10ebf00;
struct C_10ebf00_1;
struct C_10ebf00_2;
struct C_10ebf00_3;
struct C_10ebf00_4;
struct C_10ebf00_5 {
};
struct C_10ebf00 {
    void f_10ebf00();
    char _0[0x10];
    unsigned long m10;
    char _18[0x8];
    unsigned long m20;
    char _28[0x18];
    C_10ebf00_5 m40;
    char _41[0x7];
    C_10ebf00_1* m48;
};
struct C_10ebf00_1 {
    C_10ebf00_4* m0;
    C_10ebf00_1* m8;
    void* m10;
    void* m18;
};
struct C_10ebf00_2 {
    C_10ebf00_3* sub_1106b80(unsigned, unsigned);
    void sub_1106f80(unsigned, unsigned);
    void sub_1107100(void*);
};
struct C_10ebf00_3 {
    char _0[0x8];
    unsigned m8;
    char _c[0xc];
    unsigned long m18;
    void* m20;
};
struct C_10ebf00_4 {
    char _0[0x8];
    C_10ebf00_1* m8;
};
C_10ebf00_2* sub_1107de0();
void C_10ebf00::f_10ebf00() {
    C_10ebf00_1* x21_1pa;
    C_10ebf00_2* x0_1 = sub_1107de0();
    C_10ebf00_3* x0_2 = x0_1->sub_1106b80(40, 0);
    x0_2->m8 = 66;
    unsigned long x8_2 = m10;
    x0_2->m18 = x8_2;
    unsigned long x8_3 = m10;
    unsigned long x9_1 = m20;
    x0_2->m20 = (void*)(x9_1 - x8_3);
    x0_1->sub_1107100(x0_2);
    x0_1->sub_1106f80(0, 0);
    C_10ebf00_1* x21_1p = m48;
    C_10ebf00_1* x21_1 = x21_1p;
    m20 = m10;
    if ((void*)&m40 != (void*)x21_1p) {
        do {
            void* x8_6 = x21_1->m10;
            if (x8_6) {
                ((void (*)(unsigned long))x8_6)((unsigned long)x21_1->m18);
            }
            x21_1pa = x21_1->m8;
            x21_1 = x21_1pa;
        } while ((void*)&m40 != (void*)x21_1pa);
        do {
            C_10ebf00_1* x8_7p = m48;
            if (x8_7p == (__typeof__(x8_7p))&m40) {
                break;
            }
            C_10ebf00_4* x9_2 = x8_7p->m0;
            C_10ebf00_1* x10_1 = x8_7p->m8;
            C_10ebf00_4* x11_1 = x10_1->m0;
            x9_2->m8 = x10_1;
            x10_1->m0 = x8_7p->m0;
            x11_1->m8 = x8_7p;
            x8_7p->m0 = x11_1;
        } while (1);
    }
}
}

}
// family 0x10e0110 _ZN3per10at_10e01109C_10e01109f_10e0110EmmPvS2_
// family 0x10e0590 _ZN3per10at_10e05909C_10e05909f_10e0590Ev
// family 0x10e2310 _ZN3per10at_10e23109C_10e23109f_10e2310EPv
// family 0x10e2330 _ZN3per10at_10e23309C_10e23309f_10e2330EPvS2_
// family 0x10e3210 _ZN3per10at_10e32109C_10e32109f_10e3210Ev
// family 0x10e34c0 _ZN3per10at_10e34c09C_10e34c09f_10e34c0Ev
// family 0x10e3d60 _ZN3per10at_10e3d609C_10e3d609f_10e3d60EPvS2_jS2_S2_
// family 0x10e4910 _ZN3per10at_10e49109C_10e49109f_10e4910EPv
// family 0x10e4920 _ZN3per10at_10e49209C_10e49209f_10e4920EPvS2_
// family 0x10e4960 _ZN3per10at_10e49609f_10e4960Ev
// family 0x10e49e0 _ZN3per10at_10e49e09C_10e49e09f_10e49e0Ev
// family 0x10e50b0 _ZN3per10at_10e50b09C_10e50b09f_10e50b0EPNS0_11C_10e50b0_1E
// family 0x10e50f0 _ZN3per10at_10e50f09C_10e50f09f_10e50f0EPNS0_11C_10e50f0_1E
// family 0x10e5130 _ZN3per10at_10e51309C_10e51309f_10e5130Ev
// family 0x10e5180 _ZN3per10at_10e51809C_10e51809f_10e5180Ev
// family 0x10e51c0 _ZN3per10at_10e51c09C_10e51c09f_10e51c0Ev
// family 0x10e5260 _ZN3per10at_10e52609C_10e52609f_10e5260Ev
// family 0x10e52b0 _ZN3per10at_10e52b09f_10e52b0EPNS0_11C_10e52b0_0Emm
// family 0x10e5360 _ZN3per10at_10e53609C_10e53609f_10e5360EPv
// family 0x10e53d0 _ZN3per10at_10e53d09f_10e53d0EPvS1_
// family 0x10e5440 _ZN3per10at_10e54409C_10e54409f_10e5440EPvS2_S2_
// family 0x10e54d0 _ZN3per10at_10e54d09C_10e54d09f_10e54d0Ev
// family 0x10e5510 _ZN3per10at_10e55109C_10e55109f_10e5510Ej
// family 0x10e5580 _ZN3per10at_10e55809C_10e55809f_10e5580EPNS0_11C_10e5580_1E
// family 0x10e5e70 _ZN3per10at_10e5e709f_10e5e70EPNS0_11C_10e5e70_0Ej
// family 0x10e63c0 _ZN3per10at_10e63c09C_10e63c09f_10e63c0EPNS0_11C_10e63c0_2E
// family 0x10e63f0 _ZN3per10at_10e63f09C_10e63f09f_10e63f0Ev
// family 0x10e73f0 _ZN3per10at_10e73f09f_10e73f0EjPvS1_S1_
// family 0x10e7440 _ZN3per10at_10e74409f_10e7440Ej
// family 0x10e75a0 _ZN3per10at_10e75a09C_10e75a09f_10e75a0Ev
// family 0x10e8400 _ZN3per10at_10e84009C_10e84009f_10e8400Ev
// family 0x10e8450 _ZN3per10at_10e84509C_10e84509f_10e8450Ev
// family 0x10e8ff0 _ZN3per10at_10e8ff09C_10e8ff09f_10e8ff0Ej
// family 0x10e9200 _ZN3per10at_10e92009C_10e92009f_10e9200EPNS0_11C_10e9200_2E
// family 0x10e92e0 _ZN3per10at_10e92e09C_10e92e09f_10e92e0EPNS0_11C_10e92e0_5E
// family 0x10e9400 _ZN3per10at_10e94009f_10e9400EPNS0_11C_10e9400_0E
// family 0x10e9410 _ZN3per10at_10e94109f_10e9410EPNS0_11C_10e9410_1Ej
// family 0x10e9440 _ZN3per10at_10e94409f_10e9440EPNS0_11C_10e9440_0E
// family 0x10e9450 _ZN3per10at_10e94509f_10e9450EPNS0_11C_10e9450_1Ej
// family 0x10eac30 _ZN3per10at_10eac309C_10eac309f_10eac30Ev
// family 0x10eac70 _ZN3per10at_10eac709C_10eac709f_10eac70Ev
// family 0x10ead40 _ZN3per10at_10ead409C_10ead409f_10ead40Ev
// family 0x10ead80 _ZN3per10at_10ead809C_10ead809f_10ead80Ejf
// family 0x10ead90 _ZN3per10at_10ead909C_10ead909f_10ead90Ev
// family 0x10eb390 _ZN3per10at_10eb3909C_10eb3909f_10eb390EPNS0_11C_10eb390_4E
// family 0x10eb8b0 _ZN3per10at_10eb8b09C_10eb8b09f_10eb8b0Ej
// family 0x10eb8e0 _ZN3per10at_10eb8e09C_10eb8e09f_10eb8e0Ev
// family 0x10eb8f0 _ZN3per10at_10eb8f09C_10eb8f09f_10eb8f0Ejf
// family 0x10eb940 _ZN3per10at_10eb9409C_10eb9409f_10eb940Ejj
// family 0x10eb980 _ZN3per10at_10eb9809C_10eb9809f_10eb980Ev
// family 0x10eb990 _ZN3per10at_10eb9909C_10eb9909f_10eb990Ej
// family 0x10eb9a0 _ZN3per10at_10eb9a09C_10eb9a09f_10eb9a0Ej
// family 0x10eb9b0 _ZN3per10at_10eb9b09C_10eb9b09f_10eb9b0Ejj
// family 0x10eb9d0 _ZN3per10at_10eb9d09C_10eb9d09f_10eb9d0Ev
// family 0x10eba00 _ZN3per10at_10eba009C_10eba009f_10eba00Ev
// family 0x10eba10 _ZN3per10at_10eba109C_10eba109f_10eba10Ef
// family 0x10eba20 _ZN3per10at_10eba209C_10eba209f_10eba20Ej
// family 0x10eba50 _ZN3per10at_10eba509C_10eba509f_10eba50Ev
// family 0x10eba60 _ZN3per10at_10eba609C_10eba609f_10eba60Ev
// family 0x10eba80 _ZN3per10at_10eba809C_10eba809f_10eba80Ej
// family 0x10ebca0 _ZN3per10at_10ebca09f_10ebca0Ej
// family 0x10ebf00 _ZN3per10at_10ebf009C_10ebf009f_10ebf00Ev
