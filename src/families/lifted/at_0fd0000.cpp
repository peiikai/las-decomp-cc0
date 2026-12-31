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
struct IMPORT mutex { ~mutex(); };
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_fd2c00 {
struct C_fd2c00_2;
struct C_fd2c00_1;
struct C_fd2c00;
struct C_fd2c00_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_fd2c00_1 {
};
struct C_fd2c00 {
    void* sub_0fd1b00(void*);
    void sub_0fd1c80(void*);
    void f_fd2c00(void* x1);
    char _0[0x8];
    C_fd2c00_1 m8;
    char _9[0xe7];
    C_fd2c00_2 mf0;
};
void C_fd2c00::f_fd2c00(void* x1) {
    void* x0_1 = sub_0fd1b00(((char*)x1 + 32));
    if ((void*)&m8 != (void*)x0_1) {
        itself(mf0).v6(((char*)x0_1 + 40));
        sub_0fd1c80(x0_1);
        return;
    }
}
}

namespace at_fd2c60 {
struct C_fd2c60_2;
struct C_fd2c60_1;
struct C_fd2c60;
struct C_fd2c60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_fd2c60_1 {
};
struct C_fd2c60 {
    void* sub_0fd1c80(void*);
    void f_fd2c60();
    void* m0;
    C_fd2c60_1 m8;
    char _9[0xe7];
    C_fd2c60_2 mf0;
};
void C_fd2c60::f_fd2c60() {
    void* x0_3;
    void* x20_1p = m0;
    void* x20_1 = x20_1p;
    if ((void*)&m8 != (void*)x20_1p) {
        do {
            itself(mf0).v6(((char*)x20_1 + 40));
            x0_3 = sub_0fd1c80(x20_1);
            x20_1 = x0_3;
        } while ((void*)&m8 != (void*)x0_3);
    }
}
}

namespace at_fd2fd0 {
struct C_fd2fd0;
struct C_fd2fd0_1;
struct C_fd2fd0 {
    void f_fd2fd0();
    char _0[0x8];
    C_fd2fd0_1* m8;
};
struct C_fd2fd0_1 {
    char _0[0x148];
    unsigned char m148;
};
void C_fd2fd0::f_fd2fd0() {
    m8->m148 = 0;
}
}

namespace at_fd3950 {
struct C_fd3950_0;
struct C_fd3950_1;
struct C_fd3950_2;
struct C_fd3950_3;
struct C_fd3950_4;
struct C_fd3950_5;
struct C_fd3950_6;
struct C_fd3950_7;
struct C_fd3950_8;
struct C_fd3950_9;
struct C_fd3950_0 {
    float m0;
};
struct C_fd3950_1 {
    unsigned char m0;
};
struct C_fd3950_2 {
    float m0;
};
struct C_fd3950_3 {
    float m0;
};
struct C_fd3950_4 {
    float m0;
};
struct C_fd3950_5 {
    float m0;
};
struct C_fd3950_6 {
    unsigned m0;
};
struct C_fd3950_7 {
    unsigned m0;
};
struct C_fd3950_8 {
    void* m0;
};
struct C_fd3950_9 {
    void* m0;
};
void* lib__ZNSt3__16chrono12steady_clock3nowEv() __asm__("_ZNSt3__16chrono12steady_clock3nowEv");
extern C_fd3950_0 data_1c34538;
extern C_fd3950_1 data_1cc6e78;
extern C_fd3950_2 data_1cc6e7c;
extern C_fd3950_3 data_1cc6e80;
extern C_fd3950_4 data_1cc6e84;
extern C_fd3950_5 data_1cc6e88;
extern C_fd3950_6 data_1cc6e8c;
extern C_fd3950_7 data_1cc6e90;
extern C_fd3950_8 data_1ccf748;
extern C_fd3950_9 data_1ccf750;
void* f_fd3950() {
    data_1cc6e78.m0 = 1;
    data_1cc6e7c.m0 = 60.f;
    data_1cc6e80.m0 = 0.016666668f;
    data_1cc6e84.m0 = 0.06666667f;
    data_1cc6e88.m0 = 0.016666668f;
    data_1c34538.m0 = 60.f;
    void* x0_1 = lib__ZNSt3__16chrono12steady_clock3nowEv();
    data_1ccf748.m0 = x0_1;
    data_1cc6e8c.m0 = 0;
    data_1ccf750.m0 = x0_1;
    data_1cc6e90.m0 = 0;
    return x0_1;
}
}

namespace at_fd3b20 {
struct C_fd3b20_2;
struct C_fd3b20;
struct C_fd3b20_1;
struct C_fd3b20_3;
struct C_fd3b20_2 {
    void sub_00a9550() noexcept;
    void* m0;
};
struct C_fd3b20 {
    void sub_0fd4470();
    void f_fd3b20() noexcept;
    void* m0;
    char _8[0x8];
    C_fd3b20_1* m10;
    C_fd3b20_2 m18;
    void* m20;
    void* m28;
    char _30[0x8];
    C_fd3b20_3* m38;
    char _40[0x10];
    std::__1::recursive_mutex m50;
};
struct C_fd3b20_1 {
    void sub_0fd4520() noexcept;
};
struct C_fd3b20_3 {
    void sub_00a94a0() noexcept;
};
extern char data_1b59008;
extern char data_1b59050;
extern char data_1b59098;
extern char data_1c34550;
void C_fd3b20::f_fd3b20() noexcept {
    C_fd3b20_1* x19_2;
    m0 = &data_1c34550;
    auto cw_ = [&]() INLINE {
        m18.sub_00a9550();
        m10->sub_0fd4520();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fd4470();
    cw.on = false;
    m18.m0 = &data_1b59008;
    m50.~recursive_mutex();
    m38->sub_00a94a0();
    m18.m0 = &data_1b59050;
    m20 = &data_1b59098;
    m28 = nullptr;
    x19_2 = m10;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_fd4470 {
struct C_fd4470;
struct C_fd4470_1;
struct C_fd4470_2;
struct C_fd4470_3;
struct C_fd4470_4;
struct C_fd4470 {
    void f_fd4470();
    char _0[0x8];
    C_fd4470_1* m8;
    Owner* m10;
    char _18[0x18];
    void* m30;
    C_fd4470_2* m38;
    void* m40;
    unsigned m48;
    char _4c[0x4];
    std::__1::recursive_mutex m50;
    char _51[0x1f];
    unsigned m70;
};
struct C_fd4470_1 {
    char _0[0x148];
    C_fd4470_3* m148;
};
struct C_fd4470_2 {
    void sub_00a94a0();
};
struct C_fd4470_3 {
    char _0[0x290];
    C_fd4470_4* m290;
};
struct C_fd4470_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void C_fd4470::f_fd4470() {
    unsigned x1_1 = m70;
    if (x1_1 != 0) {
        m8->m148->m290->v5(x1_1);
        m70 = 0;
    }
    Owner* x20_1 = m10;
    m8 = nullptr;
    m10 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m50.lock();
    __atomic_store_n(&m48, 0, __ATOMIC_RELEASE);
    m38->sub_00a94a0();
    m38 = nullptr;
    m40 = nullptr;
    m30 = &m38;
    m50.unlock();
}
}

namespace at_fd49f0 {
struct C_fd49f0;
struct C_fd49f0_3;
struct C_fd49f0_1;
struct C_fd49f0_2;
struct C_fd49f0 {
    void f_fd49f0(C_fd49f0_2* x1);
    char _0[0x8];
    C_fd49f0_1* m8;
};
struct C_fd49f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_fd49f0_1 {
    void sub_0fd4470();
    char _0[0x18];
    C_fd49f0_3 m18;
};
struct C_fd49f0_2 {
    unsigned char m0;
};
void C_fd49f0::f_fd49f0(C_fd49f0_2* x1) {
    C_fd49f0_1* x19_1 = m8;
    unsigned x20_1 = x1->m0;
    itself(x19_1->m18).v6(x20_1 != 0);
    if (x20_1 == 0) {
        return;
    }
    x19_1->sub_0fd4470();
}
}

namespace at_fd4f70 {
struct C_fd4f70;
struct C_fd4f70_1;
struct C_fd4f70_2;
struct C_fd4f70 {
    void f_fd4f70() noexcept;
    C_fd4f70_2* m0;
    C_fd4f70_1* m8;
};
struct C_fd4f70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void sub_0fd50f0() noexcept;
};
struct C_fd4f70_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void sub_0fd5130() noexcept;
};
void C_fd4f70::f_fd4f70() noexcept {
    C_fd4f70_1* x0_1;
    C_fd4f70_2* x0_2;
    C_fd4f70_1* x0_3;
    C_fd4f70_2* x0_4;
    x0_1 = m8;
    if (x0_1) {
        if ((int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
            auto cw_ = [&]() INLINE {
                m8->sub_0fd50f0();
                m0->sub_0fd5130();
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->v3();
            cw.on = false;
        }
        m8 = nullptr;
    }
    x0_2 = m0;
    if (x0_2) {
        if ((int)__atomic_fetch_sub((unsigned*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
            {
            auto c8_ = [&]() INLINE {
                m8->sub_0fd50f0();
                m0->sub_0fd5130();
            };
            Guard<decltype(c8_)> c8{c8_, true};
            x0_2->v3();
            c8.on = false;
            }
        }
        x0_3 = m8;
        m0 = nullptr;
        if (x0_3) {
            if ((int)__atomic_fetch_sub((unsigned*)((char*)x0_3 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
                x0_3->v3();
            }
            auto v_38_ = m0;
            x0_4 = v_38_;
            if (x0_4 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_4 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
                x0_4->v3();
            }
        }
    }
}
}

namespace at_fd50f0 {
struct C_fd50f0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void f_fd50f0(C_fd50f0_0* x0) noexcept {
    if (x0 && (int)__atomic_fetch_sub((unsigned*)((char*)x0 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0->v3();
    }
}
}

namespace at_fd5380 {
struct C_fd5380_0;
struct C_fd5380_1;
struct C_fd5380_0 {
    char _0[0x10];
    int m10;
    char _14[0x4];
    unsigned long m18;
    char _20[0x10];
    int m30;
};
struct C_fd5380_1 {
    char _0[0x8];
    C_fd5380_0* m8;
    unsigned char m10;
};
void* sub_113e540(unsigned long);
void sub_113e560(unsigned long);
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
void f_fd5380(C_fd5380_1* x0, void* x1) {
    unsigned long x0_1;
    void* x0_2;
    C_fd5380_0* x19_2;
    void* x1_1;
    C_fd5380_0* x21_1;
    unsigned long x8_2;
    unsigned long x8_3;
    if (x0->m10 == 0) {
        goto Lfd53f0;
    }
n1:;
    x21_1 = x0->m8;
    x8_2 = (long)x21_1->m30;
    if (!(x8_2 >> 31 & 1)) {
        goto Lfd5400;
    }
Lfd53ac:;
    x0_1 = x21_1->m18;
    x21_1->m30 = 0;
    x0_2 = sub_113e540(x0_1);
    x21_1 = x0->m8;
    x1_1 = x0_2;
Lfd53c0:;
    (unsigned long)__builtin_memcpy(x1, x1_1, (long)x21_1->m10);
    x19_2 = x0->m8;
    x8_3 = (long)x19_2->m30;
    if (x8_3 >> 31 & 1) {
        goto Lfd53f0;
    }
n3:;
    sub_113e560((unsigned long)((unsigned long)((char*)x19_2->m18 + x8_3 * 72)));
    x19_2->m30 = 0xffffffff;
Lfd53f0:;
    return;
Lfd5400:;
    if ((unsigned)x8_2 == 0) {
        goto Lfd5420;
    }
n4:;
    sub_113e560((unsigned long)((unsigned long)((char*)x21_1->m18 + x8_2 * 72)));
    x21_1->m30 = 0xffffffff;
    goto Lfd53ac;
Lfd5420:;
    x1_1 = nullptr;
    goto Lfd53c0;
}
}

namespace at_fd5f50 {
struct C_fd5f50 {
    virtual void v0();
    void sub_0fee220();
    void f_fd5f50();
};
void C_fd5f50::f_fd5f50() {
    v0();
    sub_0fee220();
}
}

namespace at_fd6b00 {
struct C_fd6b00_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*);
};
void f_fd6b00(void* x0, C_fd6b00_0* x1) {
    x1->v4(x0);
}
}

namespace at_fd7130 {
struct C_fd7130 {
    void f_fd7130();
    void* m0;
    char _8[0x28];
    std::__1::mutex m30;
};
extern char data_1c34788;
void C_fd7130::f_fd7130() {
    m0 = &data_1c34788;
    m30.~mutex();
}
}

namespace at_fd7140 {
struct C_fd7140 {
    void f_fd7140();
    void* m0;
    char _8[0x28];
    std::__1::mutex m30;
};
extern char data_1c34788;
void C_fd7140::f_fd7140() {
    m0 = &data_1c34788;
    m30.~mutex();
    ::operator delete(this);
}
}

namespace at_fd74a0 {
struct C_fd74a0_0;
struct C_fd74a0_1;
struct C_fd74a0_2;
struct C_fd74a0_3;
struct C_fd74a0_0 {
    virtual bool v0(void*);
};
struct C_fd74a0_1 {
    char _0[0x48];
    int m48;
};
struct C_fd74a0_2 {
    unsigned char m0;
};
struct C_fd74a0_3 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50908;
extern C_fd74a0_2 data_1cc6eb8;
extern __attribute__((aligned(8))) C_fd74a0_3 data_1cc6ec0;
unsigned long f_fd74a0(unsigned long x0, unsigned p1) {
    unsigned long x0_3;
    C_fd74a0_0* x19_1;
    C_fd74a0_1* x8_3;
    x8_3 = *(C_fd74a0_1**)((char*)x0 + (long)(int)p1 * 24);
    x19_1 = *(C_fd74a0_0**)((char*)((char*)x8_3 + ((long)x8_3->m48 << 5)) + 24);
    if (!((unsigned long)__atomic_load_n(&data_1cc6eb8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6eb8) != 0) {
        goto n3;
    }
Lfd74d4:;
    if (!x19_1) {
        goto Lfd7534;
    }
Lfd74d8:;
    x0_3 = (unsigned long)((unsigned long)(((x19_1->v0(&data_1cc6ec0)) != 0 ? (char*)x19_1 : (char*)0)));
Lfd74f8:;
    return x0_3;
n3:;
    data_1cc6ec0.m0 = &data_1b50908;
    __cxa_guard_release(&data_1cc6eb8);
    if (x19_1) {
        goto Lfd74d8;
    }
Lfd7534:;
    x0_3 = 0;
    goto Lfd74f8;
}
}

namespace at_fd76b0 {
struct C_fd76b0;
struct C_fd76b0_1;
struct C_fd76b0 {
    void f_fd76b0() noexcept;
    char _0[0x18];
    C_fd76b0_1* m18;
};
struct C_fd76b0_1 {
    void sub_0fd5430() noexcept;
    void sub_0fee220();
    char _0[0x10];
    Owner* m10;
};
void C_fd76b0::f_fd76b0() noexcept {
    C_fd76b0_1* x19_1 = m18;
    x19_1->sub_0fd5430();
    Owner* x0_2 = x19_1->m10;
    if (x0_2) {
        x0_2->__release_weak();
    }
    x19_1->sub_0fee220();
}
}

namespace at_fd8db0 {
struct C_fd8db0_2;
struct C_fd8db0;
struct C_fd8db0_1;
struct C_fd8db0_3;
struct C_fd8db0_4;
struct C_fd8db0_2 {
};
struct C_fd8db0 {
    void f_fd8db0(unsigned long x1, unsigned p2);
    char _0[0x10];
    unsigned m10;
    unsigned m14;
    char _18[0x8];
    C_fd8db0_2 m20;
    char _21[0x1f];
    C_fd8db0_3* m40;
    C_fd8db0_4* m48;
};
struct C_fd8db0_1 {
    void* m0;
    void* m8;
};
struct C_fd8db0_3 {
    void sub_103ffa0(unsigned, unsigned);
};
struct C_fd8db0_4 {
    char _0[0x18];
    unsigned long m18;
};
void sub_113e5b0(unsigned long, void*);
void sub_113ea20(unsigned long, unsigned, unsigned, void*, unsigned, unsigned);
void sub_113edd0(unsigned long, void*);
void C_fd8db0::f_fd8db0(unsigned long x1, unsigned p2) {
    C_fd8db0_1 fr0;
    unsigned long x2 = p2;
    m40->sub_103ffa0((unsigned)x1, (unsigned)x2);
    sub_113edd0(x1, &m20);
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    sub_113e5b0(m48->m18 + (long)(int)x2 * 72, &fr0);
    sub_113ea20(x1, m14, 1, &fr0, m10, 0);
}
}

namespace at_fd8e30 {
void sub_0fd94e0();
void sub_0fd9580();
extern char data_1cc6f00;
extern char data_1cc6f10;
unsigned long f_fd8e30(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0fd94e0();
    if ((void*)x1 != (void*)&data_1cc6f00) {
        sub_0fd9580();
        x0_1 = (void*)x1 == (void*)&data_1cc6f10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_fd9420 {
struct C_fd9420;
struct C_fd9420_7;
struct C_fd9420_1;
struct C_fd9420_2;
struct C_fd9420_3;
struct C_fd9420_4;
struct C_fd9420_5;
struct C_fd9420_6;
struct C_fd9420_8;
struct C_fd9420_9;
struct C_fd9420 {
    void sub_1030670(void*, unsigned, void*, void*, void*);
    void f_fd9420(void* x1, C_fd9420_6* x2);
    char _0[0xa0];
    C_fd9420_1* ma0;
};
struct C_fd9420_7 {
    void sub_0fd8db0(void*, unsigned);
};
struct C_fd9420_1 {
    char _0[0x98];
    C_fd9420_7 m98;
    char _99[0x9f];
    C_fd9420_2* m138;
    C_fd9420_2* m140;
};
struct C_fd9420_2 {
    char _0[0x40];
    void* m40;
    char _48[0x8];
    void* m50;
    char _58[0x8];
};
struct C_fd9420_3 {
    char _0[0x28];
    void* m28;
    char _30[0x8];
    C_fd9420_8* m38;
};
struct C_fd9420_4 {
    char _0[0x8];
    void* m8;
};
struct C_fd9420_5 {
    char _0[0xf0];
    unsigned char mf0;
};
struct C_fd9420_6 {
    char _0[0x4];
    unsigned m4;
    char _8[0x18];
    C_fd9420_3* m20;
    C_fd9420_4* m28;
};
struct C_fd9420_8 {
    char _0[0x30];
    C_fd9420_5* m30;
    char _38[0x8];
    C_fd9420_9* m40;
};
struct C_fd9420_9 {
    void* m0;
};
void sub_0fdf120(unsigned, void*, unsigned, void*, void*);
void C_fd9420::f_fd9420(void* x1, C_fd9420_6* x2) {
    C_fd9420_1* x8_1 = ma0;
    C_fd9420_2* x24_1 = x8_1->m138;
    C_fd9420_2* x25_1 = x8_1->m140;
    if ((void*)x24_1 != (void*)x25_1) {
        C_fd9420_3* x8_2 = x2->m20;
        C_fd9420_4* x26_1 = x2->m28;
        void* x22_1 = x8_2->m28;
        void* x23_1 = x8_2->m38->m40->m0;
        do {
            unsigned x2_1 = x2->m4;
            void* x3_1 = x24_1->m50;
            sub_1030670(x1, x2_1, x3_1, x22_1, x23_1);
            C_fd9420_5* x8_7 = x2->m20->m38->m30;
            unsigned x2_2 = x2->m4;
            void* x4_2 = x24_1->m40;
            unsigned x0_2 = x8_7->mf0;
            sub_0fdf120(x0_2, x1, x2_2, x22_1, x4_2);
            C_fd9420_1* x8_8 = ma0;
            x8_8->m98.sub_0fd8db0(x26_1->m8, 0);
            x24_1 = x24_1 + 1;
        } while ((void*)x25_1 != (void*)x24_1);
    }
}
}

namespace at_fd95d0 {
struct C_fd95d0 {
    void sub_0019810();
    void f_fd95d0();
    void* m0;
    char _8[0x84];
    unsigned m8c;
    unsigned m90;
    float m94;
    unsigned m98;
    unsigned m9c;
    unsigned ma0;
    char _a4[0x4];
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    void* me8;
    void* mf0;
};
extern char data_1c34998;
void C_fd95d0::f_fd95d0() {
    sub_0019810();
    m8c = 0;
    m90 = 0;
    mf0 = nullptr;
    m94 = 0.7853982f;
    m98 = 1;
    m0 = &data_1c34998;
    ma8 = nullptr;
    m9c = 1;
    ma0 = 1;
    mb8 = nullptr;
    me0 = nullptr;
    mc8 = nullptr;
    md0 = nullptr;
    md8 = nullptr;
    mc0 = nullptr;
    me8 = nullptr;
    mb0 = nullptr;
}
}

namespace at_fd9740 {
struct C_fd9740_3;
struct C_fd9740;
struct C_fd9740_1;
struct C_fd9740_2;
struct C_fd9740_3 {
    void sub_0fdaa10();
};
struct C_fd9740 {
    void sub_0fdbe60();
    void f_fd9740();
    void* m0;
    char _8[0xa8];
    C_fd9740_1* mb0;
    char _b8[0x8];
    C_fd9740_2* mc0;
    C_fd9740_3 mc8;
};
struct C_fd9740_1 {
    void sub_0fdab00();
};
struct C_fd9740_2 {
    void sub_0fdaaa0();
};
extern char data_1c34998;
extern char data_1c34af8;
void C_fd9740::f_fd9740() {
    m0 = &data_1c34998;
    mc8.sub_0fdaa10();
    mc0->sub_0fdaaa0();
    mb0->sub_0fdab00();
    m0 = &data_1c34af8;
    sub_0fdbe60();
}
}

namespace at_fda530 {
struct C_fda530 {
    void f_fda530();
    char _0[0x8c];
    unsigned m8c;
};
void C_fda530::f_fda530() {
    m8c = m8c + 1;
}
}

namespace at_fda9e0 {
struct C_fda9e0;
struct C_fda9e0_3;
struct C_fda9e0_1;
struct C_fda9e0_2;
struct C_fda9e0 {
    void f_fda9e0();
    char _0[0x8];
    C_fda9e0_1* m8;
};
struct C_fda9e0_3 {
};
struct C_fda9e0_1 {
    C_fda9e0_2* m0;
    char _8[0x18];
    C_fda9e0_3 m20;
    char _21[0x187];
    unsigned char m1a8;
};
struct C_fda9e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
    unsigned char m8;
    unsigned char m9;
};
void C_fda9e0::f_fda9e0() {
    C_fda9e0_1* x8_1 = m8;
    C_fda9e0_2* x0_1 = x8_1->m0;
    if (x0_1->m9 != 0) {
        x8_1->m1a8 = x0_1->m8;
        x0_1->v7(&x8_1->m20);
        return;
    }
}
}

namespace at_fdaa10 {
struct C_fdaa10;
struct C_fdaa10_1;
struct C_fdaa10 {
    void f_fdaa10() noexcept;
    C_fdaa10_1* m0;
    C_fdaa10_1* m8;
};
struct C_fdaa10_1 {
    void* m0;
};
void C_fdaa10::f_fdaa10() noexcept {
    C_fdaa10_1* x20_1 = m0;
    if (x20_1) {
        C_fdaa10_1* x8_1 = m8;
        C_fdaa10_1* x0_1 = x20_1;
        if (x8_1 != x20_1) {
            C_fdaa10_1* x21_1 = x8_1;
            do {
                x21_1 = (C_fdaa10_1*)((char*)x21_1 - 16);
                void* x0_2 = x21_1->m0;
                x21_1->m0 = nullptr;
                if (x0_2) {
                    ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_2);
                }
                x8_1 = x21_1;
            } while (x20_1 != x21_1);
            x0_1 = m0;
        }
        m8 = x20_1;
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_fdba70 {
struct C_fdba70;
struct C_fdba70_1;
struct C_fdba70_2;
struct C_fdba70 {
    void f_fdba70(C_fdba70_2* x1);
    C_fdba70_1* m0;
    C_fdba70_1* m8;
    void* m10;
};
struct C_fdba70_1 {
    void* m0;
    void* m8;
};
struct C_fdba70_2 {
    C_fdba70_1* m0;
    C_fdba70_1* m8;
    C_fdba70_1* m10;
    void* m18;
};
void C_fdba70::f_fdba70(C_fdba70_2* x1) {
    C_fdba70_1* x9_1;
    C_fdba70_1* x8_1 = m0;
    C_fdba70_1* x10_1 = m8;
    if (x10_1 == x8_1) {
        x9_1 = x1->m8;
    } else {
        C_fdba70_1* x9_4 = x1->m8;
        C_fdba70_1* x10_2 = (C_fdba70_1*)((char*)x10_1 - 16);
        void* x11_1 = x10_2->m0;
        x10_2->m0 = nullptr;
        *(void**)((char*)x9_4 - 16) = x11_1;
        *(void**)((char*)x9_4 - 8) = x10_2->m8;
        x9_1 = (C_fdba70_1*)((char*)x1->m8 - 16);
        x1->m8 = x9_1;
        if (x10_2 != x8_1) {
            do {
                x10_2 = (C_fdba70_1*)((char*)x10_2 - 16);
                void* x11_3 = x10_2->m0;
                x10_2->m0 = nullptr;
                *(void**)((char*)x9_1 - 16) = x11_3;
                *(void**)((char*)x9_1 - 8) = x10_2->m8;
                x9_1 = (C_fdba70_1*)((char*)x1->m8 - 16);
                x1->m8 = x9_1;
            } while (x8_1 != x10_2);
        }
        x8_1 = m0;
    }
    m0 = x9_1;
    x1->m8 = x8_1;
    C_fdba70_1* x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    void* x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_fdbb10 {
struct C_fdbb10 {
    void f_fdbb10() noexcept;
    void* m0;
    void* m8;
    void* m10;
};
void C_fdbb10::f_fdbb10() noexcept {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        m10 = ((char*)x8_1 - 16);
        void* x0_2 = *(void**)((char*)x8_1 - 16);
        *(void**)((char*)x8_1 - 16) = nullptr;
        if (x0_2) {
            ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_2);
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

namespace at_fdbb80 {
struct C_fdbb80;
struct C_fdbb80_1;
struct C_fdbb80_2;
struct C_fdbb80 {
    void sub_0fdbc30() noexcept;
    void f_fdbb80() noexcept;
    char _0[0x8];
    C_fdbb80_1* m8;
    C_fdbb80_1* m10;
    char _18[0x8];
    void* m20;
    char _28[0x198];
    Owner* m1c0;
};
struct C_fdbb80_1 {
    C_fdbb80_2* m0;
};
struct C_fdbb80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern char data_1c45b58;
void C_fdbb80::f_fdbb80() noexcept {
    sub_0fdbc30();
    Owner* x0_1 = m1c0;
    m20 = &data_1c45b58;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_fdbb80_1* x20_1 = m8;
    if (x20_1) {
        C_fdbb80_1* x21_1 = m10;
        C_fdbb80_1* x0_3 = x20_1;
        if (x21_1 != x20_1) {
            do {
                x21_1 = (C_fdbb80_1*)((char*)x21_1 - 8);
                C_fdbb80_2* x0_2 = x21_1->m0;
                if (x0_2 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
                    x0_2->v3();
                }
            } while (x21_1 != x20_1);
            x0_3 = m8;
        }
        m10 = x20_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_fdbda0 {
void sub_0fd7590();
void sub_0fd7630();
extern char data_1cc6ee0;
extern char data_1cc6ef0;
unsigned long f_fdbda0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0fd7590();
    if ((void*)x1 != (void*)&data_1cc6ee0) {
        sub_0fd7630();
        x0_1 = (void*)x1 == (void*)&data_1cc6ef0;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_fdbe10 {
struct C_fdbe10 {
    void sub_0fdbe60();
    void f_fdbe10();
    void* m0;
};
extern char data_1c34af8;
void C_fdbe10::f_fdbe10() {
    m0 = &data_1c34af8;
    sub_0fdbe60();
}
}

namespace at_fdbe20 {
struct C_fdbe20 {
    void sub_0fdbe60();
    void f_fdbe20();
    void* m0;
};
extern char data_1c34af8;
void C_fdbe20::f_fdbe20() {
    m0 = &data_1c34af8;
    sub_0fdbe60();
    ::operator delete(this);
}
}

namespace at_fdbe60 {
struct C_fdbe60_1;
struct C_fdbe60;
struct C_fdbe60_1 {
    void sub_0fdbea0();
};
struct C_fdbe60 {
    void f_fdbe60();
    void* m0;
    char _8[0x8];
    Owner* m10;
    C_fdbe60_1 m18;
};
extern char data_1c46eb0;
void C_fdbe60::f_fdbe60() {
    m0 = &data_1c46eb0;
    m18.sub_0fdbea0();
    Owner* x0_2 = m10;
    if (x0_2) {
        x0_2->__release_weak();
        return;
    }
}
}

namespace at_fdd490 {
struct C_fdd490;
struct C_fdd490_1;
struct C_fdd490_2;
struct C_fdd490_3;
struct C_fdd490 {
    void f_fdd490();
    void* m0;
    C_fdd490_2* m8;
    char _10[0x8];
    C_fdd490_1* m18;
};
struct C_fdd490_1 {
    void sub_0fdd570() noexcept;
};
struct C_fdd490_2 {
    virtual void v0();
    void sub_0fee220();
    char _8[0x48];
    C_fdd490_3* m50;
};
struct C_fdd490_3 {
    void sub_0fee220();
};
extern char data_1c34b98;
void C_fdd490::f_fdd490() {
    C_fdd490_1* x19_2;
    C_fdd490_2* x20_1;
    m0 = &data_1c34b98;
    auto cw_ = [&]() INLINE {
        m18->sub_0fdd570();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m8->m50->sub_0fee220();
    cw.on = false;
    x20_1 = m8;
    x20_1->v0();
    cw.on = true;
    x20_1->sub_0fee220();
    cw.on = false;
    m8 = nullptr;
    x19_2 = m18;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_fdd5d0 {
struct C_fdd5d0 {
    void f_fdd5d0() noexcept;
    float m0;
    float m4;
    float m8;
    float mc;
    void* m10;
    void* m18;
};
void C_fdd5d0::f_fdd5d0() noexcept {
    float s3_1 = m0;
    float s1_1 = m4;
    float s2_1 = m8;
    float s0_2 = s3_1 + mc;
    void* x8_1 = m10;
    void* x0_1 = m18;
    m0 = ((float (*)(unsigned long, float, float, float, float))x8_1)((unsigned long)x0_1, s0_2, s1_1, s2_1, s3_1);
}
}

namespace at_fde030 {
struct C_fde030;
struct C_fde030_1;
struct C_fde030 {
    void sub_1128d70();
    void sub_1129100();
    void f_fde030();
    C_fde030_1* m0;
    char _8[0x40];
    void* m48;
};
struct C_fde030_1 {
    char _0[0x60];
    void* m60;
    char _68[0x3a];
    unsigned short ma2;
};
void C_fde030::f_fde030() {
    sub_1129100();
    C_fde030_1* x8_1 = m0;
    (unsigned long)__builtin_memcpy(m48, x8_1->m60, x8_1->ma2);
    sub_1128d70();
}
}

namespace at_fde070 {
void sub_0fdf0d0();
extern char data_1cc6f60;
unsigned long f_fde070(void* x0, void* x1) {
    sub_0fdf0d0();
    return (unsigned long)((void*)x1 == (void*)&data_1cc6f60);
}
}

}
// family 0x0fd2c00 _ZN3per9at_fd2c008C_fd2c008f_fd2c00EPv
// family 0x0fd2c60 _ZN3per9at_fd2c608C_fd2c608f_fd2c60Ev
// family 0x0fd2fd0 _ZN3per9at_fd2fd08C_fd2fd08f_fd2fd0Ev
// family 0x0fd3950 _ZN3per9at_fd39508f_fd3950Ev
// family 0x0fd3b20 _ZN3per9at_fd3b208C_fd3b208f_fd3b20Ev
// family 0x0fd4470 _ZN3per9at_fd44708C_fd44708f_fd4470Ev
// family 0x0fd49f0 _ZN3per9at_fd49f08C_fd49f08f_fd49f0EPNS0_10C_fd49f0_2E
// family 0x0fd4f70 _ZN3per9at_fd4f708C_fd4f708f_fd4f70Ev
// family 0x0fd50f0 _ZN3per9at_fd50f08f_fd50f0EPNS0_10C_fd50f0_0E
// family 0x0fd5380 _ZN3per9at_fd53808f_fd5380EPNS0_10C_fd5380_1EPv
// family 0x0fd5f50 _ZN3per9at_fd5f508C_fd5f508f_fd5f50Ev
// family 0x0fd6b00 _ZN3per9at_fd6b008f_fd6b00EPvPNS0_10C_fd6b00_0E
// family 0x0fd7130 _ZN3per9at_fd71308C_fd71308f_fd7130Ev
// family 0x0fd7140 _ZN3per9at_fd71408C_fd71408f_fd7140Ev
// family 0x0fd74a0 _ZN3per9at_fd74a08f_fd74a0Emj
// family 0x0fd76b0 _ZN3per9at_fd76b08C_fd76b08f_fd76b0Ev
// family 0x0fd8db0 _ZN3per9at_fd8db08C_fd8db08f_fd8db0Emj
// family 0x0fd8e30 _ZN3per9at_fd8e308f_fd8e30EPvS1_
// family 0x0fd9420 _ZN3per9at_fd94208C_fd94208f_fd9420EPvPNS0_10C_fd9420_6E
// family 0x0fd95d0 _ZN3per9at_fd95d08C_fd95d08f_fd95d0Ev
// family 0x0fd9740 _ZN3per9at_fd97408C_fd97408f_fd9740Ev
// family 0x0fda530 _ZN3per9at_fda5308C_fda5308f_fda530Ev
// family 0x0fda9e0 _ZN3per9at_fda9e08C_fda9e08f_fda9e0Ev
// family 0x0fdaa10 _ZN3per9at_fdaa108C_fdaa108f_fdaa10Ev
// family 0x0fdba70 _ZN3per9at_fdba708C_fdba708f_fdba70EPNS0_10C_fdba70_2E
// family 0x0fdbb10 _ZN3per9at_fdbb108C_fdbb108f_fdbb10Ev
// family 0x0fdbb80 _ZN3per9at_fdbb808C_fdbb808f_fdbb80Ev
// family 0x0fdbda0 _ZN3per9at_fdbda08f_fdbda0EPvS1_
// family 0x0fdbe10 _ZN3per9at_fdbe108C_fdbe108f_fdbe10Ev
// family 0x0fdbe20 _ZN3per9at_fdbe208C_fdbe208f_fdbe20Ev
// family 0x0fdbe60 _ZN3per9at_fdbe608C_fdbe608f_fdbe60Ev
// family 0x0fdd490 _ZN3per9at_fdd4908C_fdd4908f_fdd490Ev
// family 0x0fdd5d0 _ZN3per9at_fdd5d08C_fdd5d08f_fdd5d0Ev
// family 0x0fde030 _ZN3per9at_fde0308C_fde0308f_fde030Ev
// family 0x0fde070 _ZN3per9at_fde0708f_fde070EPvS1_
