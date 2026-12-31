// build: lto ../actor/angles.cpp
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
#include "actor/angle_calls.h"

namespace per {
namespace at_b28720 {
struct C_b28720;
struct C_b28720_1;
struct C_b28720_2;
struct C_b28720 {
    void sub_0b2ccc0();
    void f_b28720();
    char _0[0x2b8];
    C_b28720_2* m2b8;
    char _2c0[0x2f4];
    float m5b4;
    unsigned m5b8;
    char _5bc[0x14];
    unsigned m5d0;
};
struct C_b28720_1 {
    V4 m0;
};
struct C_b28720_2 {
    void sub_0fb73c0(void*);
};
__attribute__((used)) void C_b28720::f_b28720() {
    C_b28720_1 fr0;
    m5b4 = 0.016666668f;
    m5b8 = 3932160;
    sub_0b2ccc0();
    m5d0 = 0;
    C_b28720_2* x0_1 = m2b8;
    fr0.m0 = vFromAngles(0.0f, 0.0f, 0.0f);
    x0_1->sub_0fb73c0(&fr0);
}
}

namespace at_b4e830 {
struct C_b4e830;
struct C_b4e830_1;
struct C_b4e830_2;
struct C_b4e830_3;
struct C_b4e830_4;
struct C_b4e830 {
    void sub_0fac040();
    ELSEWHERE void b_b4e830();
    void f_b4e830();
    char _0[0x488];
    C_b4e830_3* m488;
};
struct C_b4e830_1 {
    void* m0;
    unsigned long m8;
};
struct C_b4e830_2 {
    void* m0;
    unsigned long m8;
};
struct C_b4e830_3 {
    char _0[0x58];
    C_b4e830_4* m58;
};
struct C_b4e830_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_b4e830::b_b4e830() {
    C_b4e830_1 fr10;
    C_b4e830_2 fr0;
    C_b4e830_3* x20_1 = m488;
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    C_b4e830_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b4e830_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
__attribute__((used)) void C_b4e830::f_b4e830() {
    b_b4e830();
    sub_0fac040();
}
}

namespace at_b64760 {
struct C_b64760;
struct C_b64760_1;
struct C_b64760_2;
struct C_b64760_3;
struct C_b64760 {
    void sub_0b57c80() noexcept;
    void sub_0b682c0() noexcept;
    void f_b64760() noexcept;
    char _0[0x80];
    C_b64760_3* m80;
    char _88[0x9f8];
    void* ma80;
    void* ma88;
    char _a90[0x5c];
    unsigned maec;
};
struct C_b64760_1 {
    char _0[0x10];
    void* m10;
    void* m18;
};
struct C_b64760_2 {
    V4 m0;
};
struct C_b64760_3 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*) noexcept;
    char _0[0xb0];
    C_b64760_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
extern C_b64760_1 data_1cc6e10;
__attribute__((used)) void C_b64760::f_b64760() noexcept {
    C_b64760_1* x8_2;
    C_b64760_2 fr0;
    sub_0b57c80();
    C_b64760_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    ma88 = x8_2->m18;
    void* x8_3 = x8_2->m10;
    maec = 0;
    ma80 = x8_3;
    sub_0b682c0();
    fr0.m0 = vFromAngles(0.0f, 0.0f, 0.0f);
    C_b64760_3* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb73c0(&fr0);
    }
}
}

namespace at_b66bf0 {
struct C_b66bf0;
struct C_b66bf0_1;
struct C_b66bf0_2;
struct C_b66bf0 {
    unsigned sub_0b67690(unsigned, float);
    void f_b66bf0();
    char _0[0x80];
    C_b66bf0_2* m80;
    char _88[0x868];
    unsigned m8f0;
    char _8f4[0x19c];
    unsigned ma90;
    char _a94[0x4c];
    unsigned mae0;
    unsigned mae4;
    unsigned mae8;
};
struct C_b66bf0_1 {
    V4 m0;
};
struct C_b66bf0_2 {
    void sub_0fb73c0(void*);
};
__attribute__((used)) void C_b66bf0::f_b66bf0() {
    unsigned x8_4;
    C_b66bf0_1 fr0;
    if (sub_0b67690(0, 1.7999999523162842f) >> 0 & 1) {
        m8f0 = 13;
    }
    if (ma90 != 0) {
        x8_4 = 0;
        mae8 = 0;
    } else {
        x8_4 = mae8;
    }
    unsigned x9_1 = mae0;
    unsigned x8_8 = (unsigned)(int)((float)(int)(x8_4 - x9_1) * 0.15000000596046448f) + mae4;
    unsigned x8_9 = x9_1 + x8_8;
    mae0 = x8_9;
    mae4 = (unsigned)(int)((float)(int)x8_8 * 0.30000001192092896f);
    fr0.m0 = vFromAngles(0.0f, 0.0f, (float)x8_9 * 1.462918119976564e-09f);
    C_b66bf0_2* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb73c0(&fr0);
    }
}
}

namespace at_b66fe0 {
struct C_b66fe0;
struct C_b66fe0_1;
struct C_b66fe0_2;
struct C_b66fe0 {
    void sub_0b5ab20();
    void f_b66fe0();
    char _0[0x80];
    C_b66fe0_2* m80;
    char _88[0xa58];
    unsigned mae0;
    unsigned mae4;
};
struct C_b66fe0_1 {
    V4 m0;
};
struct C_b66fe0_2 {
    void sub_0fb73c0(void*);
};
__attribute__((used)) void C_b66fe0::f_b66fe0() {
    C_b66fe0_1 fr0;
    sub_0b5ab20();
    unsigned x8_1 = mae0;
    unsigned x9_4 = (unsigned)(int)((float)(int)-x8_1 * 0.15000000596046448f) + mae4;
    unsigned x8_2 = x8_1 + x9_4;
    mae0 = x8_2;
    mae4 = (unsigned)(int)((float)(int)x9_4 * 0.30000001192092896f);
    fr0.m0 = vFromAngles(0.0f, 0.0f, (float)x8_2 * 1.462918119976564e-09f);
    C_b66fe0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb73c0(&fr0);
    }
}
}

namespace at_b6eec0 {
struct C_b6eec0_3;
struct C_b6eec0;
struct C_b6eec0_1;
struct C_b6eec0_2;
struct C_b6eec0_3 {
    void sub_0b6f230(unsigned);
    void sub_0b6f270();
};
struct C_b6eec0 {
    void f_b6eec0();
    char _0[0x80];
    C_b6eec0_2* m80;
    char _88[0x288];
    C_b6eec0_3 m310;
    char _311[0xc];
    unsigned char m31d;
    char _31e[0x132];
    unsigned m450;
    char _454[0x2c];
    unsigned m480;
};
struct C_b6eec0_1 {
    V4 m0;
};
struct C_b6eec0_2 {
    void sub_0fb73c0(void*);
};
__attribute__((used)) void C_b6eec0::f_b6eec0() {
    C_b6eec0_1 fr0;
    unsigned x1_1 = m450;
    if ((int)x1_1 <= 3) {
        if (m31d != (unsigned char)x1_1) {
            m310.sub_0b6f230(x1_1);
        }
        m450 = 4;
    }
    m310.sub_0b6f270();
    unsigned x8_3 = m480;
    unsigned x8_4 = ((int)x8_3 < 119304648 ? x8_3 : 119304648);
    fr0.m0 = vFromAngles(0.0f, 0.0f, (float)((int)x8_4 > -119304648 ? x8_4 : 0xf8e38e38) * 1.462918119976564e-09f);
    C_b6eec0_2* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb73c0(&fr0);
    }
}
}

namespace at_b8ece0 {
struct C_b8ece0;
struct C_b8ece0_1;
struct C_b8ece0_2;
struct C_b8ece0_3;
struct C_b8ece0_4;
struct C_b8ece0_5;
struct C_b8ece0_6;
struct C_b8ece0 {
    void sub_0fac040();
    ELSEWHERE void b_b8ece0();
    void f_b8ece0();
    char _0[0x414];
    unsigned char m414;
    char _415[0x2b];
    C_b8ece0_4* m440;
    char _448[0x8];
    C_b8ece0_3* m450;
    char _458[0x8];
    C_b8ece0_5* m460;
};
struct C_b8ece0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b8ece0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b8ece0_3 {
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
};
struct C_b8ece0_4 {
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
};
struct C_b8ece0_5 {
    void sub_0e3e310();
    char _0[0x58];
    C_b8ece0_6* m58;
};
struct C_b8ece0_6 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_b8ece0::b_b8ece0() {
    C_b8ece0_1 fr10;
    C_b8ece0_2 fr0;
    C_b8ece0_3* x0_1 = m450;
    x0_1->v21(0);
    C_b8ece0_4* x0_2 = m440;
    x0_2->v21(0);
    unsigned x8_5 = m414;
    if (x8_5 != 1) {
        if (x8_5 == 0) {
            C_b8ece0_5* x20_1 = m460;
            fr0.m0 = &data_16dc7a6;
            fr0.m8 = 8;
            C_b8ece0_6* x0_3 = x20_1->m58;
            if (x0_3) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4ee0(&fr10, &fr0);
                C_b8ece0_6* x0_4 = x20_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_4->sub_10d4410(&fr10, &fr0);
            }
        }
    } else {
        m460->sub_0e3e310();
    }
}
__attribute__((used)) void C_b8ece0::f_b8ece0() {
    b_b8ece0();
    sub_0fac040();
}
}

}
// family 0x0b28720 _ZN3per9at_b287208C_b287208f_b28720Ev
// family 0x0b4e830 _ZN3per9at_b4e8308C_b4e8308f_b4e830Ev
// family 0x0b64760 _ZN3per9at_b647608C_b647608f_b64760Ev
// family 0x0b66bf0 _ZN3per9at_b66bf08C_b66bf08f_b66bf0Ev
// family 0x0b66fe0 _ZN3per9at_b66fe08C_b66fe08f_b66fe0Ev
// family 0x0b6eec0 _ZN3per9at_b6eec08C_b6eec08f_b6eec0Ev
// family 0x0b8ece0 _ZN3per9at_b8ece08C_b8ece08f_b8ece0Ev
