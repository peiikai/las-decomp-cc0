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
struct IMPORT ios_base { void init(void*); };
}}

namespace per {
namespace at_20070 {
struct C_20070_2;
struct C_20070_0;
struct C_20070_1;
struct C_20070_3;
struct C_20070_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_20070_0 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_20070_2 m280;
};
struct C_20070_1 {
    C_20070_3* m0;
};
struct C_20070_3 {
    char _0[0x148];
    C_20070_0* m148;
};
unsigned long f_20070(void* x0, C_20070_1* x1) {
    C_20070_0* x8_2 = x1->m0->m148;
    if (x8_2) {
        unsigned x9_1 = x8_2->m26d;
        x8_2->m26d = 1;
        if (x9_1 == 0) {
            itself(x8_2->m280).v6(0);
        }
    }
    return 1;
}
}

namespace at_216a0 {
struct C_216a0_0 {
    void sub_00216c0();
};
unsigned long f_216a0(void* x0, C_216a0_0* x1) {
    x1->sub_00216c0();
    return 1;
}
}

namespace at_22580 {
struct C_22580_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void f_22580(C_22580_0* x0) {
    if (!x0 || __atomic_fetch_sub((unsigned long*)((char*)x0 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x0->v2();
    ((Owner*)x0)->__release_weak();
}
}

namespace at_22d20 {
struct C_22d20;
struct C_22d20_1;
struct C_22d20 {
    void f_22d20();
    char _0[0x8];
    C_22d20_1* m8;
};
struct C_22d20_1 {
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
    char _8[0x3b];
    unsigned char m43;
};
void C_22d20::f_22d20() {
    C_22d20_1* x0_1 = m8;
    if (!(x0_1->m43 >> 6 & 1)) {
        x0_1->v23();
        return;
    }
}
}

namespace at_22dd0 {
struct C_22dd0;
struct C_22dd0_1;
struct C_22dd0 {
    void f_22dd0();
    char _0[0x8];
    C_22dd0_1* m8;
};
struct C_22dd0_1 {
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
    char _8[0x3b];
    unsigned char m43;
};
void C_22dd0::f_22dd0() {
    C_22dd0_1* x0_1 = m8;
    if (!(x0_1->m43 >> 6 & 1)) {
        x0_1->v22();
        return;
    }
}
}

namespace at_23f60 {
struct C_23f60 {
    void f_23f60();
    char _0[0x18];
    void* m18;
};
void C_23f60::f_23f60() {
    void* x0_1 = m18;
    if (x0_1) {
        delete[] (char*)x0_1;
        return;
    }
}
}

namespace at_23f80 {
struct C_23f80;
struct C_23f80_1;
struct C_23f80 {
    void f_23f80(unsigned long x1, unsigned long x2);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    unsigned long m28;
    unsigned long m30;
    C_23f80_1* m38;
    unsigned long m40;
    unsigned long m48;
    C_23f80_1* m50;
    unsigned char m58;
    char _59[0x7];
    void* m60;
    char _68[0x80];
    void* me8;
    unsigned mf0;
};
struct C_23f80_1 {
    unsigned char m0;
};
void lib__ZNSt3__114basic_iostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__114basic_iostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1b514a8;
extern char data_1b51508;
extern char data_1b51608;
extern char data_1b516a0;
void C_23f80::f_23f80(unsigned long x1, unsigned long x2) {
    C_23f80_1* x8_9;
    m60 = ((char*)&data_1b51608 + 40);
    m0 = &data_1b51608;
    m8 = nullptr;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 96)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 96)).init(nullptr);
    cw.on = false;
    m0 = &data_1b51508;
    me8 = nullptr;
    mf0 = 0xffffffff;
    m60 = ((char*)&data_1b51508 + 80);
    m10 = ((char*)&data_1b51508 + 40);
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__114basic_iostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b514a8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 96)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(&m18);
    c6.on = false;
    }
    m18 = &data_1b516a0;
    m58 = 1;
    x8_9 = (C_23f80_1*)(x1 + x2 + 0xfffffffffffffffful);
    x8_9->m0 = 0;
    m38 = x8_9;
    m40 = x1;
    m48 = x1;
    m50 = x8_9;
    m28 = x1;
    m30 = x1;
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m18);
        lib__ZNSt3__114basic_iostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b514a8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 96)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)this + 96)).init(&m18);
    c7.on = false;
    }
    me8 = nullptr;
    mf0 = 0xffffffff;
}
}

namespace at_24180 {
void sub_0024090(void*);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_24180(void* x0) {
    sub_0024090(((char*)x0 - 16));
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(((char*)x0 + 80));
}
}

namespace at_241b0 {
struct C_241b0_0 {
    void sub_0024090();
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
void f_241b0(void* x0) {
    C_241b0_0* x20_1 = (C_241b0_0*)((char*)x0 - 16);
    x20_1->sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(((char*)x0 + 80));
    ::operator delete(x20_1);
}
}

namespace at_241f0 {
struct C_241f0_0 {
    void* m0;
};
void sub_0024090(unsigned long);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(unsigned long) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_241f0(C_241f0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0024090(x19_1);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_1 + 96);
}
}

namespace at_24220 {
struct C_24220_0 {
    void* m0;
};
void sub_0024090(unsigned long);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(unsigned long) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_24220(C_24220_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0024090(x19_1);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_1 + 96);
    ::operator delete((void*)x19_1);
}
}

namespace at_25d30 {
struct C_25d30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, unsigned, void*);
    void f_25d30(void* x1, void* x2, void* x3);
};
void C_25d30::f_25d30(void* x1, void* x2, void* x3) {
    v4(x2, 0, x3);
}
}

namespace at_25d50 {
struct C_25d50;
struct C_25d50_1;
struct C_25d50 {
    unsigned f_25d50();
    char _0[0x30];
    C_25d50_1* m30;
    char _38[0x8];
    unsigned char m40;
};
struct C_25d50_1 {
    unsigned char m0;
};
unsigned C_25d50::f_25d50() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    return 0;
}
}

namespace at_25d70 {
struct C_25d70_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_25d70(C_25d70_0* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    x0->v6();
    return 0xffffffff;
}
}

namespace at_25db0 {
struct C_25db0;
struct C_25db0_1;
struct C_25db0_2;
struct C_25db0_3;
struct C_25db0_4;
struct C_25db0 {
    float sub_0025e40(void*, void*, unsigned);
    void f_25db0(C_25db0_2* x1, unsigned p2);
    C_25db0_1* m0;
};
struct C_25db0_1 {
    char _0[0x20];
    C_25db0_3* m20;
    float m28;
    char _2c[0x4];
    unsigned m30;
};
struct C_25db0_2 {
    char _0[0x18];
    unsigned m18;
    unsigned m1c;
    C_25db0_4* m20;
};
struct C_25db0_3 {
    char _0[0x2c];
    unsigned short m2c;
};
struct C_25db0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* v7(unsigned);
};
void C_25db0::f_25db0(C_25db0_2* x1, unsigned p2) {
    sub_0025e40(&x1->m20, x1->m20->v7(x1->m18), p2);
    unsigned x8_3 = x1->m1c;
    if (x8_3 != 0) {
        C_25db0_1* x9_1 = m0;
        x9_1->m30 = (unsigned)(int)((float)x9_1->m20->m2c / (float)x8_3 * (float)bits<unsigned>(x9_1->m28) + 0.5f);
    }
}
}

namespace at_286e0 {
struct C_286e0;
struct C_286e0_1;
struct C_286e0_2;
struct C_286e0 {
    void f_286e0(C_286e0_2* x1);
    char _0[0x10];
    void* m10;
    C_286e0_1* m18;
};
struct C_286e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_286e0_2 {
    void* m0;
    C_286e0_1* m8;
};
void C_286e0::f_286e0(C_286e0_2* x1) {
    void* x9_1 = x1->m0;
    C_286e0_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_286e0_1* x19_1 = m18;
    m10 = x9_1;
    m18 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_2a560 {
struct C_2a560;
struct C_2a560_1;
struct C_2a560_2;
struct C_2a560_3;
struct C_2a560 {
    unsigned long f_2a560(C_2a560_2* x1) noexcept;
    char _0[0x8];
    unsigned char m8;
};
struct C_2a560_1 {
    C_2a560_3* m0;
    char _8[0x38];
    unsigned m40;
};
struct C_2a560_2 {
    C_2a560_1* m0;
};
struct C_2a560_3 {
    char _0[0x50];
    void* m50;
};
unsigned long C_2a560::f_2a560(C_2a560_2* x1) noexcept {
    unsigned x8_1 = m8;
    C_2a560_1* x0_1 = x1->m0;
    bool x9_1 = isActive((const void*)x0_1);
    x0_1->m40 = (x8_1 == 0 ? x0_1->m40 & 0xfffffffe : x0_1->m40 | 1);
    if (x9_1 != isActive((const void*)x0_1)) {
        ((void (*)(unsigned, unsigned long))x0_1->m0->m50)((unsigned)(unsigned long)x0_1, (unsigned long)x1);
    }
    return 1;
}
}

namespace at_2b3c0 {
struct C_2b3c0_0;
struct C_2b3c0_1;
struct C_2b3c0_2;
struct C_2b3c0_3;
struct C_2b3c0_0 {
    char _0[0x230];
    C_2b3c0_1* m230;
};
struct C_2b3c0_1 {
    char _0[0xb9];
    unsigned char mb9;
};
struct C_2b3c0_2 {
    void sub_001b730(void*) noexcept;
    C_2b3c0_0* m0;
    Owner* m8;
};
struct C_2b3c0_3 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_2b3c0() {
    unsigned x19_2;
    Owner* x20_2;
    C_2b3c0_0* x8_1;
    C_2b3c0_1* x8_2;
    C_2b3c0_2 fr0;
    fr0.sub_001b730(((C_2b3c0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_1 = fr0.m0;
    if (!x8_1) {
        goto L2b438;
    }
n2:;
    x8_2 = x8_1->m230;
    if (!x8_2) {
        goto L2b438;
    }
n3:;
    x19_2 = x8_2->mb9 == 1;
    goto tail1;
L2b424:;
    return x19_2;
L2b438:;
    x19_2 = 0;
tail1:;
    x20_2 = fr0.m8;
    if (!x20_2) {
        goto L2b424;
    }
L2b448:;
    x20_2->__release_shared();
    goto L2b424;
}
}

namespace at_2b4c0 {
struct C_2b4c0_0;
struct C_2b4c0_1;
struct C_2b4c0_2;
struct C_2b4c0_3;
struct C_2b4c0_4;
struct C_2b4c0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual C_2b4c0_1* v5(void*);
};
struct C_2b4c0_1 {
    char _0[0xb9];
    unsigned char mb9;
};
struct C_2b4c0_2 {
    char _0[0x208];
    C_2b4c0_0* m208;
};
struct C_2b4c0_3 {
    void sub_001b730(void*) noexcept;
    C_2b4c0_2* m0;
    Owner* m8;
};
struct C_2b4c0_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_2b4c0(void* x0) {
    C_2b4c0_0* x0_2;
    C_2b4c0_1* x0_3;
    unsigned x19_2;
    Owner* x20_2;
    C_2b4c0_2* x8_2;
    C_2b4c0_3 fr10;
    fr10.sub_001b730(((C_2b4c0_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (!x8_2) {
        goto L2b528;
    }
n2:;
    x0_2 = x8_2->m208;
    if (!x0_2) {
        goto L2b528;
    }
n3:;
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3 = x0_2->v5(x0);
    c11.on = false;
    }
    if (!x0_3) {
        goto L2b528;
    }
n4:;
    x19_2 = x0_3->mb9 == 1;
    goto tail1;
L2b528:;
    x19_2 = 0;
tail1:;
    x20_2 = fr10.m8;
    if (x20_2) {
        goto L2b560;
    }
L2b54c:;
    return x19_2;
L2b560:;
    x20_2->__release_shared();
    goto L2b54c;
}
}

namespace at_2b8e0 {
struct C_2b8e0_0;
struct C_2b8e0_1;
struct C_2b8e0_2;
struct C_2b8e0_3;
struct C_2b8e0_4;
struct C_2b8e0_5;
struct C_2b8e0_0 {
    bool sub_0fb1fc0(void*);
    bool sub_0fb3360(void*);
};
struct C_2b8e0_1 {
    char _0[0x1a8];
    C_2b8e0_5* m1a8;
    char _1b0[0x8];
    C_2b8e0_0* m1b8;
    Owner* m1c0;
};
struct C_2b8e0_2 {
    char _0[0xb4];
    unsigned mb4;
};
struct C_2b8e0_3 {
    C_2b8e0_2* m0;
    Owner* m8;
};
struct C_2b8e0_4 {
    C_2b8e0_2* m0;
    Owner* m8;
};
struct C_2b8e0_5 {
    char _0[0x60];
    unsigned m60;
};
unsigned f_2b8e0(C_2b8e0_1* x0, C_2b8e0_4* x1) {
    C_2b8e0_0* x0_1;
    C_2b8e0_0* x0_3;
    bool x0_4;
    C_2b8e0_1* x20_1;
    Owner* x20_2;
    Owner* x21_1;
    bool x22_1;
    Owner* x22_2;
    Owner* x23_1;
    unsigned x24_1;
    Owner* x8_10;
    C_2b8e0_2* x8_2;
    unsigned x9_1;
    C_2b8e0_3 fr0;
    if (x0) {
        x24_1 = x0->m1a8->m60;
        x8_2 = x1->m0;
        x9_1 = x8_2->mb4;
        x20_1 = x0;
        if (x9_1 == x24_1) {
L2b920:;
            x0 = nullptr;
        } else {
            if (x9_1 == 0xffffffff) {
                x0_1 = x20_1->m1b8;
                x21_1 = x20_1->m1c0;
                if (x21_1) {
                    x21_1->__add_shared();
                    x8_2 = x1->m0;
                }
                x23_1 = x1->m8;
                fr0.m0 = x8_2;
                fr0.m8 = x23_1;
                if (x23_1) {
                    x23_1->__add_shared();
                    x22_1 = x0_1->sub_0fb1fc0(&fr0);
                    x23_1->__release_shared();
                } else {
                    x22_1 = x0_1->sub_0fb1fc0(&fr0);
                }
                if (x21_1) {
                    x21_1->__release_shared();
                }
                if (!x22_1) {
L2b9c8:;
                    x0_3 = x20_1->m1b8;
                    x20_2 = x20_1->m1c0;
                    if (x20_2) {
                        x20_2->__add_shared();
                    }
                    fr0.m0 = x1->m0;
                    x8_10 = x1->m8;
                    fr0.m8 = x8_10;
                    if (x8_10) {
                        x8_10->__add_shared();
                    }
                    {
                    auto c3_ = [&]() INLINE {
                        Owner* x21_3e = fr0.m8;
                        if (x21_3e) {
                            x21_3e->__release_shared();
                        }
                        if (x20_2) {
                            x20_2->__release_shared();
                        }
                    };
                    Guard<decltype(c3_)> c3{c3_, true};
                    x0_4 = x0_3->sub_0fb3360(&fr0);
                    c3.on = false;
                    }
                    x22_2 = fr0.m8;
                    if (x22_2) {
                        x22_2->__release_shared();
                    }
                    if (x20_2) {
                        x20_2->__release_shared();
                    }
                    if (x0_4) {
                        x0 = (C_2b8e0_1*)1;
                        x1->m0->mb4 = x24_1;
                    } else {
                        goto L2b920;
                    }
                } else {
                    goto L2b920;
                }
            } else {
                goto L2b9c8;
            }
        }
    }
    return (unsigned)(unsigned long)x0;
}
}

namespace at_2bf00 {
struct C_2bf00_0;
struct C_2bf00_1;
struct C_2bf00_2;
struct C_2bf00_3;
struct C_2bf00_4;
struct C_2bf00_0 {
    unsigned sub_08e9780(void*);
};
struct C_2bf00_1 {
    char _0[0x208];
    C_2bf00_2* m208;
};
struct C_2bf00_2 {
    char _0[0x228];
    C_2bf00_0* m228;
};
struct C_2bf00_3 {
    void sub_001b730(void*);
    C_2bf00_1* m0;
    Owner* m8;
};
struct C_2bf00_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_2bf00(void* x0) {
    C_2bf00_0* x0_2;
    unsigned x0_3;
    unsigned x19_2;
    Owner* x20_2;
    C_2bf00_1* x8_2;
    C_2bf00_2* x8_3;
    C_2bf00_3 fr10;
    fr10.sub_001b730(((C_2bf00_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (!x8_2) {
        goto L2bfa0;
    }
n2:;
    x8_3 = x8_2->m208;
    if (!x8_3) {
        goto L2bfa0;
    }
n3:;
    x0_2 = x8_3->m228;
    if (!x0_2) {
        goto L2bfa0;
    }
n4:;
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3 = x0_2->sub_08e9780(x0);
    c11.on = false;
    }
    x19_2 = x0_3;
    goto tail1;
L2bf70:;
    return x19_2;
L2bf84:;
    x20_2->__release_shared();
    goto L2bf70;
L2bfa0:;
    x19_2 = 2;
tail1:;
    x20_2 = fr10.m8;
    if (x20_2) {
        goto L2bf84;
    }
    goto L2bf70;
}
}

namespace at_2c060 {
struct C_2c060_0;
struct C_2c060_1;
struct C_2c060_2;
struct C_2c060_3;
struct C_2c060_4;
struct C_2c060_0 {
    void sub_08e9970(void*, unsigned);
};
struct C_2c060_1 {
    char _0[0x208];
    C_2c060_2* m208;
};
struct C_2c060_2 {
    char _0[0x228];
    C_2c060_0* m228;
};
struct C_2c060_3 {
    void sub_001b730(void*);
    C_2c060_1* m0;
    Owner* m8;
};
struct C_2c060_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_2c060(void* x0, unsigned p1) {
    C_2c060_0* x0_2;
    Owner* x19_2;
    C_2c060_1* x8_3;
    C_2c060_2* x8_4;
    C_2c060_3 fr10;
    fr10.sub_001b730(((C_2c060_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_3 = fr10.m0;
    if (x8_3) {
        x8_4 = x8_3->m208;
        if (x8_4) {
            x0_2 = x8_4->m228;
            if (x0_2) {
                {
                auto c11_ = [&]() INLINE {
                    Owner* x20_2e = fr10.m8;
                    if (x20_2e) {
                        x20_2e->__release_shared();
                    }
                };
                Guard<decltype(c11_)> c11{c11_, true};
                x0_2->sub_08e9970(x0, p1);
                c11.on = false;
                }
            }
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_2c1c0 {
struct C_2c1c0_0;
struct C_2c1c0_1;
struct C_2c1c0_2;
struct C_2c1c0_3;
struct C_2c1c0_4;
struct C_2c1c0_0 {
    void sub_08e9b30(void*, void*, unsigned);
};
struct C_2c1c0_1 {
    char _0[0x208];
    C_2c1c0_2* m208;
};
struct C_2c1c0_2 {
    char _0[0x228];
    C_2c1c0_0* m228;
};
struct C_2c1c0_3 {
    void sub_001b730(void*);
    C_2c1c0_1* m0;
    Owner* m8;
};
struct C_2c1c0_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_2c1c0(void* x0, void* x1, unsigned p2) {
    C_2c1c0_0* x0_2;
    Owner* x19_2;
    C_2c1c0_1* x8_3;
    C_2c1c0_2* x8_4;
    C_2c1c0_3 fr0;
    fr0.sub_001b730(((C_2c1c0_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_3 = fr0.m0;
    if (x8_3) {
        x8_4 = x8_3->m208;
        if (x8_4) {
            x0_2 = x8_4->m228;
            if (x0_2) {
                {
                auto c11_ = [&]() INLINE {
                    Owner* x20_2e = fr0.m8;
                    if (x20_2e) {
                        x20_2e->__release_shared();
                    }
                };
                Guard<decltype(c11_)> c11{c11_, true};
                x0_2->sub_08e9b30(x0, x1, p2);
                c11.on = false;
                }
            }
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_2c3a0 {
struct C_2c3a0_0;
struct C_2c3a0_1;
struct C_2c3a0_2;
struct C_2c3a0_3;
struct C_2c3a0_4;
struct C_2c3a0_0 {
    void sub_08e9a70(unsigned, unsigned, unsigned, unsigned);
};
struct C_2c3a0_1 {
    char _0[0x208];
    C_2c3a0_2* m208;
};
struct C_2c3a0_2 {
    char _0[0x228];
    C_2c3a0_0* m228;
};
struct C_2c3a0_3 {
    void sub_001b730(void*);
    C_2c3a0_1* m0;
    Owner* m8;
};
struct C_2c3a0_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_2c3a0(unsigned p0, unsigned p1, unsigned p2, unsigned p3) {
    C_2c3a0_0* x0_2;
    Owner* x19_2;
    C_2c3a0_1* x8_3;
    C_2c3a0_2* x8_4;
    C_2c3a0_3 fr10;
    fr10.sub_001b730(((C_2c3a0_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_3 = fr10.m0;
    if (x8_3) {
        x8_4 = x8_3->m208;
        if (x8_4) {
            x0_2 = x8_4->m228;
            if (x0_2) {
                {
                auto c11_ = [&]() INLINE {
                    Owner* x20_2e = fr10.m8;
                    if (x20_2e) {
                        x20_2e->__release_shared();
                    }
                };
                Guard<decltype(c11_)> c11{c11_, true};
                x0_2->sub_08e9a70(p0, p1, p2, p3);
                c11.on = false;
                }
            }
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_2c520 {
struct C_2c520_0;
struct C_2c520_1;
struct C_2c520_2;
struct C_2c520_3;
struct C_2c520_4;
struct C_2c520_5;
struct C_2c520_0 {
    float sub_08e8bf0(void*);
};
struct C_2c520_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_2c520_2 {
    char _0[0x208];
    C_2c520_3* m208;
};
struct C_2c520_3 {
    char _0[0x228];
    C_2c520_0* m228;
};
struct C_2c520_4 {
    float sub_001b730(void*);
    C_2c520_2* m0;
    C_2c520_1* m8;
};
struct C_2c520_5 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_2c520(void* x0) {
    float s0_1;
    C_2c520_0* x0_2;
    C_2c520_1* x19_2;
    C_2c520_2* x8_2;
    C_2c520_3* x8_3;
    C_2c520_4 fr10;
    s0_1 = fr10.sub_001b730(((C_2c520_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (x8_2) {
        x8_3 = x8_2->m208;
        if (x8_3) {
            x0_2 = x8_3->m228;
            if (x0_2) {
                {
                auto c11_ = [&]() INLINE {
                    C_2c520_1* x20_2e = fr10.m8;
                    if (x20_2e) {
                        ((Owner*)x20_2e)->__release_shared();
                    }
                };
                Guard<decltype(c11_)> c11{c11_, true};
                s0_1 = x0_2->sub_08e8bf0(x0);
                c11.on = false;
                }
            }
        }
    }
    x19_2 = fr10.m8;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        x19_2->v2();
        ((Owner*)x19_2)->__release_weak();
    }
}
}

namespace at_2cdd0 {
struct C_2cdd0_1;
struct C_2cdd0;
struct C_2cdd0_1 {
    void sub_002ce00(void*, unsigned);
};
struct C_2cdd0 {
    unsigned long f_2cdd0(void* x1);
    char _0[0x8];
    C_2cdd0_1 m8;
    char _9[0xf];
    unsigned short m18;
};
unsigned long C_2cdd0::f_2cdd0(void* x1) {
    m8.sub_002ce00(x1, m18);
    return 1;
}
}

namespace at_2dcc0 {
struct C_2dcc0_0;
struct C_2dcc0_1;
struct C_2dcc0_2;
struct C_2dcc0_3;
struct C_2dcc0_4;
struct TC_2dcc0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2dcc0_0 {
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    C_2dcc0_1* m20;
};
struct C_2dcc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_2dcc0_2 {
    char _0[0x20];
    C_2dcc0_0* m20;
    char _28[0x8];
};
struct C_2dcc0_3 {
    void sub_0fb4f40(void*);
};
struct C_2dcc0_4 {
    void* m0;
    C_2dcc0_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1b519e0;
void f_2dcc0(C_2dcc0_3* x0, void* x1, Owner* x2, C_2dcc0_4* x3) {
    C_2dcc0_0* x0_2;
    C_2dcc0_0* x0_4p;
    C_2dcc0_1* x22_1;
    void* x23_1;
    C_2dcc0_2 fr0;
    if (x0 && x1) {
        x23_1 = x3->m0;
        if (x23_1) {
            if (x2) {
                x2->__add_shared();
                x23_1 = x3->m0;
            }
            x22_1 = x3->m8;
            if (x22_1) {
                ((Owner*)x22_1)->__add_shared();
            }
            fr0.m20 = nullptr;
            {
            auto c10_ = [&]() INLINE {
                if (x22_1 && !__atomic_fetch_sub((unsigned long*)((char*)x22_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                    goto L2de38;
                }
L2ddfc:;
                if (!x2) {
                    goto L2de30;
                }
L2de00:;
                x2->__release_shared();
L2de30:;
                return;
L2de38:;
                x22_1->v2();
                ((Owner*)x22_1)->__release_weak();
                if (x2) {
                    goto L2de00;
                }
                goto L2de30;
            };
            Guard<decltype(c10_)> c10{c10_, true};
            x0_2 = (C_2dcc0_0*)::operator new(40);
            c10.on = false;
            }
            x0_2->m8 = x1;
            x0_2->m0 = &data_1b519e0;
            x0_2->m18 = x23_1;
            x0_2->m20 = x22_1;
            fr0.m20 = x0_2;
            x0_2->m10 = x2;
            {
            auto c11_ = [&]() INLINE {
                C_2dcc0_0* x0_6e = fr0.m20;
                if ((void*)&fr0 == (void*)x0_6e) {
                    ((TC_2dcc0_0*)x0_6e)->v4();
                    return;
                }
                if (x0_6e) {
                    ((TC_2dcc0_0*)x0_6e)->v5();
                }
            };
            Guard<decltype(c11_)> c11{c11_, true};
            x0->sub_0fb4f40(&fr0);
            c11.on = false;
            }
            x0_4p = fr0.m20;
            if ((void*)&fr0 == (void*)x0_4p) {
                ((TC_2dcc0_0*)x0_4p)->v4();
            } else {
                if (x0_4p) {
                    ((TC_2dcc0_0*)x0_4p)->v5();
                }
            }
        }
    }
}
}

namespace at_2e1e0 {
struct C_2e1e0_1;
struct C_2e1e0;
struct C_2e1e0_1 {
    void sub_002e200(void*);
};
struct C_2e1e0 {
    unsigned long f_2e1e0(void* x1);
    char _0[0x8];
    C_2e1e0_1 m8;
};
unsigned long C_2e1e0::f_2e1e0(void* x1) {
    m8.sub_002e200(x1);
    return 1;
}
}

namespace at_2e200 {
struct C_2e200_0;
struct C_2e200_1;
struct C_2e200_2;
struct C_2e200_3;
struct C_2e200_0 {
    void sub_002e5f0() noexcept;
    void sub_002e650() noexcept;
};
struct C_2e200_1 {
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
    virtual unsigned v13(void*);
    void sub_002e440(void*);
    void sub_002e5a0(void*);
    char _8[0xf8];
    C_2e200_3* m100;
    void* m108;
};
struct C_2e200_2 {
    C_2e200_1* m0;
    C_2e200_0* m8;
};
struct C_2e200_3 {
    bool sub_002e380(void*, void*);
};
void sub_002e330();
void sub_002e550();
extern char data_1cab440;
extern char data_1cab450;
LOCAL void f_2e200(void* x0, C_2e200_2* x1) {
    bool x0_4;
    bool x0_7;
    bool x0_9;
    C_2e200_0* x19_1;
    C_2e200_0* x21_2;
    C_2e200_1* x22_1;
    C_2e200_1* x22_2;
    x22_1 = x1->m0;
    sub_002e330();
    if (!x22_1 || !(x22_1->v13(&data_1cab450) >> 0 & 1)) {
        x19_1 = nullptr;
    } else {
        x19_1 = x1->m8;
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        {
        auto c01_ = [&]() INLINE {
            x19_1->sub_002e650();
        };
        Guard<decltype(c01_)> c01{c01_, true};
        x0_4 = x22_1->m100->sub_002e380(x22_1->m108, x0);
        if (x0_4) {
            x22_1->sub_002e440(((char*)x0 + 16));
        }
        c01.on = false;
        }
    }
    x22_2 = x1->m0;
    sub_002e550();
    if (x22_2) {
        {
        auto c30_ = [&]() INLINE {
            x19_1->sub_002e650();
        };
        Guard<decltype(c30_)> c30{c30_, true};
        x0_7 = (*(bool (***)(void*, unsigned long))x22_2)[13]((void*)x22_2, (unsigned long)&data_1cab440);
        c30.on = false;
        }
        if (x0_7) {
            x21_2 = x1->m8;
            if (x21_2) {
                ((Owner*)x21_2)->__add_shared();
            }
            {
            auto c02_ = [&]() INLINE {
                x21_2->sub_002e5f0();
                x19_1->sub_002e650();
            };
            Guard<decltype(c02_)> c02{c02_, true};
            x0_9 = x22_2->m100->sub_002e380(x22_2->m108, x0);
            if (x0_9) {
                x22_2->sub_002e5a0(((char*)x0 + 16));
            }
            c02.on = false;
            }
        } else {
L2e2e4:;
            x21_2 = nullptr;
        }
    } else {
        goto L2e2e4;
    }
    x21_2->sub_002e5f0();
    x19_1->sub_002e650();
}
}

namespace at_2e380 {
struct C_2e380_0;
struct C_2e380_1;
struct C_2e380_2;
struct C_2e380_3;
struct C_2e380_0 {
    void* m0;
};
struct C_2e380_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_2e380_2 {
    void sub_002ebe0(void*);
    void* m0;
    C_2e380_1* m8;
};
struct C_2e380_3 {
    void* m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned f_2e380(C_2e380_0* x0, C_2e380_0* x1, C_2e380_3* x2) {
    unsigned x0_4;
    C_2e380_0* x21_1;
    C_2e380_1* x22_1;
    void* x23_1;
    void* x24_1;
    C_2e380_2 fr0;
    if (x0 == x1) {
        goto L2e41c;
    }
n1:;
    x21_1 = x0;
L2e3ac:;
    fr0.sub_002ebe0(x21_1->m0);
    x23_1 = fr0.m0;
    x22_1 = fr0.m8;
    x24_1 = x2->m0;
    if (x22_1 && !__atomic_fetch_sub((unsigned long*)((char*)x22_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L2e3f4;
    }
L2e3dc:;
    if (x23_1 == x24_1) {
        goto L2e414;
    }
L2e3e4:;
    x21_1 = x21_1 + 1;
    if (x21_1 != x1) {
        goto L2e3ac;
    }
    goto L2e41c;
L2e3f4:;
    x22_1->v2();
    ((Owner*)x22_1)->__release_weak();
    if (x23_1 != x24_1) {
        goto L2e3e4;
    }
L2e414:;
    x0_4 = 1;
    goto L2e420;
L2e41c:;
    x0_4 = 0;
L2e420:;
    return x0_4;
}
}

namespace at_2e5a0 {
struct C_2e5a0_3;
struct C_2e5a0;
struct C_2e5a0_4;
struct C_2e5a0_1;
struct C_2e5a0_2;
struct C_2e5a0_3 {
    void sub_002e6b0(void*);
};
struct C_2e5a0 {
    void f_2e5a0(C_2e5a0_2* x1);
    char _0[0x2a8];
    C_2e5a0_3 m2a8;
    char _2a9[0x7];
    C_2e5a0_1* m2b0;
    unsigned long m2b8;
};
struct C_2e5a0_4 {
};
struct C_2e5a0_1 {
    void* m0;
    Owner* m8;
    C_2e5a0_4 m10;
};
struct C_2e5a0_2 {
    void* m0;
    Owner* m8;
};
void C_2e5a0::f_2e5a0(C_2e5a0_2* x1) {
    C_2e5a0_1* x8_1 = m2b0;
    if (x8_1 < *(__typeof__(x8_1)*)&m2b8) {
        x8_1->m0 = x1->m0;
        Owner* x9_3 = x1->m8;
        x8_1->m8 = x9_3;
        if (x9_3) {
            x9_3->__add_weak();
        }
        m2b0 = (C_2e5a0_1*)&m2b0->m10;
        return;
    }
    m2a8.sub_002e6b0(x1);
}
}

namespace at_2eb50 {
struct C_2eb50;
struct C_2eb50_1;
struct C_2eb50 {
    void f_2eb50();
    void* m0;
    void* m8;
    void* m10;
};
struct C_2eb50_1 {
    char _0[0x8];
    Owner* m8;
};
void C_2eb50::f_2eb50() {
    void* x21_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x21_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_2eb50_1* x20_1 = *(C_2eb50_1**)((char*)x8_1 - 8);
        *(C_2eb50_1**)((char*)x8_1 - 8) = nullptr;
        if (x20_1) {
            Owner* x0_1 = x20_1->m8;
            if (x0_1) {
                x0_1->__release_weak();
            }
            ::operator delete(x20_1);
            continue;
        }
    } while (1);
    void* x0_3 = m0;
    if (x0_3) {
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_2ed40 {
struct C_2ed40_0;
struct C_2ed40_1;
struct C_2ed40_2;
struct C_2ed40_3;
struct C_2ed40_0 {
    char _0[0x208];
    C_2ed40_1* m208;
};
struct C_2ed40_1 {
    char _0[0x228];
    void* m228;
};
struct C_2ed40_2 {
    void sub_001b730(void*) noexcept;
    C_2ed40_0* m0;
    Owner* m8;
};
struct C_2ed40_3 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void* f_2ed40() {
    void* x19_2;
    Owner* x20_2;
    C_2ed40_0* x8_1;
    C_2ed40_1* x8_2;
    C_2ed40_2 fr0;
    fr0.sub_001b730(((C_2ed40_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_1 = fr0.m0;
    if (!x8_1) {
        goto L2edcc;
    }
n2:;
    x8_2 = x8_1->m208;
    if (!x8_2) {
        goto L2edcc;
    }
n3:;
    x19_2 = x8_2->m228;
    goto tail1;
L2ed9c:;
    return x19_2;
L2edb0:;
    x20_2->__release_shared();
    goto L2ed9c;
L2edcc:;
    x19_2 = nullptr;
tail1:;
    x20_2 = fr0.m8;
    if (x20_2) {
        goto L2edb0;
    }
    goto L2ed9c;
}
}

}
// family 0x0020070 _ZN3per8at_200707f_20070EPvPNS0_9C_20070_1E
// family 0x00216a0 _ZN3per8at_216a07f_216a0EPvPNS0_9C_216a0_0E
// family 0x0022580 _ZN3per8at_225807f_22580EPNS0_9C_22580_0E
// family 0x0022d20 _ZN3per8at_22d207C_22d207f_22d20Ev
// family 0x0022dd0 _ZN3per8at_22dd07C_22dd07f_22dd0Ev
// family 0x0023f60 _ZN3per8at_23f607C_23f607f_23f60Ev
// family 0x0023f80 _ZN3per8at_23f807C_23f807f_23f80Emm
// family 0x0024180 _ZN3per8at_241807f_24180EPv
// family 0x00241b0 _ZN3per8at_241b07f_241b0EPv
// family 0x00241f0 _ZN3per8at_241f07f_241f0EPNS0_9C_241f0_0E
// family 0x0024220 _ZN3per8at_242207f_24220EPNS0_9C_24220_0E
// family 0x0025d30 _ZN3per8at_25d307C_25d307f_25d30EPvS2_S2_
// family 0x0025d50 _ZN3per8at_25d507C_25d507f_25d50Ev
// family 0x0025d70 _ZN3per8at_25d707f_25d70EPNS0_9C_25d70_0E
// family 0x0025db0 _ZN3per8at_25db07C_25db07f_25db0EPNS0_9C_25db0_2Ej
// family 0x00286e0 _ZN3per8at_286e07C_286e07f_286e0EPNS0_9C_286e0_2E
// family 0x002a560 _ZN3per8at_2a5607C_2a5607f_2a560EPNS0_9C_2a560_2E
// family 0x002b3c0 _ZN3per8at_2b3c07f_2b3c0Ev
// family 0x002b4c0 _ZN3per8at_2b4c07f_2b4c0EPv
// family 0x002b8e0 _ZN3per8at_2b8e07f_2b8e0EPNS0_9C_2b8e0_1EPNS0_9C_2b8e0_4E
// family 0x002bf00 _ZN3per8at_2bf007f_2bf00EPv
// family 0x002c060 _ZN3per8at_2c0607f_2c060EPvj
// family 0x002c1c0 _ZN3per8at_2c1c07f_2c1c0EPvS1_j
// family 0x002c3a0 _ZN3per8at_2c3a07f_2c3a0Ejjjj
// family 0x002c520 _ZN3per8at_2c5207f_2c520EPv
// family 0x002cdd0 _ZN3per8at_2cdd07C_2cdd07f_2cdd0EPv
// family 0x002dcc0 _ZN3per8at_2dcc07f_2dcc0EPNS0_9C_2dcc0_3EPvPNSt3__119__shared_weak_countEPNS0_9C_2dcc0_4E
// family 0x002e1e0 _ZN3per8at_2e1e07C_2e1e07f_2e1e0EPv
// family 0x002e200 _ZN3per8at_2e2007f_2e200EPvPNS0_9C_2e200_2E
// family 0x002e380 _ZN3per8at_2e3807f_2e380EPNS0_9C_2e380_0ES2_PNS0_9C_2e380_3E
// family 0x002e5a0 _ZN3per8at_2e5a07C_2e5a07f_2e5a0EPNS0_9C_2e5a0_2E
// family 0x002eb50 _ZN3per8at_2eb507C_2eb507f_2eb50Ev
// family 0x002ed40 _ZN3per8at_2ed407f_2ed40Ev
