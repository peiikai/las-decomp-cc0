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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; };
}}

namespace per {
namespace at_b910b0 {
struct C_b910b0;
struct C_b910b0_1;
struct C_b910b0 {
    void sub_001de40();
    void f_b910b0();
    char _0[0x418];
    void* m418;
    C_b910b0_1* m420;
    void* m428;
    Owner* m430;
    void* m438;
    Owner* m440;
};
struct C_b910b0_1 {
    void sub_0b90780();
};
void sub_0b90780(void*);
LOCAL void C_b910b0::f_b910b0() {
    Owner* x20_1 = m440;
    m438 = nullptr;
    m440 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m430;
    m428 = nullptr;
    m430 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_b910b0_1* x0_1 = m420;
    m418 = nullptr;
    m420 = nullptr;
    x0_1->sub_0b90780();
    sub_0b90780(nullptr);
    sub_001de40();
}
}

namespace at_b91c60 {
struct C_b91c60_2;
struct C_b91c60;
struct C_b91c60_1;
struct C_b91c60_3;
struct C_b91c60_2 {
    C_b91c60_3* sub_0fd3c10();
};
struct C_b91c60 {
    void f_b91c60();
    char _0[0x264];
    float m264;
    char _268[0x1c0];
    C_b91c60_1* m428;
    char _430[0x30];
    C_b91c60_2 m460;
};
struct C_b91c60_1 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
struct C_b91c60_3 {
    char _0[0x4];
    float m4;
};
LOCAL void C_b91c60::f_b91c60() {
    float s0_1 = m460.sub_0fd3c10()->m4;
    C_b91c60_1* x0_3 = m428;
    x0_3->m80 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s0_1 - m264 + -0.20000000298023224f), 0, 4, 2, 3);
    x0_3->sub_0fb6b70();
}
}

namespace at_b92150 {
struct C_b92150_1;
struct C_b92150;
struct C_b92150_1 {
    void sub_0b91e90(unsigned);
};
struct C_b92150 {
    unsigned sub_0b95490();
    void f_b92150();
    char _0[0x2b0];
    C_b92150_1 m2b0;
};
void C_b92150::f_b92150() {
    if (sub_0b95490() >> 0 & 1) {
        m2b0.sub_0b91e90(2);
        return;
    }
}
}

namespace at_b92a40 {
struct C_b92a40;
struct C_b92a40_1;
struct C_b92a40_2;
struct C_b92a40 {
    void sub_0943e90(void*, void*, void*);
    void f_b92a40(void* x1);
    void* m0;
};
struct C_b92a40_1 {
    void* m0;
    unsigned long m8;
};
struct C_b92a40_2 {
    void* m0;
    void* m8;
};
extern char data_16d747d;
extern char data_1c020f8;
void C_b92a40::f_b92a40(void* x1) {
    C_b92a40_1 fr10;
    C_b92a40_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d747d;
    fr10.m8 = 13;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c020f8;
}
}

namespace at_b94d00 {
struct C_b94d00;
struct C_b94d00_1;
struct C_b94d00_2;
struct C_b94d00_3;
struct C_b94d00_4;
struct C_b94d00_5;
struct C_b94d00 {
    unsigned f_b94d00(C_b94d00_4* x1, C_b94d00_5* x2);
    void* m0;
};
struct C_b94d00_1 {
    void* m0;
};
struct C_b94d00_2 {
    unsigned char m0;
};
struct C_b94d00_3 {
    unsigned char m0;
};
struct C_b94d00_4 {
    void sub_0b94d90(void*);
};
struct C_b94d00_5 {
    C_b94d00_2* m0;
    void* m8;
};
extern C_b94d00_3 data_16e6ecb;
extern char data_16e6ed3;
unsigned C_b94d00::f_b94d00(C_b94d00_4* x1, C_b94d00_5* x2) {
    C_b94d00_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 8) {
        return 0;
    }
    void* x10_2 = m0;
    C_b94d00_3* x11_2 = &data_16e6ecb;
    C_b94d00_1 fr8;
    do {
        if (x11_2 < (__typeof__(x11_2))&data_16e6ed3) {
            unsigned x13_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x14_1 = x11_2->m0;
            x11_2 = x11_2 + 1;
            if (x13_1 != x14_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x10_2;
        x1->sub_0b94d90(&fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_b969a0 {
struct C_b969a0;
struct C_b969a0_1;
struct C_b969a0_2;
struct C_b969a0_3;
struct C_b969a0_4;
struct C_b969a0 {
    void f_b969a0(C_b969a0_3* x1);
    char _0[0x8];
    C_b969a0_2* m8;
};
struct C_b969a0_1 {
    char _0[0x180];
    V4 m180;
};
struct C_b969a0_2 {
    char _0[0x2b9];
    unsigned char m2b9;
};
struct C_b969a0_3 {
    C_b969a0_1* m0;
};
struct C_b969a0_4 {
    float m0;
};
extern C_b969a0_4 data_1cc6e88;
void C_b969a0::f_b969a0(C_b969a0_3* x1) {
    C_b969a0_1* x9_1 = x1->m0;
    C_b969a0_2* x8_3 = m8;
    x9_1->m180 = vAdd(x9_1->m180, vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 2, data_1cc6e88.m0));
    x8_3->m2b9 = 1;
}
}

namespace at_b98720 {
struct C_b98720_1;
struct C_b98720;
struct C_b98720_1 {
    void sub_0b98910(unsigned);
};
struct C_b98720 {
    void f_b98720();
    char _0[0x310];
    C_b98720_1 m310;
};
void C_b98720::f_b98720() {
    m310.sub_0b98910(0);
}
}

namespace at_b98730 {
struct C_b98730;
struct C_b98730_1;
struct C_b98730_2;
struct C_b98730_4;
struct C_b98730_3;
struct C_b98730_5;
struct C_b98730_6;
struct C_b98730_7;
struct C_b98730 {
    void f_b98730() noexcept;
    char _0[0x80];
    C_b98730_3* m80;
    char _88[0x400];
    C_b98730_2* m488;
};
struct C_b98730_1 {
    void sub_10d4410(void*, void*) noexcept;
    void sub_10d4ee0(void*, void*) noexcept;
};
struct C_b98730_2 {
    char _0[0x58];
    C_b98730_1* m58;
    char _60[0x8];
    C_b98730_5* m68;
};
struct C_b98730_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_b98730_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b98730_4 mb0;
    unsigned char me0;
};
struct C_b98730_5 {
    char _0[0x30];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_b98730_6 {
    void* m0;
    unsigned long m8;
};
struct C_b98730_7 {
    void* m0;
    unsigned long m8;
};
extern char data_16dc7b9;
extern char data_16e1908;
extern C_b98730_4 data_1cc6e10;
void C_b98730::f_b98730() noexcept {
    C_b98730_1* x0_1;
    C_b98730_1* x0_2;
    void* x10_1;
    void* x10_2;
    void* x11_1;
    void* x12_1;
    void* x13_1;
    C_b98730_2* x19_2;
    C_b98730_3* x20_1;
    C_b98730_2* x21_1;
    C_b98730_4* x8_2;
    void* x8_3;
    C_b98730_5* x9_2;
    C_b98730_6 fr10;
    C_b98730_7 fr0;
    x21_1 = m488;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    if (x21_1->m58) {
        x9_2 = x21_1->m68;
        x10_1 = x8_2->m0;
        x11_1 = x8_2->m8;
        x9_2->m30 = x10_1;
        x10_2 = x8_2->m10;
        x12_1 = x8_2->m18;
        x13_1 = x8_2->m20;
        x8_3 = x8_2->m28;
        x9_2->m48 = x12_1;
        x9_2->m38 = x11_1;
        x9_2->m40 = x10_2;
        x9_2->m58 = x8_3;
        x9_2->m50 = x13_1;
    }
    x19_2 = m488;
    fr0.m0 = &data_16e1908;
    fr0.m8 = 8;
    x0_1 = x19_2->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        x0_2 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_b98810 {
struct C_b98810_0;
struct C_b98810_1;
struct C_b98810_2;
struct C_b98810_3;
struct C_b98810_0 {
    void* m0;
    unsigned long m8;
};
struct C_b98810_1 {
    void* m0;
    unsigned long m8;
};
struct C_b98810_2 {
    char _0[0x58];
    void* m58;
};
struct C_b98810_3 {
    char _0[0x305];
    unsigned char m305;
    char _306[0x182];
    C_b98810_2* m488;
};
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
extern char data_16c0f14;
extern char data_16dc7b9;
void f_b98810(C_b98810_3* x0) {
    C_b98810_0 fr10;
    C_b98810_1 fr0;
    x0->m305 = 1;
    C_b98810_2* x19_1 = x0->m488;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    void* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        sub_10d4ee0(x0_1, &fr10, &fr0);
        void* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        sub_10d4410(x0_2, &fr10, &fr0);
    }
}
}

namespace at_b98890 {
struct C_b98890;
struct C_b98890_1;
struct C_b98890_2;
struct C_b98890_3;
struct C_b98890_4;
struct C_b98890 {
    void f_b98890();
    char _0[0x488];
    C_b98890_3* m488;
};
struct C_b98890_1 {
    void* m0;
    unsigned long m8;
};
struct C_b98890_2 {
    void* m0;
    unsigned long m8;
};
struct C_b98890_3 {
    char _0[0x58];
    C_b98890_4* m58;
};
struct C_b98890_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c0f14;
extern char data_16dc7b9;
void C_b98890::f_b98890() {
    C_b98890_1 fr10;
    C_b98890_2 fr0;
    C_b98890_3* x19_1 = m488;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    C_b98890_4* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b98890_4* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_b98e80 {
struct C_b98e80;
struct C_b98e80_1;
struct C_b98e80_3;
struct C_b98e80_2;
struct C_b98e80 {
    C_b98e80_1 f_b98e80();
    char _0[0x8];
    C_b98e80_2* m8;
};
struct C_b98e80_1 {
    C_b98e80_1() {}
    C_b98e80_1(const C_b98e80_1&);
    void* m0;
};
struct C_b98e80_3 {
    void sub_0b98ed0();
};
struct C_b98e80_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x2cc];
    C_b98e80_3 m310;
};
C_b98e80_1 C_b98e80::f_b98e80() {
    C_b98e80_1 result;
    C_b98e80_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m310.sub_0b98ed0();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_b98fc0 {
struct C_b98fc0;
struct C_b98fc0_1;
struct C_b98fc0_2;
struct C_b98fc0_3;
struct C_b98fc0_4;
struct C_b98fc0 {
    void f_b98fc0();
    char _0[0x450];
    void* m450;
    char _458[0x30];
    C_b98fc0_3* m488;
};
struct C_b98fc0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b98fc0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b98fc0_3 {
    char _0[0x58];
    C_b98fc0_4* m58;
};
struct C_b98fc0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16cece4;
extern char data_16dc7b9;
void C_b98fc0::f_b98fc0() {
    C_b98fc0_1 fr10;
    C_b98fc0_2 fr0;
    C_b98fc0_3* x20_1 = m488;
    fr0.m0 = &data_16cece4;
    fr0.m8 = 6;
    C_b98fc0_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b98fc0_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m450 = nullptr;
}
}

namespace at_b99040 {
struct C_b99040_3;
struct C_b99040;
struct C_b99040_1;
struct C_b99040_2;
struct C_b99040_4;
struct C_b99040_3 {
    void sub_0b98910(unsigned);
};
struct C_b99040 {
    void f_b99040();
    char _0[0x310];
    C_b99040_3 m310;
    char _311[0x143];
    short m454;
    short m456;
    C_b99040_4* m458;
    char _460[0x8];
    C_b99040_1* m468;
    char _470[0x8];
    void* m478;
    Owner* m480;
};
struct C_b99040_1 {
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
    virtual void v17(void*, float, float);
};
struct C_b99040_2 {
    void* m0;
    Owner* m8;
};
struct C_b99040_4 {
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
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
};
void C_b99040::f_b99040() {
    C_b99040_1* x0_2;
    Owner* x20_1;
    unsigned x8_1;
    Owner* x8_5;
    C_b99040_2 fr0;
    x8_1 = (unsigned)m454;
    if ((int)x8_1 >= (int)m456) {
        m458->v33();
        x0_2 = m468;
        fr0.m0 = m478;
        x8_5 = m480;
        fr0.m8 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_2->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        m310.sub_0b98910(2);
    } else {
        m454 = x8_1 + 1;
    }
}
}

namespace at_b99160 {
struct C_b99160 {
    void f_b99160();
    char _0[0x450];
    unsigned long m450;
};
void C_b99160::f_b99160() {
    m450 = 0xb400003bb60b61ul;
}
}

namespace at_b99180 {
struct C_b99180_1;
struct C_b99180;
struct C_b99180_1 {
    void sub_0b98910(unsigned);
};
struct C_b99180 {
    void f_b99180();
    char _0[0x310];
    C_b99180_1 m310;
    char _311[0x143];
    short m454;
    short m456;
};
void C_b99180::f_b99180() {
    unsigned x8_1 = (unsigned)m454;
    if ((int)x8_1 >= (int)m456) {
        m310.sub_0b98910(3);
        return;
    }
    m454 = x8_1 + 1;
}
}

namespace at_b998f0 {
struct C_b998f0_4;
struct C_b998f0;
struct C_b998f0_1;
struct C_b998f0_2;
struct C_b998f0_3;
struct C_b998f0_4 {
    void sub_0b98910(unsigned);
};
struct C_b998f0 {
    void f_b998f0(C_b998f0_3* x1);
    char _0[0x80];
    C_b998f0_2* m80;
    char _88[0x288];
    C_b998f0_4 m310;
    char _311[0xc];
    unsigned char m31d;
};
struct C_b998f0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_b998f0_2 {
    void sub_0fb68e0(void*);
};
struct C_b998f0_3 {
    void* m0;
    void* m8;
};
void C_b998f0::f_b998f0(C_b998f0_3* x1) {
    C_b998f0_1 fr0;
    fr0.m8 = x1->m8;
    fr0.m0 = x1->m0;
    void* x8_3 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    fr0.m18 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    fr0.m10 = x8_3;
    void* x9_6 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m20 = *(void**)&nn::util::Vector3f::ConstantOne;
    fr0.m28 = x9_6;
    C_b998f0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&fr0);
    }
    if (m31d != 1) {
        m310.sub_0b98910(1);
    }
}
}

namespace at_b9a260 {
struct C_b9a260_8;
struct C_b9a260;
struct C_b9a260_1;
struct C_b9a260_2;
struct C_b9a260_3;
struct C_b9a260_4;
struct C_b9a260_5;
struct C_b9a260_6;
struct C_b9a260_7;
struct C_b9a260_9;
struct C_b9a260_10;
struct C_b9a260_8 {
};
struct C_b9a260 {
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
    void sub_0cc4ac0();
    void sub_0cc5190(unsigned);
    void f_b9a260();
    char _8[0x1a8];
    C_b9a260_8 m1b0;
    char _1b1[0xf7];
    C_b9a260_6* m2a8;
    char _2b0[0x8];
    C_b9a260_4* m2b8;
    Owner* m2c0;
    char _2c8[0x28];
    unsigned m2f0;
    unsigned m2f4;
    unsigned m2f8;
    char _2fc[0xc];
    C_b9a260_3* m308;
    Owner* m310;
};
struct C_b9a260_1 {
    void sub_0e24ae0(void*, void*, void*);
    C_b9a260_3* m0;
    Owner* m8;
};
struct C_b9a260_2 {
    void* m0;
    unsigned long m8;
};
struct C_b9a260_3 {
    char _0[0x58];
    C_b9a260_7* m58;
};
struct C_b9a260_4 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_b9a260_9* v24(unsigned);
};
struct C_b9a260_5 {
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
    virtual Pair v23();
};
struct C_b9a260_6 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
struct C_b9a260_7 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_b9a260_9 {
    C_b9a260_10* m0;
};
struct C_b9a260_10 {
    char _0[0x18];
    C_b9a260_5* m18;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16cd120;
extern char data_16cedd5;
extern C_b9a260_3 data_16dc7b9;
void C_b9a260::f_b9a260() {
    C_b9a260_1 fr10;
    C_b9a260_2 fr0;
    void* x3_1 = &m1b0;
    fr0.m0 = &data_16cedd5;
    fr0.m8 = 17;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    C_b9a260_3* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_1 = m310;
    m308 = x8_4;
    m310 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0cc4ac0();
    C_b9a260_4* x21_1 = m2b8;
    Owner* x20_3 = m2c0;
    if (x20_3) {
        x20_3->__add_shared();
    }
    if (x21_1 && x21_1->v23() != 0) {
        C_b9a260_5* x0_12 = x21_1->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_12->v23(); }();
        C_b9a260_3* x0_13 = (C_b9a260_3*)pairA(pr1);
        fr10.m0 = x0_13;
        fr10.m8 = (Owner*)pairB(pr1);
        *(unsigned*)&fr10 = (unsigned)(unsigned long)x0_13 & 2147483647;
        x21_1->v19(0, &fr10);
        if (x21_1->v23() >= 2) {
            unsigned x22_2 = 1;
            do {
                C_b9a260_5* x0_19 = x21_1->v24(x22_2)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_19->v23(); }();
                C_b9a260_3* x0_20 = (C_b9a260_3*)pairA(pr3);
                fr10.m0 = x0_20;
                fr10.m8 = (Owner*)pairB(pr3);
                *(unsigned*)&fr10 = (unsigned)(unsigned long)x0_20 & 2147483647;
                x21_1->v19(x22_2, &fr10);
                x22_2 = x22_2 + 1;
            } while (x22_2 < x21_1->v23());
        }
    }
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_0cc5190(1);
    C_b9a260_6* x8_11 = m2a8;
    m2f0 = 0;
    m2f4 = x8_11->m24;
    C_b9a260_3* x20_4 = m308;
    m2f8 = x8_11->m28;
    fr0.m0 = &data_16cd120;
    fr0.m8 = 4;
    C_b9a260_7* x0_6 = x20_4->m58;
    if (x0_6) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = (Owner*)5;
        x0_6->sub_10d4ee0(&fr10, &fr0);
        C_b9a260_7* x0_7 = x20_4->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = (Owner*)5;
        x0_7->sub_10d4410(&fr10, &fr0);
    }
    put<21>(&fr10, this);
    Owner* x20_5 = fr10.m8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    v18();
}
}

namespace at_b9ed60 {
struct C_b9ed60;
struct C_b9ed60_1;
struct C_b9ed60 {
    void sub_0ba2a70(unsigned, unsigned);
    void f_b9ed60();
    char _0[0x250];
    C_b9ed60_1* m250;
    char _258[0x2f4];
    unsigned char m54c;
};
struct C_b9ed60_1 {
    unsigned sub_0023490(void*);
};
void C_b9ed60::f_b9ed60() {
    if (m54c - 1 < 2u || !(m250->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    sub_0ba2a70(0, 0);
}
}

namespace at_b9edc0 {
struct C_b9edc0_3;
struct C_b9edc0;
struct C_b9edc0_1;
struct C_b9edc0_2;
struct C_b9edc0_3 {
    void sub_002c060(unsigned);
};
struct C_b9edc0 {
    void sub_001de40() noexcept;
    void f_b9edc0() noexcept;
    char _0[0x260];
    C_b9edc0_3 m260;
    char _261[0x2ec];
    unsigned char m54d;
    char _54e[0x2];
    void* m550;
    C_b9edc0_2* m558;
    C_b9edc0_1* m560;
    Owner* m568;
    char _570[0x10];
    void* m580;
    Owner* m588;
    void* m590;
    Owner* m598;
    char _5a0[0x28];
    unsigned m5c8;
    char _5cc[0x1];
    unsigned char m5cd;
};
struct C_b9edc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned, unsigned);
};
struct C_b9edc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_b9edc0::f_b9edc0() noexcept {
    C_b9edc0_1* x0_7;
    C_b9edc0_2* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    unsigned x2_1;
    m260.sub_002c060(m54d);
    x20_1 = m558;
    m550 = nullptr;
    m558 = nullptr;
    if (x20_1 && !__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lb9eeb0;
    }
Lb9ee04:;
    if (m5cd != 0) {
        goto Lb9eed0;
    }
Lb9ee0c:;
    x20_2 = m568;
    m560 = nullptr;
    m568 = nullptr;
    if (x20_2) {
        goto n9;
    }
Lb9ee1c:;
    x20_3 = m588;
    m580 = nullptr;
    m588 = nullptr;
    if (x20_3) {
        goto Lb9eeec;
    }
Lb9ee44:;
    x20_4 = m598;
    m590 = nullptr;
    m598 = nullptr;
    if (x20_4) {
        goto Lb9ef08;
    }
Lb9ee6c:;
    sub_001de40();
    return;
n9:;
    x20_2->__release_shared();
    goto Lb9ee1c;
Lb9eeb0:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (m5cd == 0) {
        goto Lb9ee0c;
    }
Lb9eed0:;
    x0_7 = m560;
    x2_1 = m5c8;
    x0_7->v5(0, x2_1);
    goto Lb9ee0c;
Lb9eeec:;
    x20_3->__release_shared();
    goto Lb9ee44;
Lb9ef08:;
    x20_4->__release_shared();
    goto Lb9ee6c;
}
}

namespace at_b9f3a0 {
struct C_b9f3a0 {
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
    void f_b9f3a0();
    char _8[0x3b5];
    unsigned char m3bd;
    char _3be[0x216];
    unsigned char m5d4;
};
void C_b9f3a0::f_b9f3a0() {
    if (m3bd != 3) {
        v24();
        m5d4 = 1;
    }
}
}

namespace at_b9f3e0 {
struct C_b9f3e0 {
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
    void f_b9f3e0();
    char _8[0x5cc];
    unsigned char m5d4;
};
void C_b9f3e0::f_b9f3e0() {
    if (m5d4 != 0) {
        v25();
        m5d4 = 0;
    }
}
}

namespace at_b9f420 {
struct C_b9f420_1;
struct C_b9f420;
struct C_b9f420_1 {
    unsigned sub_002bf00();
    void sub_002c060(unsigned);
};
struct C_b9f420 {
    void f_b9f420();
    char _0[0x260];
    C_b9f420_1 m260;
    char _261[0x2ec];
    unsigned char m54d;
};
void C_b9f420::f_b9f420() {
    m54d = m260.sub_002bf00();
    m260.sub_002c060(2);
}
}

}
// family 0x0b910b0 _ZN3per9at_b910b08C_b910b08f_b910b0Ev
// family 0x0b91c60 _ZN3per9at_b91c608C_b91c608f_b91c60Ev
// family 0x0b92150 _ZN3per9at_b921508C_b921508f_b92150Ev
// family 0x0b92a40 _ZN3per9at_b92a408C_b92a408f_b92a40EPv
// family 0x0b94d00 _ZN3per9at_b94d008C_b94d008f_b94d00EPNS0_10C_b94d00_4EPNS0_10C_b94d00_5E
// family 0x0b969a0 _ZN3per9at_b969a08C_b969a08f_b969a0EPNS0_10C_b969a0_3E
// family 0x0b98720 _ZN3per9at_b987208C_b987208f_b98720Ev
// family 0x0b98730 _ZN3per9at_b987308C_b987308f_b98730Ev
// family 0x0b98810 _ZN3per9at_b988108f_b98810EPNS0_10C_b98810_3E
// family 0x0b98890 _ZN3per9at_b988908C_b988908f_b98890Ev
// family 0x0b98e80 _ZN3per9at_b98e808C_b98e808f_b98e80Ev
// family 0x0b98fc0 _ZN3per9at_b98fc08C_b98fc08f_b98fc0Ev
// family 0x0b99040 _ZN3per9at_b990408C_b990408f_b99040Ev
// family 0x0b99160 _ZN3per9at_b991608C_b991608f_b99160Ev
// family 0x0b99180 _ZN3per9at_b991808C_b991808f_b99180Ev
// family 0x0b998f0 _ZN3per9at_b998f08C_b998f08f_b998f0EPNS0_10C_b998f0_3E
// family 0x0b9a260 _ZN3per9at_b9a2608C_b9a2608f_b9a260Ev
// family 0x0b9ed60 _ZN3per9at_b9ed608C_b9ed608f_b9ed60Ev
// family 0x0b9edc0 _ZN3per9at_b9edc08C_b9edc08f_b9edc0Ev
// family 0x0b9f3a0 _ZN3per9at_b9f3a08C_b9f3a08f_b9f3a0Ev
// family 0x0b9f3e0 _ZN3per9at_b9f3e08C_b9f3e08f_b9f3e0Ev
// family 0x0b9f420 _ZN3per9at_b9f4208C_b9f4208f_b9f420Ev
