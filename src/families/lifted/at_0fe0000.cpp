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
namespace nn { namespace os { struct MutexType; }}
namespace nn { namespace os {
IMPORT void FinalizeMutex(nn::os::MutexType*) noexcept;
}}
namespace nn { namespace util {
struct IMPORT BinaryFileHeader { void* GetFirstBlock() noexcept; };
struct IMPORT Color4u8 { static char ConstantWhite; };
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; ~mutex(); };
}}

namespace per {
namespace at_fe0a40 {
struct C_fe0a40_3;
struct C_fe0a40;
struct C_fe0a40_1;
struct C_fe0a40_4;
struct C_fe0a40_2;
struct C_fe0a40_3 {
    void sub_113e6d0() noexcept;
    void sub_113e7f0(void*) noexcept;
};
struct C_fe0a40 {
    void f_fe0a40() noexcept;
    void* m0;
    char _8[0x8];
    C_fe0a40_3 m10;
    char _11[0xe7];
    void* mf8;
    char _100[0x8];
    void* m108;
    char _110[0x8];
    void* m118;
    C_fe0a40_2* m120;
    C_fe0a40_1* m128;
    unsigned char m130;
};
struct C_fe0a40_1 {
    void sub_0ff1020(void*);
};
struct C_fe0a40_4 {
    void sub_1148900(void*) noexcept;
};
struct C_fe0a40_2 {
    char _0[0x120];
    C_fe0a40_4 m120;
    char _121[0x87];
    std::__1::mutex m1a8;
};
extern char data_1c34d28;
void C_fe0a40::f_fe0a40() noexcept {
    C_fe0a40_1* x0_5;
    void* x1_1;
    void* x22_1;
    C_fe0a40_2* x23_1;
    m0 = &data_1c34d28;
    auto cw_ = [&]() INLINE {
        m10.sub_113e6d0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m130 != 0) {
        x1_1 = m118;
        m10.sub_113e7f0(x1_1);
        x23_1 = m120;
        x22_1 = mf8;
        x23_1->m1a8.lock();
        x23_1->m120.sub_1148900(x22_1);
        x23_1->m1a8.unlock();
        x0_5 = m128;
        cw.on = true;
        x0_5->sub_0ff1020(m108);
        cw.on = false;
        m130 = 0;
    }
    m10.sub_113e6d0();
}
}

namespace at_fe0af0 {
struct C_fe0af0_3;
struct C_fe0af0;
struct C_fe0af0_1;
struct C_fe0af0_4;
struct C_fe0af0_2;
struct C_fe0af0_3 {
    void sub_113e6d0() noexcept;
    void sub_113e7f0(void*) noexcept;
};
struct C_fe0af0 {
    void f_fe0af0() noexcept;
    void* m0;
    char _8[0x8];
    C_fe0af0_3 m10;
    char _11[0xe7];
    void* mf8;
    char _100[0x8];
    void* m108;
    char _110[0x8];
    void* m118;
    C_fe0af0_2* m120;
    C_fe0af0_1* m128;
    unsigned char m130;
};
struct C_fe0af0_1 {
    void sub_0ff1020(void*);
};
struct C_fe0af0_4 {
    void sub_1148900(void*) noexcept;
};
struct C_fe0af0_2 {
    char _0[0x120];
    C_fe0af0_4 m120;
    char _121[0x87];
    std::__1::mutex m1a8;
};
extern char data_1c34d28;
void C_fe0af0::f_fe0af0() noexcept {
    C_fe0af0_1* x0_5;
    void* x1_1;
    void* x22_1;
    C_fe0af0_2* x23_1;
    m0 = &data_1c34d28;
    auto cw_ = [&]() INLINE {
        m10.sub_113e6d0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m130 != 0) {
        x1_1 = m118;
        m10.sub_113e7f0(x1_1);
        x23_1 = m120;
        x22_1 = mf8;
        x23_1->m1a8.lock();
        x23_1->m120.sub_1148900(x22_1);
        x23_1->m1a8.unlock();
        x0_5 = m128;
        cw.on = true;
        x0_5->sub_0ff1020(m108);
        cw.on = false;
        m130 = 0;
    }
    m10.sub_113e6d0();
    ::operator delete(this);
}
}

namespace at_fe0c20 {
struct C_fe0c20_1;
struct C_fe0c20_2;
struct C_fe0c20;
struct C_fe0c20_1 {
    void sub_0fe0ce0() noexcept;
};
struct C_fe0c20_2 {
};
struct C_fe0c20 {
    void sub_0fe0c80();
    void sub_11405b0() noexcept;
    void f_fe0c20();
    char _0[0x120];
    C_fe0c20_1 m120;
    char _121[0x17];
    C_fe0c20_2 m138;
    char _139[0x6f];
    std::__1::mutex m1a8;
};
void C_fe0c20::f_fe0c20() {
    auto cw_ = [&]() INLINE {
        m1a8.~mutex();
        m120.sub_0fe0ce0();
        sub_11405b0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fe0c80();
    cw.on = false;
    m1a8.~mutex();
    nn::os::FinalizeMutex((nn::os::MutexType*)&m138);
    sub_11405b0();
}
}

namespace at_fe0c80 {
struct C_fe0c80_2;
struct C_fe0c80;
struct C_fe0c80_1;
struct C_fe0c80_2 {
    void sub_1148850();
};
struct C_fe0c80 {
    void sub_1140650(void*);
    void f_fe0c80();
    char _0[0x120];
    C_fe0c80_2 m120;
    char _121[0x67];
    void* m188;
    void* m190;
    void* m198;
    C_fe0c80_1* m1a0;
    char _1a8[0x20];
    unsigned char m1c8;
};
struct C_fe0c80_1 {
    void sub_0ff1020(void*);
};
void C_fe0c80::f_fe0c80() {
    if (m1c8 != 0 && m190) {
        m120.sub_1148850();
        sub_1140650(m198);
        C_fe0c80_1* x0_3 = m1a0;
        void* x1_2 = m188;
        m190 = nullptr;
        x0_3->sub_0ff1020(x1_2);
        m1c8 = 0;
    }
}
}

namespace at_fe0f90 {
struct C_fe0f90_0;
struct C_fe0f90_1;
struct C_fe0f90_0 {
    char _0[0x1a0];
    C_fe0f90_1* m1a0;
};
struct C_fe0f90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
void f_fe0f90(void* x0, C_fe0f90_0* x1) {
    x1->m1a0->v2(x0);
}
}

namespace at_fe0fb0 {
struct C_fe0fb0_0;
struct C_fe0fb0_1;
struct C_fe0fb0_0 {
    char _0[0x1a0];
    C_fe0fb0_1* m1a0;
};
struct C_fe0fb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
void f_fe0fb0(void* x0, C_fe0fb0_0* x1) {
    x1->m1a0->v6(x0);
}
}

namespace at_fe2300 {
struct C_fe2300_1;
struct C_fe2300;
struct C_fe2300_1 {
    void sub_0fe1000();
    void sub_1144fd0();
};
struct C_fe2300 {
    void f_fe2300();
    void* m0;
    char _8[0x10];
    C_fe2300_1 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c34d58;
void C_fe2300::f_fe2300() {
    m0 = &data_1c34d58;
    m18.sub_0fe1000();
    m18.sub_1144fd0();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_fe2340 {
struct C_fe2340_1;
struct C_fe2340;
struct C_fe2340_1 {
    void sub_0fe1000();
    void sub_1144fd0();
};
struct C_fe2340 {
    void f_fe2340();
    void* m0;
    char _8[0x10];
    C_fe2340_1 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c34d58;
void C_fe2340::f_fe2340() {
    m0 = &data_1c34d58;
    m18.sub_0fe1000();
    m18.sub_1144fd0();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_fe2390 {
struct C_fe2390_1;
struct C_fe2390;
struct C_fe2390_1 {
    void sub_0fe1000();
    void sub_1144fd0();
};
struct C_fe2390 {
    void f_fe2390();
    char _0[0x18];
    C_fe2390_1 m18;
};
void C_fe2390::f_fe2390() {
    m18.sub_0fe1000();
    m18.sub_1144fd0();
}
}

namespace at_fe2420 {
struct C_fe2420_0;
struct C_fe2420_1;
struct C_fe2420_2;
struct C_fe2420_0 {
    void sub_0fe24c0(void*, void*);
    C_fe2420_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_fe2420_1 {
    char _0[0x38];
    Owner* m38;
};
struct C_fe2420_2 {
    void* m0;
};
void* f_fe2420(void* x0, C_fe2420_2* x1) {
    C_fe2420_0 fr8;
    void* x19_1 = x1->m0;
    fr8.sub_0fe24c0(x0, x1);
    C_fe2420_1* x20_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x20_1) {
        if (fr8.m10 != 0) {
            Owner* x21_1 = x20_1->m38;
            if (x21_1) {
                x21_1->__release_shared();
            }
        }
        ::operator delete(x20_1);
    }
    return x19_1;
}
}

namespace at_fe34d0 {
struct C_fe34d0_0 {
    void sub_0fe3510();
    char _0[0x18];
    std::__1::mutex m18;
};
void f_fe34d0(C_fe34d0_0* x0) {
    if (x0) {
        x0->m18.~mutex();
        x0->sub_0fe3510();
        ::operator delete(x0);
        return;
    }
}
}

namespace at_fe3510 {
struct C_fe3510;
struct C_fe3510_1;
struct C_fe3510_2;
struct C_fe3510 {
    void f_fe3510();
    C_fe3510_1* m0;
    C_fe3510_1* m8;
};
struct C_fe3510_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x28];
    Owner* m38;
};
struct C_fe3510_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_fe3510::f_fe3510() {
    Owner* x0_1;
    Owner* x0_2;
    C_fe3510_1* x0_3;
    C_fe3510_1* x20_1;
    C_fe3510_2* x20_2;
    Owner* x20_3;
    C_fe3510_1* x21_1;
    C_fe3510_1* x22_1;
    C_fe3510_1* x23_1;
    x21_1 = m0;
    if (!x21_1) {
        goto Lfe35d0;
    }
n1:;
    x20_1 = m8;
    x0_3 = x21_1;
    if (x20_1 == x21_1) {
        goto Lfe35b8;
    }
n2:;
    x0_1 = x20_1[-1].m38;
    if (!x0_1) {
        goto Lfe354c;
    }
n3:;
    x0_1->__release_weak();
Lfe354c:;
    x22_1 = x20_1 - 1;
    x20_2 = (C_fe3510_2*)x20_1[-1].m8;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lfe35e4;
    }
Lfe3570:;
    if (x22_1 == x21_1) {
        goto Lfe35b4;
    }
Lfe3578:;
    x0_2 = x22_1[-1].m38;
    if (!x0_2) {
        goto Lfe3584;
    }
n7:;
    x0_2->__release_weak();
Lfe3584:;
    x20_3 = x22_1[-1].m8;
    x23_1 = x22_1 - 1;
    if (x20_3) {
        goto Lfe3608;
    }
Lfe35a8:;
    x22_1 = x23_1;
    if (x23_1 != x21_1) {
        goto Lfe3578;
    }
Lfe35b4:;
    x0_3 = m0;
Lfe35b8:;
    m8 = x21_1;
    ::operator delete(x0_3);
    return;
Lfe35d0:;
    return;
Lfe35e4:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x22_1 != x21_1) {
        goto Lfe3578;
    }
    goto Lfe35b4;
Lfe3608:;
    x20_3->__release_shared();
    goto Lfe35a8;
}
}

namespace at_fe3630 {
struct C_fe3630_0;
struct C_fe3630_1;
struct C_fe3630_0 {
    void* m0;
};
struct C_fe3630_1 {
    void* m0;
};
extern C_fe3630_0 data_1cc6f78;
extern C_fe3630_1 data_1cc6f80;
void f_fe3630() noexcept {
    void* x0_1 = data_1cc6f78.m0;
    data_1cc6f78.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cc6f80.m0)((unsigned long)x0_1);
    }
}
}

namespace at_fe3e40 {
struct C_fe3e40;
struct C_fe3e40_1;
struct C_fe3e40 {
    void f_fe3e40() noexcept;
    char _0[0x18];
    void* m18;
    C_fe3e40_1* m20;
};
struct C_fe3e40_1 {
    void sub_0fe3940(void*);
};
void C_fe3e40::f_fe3e40() noexcept {
    m20->sub_0fe3940(m18);
}
}

namespace at_fe4030 {
struct C_fe4030 {
    void sub_1037420() noexcept;
    void f_fe4030() noexcept;
    void* m0;
    char _8[0x390];
    void* m398;
    void* m3a0;
    char _3a8[0x8];
    void* m3b0;
    void* m3b8;
};
extern char data_1c34eb8;
void C_fe4030::f_fe4030() noexcept {
    m0 = &data_1c34eb8;
    void* x0_1 = m3b0;
    m3b0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m3b8)((unsigned long)x0_1);
    }
    void* x0_2 = m398;
    if (x0_2) {
        m3a0 = x0_2;
        ::operator delete(x0_2);
    }
    sub_1037420();
}
}

namespace at_fe4090 {
struct C_fe4090 {
    void sub_1037420() noexcept;
    void f_fe4090() noexcept;
    void* m0;
    char _8[0x390];
    void* m398;
    void* m3a0;
    char _3a8[0x8];
    void* m3b0;
    void* m3b8;
};
extern char data_1c34eb8;
void C_fe4090::f_fe4090() noexcept {
    m0 = &data_1c34eb8;
    void* x0_1 = m3b0;
    m3b0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m3b8)((unsigned long)x0_1);
    }
    void* x0_2 = m398;
    if (x0_2) {
        m3a0 = x0_2;
        ::operator delete(x0_2);
    }
    sub_1037420();
    ::operator delete(this);
}
}

namespace at_fe48c0 {
struct C_fe48c0;
struct C_fe48c0_1;
struct C_fe48c0 {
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
    virtual C_fe48c0_1* v21(unsigned);
    void f_fe48c0();
};
struct C_fe48c0_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x48];
    unsigned char m60;
    char _61[0xb];
    unsigned m6c;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
};
extern char data_1c34fa0;
void C_fe48c0::f_fe48c0() {
    C_fe48c0_1* x0_1 = v21(144);
    x0_1->m8 = nullptr;
    x0_1->m0 = &data_1c34fa0;
    x0_1->m10 = nullptr;
    x0_1->m60 = 0;
    x0_1->m6c = 3;
    x0_1->m70 = nullptr;
    x0_1->m88 = nullptr;
    *(unsigned short*)((char*)x0_1 + 112) = 1;
    *(unsigned char*)((char*)x0_1 + 114) = 0;
    x0_1->m78 = nullptr;
    x0_1->m80 = nullptr;
}
}

namespace at_fe4930 {
struct C_fe4930 {
    void f_fe4930();
    void* m0;
    char _8[0x68];
    std::__1::mutex m70;
};
extern char data_1c47870;
void C_fe4930::f_fe4930() {
    m0 = &data_1c47870;
    m70.~mutex();
    ::operator delete(this);
}
}

namespace at_fe4960 {
struct C_fe4960;
struct C_fe4960_1;
struct C_fe4960_2;
struct C_fe4960_3;
struct C_fe4960_4;
struct C_fe4960 {
    void sub_1039f90(void*, void*);
    void f_fe4960(C_fe4960_2* x1, void* x2);
    char _0[0x30];
    C_fe4960_1* m30;
};
struct C_fe4960_1 {
    virtual unsigned v0(void*);
    char _8[0x3a8];
    void* m3b0;
};
struct C_fe4960_2 {
    void sub_10315d0(void*);
};
struct C_fe4960_3 {
    unsigned char m0;
};
struct C_fe4960_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1c34fe0;
extern C_fe4960_3 data_1cc6f88;
extern C_fe4960_4 data_1cc6f90;
void C_fe4960::f_fe4960(C_fe4960_2* x1, void* x2) {
    C_fe4960_1* x20_2;
    sub_1039f90(x1, x2);
    x20_2 = m30;
    if (!((unsigned long)__atomic_load_n(&data_1cc6f88.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6f88) != 0) {
        goto n4;
    }
Lfe498c:;
    if (!x20_2) {
        goto Lfe49f0;
    }
Lfe4990:;
    if (!(x20_2->v0(&data_1cc6f90) >> 0 & 1)) {
        goto Lfe49f0;
    }
n3:;
    x1->sub_10315d0(x20_2->m3b0);
    return;
n4:;
    data_1cc6f90.m0 = &data_1c34fe0;
    __cxa_guard_release(&data_1cc6f88);
    if (x20_2) {
        goto Lfe4990;
    }
Lfe49f0:;
}
}

namespace at_fe4a00 {
struct C_fe4a00;
struct C_fe4a00_1;
struct C_fe4a00_2;
struct C_fe4a00_3;
struct C_fe4a00_4;
struct C_fe4a00_5;
struct C_fe4a00 {
    void f_fe4a00(C_fe4a00_2* x1, C_fe4a00_3* x2);
    char _0[0x30];
    C_fe4a00_1* m30;
};
struct C_fe4a00_1 {
    virtual unsigned v0(void*);
    char _8[0x3a8];
    void* m3b0;
};
struct C_fe4a00_2 {
    void sub_1031430(void*);
    void sub_10315d0(void*);
};
struct C_fe4a00_3 {
    char _0[0xc0];
    void* mc0;
};
struct C_fe4a00_4 {
    unsigned char m0;
};
struct C_fe4a00_5 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1c34fe0;
extern C_fe4a00_4 data_1cc6f88;
extern C_fe4a00_5 data_1cc6f90;
void C_fe4a00::f_fe4a00(C_fe4a00_2* x1, C_fe4a00_3* x2) {
    C_fe4a00_1* x20_2;
    x1->sub_1031430(x2->mc0);
    x20_2 = m30;
    if (!((unsigned long)__atomic_load_n(&data_1cc6f88.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6f88) != 0) {
        goto n4;
    }
Lfe4a34:;
    if (!x20_2) {
        goto Lfe4a98;
    }
Lfe4a38:;
    if (!(x20_2->v0(&data_1cc6f90) >> 0 & 1)) {
        goto Lfe4a98;
    }
n3:;
    x1->sub_10315d0(x20_2->m3b0);
    return;
n4:;
    data_1cc6f90.m0 = &data_1c34fe0;
    __cxa_guard_release(&data_1cc6f88);
    if (x20_2) {
        goto Lfe4a38;
    }
Lfe4a98:;
}
}

namespace at_fe4bf0 {
struct C_fe4bf0;
struct C_fe4bf0_1;
struct C_fe4bf0 {
    void f_fe4bf0() noexcept;
    void* m0;
    char _8[0xa008];
    C_fe4bf0_1* ma010;
    unsigned char ma018;
    char _a019[0xf];
    void* ma028;
};
struct C_fe4bf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern char data_1c34ff8;
void C_fe4bf0::f_fe4bf0() noexcept {
    m0 = &data_1c34ff8;
    if ((unsigned long)ma018 >> 0 & 1) {
        ::operator delete(ma028);
    }
    C_fe4bf0_1* x0_1 = ma010;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
}
}

namespace at_fe4c70 {
struct C_fe4c70;
struct C_fe4c70_1;
struct C_fe4c70 {
    void f_fe4c70() noexcept;
    void* m0;
    char _8[0xa008];
    C_fe4c70_1* ma010;
    unsigned char ma018;
    char _a019[0xf];
    void* ma028;
};
struct C_fe4c70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern char data_1c34ff8;
void C_fe4c70::f_fe4c70() noexcept {
    m0 = &data_1c34ff8;
    if ((unsigned long)ma018 >> 0 & 1) {
        ::operator delete(ma028);
    }
    C_fe4c70_1* x0_1 = ma010;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
    ::operator delete(this);
}
}

namespace at_fe4e50 {
struct C_fe4e50;
struct C_fe4e50_1;
struct C_fe4e50 {
    unsigned long f_fe4e50(unsigned p1);
    char _0[0xa010];
    C_fe4e50_1* ma010;
};
struct C_fe4e50_1 {
    char _0[0x18];
    unsigned long m18;
};
unsigned long C_fe4e50::f_fe4e50(unsigned p1) {
    return ma010->m18 + (long)(int)p1 * 72;
}
}

namespace at_fe4e70 {
struct C_fe4e70;
struct C_fe4e70_1;
struct C_fe4e70 {
    unsigned long f_fe4e70();
    char _0[0xa010];
    C_fe4e70_1* ma010;
};
struct C_fe4e70_1 {
    char _0[0x10];
    int m10;
};
unsigned long C_fe4e70::f_fe4e70() {
    return (long)ma010->m10;
}
}

namespace at_fe4e80 {
struct C_fe4e80_1;
struct C_fe4e80_0;
struct C_fe4e80_1 {
};
struct C_fe4e80_0 {
    char _0[0xa018];
    C_fe4e80_1 ma018;
};
void* f_fe4e80(C_fe4e80_0* x0) {
    return &x0->ma018;
}
}

namespace at_fe5fe0 {
struct C_fe5fe0;
struct C_fe5fe0_1;
struct C_fe5fe0 {
    unsigned long f_fe5fe0();
    char _0[0x20];
    C_fe5fe0_1* m20;
};
struct C_fe5fe0_1 {
    char _0[0x68];
    void* m68;
};
unsigned long C_fe5fe0::f_fe5fe0() {
    return (unsigned long)(m20->m68 != nullptr);
}
}

namespace at_fe6000 {
struct C_fe6000;
struct C_fe6000_1;
struct C_fe6000_2;
struct C_fe6000 {
    void f_fe6000() noexcept;
    char _0[0x20];
    C_fe6000_2* m20;
};
struct C_fe6000_1 {
    float m0;
    float m4;
    float m8;
    float mc;
    void* m10;
    void* m18;
};
struct C_fe6000_2 {
    char _0[0x8];
    C_fe6000_1* m8;
};
void C_fe6000::f_fe6000() noexcept {
    C_fe6000_1* x19_1 = m20->m8;
    float s3_1 = x19_1->m0;
    x19_1->m0 = ((float (*)(unsigned long, float, float, float, float))x19_1->m10)((unsigned long)x19_1->m18, s3_1 + x19_1->mc, x19_1->m4, x19_1->m8, s3_1);
}
}

namespace at_fe6050 {
struct C_fe6050;
struct C_fe6050_1;
struct C_fe6050 {
    void f_fe6050(void* x1);
    char _0[0x20];
    C_fe6050_1* m20;
};
struct C_fe6050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
void C_fe6050::f_fe6050(void* x1) {
    m20->v7(x1);
}
}

namespace at_fe6060 {
struct C_fe6060;
struct C_fe6060_1;
struct C_fe6060_2;
struct C_fe6060_3;
struct C_fe6060_4;
struct C_fe6060_5;
struct C_fe6060 {
    void f_fe6060(unsigned long x1, C_fe6060_3* x2);
    char _0[0x20];
    C_fe6060_1* m20;
};
struct C_fe6060_1 {
    void sub_1127600(unsigned, unsigned);
    char _0[0x58];
    C_fe6060_2* m58;
};
struct C_fe6060_2 {
    unsigned m0;
};
struct C_fe6060_3 {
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
    virtual C_fe6060_4* v19(unsigned, unsigned);
};
struct C_fe6060_4 {
    C_fe6060_5* m0;
};
struct C_fe6060_5 {
    unsigned sub_0fe6250(unsigned long);
};
void C_fe6060::f_fe6060(unsigned long x1, C_fe6060_3* x2) {
    unsigned x0_4 = x2->v19((unsigned)x1, (unsigned)(unsigned long)x2)->m0->sub_0fe6250(x1);
    C_fe6060_1* x8_3 = m20;
    C_fe6060_2* x9_1 = x8_3->m58;
    x9_1->m0 = x9_1->m0 & 1073709056;
    x8_3->m58->m0 |= x0_4 & 32767;
    C_fe6060_2* x8_4 = x8_3->m58;
    unsigned long x1_2 = x0_4;
    unsigned long x9_4 = (long)(x1_2 << 32) >> 30;
    *(unsigned*)((char*)x8_4 + x9_4) = *(unsigned*)((char*)x8_4 + x9_4) & 0xc0007fff;
    m20->sub_1127600((unsigned)x1_2, 0);
}
}

namespace at_fe60f0 {
struct C_fe60f0;
struct C_fe60f0_1;
struct C_fe60f0_2;
struct C_fe60f0_3;
struct C_fe60f0_4;
struct C_fe60f0 {
    void f_fe60f0(unsigned long x1, C_fe60f0_1* x2);
    char _0[0x20];
    C_fe60f0_2* m20;
};
struct C_fe60f0_1 {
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
    virtual C_fe60f0_3* v19(unsigned, unsigned);
};
struct C_fe60f0_2 {
    void sub_1127600(unsigned, unsigned);
};
struct C_fe60f0_3 {
    C_fe60f0_4* m0;
};
struct C_fe60f0_4 {
    unsigned sub_0fe6250(unsigned long);
};
void C_fe60f0::f_fe60f0(unsigned long x1, C_fe60f0_1* x2) {
    unsigned x1_2 = x2->v19((unsigned)x1, (unsigned)(unsigned long)x2)->m0->sub_0fe6250(x1);
    m20->sub_1127600(x1_2, 3);
}
}

namespace at_fe6140 {
struct C_fe6140;
struct C_fe6140_1;
struct C_fe6140_2;
struct C_fe6140_3;
struct C_fe6140_5;
struct C_fe6140_4;
struct C_fe6140 {
    C_fe6140_1 f_fe6140();
    char _0[0x20];
    C_fe6140_2* m20;
};
struct C_fe6140_1 {
    C_fe6140_1() {}
    C_fe6140_1(const C_fe6140_1&);
    void* m0;
    void* m8;
};
struct C_fe6140_2 {
    char _0[0x68];
    C_fe6140_3* m68;
};
struct C_fe6140_3 {
    char _0[0x8];
    C_fe6140_4* m8;
};
struct C_fe6140_5 {
};
struct C_fe6140_4 {
    char _0[0x2];
    C_fe6140_5 m2;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
C_fe6140_1 C_fe6140::f_fe6140() {
    C_fe6140_1 result;
    void* x0_1 = &m20->m68->m8->m2;
    result.m0 = x0_1;
    result.m8 = (void*)(__builtin_strlen((char*)x0_1));
    return result;
}
}

namespace at_fe6180 {
struct C_fe6180;
struct C_fe6180_1;
struct C_fe6180_2;
struct C_fe6180 {
    unsigned long f_fe6180();
    char _0[0x20];
    C_fe6180_1* m20;
};
struct C_fe6180_1 {
    char _0[0x8];
    C_fe6180_2* m8;
};
struct C_fe6180_2 {
    char _0[0x10];
    void* m10;
};
void sub_11273c0();
unsigned long C_fe6180::f_fe6180() {
    return (unsigned long)((void*)m20->m8->m10 == (void*)(void*)sub_11273c0);
}
}

namespace at_fe61a0 {
struct C_fe61a0;
struct C_fe61a0_1;
struct C_fe61a0_2;
struct C_fe61a0 {
    float f_fe61a0();
    char _0[0x20];
    C_fe61a0_1* m20;
};
struct C_fe61a0_1 {
    char _0[0x8];
    C_fe61a0_2* m8;
};
struct C_fe61a0_2 {
    char _0[0x8];
    float m8;
};
float C_fe61a0::f_fe61a0() {
    return m20->m8->m8;
}
}

namespace at_fe61b0 {
struct C_fe61b0;
struct C_fe61b0_1;
struct C_fe61b0_2;
struct C_fe61b0 {
    void f_fe61b0(bool p1);
    char _0[0x20];
    C_fe61b0_1* m20;
};
struct C_fe61b0_1 {
    char _0[0x8];
    C_fe61b0_2* m8;
};
struct C_fe61b0_2 {
    char _0[0x10];
    void* m10;
};
void sub_11273a0();
void sub_11273c0();
void C_fe61b0::f_fe61b0(bool p1) {
    C_fe61b0_2* p = m20->m8;
p->m10 = p1 ? (void*)(char*)sub_11273c0 : (void*)(char*)sub_11273a0;
}
}

namespace at_fe61e0 {
struct C_fe61e0;
struct C_fe61e0_1;
struct C_fe61e0_2;
struct C_fe61e0 {
    void f_fe61e0() noexcept;
    char _0[0x20];
    C_fe61e0_2* m20;
};
struct C_fe61e0_1 {
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_fe61e0_2 {
    char _0[0x8];
    C_fe61e0_1* m8;
};
void C_fe61e0::f_fe61e0() noexcept {
    C_fe61e0_1* x19_1 = m20->m8;
    float s1_1 = x19_1->m4;
    float s2_1 = x19_1->m8;
    void* x8_2 = x19_1->m10;
    void* x0_1 = x19_1->m18;
    x19_1->m0 = ((float (*)(unsigned long, float, float, float))x8_2)((unsigned long)x0_1, fundef, s1_1, s2_1);
}
}

namespace at_fe6220 {
struct C_fe6220;
struct C_fe6220_1;
struct C_fe6220_2;
struct C_fe6220 {
    float f_fe6220();
    char _0[0x20];
    C_fe6220_1* m20;
};
struct C_fe6220_1 {
    char _0[0x8];
    C_fe6220_2* m8;
};
struct C_fe6220_2 {
    float m0;
};
float C_fe6220::f_fe6220() {
    return m20->m8->m0;
}
}

namespace at_fe6230 {
struct C_fe6230;
struct C_fe6230_1;
struct C_fe6230_2;
struct C_fe6230 {
    void f_fe6230(float s0);
    char _0[0x20];
    C_fe6230_1* m20;
};
struct C_fe6230_1 {
    char _0[0x8];
    C_fe6230_2* m8;
};
struct C_fe6230_2 {
    char _0[0xc];
    float mc;
};
void C_fe6230::f_fe6230(float s0) {
    m20->m8->mc = s0;
}
}

namespace at_fe6240 {
struct C_fe6240;
struct C_fe6240_1;
struct C_fe6240_2;
struct C_fe6240 {
    float f_fe6240();
    char _0[0x20];
    C_fe6240_1* m20;
};
struct C_fe6240_1 {
    char _0[0x8];
    C_fe6240_2* m8;
};
struct C_fe6240_2 {
    char _0[0xc];
    float mc;
};
float C_fe6240::f_fe6240() {
    return m20->m8->mc;
}
}

namespace at_fe6460 {
struct C_fe6460_0;
struct C_fe6460_1;
struct C_fe6460_2;
struct C_fe6460_0 {
    C_fe6460_1* m0;
};
struct C_fe6460_1 {
    virtual void v0();
    char _8[0x48];
    void* m50;
};
struct C_fe6460_2 {
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    C_fe6460_0* m20;
    C_fe6460_0* m28;
};
void sub_0fe5eb0(void*) noexcept;
void sub_0fe6560(void*) noexcept;
void sub_0fee220(void*);
extern char data_1c351e0;
extern char data_1c35270;
void f_fe6460(C_fe6460_2* x0) noexcept {
    Owner* x19_2;
    C_fe6460_0* x20_1;
    C_fe6460_1* x22_1;
    C_fe6460_0* x23_1;
    x0->m0 = &data_1c35270;
    x20_1 = x0->m20;
    x23_1 = x0->m28;
    if (x20_1 != x23_1) {
        do {
            x22_1 = x20_1->m0;
            {
            auto c6_ = [&]() INLINE {
                sub_0fe6560(&x0->m20);
                sub_0fe5eb0(x0);
            };
            Guard<decltype(c6_)> c6{c6_, true};
            sub_0fee220(x22_1->m50);
            x22_1->v0();
            sub_0fee220(x22_1);
            c6.on = false;
            }
            x20_1 = x20_1 + 1;
        } while (x23_1 != x20_1);
        x20_1 = x0->m20;
    }
    if (x20_1) {
        x0->m28 = x20_1;
        ::operator delete(x20_1);
    }
    x0->m0 = &data_1c351e0;
    x19_2 = x0->m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_fe65b0 {
struct C_fe65b0;
struct C_fe65b0_1;
struct C_fe65b0_2;
struct C_fe65b0 {
    unsigned f_fe65b0();
    char _0[0x20];
    C_fe65b0_1* m20;
    C_fe65b0_1* m28;
};
struct C_fe65b0_1 {
    C_fe65b0_2* m0;
};
struct C_fe65b0_2 {
    char _0[0x68];
    void* m68;
};
unsigned C_fe65b0::f_fe65b0() {
    C_fe65b0_1* x8_1 = m20;
    if (m28 != x8_1 && x8_1->m0->m68 != 0) {
        return 1;
    }
    return 0;
}
}

namespace at_fe65e0 {
struct C_fe65e0;
struct C_fe65e0_1;
struct C_fe65e0_2;
struct C_fe65e0_3;
struct C_fe65e0 {
    void f_fe65e0() noexcept;
    char _0[0x20];
    C_fe65e0_1* m20;
    C_fe65e0_1* m28;
};
struct C_fe65e0_1 {
    C_fe65e0_3* m0;
};
struct C_fe65e0_2 {
    float m0;
    float m4;
    float m8;
    float mc;
    void* m10;
    void* m18;
};
struct C_fe65e0_3 {
    char _0[0x8];
    C_fe65e0_2* m8;
};
void C_fe65e0::f_fe65e0() noexcept {
    C_fe65e0_1* x19_1 = m20;
    C_fe65e0_1* x20_1 = m28;
    while (x19_1 != x20_1) {
        C_fe65e0_2* x21_1 = x19_1->m0->m8;
        float s3_1 = x21_1->m0;
        x19_1 = x19_1 + 1;
        x21_1->m0 = ((float (*)(unsigned long, float, float, float, float))x21_1->m10)((unsigned long)x21_1->m18, s3_1 + x21_1->mc, x21_1->m4, x21_1->m8, s3_1);
    }
}
}

namespace at_fe6640 {
struct C_fe6640;
struct C_fe6640_2;
struct C_fe6640_1;
struct C_fe6640_3;
struct C_fe6640_4;
struct C_fe6640_5;
struct C_fe6640_6;
struct C_fe6640_7;
struct C_fe6640_8;
struct C_fe6640_9;
struct C_fe6640_10;
struct C_fe6640 {
    void f_fe6640();
    char _0[0x20];
    C_fe6640_1* m20;
    C_fe6640_2* m28;
};
struct C_fe6640_2 {
    C_fe6640_10* m0;
};
struct C_fe6640_1 {
    C_fe6640_3* m0;
    C_fe6640_4* m8;
    C_fe6640_5* m10;
    C_fe6640_6* m18;
    C_fe6640_7* m20;
    C_fe6640_8* m28;
    C_fe6640_9* m30;
    C_fe6640_2 m38;
};
struct C_fe6640_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_fe6640_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_fe6640::f_fe6640() {
    C_fe6640_1* x20_1 = m20;
    C_fe6640_2* x19_1 = m28;
    if ((void*)x20_1 != (void*)x19_1) {
        C_fe6640_3* x0_1 = x20_1->m0;
        x0_1->v3();
        if ((void*)&x20_1->m8 != (void*)x19_1) {
            C_fe6640_4* x0_2 = x20_1->m8;
            x0_2->v3();
            if ((void*)&x20_1->m10 != (void*)x19_1) {
                C_fe6640_5* x0_3 = x20_1->m10;
                x0_3->v3();
                if ((void*)&x20_1->m18 != (void*)x19_1) {
                    C_fe6640_6* x0_4 = x20_1->m18;
                    x0_4->v3();
                    if ((void*)&x20_1->m20 != (void*)x19_1) {
                        C_fe6640_7* x0_5 = x20_1->m20;
                        x0_5->v3();
                        if ((void*)&x20_1->m28 != (void*)x19_1) {
                            C_fe6640_8* x0_6 = x20_1->m28;
                            x0_6->v3();
                            if ((void*)&x20_1->m30 != (void*)x19_1) {
                                C_fe6640_9* x0_7 = x20_1->m30;
                                x0_7->v3();
                                C_fe6640_2* x20_2 = &x20_1->m38;
                                while ((unsigned long)x20_2 != (unsigned long)x19_1) {
                                    C_fe6640_10* x0_8 = x20_2->m0;
                                    x20_2 = x20_2 + 1;
                                    x0_8->v3();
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

namespace at_fe6750 {
struct C_fe6750;
struct C_fe6750_2;
struct C_fe6750_1;
struct C_fe6750_3;
struct C_fe6750_4;
struct C_fe6750_5;
struct C_fe6750_6;
struct C_fe6750_7;
struct C_fe6750_8;
struct C_fe6750_9;
struct C_fe6750_10;
struct C_fe6750 {
    void f_fe6750(void* x1);
    char _0[0x20];
    C_fe6750_1* m20;
    C_fe6750_2* m28;
};
struct C_fe6750_2 {
    C_fe6750_10* m0;
};
struct C_fe6750_1 {
    C_fe6750_3* m0;
    C_fe6750_4* m8;
    C_fe6750_5* m10;
    C_fe6750_6* m18;
    C_fe6750_7* m20;
    C_fe6750_8* m28;
    C_fe6750_9* m30;
    C_fe6750_2 m38;
};
struct C_fe6750_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
struct C_fe6750_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
};
void C_fe6750::f_fe6750(void* x1) {
    C_fe6750_1* x21_1 = m20;
    C_fe6750_2* x20_1 = m28;
    if ((void*)x21_1 != (void*)x20_1) {
        C_fe6750_3* x0_1 = x21_1->m0;
        x0_1->v7(x1);
        if ((void*)&x21_1->m8 != (void*)x20_1) {
            C_fe6750_4* x0_2 = x21_1->m8;
            x0_2->v7(x1);
            if ((void*)&x21_1->m10 != (void*)x20_1) {
                C_fe6750_5* x0_3 = x21_1->m10;
                x0_3->v7(x1);
                if ((void*)&x21_1->m18 != (void*)x20_1) {
                    C_fe6750_6* x0_4 = x21_1->m18;
                    x0_4->v7(x1);
                    if ((void*)&x21_1->m20 != (void*)x20_1) {
                        C_fe6750_7* x0_5 = x21_1->m20;
                        x0_5->v7(x1);
                        if ((void*)&x21_1->m28 != (void*)x20_1) {
                            C_fe6750_8* x0_6 = x21_1->m28;
                            x0_6->v7(x1);
                            if ((void*)&x21_1->m30 != (void*)x20_1) {
                                C_fe6750_9* x0_7 = x21_1->m30;
                                x0_7->v7(x1);
                                C_fe6750_2* x21_2 = &x21_1->m38;
                                while ((unsigned long)x21_2 != (unsigned long)x20_1) {
                                    C_fe6750_10* x0_8 = x21_2->m0;
                                    x21_2 = x21_2 + 1;
                                    x0_8->v7(x1);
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

namespace at_fe6880 {
struct C_fe6880;
struct C_fe6880_1;
struct C_fe6880_2;
struct C_fe6880_3;
struct C_fe6880_4;
struct C_fe6880_5;
struct C_fe6880 {
    void f_fe6880(unsigned long x1, C_fe6880_3* x2);
    char _0[0x20];
    unsigned long m20;
};
struct C_fe6880_1 {
    void sub_1127600(unsigned, unsigned);
    char _0[0x58];
    C_fe6880_2* m58;
};
struct C_fe6880_2 {
    unsigned m0;
};
struct C_fe6880_3 {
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
    virtual C_fe6880_4* v19(unsigned, unsigned);
};
struct C_fe6880_4 {
    C_fe6880_5* m0;
};
struct C_fe6880_5 {
    unsigned sub_0fe6250(unsigned long);
};
void C_fe6880::f_fe6880(unsigned long x1, C_fe6880_3* x2) {
    unsigned long x0_4 = x2->v19((unsigned)x1, (unsigned)(unsigned long)x2)->m0->sub_0fe6250(x1);
    unsigned long x1_2 = (unsigned)x0_4;
    C_fe6880_1* x0_5 = *(C_fe6880_1**)((char*)m20 + ((long)(int)x0_4 << 3));
    C_fe6880_2* x8_4 = x0_5->m58;
    x8_4->m0 = x8_4->m0 & 1073709056;
    C_fe6880_2* x8_5 = x0_5->m58;
    x8_5->m0 = x8_5->m0 | (unsigned)x1_2 & 32767;
    C_fe6880_2* x8_6 = x0_5->m58;
    unsigned long x9_5 = (long)(x1_2 << 32) >> 30;
    *(unsigned*)((char*)x8_6 + x9_5) = *(unsigned*)((char*)x8_6 + x9_5) & 0xc0007fff;
    x0_5->sub_1127600((unsigned)x1_2, 0);
}
}

namespace at_fe6910 {
struct C_fe6910;
struct C_fe6910_1;
struct C_fe6910_2;
struct C_fe6910_3;
struct C_fe6910_4;
struct C_fe6910 {
    void f_fe6910(unsigned long x1, C_fe6910_2* x2);
    char _0[0x20];
    unsigned long m20;
};
struct C_fe6910_1 {
    void sub_1127600(unsigned, unsigned);
};
struct C_fe6910_2 {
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
    virtual C_fe6910_3* v19(unsigned, unsigned);
};
struct C_fe6910_3 {
    C_fe6910_4* m0;
};
struct C_fe6910_4 {
    unsigned sub_0fe6250(unsigned long);
};
void C_fe6910::f_fe6910(unsigned long x1, C_fe6910_2* x2) {
    unsigned long x0_4 = x2->v19((unsigned)x1, (unsigned)(unsigned long)x2)->m0->sub_0fe6250(x1);
    (*(C_fe6910_1**)((char*)m20 + ((long)(int)x0_4 << 3)))->sub_1127600((unsigned)x0_4, 3);
}
}

namespace at_fe6960 {
struct C_fe6960;
struct C_fe6960_1;
struct C_fe6960_2;
struct C_fe6960_3;
struct C_fe6960_4;
struct C_fe6960_6;
struct C_fe6960_5;
struct C_fe6960 {
    C_fe6960_1 f_fe6960();
    char _0[0x20];
    C_fe6960_2* m20;
    C_fe6960_2* m28;
};
struct C_fe6960_1 {
    C_fe6960_1() {}
    C_fe6960_1(const C_fe6960_1&);
    void* m0;
    void* m8;
};
struct C_fe6960_2 {
    C_fe6960_3* m0;
};
struct C_fe6960_3 {
    char _0[0x68];
    C_fe6960_4* m68;
};
struct C_fe6960_4 {
    char _0[0x8];
    C_fe6960_5* m8;
};
struct C_fe6960_6 {
};
struct C_fe6960_5 {
    char _0[0x2];
    C_fe6960_6 m2;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_1703a6c;
C_fe6960_1 C_fe6960::f_fe6960() {
    C_fe6960_1 result;
    result.m8 = nullptr;
    result.m0 = &data_1703a6c;
    C_fe6960_2* x8_3 = m20;
    if (m28 != x8_3) {
        void* x20_1 = &x8_3->m0->m68->m8->m2;
        void* x0_2 = (void*)(__builtin_strlen((char*)x20_1));
        result.m0 = x20_1;
        result.m8 = x0_2;
    }
    return result;
}
}

namespace at_fe69c0 {
struct C_fe69c0;
struct C_fe69c0_1;
struct C_fe69c0_2;
struct C_fe69c0_3;
struct C_fe69c0 {
    unsigned long f_fe69c0();
    char _0[0x20];
    C_fe69c0_1* m20;
};
struct C_fe69c0_1 {
    C_fe69c0_2* m0;
};
struct C_fe69c0_2 {
    char _0[0x8];
    C_fe69c0_3* m8;
};
struct C_fe69c0_3 {
    char _0[0x10];
    void* m10;
};
void sub_11273c0();
unsigned long C_fe69c0::f_fe69c0() {
    return (unsigned long)((void*)m20->m0->m8->m10 == (void*)(void*)sub_11273c0);
}
}

namespace at_fe69f0 {
struct C_fe69f0;
struct C_fe69f0_1;
struct C_fe69f0_2;
struct C_fe69f0_3;
struct C_fe69f0 {
    float f_fe69f0();
    char _0[0x20];
    C_fe69f0_1* m20;
};
struct C_fe69f0_1 {
    C_fe69f0_2* m0;
};
struct C_fe69f0_2 {
    char _0[0x8];
    C_fe69f0_3* m8;
};
struct C_fe69f0_3 {
    char _0[0x8];
    float m8;
};
float C_fe69f0::f_fe69f0() {
    return m20->m0->m8->m8;
}
}

namespace at_fe6b30 {
struct C_fe6b30;
struct C_fe6b30_1;
struct C_fe6b30_2;
struct C_fe6b30_3;
struct C_fe6b30 {
    float f_fe6b30();
    char _0[0x20];
    C_fe6b30_1* m20;
};
struct C_fe6b30_1 {
    C_fe6b30_2* m0;
};
struct C_fe6b30_2 {
    char _0[0x8];
    C_fe6b30_3* m8;
};
struct C_fe6b30_3 {
    float m0;
};
float C_fe6b30::f_fe6b30() {
    return m20->m0->m8->m0;
}
}

namespace at_fe6be0 {
struct C_fe6be0;
struct C_fe6be0_1;
struct C_fe6be0_2;
struct C_fe6be0_3;
struct C_fe6be0 {
    float f_fe6be0();
    char _0[0x20];
    C_fe6be0_1* m20;
};
struct C_fe6be0_1 {
    C_fe6be0_2* m0;
};
struct C_fe6be0_2 {
    char _0[0x8];
    C_fe6be0_3* m8;
};
struct C_fe6be0_3 {
    char _0[0xc];
    float mc;
};
float C_fe6be0::f_fe6be0() {
    return m20->m0->m8->mc;
}
}

namespace at_fe6e30 {
struct C_fe6e30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void f_fe6e30();
    char _8[0x1a];
    unsigned char m22;
};
void C_fe6e30::f_fe6e30() {
    v3();
    m22 = 0;
}
}

namespace at_fe6e60 {
struct C_fe6e60;
struct C_fe6e60_1;
struct C_fe6e60 {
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
    virtual float v10();
    void f_fe6e60();
    C_fe6e60_1* m8;
    char _10[0x10];
    unsigned char m20;
    char _21[0x1];
    unsigned char m22;
    char _23[0x1];
    float m24;
    unsigned m28;
};
struct C_fe6e60_1 {
    virtual void v0();
    virtual void v1();
    virtual unsigned v2();
    virtual void v3();
};
void C_fe6e60::f_fe6e60() {
    C_fe6e60_1* x0_1 = m8;
    if (x0_1 && x0_1->v2() >> 0 & 1 && m20 == 0) {
        if (m22 == 0) {
            m8->v3();
            m22 = 1;
        }
        if (m24 > v10()) {
            m28 = m28 + 1;
        }
        m24 = v10();
    }
}
}

namespace at_fe6f20 {
struct C_fe6f20;
struct C_fe6f20_1;
struct C_fe6f20 {
    void f_fe6f20();
    char _0[0x8];
    C_fe6f20_1* m8;
};
struct C_fe6f20_1 {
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
};
void C_fe6f20::f_fe6f20() {
    C_fe6f20_1* x0_1 = m8;
    if (!x0_1) {
        return;
    }
    x0_1->v9();
}
}

namespace at_fe6f40 {
struct C_fe6f40;
struct C_fe6f40_1;
struct C_fe6f40 {
    void f_fe6f40(unsigned p1);
    char _0[0x8];
    C_fe6f40_1* m8;
};
struct C_fe6f40_1 {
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
    virtual void v11(unsigned);
};
void C_fe6f40::f_fe6f40(unsigned p1) {
    C_fe6f40_1* x0_1 = m8;
    if (x0_1) {
        x0_1->v11(p1 & 1);
        return;
    }
}
}

namespace at_fe7020 {
struct C_fe7020;
struct C_fe7020_1;
struct C_fe7020 {
    void f_fe7020();
    char _0[0x8];
    C_fe7020_1* m8;
};
struct C_fe7020_1 {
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
};
void C_fe7020::f_fe7020() {
    C_fe7020_1* x0_1 = m8;
    if (x0_1) {
        x0_1->v12();
        return;
    }
}
}

namespace at_fe7040 {
struct C_fe7040;
struct C_fe7040_1;
struct C_fe7040 {
    float f_fe7040();
    char _0[0x8];
    C_fe7040_1* m8;
};
struct C_fe7040_1 {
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
    virtual float v13();
};
float C_fe7040::f_fe7040() {
    C_fe7040_1* x0_1 = m8;
    if (x0_1) {
        return x0_1->v13();
    }
    return 0.0f;
}
}

namespace at_fe7060 {
struct C_fe7060;
struct C_fe7060_1;
struct C_fe7060 {
    float f_fe7060();
    char _0[0x8];
    C_fe7060_1* m8;
};
struct C_fe7060_1 {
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
    virtual float v10();
};
float C_fe7060::f_fe7060() {
    C_fe7060_1* x0_1 = m8;
    if (x0_1) {
        return x0_1->v10();
    }
    return 0.0f;
}
}

namespace at_fe7080 {
struct C_fe7080;
struct C_fe7080_1;
struct C_fe7080 {
    void f_fe7080();
    char _0[0x8];
    C_fe7080_1* m8;
};
struct C_fe7080_1 {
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
};
void C_fe7080::f_fe7080() {
    C_fe7080_1* x0_1 = m8;
    if (x0_1) {
        x0_1->v14();
        return;
    }
}
}

namespace at_fe70a0 {
struct C_fe70a0;
struct C_fe70a0_1;
struct C_fe70a0 {
    float f_fe70a0();
    char _0[0x8];
    C_fe70a0_1* m8;
};
struct C_fe70a0_1 {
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
    virtual float v15();
};
float C_fe70a0::f_fe70a0() {
    C_fe70a0_1* x0_1 = m8;
    if (x0_1) {
        return x0_1->v15();
    }
    return 0.0f;
}
}

namespace at_fe7120 {
struct C_fe7120_0;
struct C_fe7120_1;
struct C_fe7120_0 {
    C_fe7120_1* m0;
};
struct C_fe7120_1 {
    char _0[0x38];
    void* m38;
};
unsigned long f_fe7120(C_fe7120_0* x0) {
    return (unsigned long)((int)((unsigned (*)(unsigned))x0->m0->m38)((unsigned)(unsigned long)x0) > 0);
}
}

namespace at_fe7160 {
struct C_fe7160 {
    unsigned long f_fe7160(void* x1);
    char _0[0x8];
    void* m8;
};
unsigned long C_fe7160::f_fe7160(void* x1) {
    return (unsigned long)((void*)m8 == (void*)x1);
}
}

namespace at_fe81a0 {
struct C_fe81a0;
struct C_fe81a0_1;
struct C_fe81a0 {
    void f_fe81a0();
    void* m0;
    char _8[0xd8];
    void* me0;
    void* me8;
    char _f0[0x20];
    void* m110;
    C_fe81a0_1* m118;
    char _120[0x4];
    unsigned m124;
    char _128[0x8];
    void* m130;
    void* m138;
    void* m140;
    void* m148;
    unsigned m150;
};
struct C_fe81a0_1 {
    void sub_0fe7f40();
};
extern char data_1c35428;
void C_fe81a0::f_fe81a0() {
    m124 = 0;
    m0 = &data_1c35428;
    C_fe81a0_1* x8_3 = m118;
    m110 = nullptr;
    me0 = nullptr;
    me8 = nullptr;
    m150 = 0;
    m140 = nullptr;
    m148 = nullptr;
    m130 = nullptr;
    m138 = nullptr;
    x8_3->sub_0fe7f40();
}
}

namespace at_fe81d0 {
struct C_fe81d0;
struct C_fe81d0_1;
struct C_fe81d0 {
    void f_fe81d0();
    void* m0;
    char _8[0xd8];
    void* me0;
    void* me8;
    char _f0[0x20];
    void* m110;
    C_fe81d0_1* m118;
    char _120[0x4];
    unsigned m124;
    char _128[0x8];
    void* m130;
    void* m138;
    void* m140;
    void* m148;
    unsigned m150;
};
struct C_fe81d0_1 {
    void sub_0fe7f40();
};
extern char data_1c35428;
void C_fe81d0::f_fe81d0() {
    m124 = 0;
    m0 = &data_1c35428;
    m110 = nullptr;
    me0 = nullptr;
    me8 = nullptr;
    m150 = 0;
    m140 = nullptr;
    m148 = nullptr;
    C_fe81d0_1* x0_1 = m118;
    m130 = nullptr;
    m138 = nullptr;
    x0_1->sub_0fe7f40();
    ::operator delete(this);
}
}

namespace at_fe8220 {
struct C_fe8220 {
    void f_fe8220();
    char _0[0xf0];
    float mf0;
    float mf4;
    float mf8;
    float mfc;
};
void C_fe8220::f_fe8220() {
    mf0 = (float)*(unsigned char*)&nn::util::Color4u8::ConstantWhite / 255.0f;
    mf4 = (float)*(unsigned char*)((char*)&nn::util::Color4u8::ConstantWhite + 1) / 255.0f;
    mf8 = (float)*(unsigned char*)((char*)&nn::util::Color4u8::ConstantWhite + 2) / 255.0f;
    mfc = (float)*(unsigned char*)((char*)&nn::util::Color4u8::ConstantWhite + 3) / 255.0f;
}
}

namespace at_feab70 {
struct C_feab70_10;
struct C_feab70_11;
struct C_feab70_12;
struct C_feab70_13;
struct C_feab70_14;
struct C_feab70_15;
struct C_feab70_16;
struct C_feab70_17;
struct C_feab70;
struct C_feab70_1;
struct C_feab70_2;
struct C_feab70_3;
struct C_feab70_4;
struct C_feab70_5;
struct C_feab70_6;
struct C_feab70_7;
struct C_feab70_8;
struct C_feab70_9;
struct C_feab70_18;
struct C_feab70_19;
struct C_feab70_20;
struct C_feab70_21;
struct C_feab70_22;
struct C_feab70_23;
struct C_feab70_24;
struct C_feab70_25;
struct C_feab70_10 {
    void sub_0fed780(void*);
};
struct C_feab70_11 {
    void sub_0fed780(void*);
};
struct C_feab70_12 {
    void sub_0fed780(void*);
};
struct C_feab70_13 {
    void sub_0fed780(void*);
};
struct C_feab70_14 {
    void sub_0fed780(void*);
};
struct C_feab70_15 {
    void sub_0fed780(void*);
};
struct C_feab70_16 {
    void sub_0fed780(void*);
};
struct C_feab70_17 {
    void sub_0fed780(void*);
};
struct C_feab70 {
    void f_feab70(void* x1);
    char _0[0xa48];
    nn::util::BinaryFileHeader* ma48;
    char _a50[0xa68];
    C_feab70_10 m14b8;
    char _14b9[0x9f];
    C_feab70_11 m1558;
    char _1559[0x9f];
    C_feab70_12 m15f8;
    char _15f9[0x9f];
    C_feab70_13 m1698;
    char _1699[0x9f];
    C_feab70_14 m1738;
    char _1739[0x9f];
    C_feab70_15 m17d8;
    char _17d9[0x9f];
    C_feab70_16 m1878;
    char _1879[0x9f];
    C_feab70_17 m1918;
    char _1919[0x9f];
    unsigned m19b8;
};
struct C_feab70_1 {
    void sub_1144f30(void*);
    char _0[0x20];
    unsigned long m20;
};
struct C_feab70_2 {
    char _0[0x68];
    C_feab70_18* m68;
};
struct C_feab70_3 {
    char _0[0x68];
    C_feab70_19* m68;
};
struct C_feab70_4 {
    char _0[0x68];
    C_feab70_20* m68;
};
struct C_feab70_5 {
    char _0[0x68];
    C_feab70_21* m68;
};
struct C_feab70_6 {
    char _0[0x68];
    C_feab70_22* m68;
};
struct C_feab70_7 {
    char _0[0x68];
    C_feab70_23* m68;
};
struct C_feab70_8 {
    char _0[0x68];
    C_feab70_24* m68;
};
struct C_feab70_9 {
    char _0[0x68];
    C_feab70_25* m68;
};
struct C_feab70_18 {
    void sub_1145c20(void*);
};
struct C_feab70_19 {
    void sub_1145c20(void*);
};
struct C_feab70_20 {
    void sub_1145c20(void*);
};
struct C_feab70_21 {
    void sub_1145c20(void*);
};
struct C_feab70_22 {
    void sub_1145c20(void*);
};
struct C_feab70_23 {
    void sub_1145c20(void*);
};
struct C_feab70_24 {
    void sub_1145c20(void*);
};
struct C_feab70_25 {
    void sub_1145c20(void*);
};
extern char data_1c454c0;
void C_feab70::f_feab70(void* x1) {
    C_feab70_1* x21_1 = (C_feab70_1*)ma48->GetFirstBlock();
    m14b8.sub_0fed780(x1);
    (*(C_feab70_2**)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))))->m68->sub_1145c20(x1);
    m1558.sub_0fed780(x1);
    (*(C_feab70_3**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 64))->m68->sub_1145c20(x1);
    m15f8.sub_0fed780(x1);
    (*(C_feab70_4**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 128))->m68->sub_1145c20(x1);
    m1698.sub_0fed780(x1);
    (*(C_feab70_5**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 192))->m68->sub_1145c20(x1);
    m1738.sub_0fed780(x1);
    (*(C_feab70_6**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 256))->m68->sub_1145c20(x1);
    m17d8.sub_0fed780(x1);
    (*(C_feab70_7**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 320))->m68->sub_1145c20(x1);
    m1878.sub_0fed780(x1);
    (*(C_feab70_8**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 384))->m68->sub_1145c20(x1);
    m1918.sub_0fed780(x1);
    (*(C_feab70_9**)((char*)((char*)x21_1->m20 + *(unsigned long*)((char*)&data_1c454c0 + ((unsigned long)m19b8 << 3))) + 448))->m68->sub_1145c20(x1);
    x21_1->sub_1144f30(x1);
    ma48 = nullptr;
}
}

namespace at_fead40 {
struct C_fead40_1;
struct C_fead40_2;
struct C_fead40_3;
struct C_fead40_4;
struct C_fead40_5;
struct C_fead40_6;
struct C_fead40_7;
struct C_fead40_8;
struct C_fead40_9;
struct C_fead40_10;
struct C_fead40_11;
struct C_fead40_12;
struct C_fead40_13;
struct C_fead40_14;
struct C_fead40_15;
struct C_fead40_16;
struct C_fead40_17;
struct C_fead40_18;
struct C_fead40_19;
struct C_fead40_20;
struct C_fead40_21;
struct C_fead40_22;
struct C_fead40_23;
struct C_fead40_24;
struct C_fead40_25;
struct C_fead40_26;
struct C_fead40_27;
struct C_fead40_28;
struct C_fead40_29;
struct C_fead40_30;
struct C_fead40_31;
struct C_fead40_32;
struct C_fead40_33;
struct C_fead40_34;
struct C_fead40_35;
struct C_fead40_36;
struct C_fead40_37;
struct C_fead40_38;
struct C_fead40_39;
struct C_fead40_40;
struct C_fead40_41;
struct C_fead40_42;
struct C_fead40_43;
struct C_fead40_44;
struct C_fead40_45;
struct C_fead40_46;
struct C_fead40_47;
struct C_fead40_48;
struct C_fead40_49;
struct C_fead40_50;
struct C_fead40_51;
struct C_fead40_52;
struct C_fead40_53;
struct C_fead40_54;
struct C_fead40;
struct C_fead40_1 {
    void sub_11466a0();
};
struct C_fead40_2 {
    void sub_11466a0(void*);
};
struct C_fead40_3 {
    void sub_11466a0(void*);
};
struct C_fead40_4 {
    void sub_11466a0(void*);
};
struct C_fead40_5 {
    void sub_11466a0(void*);
};
struct C_fead40_6 {
    void sub_1146880(void*);
};
struct C_fead40_7 {
    void sub_1146880(void*);
};
struct C_fead40_8 {
    void sub_1146880(void*);
};
struct C_fead40_9 {
    void sub_1146880(void*);
};
struct C_fead40_10 {
    void sub_1146430(void*);
};
struct C_fead40_11 {
    void sub_1146430(void*);
};
struct C_fead40_12 {
    void sub_1146430(void*);
};
struct C_fead40_13 {
    void sub_1146430(void*);
};
struct C_fead40_14 {
    void sub_1146430(void*);
};
struct C_fead40_15 {
    void sub_1146430(void*);
};
struct C_fead40_16 {
    void sub_1146430(void*);
};
struct C_fead40_17 {
    void sub_1146430(void*);
};
struct C_fead40_18 {
    void sub_1146430(void*);
};
struct C_fead40_19 {
    void sub_1146430(void*);
};
struct C_fead40_20 {
    void sub_1146430(void*);
};
struct C_fead40_21 {
    void sub_1146430(void*);
};
struct C_fead40_22 {
    void sub_1146430(void*);
};
struct C_fead40_23 {
    void sub_1146430(void*);
};
struct C_fead40_24 {
    void sub_1146430(void*);
};
struct C_fead40_25 {
    void sub_1146430(void*);
};
struct C_fead40_26 {
    void sub_1146430(void*);
};
struct C_fead40_27 {
    void sub_1146430(void*);
};
struct C_fead40_28 {
    void sub_1146430(void*);
};
struct C_fead40_29 {
    void sub_1146430(void*);
};
struct C_fead40_30 {
    void sub_1146430(void*);
};
struct C_fead40_31 {
    void sub_1146430(void*);
};
struct C_fead40_32 {
    void sub_1146430(void*);
};
struct C_fead40_33 {
    void sub_1146430(void*);
};
struct C_fead40_34 {
    void sub_1146430(void*);
};
struct C_fead40_35 {
    void sub_1146430(void*);
};
struct C_fead40_36 {
    void sub_1146430(void*);
};
struct C_fead40_37 {
    void sub_1146430(void*);
};
struct C_fead40_38 {
    void sub_1146430(void*);
};
struct C_fead40_39 {
    void sub_1146430(void*);
};
struct C_fead40_40 {
    void sub_1146430(void*);
};
struct C_fead40_41 {
    void sub_1146430(void*);
};
struct C_fead40_42 {
    void sub_1146430(void*);
};
struct C_fead40_43 {
    void sub_1146430(void*);
};
struct C_fead40_44 {
    void sub_1146430(void*);
};
struct C_fead40_45 {
    void sub_1146430(void*);
};
struct C_fead40_46 {
    void sub_1146430(void*);
};
struct C_fead40_47 {
    void sub_1146430(void*);
};
struct C_fead40_48 {
    void sub_1146430(void*);
};
struct C_fead40_49 {
    void sub_1146430(void*);
};
struct C_fead40_50 {
    void sub_1146430(void*);
};
struct C_fead40_51 {
    void sub_1146430(void*);
};
struct C_fead40_52 {
    void sub_1146430(void*);
};
struct C_fead40_53 {
    void sub_1146430(void*);
};
struct C_fead40_54 {
    void sub_1146430(void*);
};
struct C_fead40 {
    void f_fead40(void* x1);
    char _0[0xa0];
    C_fead40_1 ma0;
    char _a1[0x27];
    C_fead40_2 mc8;
    char _c9[0x27];
    C_fead40_3 mf0;
    char _f1[0x27];
    C_fead40_4 m118;
    char _119[0x27];
    C_fead40_5 m140;
    char _141[0x27];
    C_fead40_6 m168;
    char _169[0x1b];
    C_fead40_7 m184;
    char _185[0x1b];
    C_fead40_8 m1a0;
    char _1a1[0x1b];
    C_fead40_9 m1bc;
    char _1bd[0x1b];
    C_fead40_10 m1d8;
    char _1d9[0x2f];
    C_fead40_11 m208;
    char _209[0x2f];
    C_fead40_12 m238;
    char _239[0x2f];
    C_fead40_13 m268;
    char _269[0x2f];
    C_fead40_14 m298;
    char _299[0x2f];
    C_fead40_15 m2c8;
    char _2c9[0x2f];
    C_fead40_16 m2f8;
    char _2f9[0x2f];
    C_fead40_17 m328;
    char _329[0x2f];
    C_fead40_18 m358;
    char _359[0x2f];
    C_fead40_19 m388;
    char _389[0x2f];
    C_fead40_20 m3b8;
    char _3b9[0x2f];
    C_fead40_21 m3e8;
    char _3e9[0x2f];
    C_fead40_22 m418;
    char _419[0x2f];
    C_fead40_23 m448;
    char _449[0x2f];
    C_fead40_24 m478;
    char _479[0x2f];
    C_fead40_25 m4a8;
    char _4a9[0x2f];
    C_fead40_26 m4d8;
    char _4d9[0x2f];
    C_fead40_27 m508;
    char _509[0x2f];
    C_fead40_28 m538;
    char _539[0x2f];
    C_fead40_29 m568;
    char _569[0x2f];
    C_fead40_30 m598;
    char _599[0x2f];
    C_fead40_31 m5c8;
    char _5c9[0x2f];
    C_fead40_32 m5f8;
    char _5f9[0x2f];
    C_fead40_33 m628;
    char _629[0x2f];
    C_fead40_34 m658;
    char _659[0x2f];
    C_fead40_35 m688;
    char _689[0x2f];
    C_fead40_36 m6b8;
    char _6b9[0x2f];
    C_fead40_37 m6e8;
    char _6e9[0x2f];
    C_fead40_38 m718;
    char _719[0x2f];
    C_fead40_39 m748;
    char _749[0x2f];
    C_fead40_40 m778;
    char _779[0x2f];
    C_fead40_41 m7a8;
    char _7a9[0x2f];
    C_fead40_42 m7d8;
    char _7d9[0x2f];
    C_fead40_43 m808;
    char _809[0x2f];
    C_fead40_44 m838;
    char _839[0x2f];
    C_fead40_45 m868;
    char _869[0x2f];
    C_fead40_46 m898;
    char _899[0x2f];
    C_fead40_47 m8c8;
    char _8c9[0x2f];
    C_fead40_48 m8f8;
    char _8f9[0x2f];
    C_fead40_49 m928;
    char _929[0x2f];
    C_fead40_50 m958;
    char _959[0x2f];
    C_fead40_51 m988;
    char _989[0x2f];
    C_fead40_52 m9b8;
    char _9b9[0x2f];
    C_fead40_53 m9e8;
    char _9e9[0x2f];
    C_fead40_54 ma18;
};
void C_fead40::f_fead40(void* x1) {
    ma0.sub_11466a0();
    mc8.sub_11466a0(x1);
    mf0.sub_11466a0(x1);
    m118.sub_11466a0(x1);
    m140.sub_11466a0(x1);
    m168.sub_1146880(x1);
    m184.sub_1146880(x1);
    m1a0.sub_1146880(x1);
    m1bc.sub_1146880(x1);
    m1d8.sub_1146430(x1);
    m208.sub_1146430(x1);
    m238.sub_1146430(x1);
    m268.sub_1146430(x1);
    m298.sub_1146430(x1);
    m2c8.sub_1146430(x1);
    m2f8.sub_1146430(x1);
    m328.sub_1146430(x1);
    m358.sub_1146430(x1);
    m388.sub_1146430(x1);
    m3b8.sub_1146430(x1);
    m3e8.sub_1146430(x1);
    m418.sub_1146430(x1);
    m448.sub_1146430(x1);
    m478.sub_1146430(x1);
    m4a8.sub_1146430(x1);
    m4d8.sub_1146430(x1);
    m508.sub_1146430(x1);
    m538.sub_1146430(x1);
    m568.sub_1146430(x1);
    m598.sub_1146430(x1);
    m5c8.sub_1146430(x1);
    m5f8.sub_1146430(x1);
    m628.sub_1146430(x1);
    m658.sub_1146430(x1);
    m688.sub_1146430(x1);
    m6b8.sub_1146430(x1);
    m6e8.sub_1146430(x1);
    m718.sub_1146430(x1);
    m748.sub_1146430(x1);
    m778.sub_1146430(x1);
    m7a8.sub_1146430(x1);
    m7d8.sub_1146430(x1);
    m808.sub_1146430(x1);
    m838.sub_1146430(x1);
    m868.sub_1146430(x1);
    m898.sub_1146430(x1);
    m8c8.sub_1146430(x1);
    m8f8.sub_1146430(x1);
    m928.sub_1146430(x1);
    m958.sub_1146430(x1);
    m988.sub_1146430(x1);
    m9b8.sub_1146430(x1);
    m9e8.sub_1146430(x1);
    ma18.sub_1146430(x1);
}
}

namespace at_fed660 {
struct C_fed660;
struct C_fed660_1;
struct C_fed660_2;
struct C_fed660 {
    void f_fed660();
    char _0[0xc];
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    char _2c[0x4];
    C_fed660_1* m30;
    char _38[0x18];
    C_fed660_2* m50;
};
struct C_fed660_1 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
struct C_fed660_2 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
extern char data_16bddc8;
extern char data_16bddd1;
extern char data_16c1293;
extern char data_16cf182;
extern char data_16d2d22;
extern char data_16e55bd;
void C_fed660::f_fed660() {
    C_fed660_1* x21_1 = m30;
    C_fed660_2* x20_1 = m50;
    if (x21_1) {
        mc = x21_1->sub_1145cc0(0, 3, &data_16c1293);
        m10 = x21_1->sub_1145cc0(0, 3, &data_16e55bd);
        m18 = x21_1->sub_1145cc0(0, 3, &data_16cf182);
    }
    if (x20_1) {
        m14 = x20_1->sub_1145cc0(4, 3, &data_16e55bd);
        m1c = x20_1->sub_1145cc0(4, 3, &data_16cf182);
        m20 = x20_1->sub_1145cc0(4, 2, &data_16bddc8);
        m24 = x20_1->sub_1145cc0(4, 2, &data_16d2d22);
        m28 = x20_1->sub_1145cc0(4, 2, &data_16bddd1);
    }
}
}

namespace at_fed780 {
struct C_fed780_1;
struct C_fed780_2;
struct C_fed780;
struct C_fed780_1 {
    void sub_1146c80();
};
struct C_fed780_2 {
    void sub_1146c80(void*);
};
struct C_fed780 {
    void f_fed780(void* x1);
    char _0[0xc];
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    char _20[0x10];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    C_fed780_1 m60;
    char _61[0x1f];
    C_fed780_2 m80;
};
void C_fed780::f_fed780(void* x1) {
    m60.sub_1146c80();
    m80.sub_1146c80(x1);
    m1c = 0xffffffff;
    m30 = nullptr;
    m58 = nullptr;
    m14 = 0xffffffff;
    m18 = 0xffffffff;
    mc = 0xffffffff;
    m10 = 0xffffffff;
    m40 = nullptr;
    m48 = nullptr;
    m50 = nullptr;
    m38 = nullptr;
}
}

namespace at_feeda0 {
struct C_feeda0;
struct C_feeda0_1;
struct C_feeda0 {
    void f_feeda0() noexcept;
    C_feeda0_1* m0;
};
struct C_feeda0_1 {
    virtual void v0();
    void sub_0fee220();
};
void C_feeda0::f_feeda0() noexcept {
    C_feeda0_1* x20_1 = m0;
    x20_1->v0();
    x20_1->sub_0fee220();
    m0 = nullptr;
}
}

namespace at_feefc0 {
struct C_feefc0_0;
struct C_feefc0_1;
struct C_feefc0_0 {
    void* m0;
};
struct C_feefc0_1 {
    void* m0;
};
extern C_feefc0_0 data_1cc8d20;
extern C_feefc0_1 data_1cc8d28;
void f_feefc0() noexcept {
    void* x0_1 = data_1cc8d20.m0;
    data_1cc8d20.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cc8d28.m0)((unsigned long)x0_1);
    }
}
}

namespace at_fef000 {
struct C_fef000_0;
struct C_fef000_1;
struct C_fef000_0 {
    void* m0;
};
struct C_fef000_1 {
    void* m0;
};
extern C_fef000_0 data_1cc6f68;
extern C_fef000_1 data_1cc6f70;
void f_fef000() noexcept {
    void* x0_1 = data_1cc6f68.m0;
    data_1cc6f68.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cc6f70.m0)((unsigned long)x0_1);
    }
}
}

}
// family 0x0fe0a40 _ZN3per9at_fe0a408C_fe0a408f_fe0a40Ev
// family 0x0fe0af0 _ZN3per9at_fe0af08C_fe0af08f_fe0af0Ev
// family 0x0fe0c20 _ZN3per9at_fe0c208C_fe0c208f_fe0c20Ev
// family 0x0fe0c80 _ZN3per9at_fe0c808C_fe0c808f_fe0c80Ev
// family 0x0fe0f90 _ZN3per9at_fe0f908f_fe0f90EPvPNS0_10C_fe0f90_0E
// family 0x0fe0fb0 _ZN3per9at_fe0fb08f_fe0fb0EPvPNS0_10C_fe0fb0_0E
// family 0x0fe2300 _ZN3per9at_fe23008C_fe23008f_fe2300Ev
// family 0x0fe2340 _ZN3per9at_fe23408C_fe23408f_fe2340Ev
// family 0x0fe2390 _ZN3per9at_fe23908C_fe23908f_fe2390Ev
// family 0x0fe2420 _ZN3per9at_fe24208f_fe2420EPvPNS0_10C_fe2420_2E
// family 0x0fe34d0 _ZN3per9at_fe34d08f_fe34d0EPNS0_10C_fe34d0_0E
// family 0x0fe3510 _ZN3per9at_fe35108C_fe35108f_fe3510Ev
// family 0x0fe3630 _ZN3per9at_fe36308f_fe3630Ev
// family 0x0fe3e40 _ZN3per9at_fe3e408C_fe3e408f_fe3e40Ev
// family 0x0fe4030 _ZN3per9at_fe40308C_fe40308f_fe4030Ev
// family 0x0fe4090 _ZN3per9at_fe40908C_fe40908f_fe4090Ev
// family 0x0fe48c0 _ZN3per9at_fe48c08C_fe48c08f_fe48c0Ev
// family 0x0fe4930 _ZN3per9at_fe49308C_fe49308f_fe4930Ev
// family 0x0fe4960 _ZN3per9at_fe49608C_fe49608f_fe4960EPNS0_10C_fe4960_2EPv
// family 0x0fe4a00 _ZN3per9at_fe4a008C_fe4a008f_fe4a00EPNS0_10C_fe4a00_2EPNS0_10C_fe4a00_3E
// family 0x0fe4bf0 _ZN3per9at_fe4bf08C_fe4bf08f_fe4bf0Ev
// family 0x0fe4c70 _ZN3per9at_fe4c708C_fe4c708f_fe4c70Ev
// family 0x0fe4e50 _ZN3per9at_fe4e508C_fe4e508f_fe4e50Ej
// family 0x0fe4e70 _ZN3per9at_fe4e708C_fe4e708f_fe4e70Ev
// family 0x0fe4e80 _ZN3per9at_fe4e808f_fe4e80EPNS0_10C_fe4e80_0E
// family 0x0fe5fe0 _ZN3per9at_fe5fe08C_fe5fe08f_fe5fe0Ev
// family 0x0fe6000 _ZN3per9at_fe60008C_fe60008f_fe6000Ev
// family 0x0fe6050 _ZN3per9at_fe60508C_fe60508f_fe6050EPv
// family 0x0fe6060 _ZN3per9at_fe60608C_fe60608f_fe6060EmPNS0_10C_fe6060_3E
// family 0x0fe60f0 _ZN3per9at_fe60f08C_fe60f08f_fe60f0EmPNS0_10C_fe60f0_1E
// family 0x0fe6140 _ZN3per9at_fe61408C_fe61408f_fe6140Ev
// family 0x0fe6180 _ZN3per9at_fe61808C_fe61808f_fe6180Ev
// family 0x0fe61a0 _ZN3per9at_fe61a08C_fe61a08f_fe61a0Ev
// family 0x0fe61b0 _ZN3per9at_fe61b08C_fe61b08f_fe61b0Eb
// family 0x0fe61e0 _ZN3per9at_fe61e08C_fe61e08f_fe61e0Ev
// family 0x0fe6220 _ZN3per9at_fe62208C_fe62208f_fe6220Ev
// family 0x0fe6230 _ZN3per9at_fe62308C_fe62308f_fe6230Ef
// family 0x0fe6240 _ZN3per9at_fe62408C_fe62408f_fe6240Ev
// family 0x0fe6460 _ZN3per9at_fe64608f_fe6460EPNS0_10C_fe6460_2E
// family 0x0fe65b0 _ZN3per9at_fe65b08C_fe65b08f_fe65b0Ev
// family 0x0fe65e0 _ZN3per9at_fe65e08C_fe65e08f_fe65e0Ev
// family 0x0fe6640 _ZN3per9at_fe66408C_fe66408f_fe6640Ev
// family 0x0fe6750 _ZN3per9at_fe67508C_fe67508f_fe6750EPv
// family 0x0fe6880 _ZN3per9at_fe68808C_fe68808f_fe6880EmPNS0_10C_fe6880_3E
// family 0x0fe6910 _ZN3per9at_fe69108C_fe69108f_fe6910EmPNS0_10C_fe6910_2E
// family 0x0fe6960 _ZN3per9at_fe69608C_fe69608f_fe6960Ev
// family 0x0fe69c0 _ZN3per9at_fe69c08C_fe69c08f_fe69c0Ev
// family 0x0fe69f0 _ZN3per9at_fe69f08C_fe69f08f_fe69f0Ev
// family 0x0fe6b30 _ZN3per9at_fe6b308C_fe6b308f_fe6b30Ev
// family 0x0fe6be0 _ZN3per9at_fe6be08C_fe6be08f_fe6be0Ev
// family 0x0fe6e30 _ZN3per9at_fe6e308C_fe6e308f_fe6e30Ev
// family 0x0fe6e60 _ZN3per9at_fe6e608C_fe6e608f_fe6e60Ev
// family 0x0fe6f20 _ZN3per9at_fe6f208C_fe6f208f_fe6f20Ev
// family 0x0fe6f40 _ZN3per9at_fe6f408C_fe6f408f_fe6f40Ej
// family 0x0fe7020 _ZN3per9at_fe70208C_fe70208f_fe7020Ev
// family 0x0fe7040 _ZN3per9at_fe70408C_fe70408f_fe7040Ev
// family 0x0fe7060 _ZN3per9at_fe70608C_fe70608f_fe7060Ev
// family 0x0fe7080 _ZN3per9at_fe70808C_fe70808f_fe7080Ev
// family 0x0fe70a0 _ZN3per9at_fe70a08C_fe70a08f_fe70a0Ev
// family 0x0fe7120 _ZN3per9at_fe71208f_fe7120EPNS0_10C_fe7120_0E
// family 0x0fe7160 _ZN3per9at_fe71608C_fe71608f_fe7160EPv
// family 0x0fe81a0 _ZN3per9at_fe81a08C_fe81a08f_fe81a0Ev
// family 0x0fe81d0 _ZN3per9at_fe81d08C_fe81d08f_fe81d0Ev
// family 0x0fe8220 _ZN3per9at_fe82208C_fe82208f_fe8220Ev
// family 0x0feab70 _ZN3per9at_feab708C_feab708f_feab70EPv
// family 0x0fead40 _ZN3per9at_fead408C_fead408f_fead40EPv
// family 0x0fed660 _ZN3per9at_fed6608C_fed6608f_fed660Ev
// family 0x0fed780 _ZN3per9at_fed7808C_fed7808f_fed780EPv
// family 0x0feeda0 _ZN3per9at_feeda08C_feeda08f_feeda0Ev
// family 0x0feefc0 _ZN3per9at_feefc08f_feefc0Ev
// family 0x0fef000 _ZN3per9at_fef0008f_fef000Ev
