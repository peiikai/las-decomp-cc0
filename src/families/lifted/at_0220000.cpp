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
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Free(void*) noexcept; };
}}

namespace per {
namespace at_225730 {
struct C_225730_0;
struct C_225730_1;
struct C_225730_0 {
    void* m0;
    Owner* m8;
};
struct C_225730_1 {
    char _0[0x20];
    V4 m20;
};
void sub_020d340(void*);
void sub_0225800(void*, bool, V4);
LOCAL void f_225730(C_225730_0* x0, C_225730_1* x1, bool p2) {
    Owner* x19_1;
    void* x22_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        sub_0225800(x22_2, p2, x1->m20);
    }
    sub_020d340(x19_1);
}
}

namespace at_225800 {
struct C_225800_1;
struct C_225800;
struct C_225800_1 {
    void sub_0212780(unsigned);
};
struct C_225800 {
    void f_225800(bool p1, V4 q0);
    char _0[0xff0];
    C_225800_1 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
void C_225800::f_225800(bool p1, V4 q0) {
    if (vGet((p1 ? vNeg(q0) : q0), 1) <= 0.5f) {
        C_225800_1* x0_1 = &mff0;
        unsigned long x8_2 = mffd;
        if ((unsigned)x8_2 != 4) {
            if ((unsigned)x8_2 == 1) {
                x0_1->sub_0212780(2);
                return;
            }
            return;
        }
        x0_1->sub_0212780(5);
        return;
    }
}
}

namespace at_225b90 {
struct C_225b90;
struct C_225b90_1;
struct C_225b90_4;
struct C_225b90_2;
struct C_225b90_5;
struct C_225b90_3;
struct C_225b90 {
    void sub_0225ce0(void*);
    void f_225b90(void* x1, void* x2, C_225b90_2* x3);
};
struct C_225b90_1 {
    C_225b90_3* m0;
    char _8[0x140];
    void* m148;
};
struct C_225b90_4 {
};
struct C_225b90_2 {
    char _0[0x10];
    C_225b90_4 m10;
};
struct C_225b90_5 {
};
struct C_225b90_3 {
    char _0[0x100];
    C_225b90_5 m100;
};
void sub_0225c20(unsigned, void*, void*, void*);
extern C_225b90_3 data_1b6b4a8;
void C_225b90::f_225b90(void* x1, void* x2, C_225b90_2* x3) {
    C_225b90_1* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_225b90_1*)::operator new(496);
    cw.on = true;
    sub_0225c20((unsigned)(unsigned long)x0_2, x1, x2, &x3->m10);
    cw.on = false;
    x0_2->m0 = &data_1b6b4a8;
    x0_2->m148 = &data_1b6b4a8.m100;
    sub_0225ce0(x0_2);
}
}

namespace at_225c20 {
struct C_225c20;
struct C_225c20_1;
struct C_225c20_2;
struct C_225c20_3;
struct C_225c20_4;
struct C_225c20_5;
struct C_225c20_6;
struct C_225c20 {
    void sub_10b6dc0(void*, unsigned, unsigned);
    void f_225c20(void* x1, unsigned long x2, unsigned long x3);
    void* m0;
    char _8[0x140];
    void* m148;
    char _150[0x8];
    C_225c20_2* m158;
    char _160[0x74];
    unsigned m1d4;
    unsigned m1d8;
    unsigned short m1dc;
    char _1de[0x2];
    unsigned m1e0;
};
struct C_225c20_1 {
    C_225c20_4* m0;
    char _8[0xf8];
};
struct C_225c20_2 {
    char _0[0x38];
    C_225c20_5* m38;
};
struct C_225c20_3 {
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
    virtual void v26(void*, unsigned, unsigned);
};
struct C_225c20_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    char _8[0x8];
    void* m10;
};
struct C_225c20_5 {
    char _0[0x28];
    C_225c20_6* m28;
};
struct C_225c20_6 {
    char _0[0x18];
    C_225c20_3* m18;
};
extern char data_1b6b668;
void C_225c20::f_225c20(void* x1, unsigned long x2, unsigned long x3) {
    C_225c20_1 fr0;
    sub_10b6dc0(x1, (unsigned)x2, (unsigned)x3);
    m0 = &data_1b6b668;
    m148 = ((char*)&data_1b6b668 + 256);
    m1d4 = 0;
    m1d8 = 0;
    m1e0 = 524288;
    C_225c20_2* x8_6 = m158;
    m1dc = 0;
    C_225c20_3* x0_1 = x8_6->m38->m28->m18;
    [&]() INLINE noexcept { x0_1->v26(&fr0, 1, 0); }();
    C_225c20_4* x20_1 = fr0.m0;
    [&]() INLINE noexcept { x20_1->v7(); }();
    if (x20_1) {
        x20_1->m10 = &m1e0;
        [&]() INLINE noexcept { x20_1->v0(); }();
    }
}
}

namespace at_225e70 {
struct C_225e70;
struct C_225e70_1;
struct C_225e70_3;
struct C_225e70_2;
struct C_225e70 {
    void sub_00a9270();
    void f_225e70();
    C_225e70_2* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    C_225e70_1* m158;
    char _160[0x8];
    Owner* m168;
};
struct C_225e70_1 {
    virtual void v0();
};
struct C_225e70_3 {
};
struct C_225e70_2 {
    char _0[0x100];
    C_225e70_3 m100;
};
extern C_225e70_2 data_1c50038;
extern nn::mem::StandardAllocator data_1ccf668;
void C_225e70::f_225e70() {
    m0 = &data_1c50038;
    m148 = &data_1c50038.m100;
    Owner* x0_1 = m168;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_225e70_1* x20_1 = m158;
    m158 = nullptr;
    if (x20_1) {
        x20_1->v0();
        data_1ccf668.Free(x20_1);
    }
    void* x1_2 = m150;
    m150 = nullptr;
    if (x1_2) {
        data_1ccf668.Free(x1_2);
    }
    sub_00a9270();
}
}

namespace at_225f00 {
struct C_225f00;
struct C_225f00_1;
struct C_225f00_3;
struct C_225f00_2;
struct C_225f00 {
    void sub_00a9270();
    void f_225f00();
    C_225f00_2* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    C_225f00_1* m158;
    char _160[0x8];
    Owner* m168;
};
struct C_225f00_1 {
    virtual void v0();
};
struct C_225f00_3 {
};
struct C_225f00_2 {
    char _0[0x100];
    C_225f00_3 m100;
};
extern C_225f00_2 data_1c50038;
extern nn::mem::StandardAllocator data_1ccf668;
void C_225f00::f_225f00() {
    m0 = &data_1c50038;
    m148 = &data_1c50038.m100;
    Owner* x0_1 = m168;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_225f00_1* x20_1 = m158;
    m158 = nullptr;
    if (x20_1) {
        x20_1->v0();
        data_1ccf668.Free(x20_1);
    }
    void* x1_2 = m150;
    m150 = nullptr;
    if (x1_2) {
        data_1ccf668.Free(x1_2);
    }
    sub_00a9270();
    ::operator delete(this);
}
}

namespace at_226090 {
struct C_226090;
struct C_226090_1;
struct C_226090 {
    void f_226090(C_226090_1* x1);
    char _0[0x1a0];
    void* m1a0;
    void* m1a8;
};
struct C_226090_1 {
    void* m0;
    void* m8;
};
void C_226090::f_226090(C_226090_1* x1) {
    m1a8 = x1->m8;
    m1a0 = x1->m0;
}
}

namespace at_2260b0 {
struct C_2260b0;
struct C_2260b0_1;
struct C_2260b0_2;
struct C_2260b0 {
    void f_2260b0();
    void* m0;
    void* m8;
    C_2260b0_2* m10;
    char _18[0x8];
    Owner* m20;
};
struct C_2260b0_1 {
    void sub_00a9270();
    void* m0;
};
struct C_2260b0_2 {
    virtual void v0();
};
extern char data_1c50038;
extern nn::mem::StandardAllocator data_1ccf668;
void C_2260b0::f_2260b0() {
    C_2260b0_1* x19_1 = (C_2260b0_1*)((char*)this - 328);
    x19_1->m0 = &data_1c50038;
    m0 = ((char*)&data_1c50038 + 256);
    Owner* x0_1 = m20;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_2260b0_2* x21_1 = m10;
    m10 = nullptr;
    if (x21_1) {
        x21_1->v0();
        data_1ccf668.Free(x21_1);
    }
    void* x1_2 = m8;
    m8 = nullptr;
    if (x1_2) {
        data_1ccf668.Free(x1_2);
    }
    x19_1->sub_00a9270();
}
}

namespace at_226140 {
struct C_226140;
struct C_226140_1;
struct C_226140_2;
struct C_226140 {
    void f_226140();
    void* m0;
    void* m8;
    C_226140_2* m10;
    char _18[0x8];
    Owner* m20;
};
struct C_226140_1 {
    void sub_00a9270();
    void* m0;
};
struct C_226140_2 {
    virtual void v0();
};
extern char data_1c50038;
extern nn::mem::StandardAllocator data_1ccf668;
void C_226140::f_226140() {
    C_226140_1* x19_1 = (C_226140_1*)((char*)this - 328);
    x19_1->m0 = &data_1c50038;
    m0 = ((char*)&data_1c50038 + 256);
    Owner* x0_1 = m20;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_226140_2* x21_1 = m10;
    m10 = nullptr;
    if (x21_1) {
        x21_1->v0();
        data_1ccf668.Free(x21_1);
    }
    void* x1_2 = m8;
    m8 = nullptr;
    if (x1_2) {
        data_1ccf668.Free(x1_2);
    }
    x19_1->sub_00a9270();
    ::operator delete(x19_1);
}
}

namespace at_22b480 {
struct C_22b480;
struct C_22b480_1;
struct C_22b480_2;
struct C_22b480 {
    void sub_022ba60(unsigned, unsigned, V4);
    void sub_022bc70(unsigned, unsigned, void*);
    void f_22b480(C_22b480_1* x1, unsigned long x2, C_22b480_2* x3);
    char _0[0x13c0];
    unsigned long m13c0;
};
struct C_22b480_1 {
    unsigned char m0;
};
struct C_22b480_2 {
    char _0[0x50];
    V4 m50;
    V4 m60;
};
void C_22b480::f_22b480(C_22b480_1* x1, unsigned long x2, C_22b480_2* x3) {
    if (x1->m0 != 1) {
        sub_022bc70((unsigned)(unsigned long)x1, (unsigned)x2, x3);
        return;
    }
    if ((int)*(short*)((char*)this + 5060) >= (int)*(short*)((char*)this + 5062)) {
        sub_022ba60(1, 1, vSub(x3->m60, x3->m50));
        m13c0 = 0x1400003d4ccccdul;
    }
}
}

namespace at_22cdf0 {
struct C_22cdf0;
struct C_22cdf0_1;
struct C_22cdf0_2;
struct C_22cdf0_3;
struct C_22cdf0_4;
struct C_22cdf0_5;
struct C_22cdf0_6;
struct C_22cdf0 {
    void f_22cdf0();
    char _0[0x1308];
    C_22cdf0_1* m1308;
    char _1310[0x48];
    C_22cdf0_3* m1358;
    char _1360[0x38];
    void* m1398;
    Owner* m13a0;
};
struct C_22cdf0_1 {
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
struct C_22cdf0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_22cdf0_3 {
    char _0[0x58];
    C_22cdf0_2* m58;
};
struct C_22cdf0_4 {
    void* m0;
    unsigned long m8;
};
struct C_22cdf0_5 {
    void* m0;
    Owner* m8;
};
struct C_22cdf0_6 {
    void* m0;
    unsigned long m8;
};
extern char data_16b9a3d;
extern char data_16dc7b9;
void C_22cdf0::f_22cdf0() {
    C_22cdf0_1* x0_1;
    C_22cdf0_2* x0_2;
    C_22cdf0_2* x0_3;
    C_22cdf0_3* x19_2;
    Owner* x20_1;
    Owner* x8_2;
    C_22cdf0_4 fr20;
    C_22cdf0_5 fr10;
    C_22cdf0_6 fr0;
    x0_1 = m1308;
    fr10.m0 = m1398;
    x8_2 = m13a0;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_2 = m1358;
    fr0.m0 = &data_16b9a3d;
    fr0.m8 = 8;
    x0_2 = x19_2->m58;
    if (x0_2) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_2->sub_10d4ee0(&fr20, &fr0);
        x0_3 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4410(&fr20, &fr0);
    }
}
}

namespace at_22e940 {
struct C_22e940;
struct C_22e940_1;
struct C_22e940_2;
struct C_22e940_3;
struct C_22e940 {
    void f_22e940(C_22e940_1* x1, C_22e940_2* x2);
    char _0[0x8];
    C_22e940_3* m8;
};
struct C_22e940_1 {
    char _0[0x20];
    V4 m20;
};
struct C_22e940_2 {
    unsigned char m0;
};
struct C_22e940_3 {
    void sub_022ba60(unsigned, unsigned, V4);
};
void C_22e940::f_22e940(C_22e940_1* x1, C_22e940_2* x2) {
    m8->sub_022ba60(x2->m0 != 0, 0, x1->m20);
}
}

}
// family 0x0225730 _ZN3per9at_2257308f_225730EPNS0_10C_225730_0EPNS0_10C_225730_1Eb
// family 0x0225800 _ZN3per9at_2258008C_2258008f_225800EbDv4_f
// family 0x0225b90 _ZN3per9at_225b908C_225b908f_225b90EPvS2_PNS0_10C_225b90_2E
// family 0x0225c20 _ZN3per9at_225c208C_225c208f_225c20EPvmm
// family 0x0225e70 _ZN3per9at_225e708C_225e708f_225e70Ev
// family 0x0225f00 _ZN3per9at_225f008C_225f008f_225f00Ev
// family 0x0226090 _ZN3per9at_2260908C_2260908f_226090EPNS0_10C_226090_1E
// family 0x02260b0 _ZN3per9at_2260b08C_2260b08f_2260b0Ev
// family 0x0226140 _ZN3per9at_2261408C_2261408f_226140Ev
// family 0x022b480 _ZN3per9at_22b4808C_22b4808f_22b480EPNS0_10C_22b480_1EmPNS0_10C_22b480_2E
// family 0x022cdf0 _ZN3per9at_22cdf08C_22cdf08f_22cdf0Ev
// family 0x022e940 _ZN3per9at_22e9408C_22e9408f_22e940EPNS0_10C_22e940_1EPNS0_10C_22e940_2E
