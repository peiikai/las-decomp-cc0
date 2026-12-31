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
namespace nn { namespace hid { struct ControllerSupportArg; struct ControllerSupportResultInfo; }}
namespace nn { namespace os { struct TimerEventType; }}
namespace nn { namespace settings { struct DebugPadGenericPadMap; }}
namespace nn { namespace detail {
IMPORT void UnexpectedDefaultImpl(char const*, char const*, int) noexcept;
}}
namespace nn { namespace hid {
struct IMPORT VibrationMixer { ~VibrationMixer(); };
struct IMPORT VibrationNodeConnection { ~VibrationNodeConnection(); };
struct IMPORT VibrationPlayer { unsigned IsPlaying() const noexcept; void Stop() noexcept; void Unload() noexcept; ~VibrationPlayer(); };
struct IMPORT VibrationTarget { ~VibrationTarget(); };
struct IMPORT VibrationWriter { ~VibrationWriter(); };
IMPORT unsigned GetNpadJoyHoldType() noexcept;
IMPORT unsigned ShowControllerSupport(nn::hid::ControllerSupportResultInfo*, nn::hid::ControllerSupportArg const&) noexcept;
IMPORT void InitializeNpad() noexcept;
IMPORT void SetNpadJoyAssignmentModeDual(unsigned int const&) noexcept;
IMPORT void SetSupportedNpadIdType(unsigned int const*, unsigned long) noexcept;
IMPORT void* GetNpadStyleSet(unsigned int const&) noexcept;
}}
namespace nn { namespace os {
IMPORT void FinalizeTimerEvent(nn::os::TimerEventType*) noexcept;
IMPORT void StopTimerEvent(nn::os::TimerEventType*) noexcept;
IMPORT void WaitTimerEvent(nn::os::TimerEventType*) noexcept;
}}
namespace nn { namespace settings {
IMPORT void GetDebugPadGenericPadMap(nn::settings::DebugPadGenericPadMap*) noexcept;
IMPORT void SetDebugPadGenericPadMap(nn::settings::DebugPadGenericPadMap const&) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_880710 {
struct C_880710_1;
struct C_880710;
struct C_880710_1 {
    void sub_08826d0();
};
struct C_880710 {
    void f_880710();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x44];
    unsigned mf0;
    char _f4[0x44];
    unsigned m138;
    char _13c[0x44];
    unsigned m180;
    char _184[0x44];
    unsigned m1c8;
    char _1cc[0x44];
    unsigned m210;
    char _214[0x44];
    unsigned m258;
    char _25c[0x44];
    unsigned m2a0;
    char _2a4[0x44];
    unsigned m2e8;
    char _2ec[0x34];
    C_880710_1 m320;
    char _321[0x1cb];
    unsigned m4ec;
};
void C_880710::f_880710() {
    m320.sub_08826d0();
    unsigned x8_1 = m4ec;
    ma8 = x8_1;
    mf0 = x8_1;
    m138 = x8_1;
    m180 = x8_1;
    m1c8 = x8_1;
    m210 = x8_1;
    m258 = x8_1;
    m2a0 = x8_1;
    m2e8 = x8_1;
}
}

namespace at_8809b0 {
struct C_8809b0;
struct C_8809b0_1;
struct C_8809b0 {
    void sub_0880760(unsigned, unsigned, unsigned long);
    void f_8809b0();
    char _0[0x538];
    unsigned char m538;
    unsigned char m539;
    char _53a[0x6];
    unsigned m540;
    char _544[0x28];
    unsigned char m56c;
};
struct C_8809b0_1 {
    unsigned m0;
};
void C_8809b0::f_8809b0() {
    auto v_3_ = m538;
    auto v_2_ = m539;
    unsigned frc_; C_8809b0_1& frc = *(C_8809b0_1*)&frc_;
    if (v_3_ != 0 && v_2_ != 0) {
        unsigned x20_1 = m540;
        frc.m0 = x20_1;
        sub_0880760(0, x20_1, (unsigned long)nn::hid::GetNpadStyleSet(*(unsigned int const*)&frc) & 0xffffffff);
        m56c = 1;
    }
}
}

namespace at_880e40 {
struct C_880e40;
struct C_880e40_1;
struct C_880e40_2;
struct C_880e40_3;
struct C_880e40_4;
struct C_880e40_5;
struct C_880e40_6;
struct C_880e40_7;
struct C_880e40_8;
struct C_880e40_9;
struct C_880e40 {
    void f_880e40(unsigned p1);
    C_880e40_1* m0;
    char _8[0x8];
    C_880e40_2* m10;
    char _18[0x8];
    C_880e40_3* m20;
    char _28[0x8];
    C_880e40_4* m30;
    char _38[0x8];
    C_880e40_5* m40;
    char _48[0x8];
    C_880e40_6* m50;
    char _58[0x8];
    C_880e40_7* m60;
    char _68[0x8];
    C_880e40_8* m70;
    char _78[0x8];
    C_880e40_9* m80;
    char _88[0x4c4];
    unsigned char m54c;
};
struct C_880e40_1 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_2 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_3 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_4 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_5 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_6 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_7 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_8 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880e40_9 {
    char _0[0x234];
    unsigned char m234;
};
void C_880e40::f_880e40(unsigned p1) {
    if (p1 == 1) {
        m54c = 1;
    }
    m0->m234 = 1;
    m10->m234 = 1;
    m20->m234 = 1;
    m30->m234 = 1;
    m40->m234 = 1;
    m50->m234 = 1;
    m60->m234 = 1;
    m70->m234 = 1;
    m80->m234 = 1;
}
}

namespace at_880ea0 {
struct C_880ea0;
struct C_880ea0_1;
struct C_880ea0_2;
struct C_880ea0_3;
struct C_880ea0_4;
struct C_880ea0_5;
struct C_880ea0_6;
struct C_880ea0_7;
struct C_880ea0_8;
struct C_880ea0_9;
struct C_880ea0 {
    void f_880ea0();
    C_880ea0_1* m0;
    char _8[0x8];
    C_880ea0_2* m10;
    char _18[0x8];
    C_880ea0_3* m20;
    char _28[0x8];
    C_880ea0_4* m30;
    char _38[0x8];
    C_880ea0_5* m40;
    char _48[0x8];
    C_880ea0_6* m50;
    char _58[0x8];
    C_880ea0_7* m60;
    char _68[0x8];
    C_880ea0_8* m70;
    char _78[0x8];
    C_880ea0_9* m80;
};
struct C_880ea0_1 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_2 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_3 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_4 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_5 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_6 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_7 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_8 {
    char _0[0x234];
    unsigned char m234;
};
struct C_880ea0_9 {
    char _0[0x234];
    unsigned char m234;
};
void C_880ea0::f_880ea0() {
    m0->m234 = 1;
    m10->m234 = 1;
    m20->m234 = 1;
    m30->m234 = 1;
    m40->m234 = 1;
    m50->m234 = 1;
    m60->m234 = 1;
    m70->m234 = 1;
    m80->m234 = 1;
}
}

namespace at_880ef0 {
struct C_880ef0_0;
struct C_880ef0_1;
struct C_880ef0_0 {
    void sub_0881e60();
    unsigned m0;
    int m4;
    unsigned char m8;
    char _9[0x7];
};
struct C_880ef0_1 {
    char _0[0x8];
    unsigned m8;
};
void f_880ef0(C_880ef0_0* x0) {
    if (!(x0[84].m8 >> 0 & 1) || x0[78].m0 == 2) {
        return;
    }
    unsigned long x9_1 = (long)x0[78].m4;
    if ((int)x9_1 >= 1) {
        unsigned long x10_1 = 0;
        C_880ef0_0* x8_3 = x0 + 50;
        do {
            if ((*(C_880ef0_1**)x0)->m8 != 0) {
                x10_1 = x10_1 + 1;
                x0 = x0 + 1;
                if ((long)x10_1 >= (long)x9_1) {
                    break;
                }
                continue;
            }
            x8_3->sub_0881e60();
            return;
        } while (1);
        return;
    }
}
}

namespace at_880f40 {
struct C_880f40;
struct C_880f40_1;
struct C_880f40_2;
struct C_880f40_3;
struct C_880f40_4;
struct C_880f40_5;
struct C_880f40_6;
struct C_880f40_7;
struct C_880f40 {
    void f_880f40(C_880f40_7* x1);
    char _0[0x550];
    C_880f40_5* m550;
    Owner* m558;
    unsigned m560;
    unsigned m564;
    unsigned m568;
};
struct C_880f40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4(void*);
};
struct C_880f40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_880f40_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4(void*);
};
struct C_880f40_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4(void*);
};
struct C_880f40_5 {
    char _0[0x18];
    C_880f40_1* m18;
    char _20[0x50];
    C_880f40_3* m70;
    char _78[0x50];
    C_880f40_4* mc8;
};
struct C_880f40_6 {
    void* m0;
    C_880f40* m8;
    char _10[0x10];
    C_880f40_2* m20;
    char _28[0x8];
};
struct C_880f40_7 {
    C_880f40_5* m0;
    Owner* m8;
};
extern char data_1bc4b90;
extern char data_1bc4bd8;
extern char data_1bc4c20;
void C_880f40::f_880f40(C_880f40_7* x1) {
    C_880f40_1* x0_1;
    unsigned x0_2;
    C_880f40_2* x0_3p;
    C_880f40_3* x0_4;
    unsigned x0_5;
    C_880f40_2* x0_6p;
    C_880f40_4* x0_7;
    unsigned x0_8;
    C_880f40_2* x0_9p;
    Owner* x20_1;
    Owner* x8_1;
    C_880f40_5* x9_1;
    C_880f40_6 fr0;
    x9_1 = x1->m0;
    x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    x20_1 = m558;
    m550 = x9_1;
    m558 = x8_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_1bc4b90;
    fr0.m8 = this;
    fr0.m20 = (C_880f40_2*)&fr0;
    x0_1 = m550->m18;
    {
    auto c16_ = [&]() INLINE {
        C_880f40_2* x0_13e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_13e) {
            x0_13e->v4();
        } else {
            if (x0_13e) {
                x0_13e->v5();
            }
        }
    };
    Guard<decltype(c16_)> c16{c16_, true};
    x0_2 = x0_1->v4(&fr0);
    c16.on = false;
    }
    m560 = x0_2;
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    fr0.m0 = &data_1bc4bd8;
    fr0.m8 = this;
    fr0.m20 = (C_880f40_2*)&fr0;
    x0_4 = m550->m70;
    {
    auto c17_ = [&]() INLINE {
        C_880f40_2* x0_13e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_13e) {
            x0_13e->v4();
        } else {
            if (x0_13e) {
                x0_13e->v5();
            }
        }
    };
    Guard<decltype(c17_)> c17{c17_, true};
    x0_5 = x0_4->v4(&fr0);
    c17.on = false;
    }
    m564 = x0_5;
    x0_6p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_6p) {
        x0_6p->v4();
    } else {
        if (x0_6p) {
            x0_6p->v5();
        }
    }
    fr0.m0 = &data_1bc4c20;
    fr0.m8 = this;
    fr0.m20 = (C_880f40_2*)&fr0;
    x0_7 = m550->mc8;
    {
    auto c18_ = [&]() INLINE {
        C_880f40_2* x0_13e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_13e) {
            x0_13e->v4();
        } else {
            if (x0_13e) {
                x0_13e->v5();
            }
        }
    };
    Guard<decltype(c18_)> c18{c18_, true};
    x0_8 = x0_7->v4(&fr0);
    c18.on = false;
    }
    m568 = x0_8;
    x0_9p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_9p) {
        x0_9p->v4();
    } else {
        if (x0_9p) {
            x0_9p->v5();
        }
    }
}
}

namespace at_8812f0 {
struct C_8812f0;
struct C_8812f0_1;
struct C_8812f0_2;
struct C_8812f0 {
    void f_8812f0(C_8812f0_1* x1);
    char _0[0x8];
    C_8812f0_2* m8;
};
struct C_8812f0_1 {
    unsigned m0;
};
struct C_8812f0_2 {
    void sub_0880e40(unsigned);
};
void C_8812f0::f_8812f0(C_8812f0_1* x1) {
    m8->sub_0880e40(x1->m0);
}
}

namespace at_881300 {
struct C_881300_0 {
    unsigned long m0;
    unsigned long m8;
    unsigned long m10;
    unsigned long m18;
    unsigned long m20;
    unsigned m28;
    char _2c[0x24];
};
void f_881300() {
    C_881300_0 fr0;
    nn::hid::InitializeNpad();
    nn::settings::GetDebugPadGenericPadMap((nn::settings::DebugPadGenericPadMap*)&fr0);
    fr0.m0 = 0x400000000ul;
    fr0.m8 = 0x200000003ul;
    fr0.m10 = 0x500000001ul;
    fr0.m18 = 0x700000006ul;
    fr0.m20 = 0xa00000008ul;
    fr0.m28 = 9;
    nn::settings::SetDebugPadGenericPadMap(*(nn::settings::DebugPadGenericPadMap const*)&fr0);
}
}

namespace at_8818a0 {
struct C_8818a0;
struct C_8818a0_1;
struct C_8818a0 {
    void* f_8818a0(C_8818a0_1* x1);
    char _0[0x10];
    unsigned m10;
    unsigned m14;
};
struct C_8818a0_1 {
    unsigned m0;
};
extern char data_1703a6c;
void* C_8818a0::f_8818a0(C_8818a0_1* x1) {
    unsigned x10_1;
    unsigned x8_12;
    unsigned long x9_36;
    unsigned x8_1 = m10;
    if (x8_1 != 0) {
        if (x8_1 == 1) {
            unsigned x8_3 = x1->m0 << 9;
            m14 = x8_3 & 16384;
            unsigned x8_5 = (x8_3 | x1->m0 >> 22) & 16400;
            m14 = x8_5;
            unsigned x8_6 = x1->m0 >> 22 & 32 | x8_5;
            m14 = x8_6;
            unsigned x8_7 = (unsigned)(x8_6 & 0xfffffffffefffffful | (x1->m0 >> 7 & 1) << 24);
            m14 = x8_7;
            unsigned x8_8 = (unsigned)(x8_7 & 0xfffffffffdfffffful | (x1->m0 >> 9 & 1) << 25);
            m14 = x8_8;
            unsigned x8_9 = (unsigned)(x8_8 & 0xffffffffffffeffful | (x1->m0 >> 10 & 1) << 12);
            m14 = x8_9;
            unsigned x8_10 = (unsigned)(x8_9 & 0xfffffffffffffffdul | (x1->m0 & 1) << 1);
            m14 = x8_10;
            unsigned x8_11 = (unsigned)(x8_10 & 0xfffffffffffffff7ul | (x1->m0 >> 1 & 1) << 3);
            m14 = x8_11;
            x8_12 = x1->m0 >> 2 & 1 | x8_11;
            m14 = x8_12;
            x9_36 = *(unsigned long*)x1 >> 1;
            x10_1 = 4;
            m14 = x10_1 & (unsigned)x9_36 | x8_12;
            return &m14;
        }
        nn::detail::UnexpectedDefaultImpl((char const*)&data_1703a6c, (char const*)&data_1703a6c, 0);
        __builtin_unreachable();
    }
    unsigned x8_14 = x1->m0 << 9;
    m14 = x8_14 & 16384;
    unsigned x8_16 = (x8_14 | x1->m0 >> 22) & 16400;
    m14 = x8_16;
    unsigned x8_17 = x1->m0 >> 22 & 32 | x8_16;
    m14 = x8_17;
    unsigned x8_18 = (unsigned)(x8_17 & 0xfffffffffefffffful | (x1->m0 >> 7 & 1) << 24);
    m14 = x8_18;
    unsigned x8_19 = (unsigned)(x8_18 & 0xfffffffffdfffffful | (x1->m0 >> 9 & 1) << 25);
    m14 = x8_19;
    unsigned x8_20 = (unsigned)(x8_19 & 0xffffffffffffeffful | (x1->m0 >> 10 & 1) << 12);
    m14 = x8_20;
    unsigned x8_21 = (unsigned)(x8_20 & 0xfffffffffffffffeul | x1->m0 >> 0 & 1);
    m14 = x8_21;
    unsigned x8_22 = x1->m0 & 2 | x8_21;
    m14 = x8_22;
    x8_12 = x1->m0 & 4 | x8_22;
    m14 = x8_12;
    x9_36 = *(unsigned long*)x1;
    x10_1 = 8;
    m14 = x10_1 & (unsigned)x9_36 | x8_12;
    return &m14;
}
}

namespace at_881a20 {
struct C_881a20;
struct C_881a20_1;
struct C_881a20 {
    float f_881a20(C_881a20_1* x1);
    char _0[0x10];
    unsigned m10;
    char _14[0x10];
    float m24;
    float m28;
};
struct C_881a20_1 {
    unsigned m0;
    float m4;
};
extern char data_1703a6c;
float C_881a20::f_881a20(C_881a20_1* x1) {
    float s0_8;
    unsigned x8_5;
    unsigned x8_1 = m10;
    if (x8_1 != 0) {
        if (x8_1 == 1) {
            m24 = (float)bits<int>(x1->m4) / 32767.0f;
            x8_5 = -x1->m0;
            s0_8 = (float)(int)x8_5 / 32767.0f;
            m28 = s0_8;
            return s0_8;
        }
        nn::detail::UnexpectedDefaultImpl((char const*)&data_1703a6c, (char const*)&data_1703a6c, 0);
        __builtin_unreachable();
    }
    m24 = (float)bits<int>(*(float*)&x1->m0) / 32767.0f;
    x8_5 = *(unsigned*)&x1->m4;
    s0_8 = (float)(int)x8_5 / 32767.0f;
    m28 = s0_8;
    return s0_8;
}
}

namespace at_881ab0 {
struct C_881ab0;
struct C_881ab0_1;
struct C_881ab0 {
    void* f_881ab0(C_881ab0_1* x1);
    char _0[0x10];
    unsigned m10;
    unsigned m14;
};
struct C_881ab0_1 {
    unsigned m0;
};
extern char data_1703a6c;
void* C_881ab0::f_881ab0(C_881ab0_1* x1) {
    unsigned long x10_1;
    unsigned x8_12;
    unsigned x9_42;
    unsigned x8_1 = m10;
    if (x8_1 != 0) {
        if (x8_1 == 1) {
            unsigned x8_3 = x1->m0 << 10;
            m14 = x8_3 & 16384;
            unsigned x8_5 = (x8_3 | x1->m0 >> 20) & 16400;
            m14 = x8_5;
            unsigned x8_6 = x1->m0 >> 20 & 32 | x8_5;
            m14 = x8_6;
            unsigned x8_7 = (unsigned)(x8_6 & 0xfffffffffefffffful | (x1->m0 >> 6 & 1) << 24);
            m14 = x8_7;
            unsigned x8_8 = (unsigned)(x8_7 & 0xfffffffffdfffffful | (x1->m0 >> 8 & 1) << 25);
            m14 = x8_8;
            unsigned x8_9 = (unsigned)(x8_8 & 0xffffffffffffdffful | (x1->m0 >> 11 & 1) << 13);
            m14 = x8_9;
            unsigned x8_10 = x1->m0 >> 11 & 2 | x8_9;
            m14 = x8_10;
            unsigned x8_11 = x1->m0 >> 10 & 8 | x8_10;
            m14 = x8_11;
            x8_12 = x1->m0 >> 12 & 4 | x8_11;
            x9_42 = 1;
            m14 = x8_12;
            x10_1 = 15;
            m14 = x9_42 & (unsigned)(*(unsigned long*)x1 >> x10_1) | x8_12;
            return &m14;
        }
        nn::detail::UnexpectedDefaultImpl((char const*)&data_1703a6c, (char const*)&data_1703a6c, 0);
        __builtin_unreachable();
    }
    unsigned x8_14 = x1->m0 << 10;
    m14 = x8_14 & 16384;
    unsigned x8_16 = (x8_14 | x1->m0 >> 20) & 16400;
    m14 = x8_16;
    unsigned x8_17 = x1->m0 >> 20 & 32 | x8_16;
    m14 = x8_17;
    unsigned x8_18 = (unsigned)(x8_17 & 0xfffffffffefffffful | (x1->m0 >> 6 & 1) << 24);
    m14 = x8_18;
    unsigned x8_19 = (unsigned)(x8_18 & 0xfffffffffdfffffful | (x1->m0 >> 8 & 1) << 25);
    m14 = x8_19;
    unsigned x8_20 = (unsigned)(x8_19 & 0xffffffffffffdffful | (x1->m0 >> 11 & 1) << 13);
    m14 = x8_20;
    unsigned x8_21 = x1->m0 >> 9 & 8 | x8_20;
    m14 = x8_21;
    unsigned x8_22 = x1->m0 >> 11 & 4 | x8_21;
    m14 = x8_22;
    x8_12 = x1->m0 >> 14 & 1 | x8_22;
    x9_42 = 2;
    x10_1 = 14;
    m14 = x8_12;
    m14 = x9_42 & (unsigned)(*(unsigned long*)x1 >> x10_1) | x8_12;
    return &m14;
}
}

namespace at_881cd0 {
struct C_881cd0_2;
struct C_881cd0;
struct C_881cd0_1;
struct C_881cd0_2 {
};
struct C_881cd0 {
    void f_881cd0();
    char _0[0x1b0];
    void* m1b0;
    C_881cd0_1* m1b8;
    char _1c0[0x18];
    C_881cd0_2 m1d8;
};
struct C_881cd0_1 {
    void sub_0881d10();
};
void sub_0881d10(void*);
LOCAL void C_881cd0::f_881cd0() {
    nn::os::FinalizeTimerEvent((nn::os::TimerEventType*)&m1d8);
    C_881cd0_1* x0_2 = m1b8;
    m1b0 = nullptr;
    m1b8 = nullptr;
    x0_2->sub_0881d10();
    sub_0881d10(nullptr);
    m1b8->sub_0881d10();
}
}

namespace at_881d70 {
struct C_881d70_1;
struct C_881d70_2;
struct C_881d70_3;
struct C_881d70_4;
struct C_881d70_5;
struct C_881d70_6;
struct C_881d70_7;
struct C_881d70_8;
struct C_881d70_9;
struct C_881d70;
struct C_881d70_1 {
};
struct C_881d70_2 {
};
struct C_881d70_3 {
};
struct C_881d70_4 {
};
struct C_881d70_5 {
};
struct C_881d70_6 {
};
struct C_881d70_7 {
};
struct C_881d70_8 {
};
struct C_881d70_9 {
};
struct C_881d70 {
    void f_881d70();
    char _0[0x30];
    C_881d70_1 m30;
    char _31[0x2f];
    C_881d70_2 m60;
    char _61[0x2f];
    C_881d70_3 m90;
    char _91[0x2f];
    C_881d70_4 mc0;
    char _c1[0x2f];
    C_881d70_5 mf0;
    char _f1[0x2f];
    C_881d70_6 m120;
    char _121[0x2f];
    C_881d70_7 m150;
    char _151[0x2f];
    C_881d70_8 m180;
    char _181[0x3f];
    unsigned m1c0;
    unsigned m1c4;
    unsigned m1c8;
    unsigned m1cc;
    char _1d0[0x8];
    C_881d70_9 m1d8;
};
void lib__ZN2nn2os20InitializeTimerEventEPNS0_14TimerEventTypeENS0_14EventClearModeE(void*, unsigned) __asm__("_ZN2nn2os20InitializeTimerEventEPNS0_14TimerEventTypeENS0_14EventClearModeE");
void lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(void*, void*, unsigned) __asm__("_ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE");
extern char data_1701e90;
void C_881d70::f_881d70() {
    m1c4 = 1;
    m1c8 = 1;
    nn::hid::SetSupportedNpadIdType((unsigned int const*)&data_1701e90, 9);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(&data_1701e90, this, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 4), &m30, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 8), &m60, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 12), &m90, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 16), &mc0, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 20), &mf0, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 24), &m120, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 28), &m150, 1);
    lib__ZN2nn3hid27BindNpadStyleSetUpdateEventERKjPNS_2os15SystemEventTypeENS3_14EventClearModeE(((char*)&data_1701e90 + 32), &m180, 1);
    m1cc = nn::hid::GetNpadJoyHoldType();
    lib__ZN2nn2os20InitializeTimerEventEPNS0_14TimerEventTypeENS0_14EventClearModeE(&m1d8, 0);
    m1c0 = 1;
}
}

namespace at_881f40 {
struct C_881f40;
struct C_881f40_2;
struct C_881f40_1;
struct C_881f40 {
    void f_881f40();
    void* m0;
    C_881f40_1* m8;
};
struct C_881f40_2 {
    void sub_0fcee00();
};
struct C_881f40_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    C_881f40_2 m20;
    char _21[0x14f];
    void* m170;
    void* m178;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
C_881f40_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1bc4ca0;
extern char data_1bc4cd8;
void C_881f40::f_881f40() {
    C_881f40_1* x0_2;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_881f40_1*)::operator new(384);
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1bc4ca0;
    x0_2->m8 = nullptr;
    x0_2->m18 = &data_1bc4cd8;
    cw.on = true;
    x0_2->m20.sub_0fcee00();
    cw.on = false;
    x0_2->m170 = nullptr;
    x0_2->m178 = nullptr;
    m0 = &x0_2->m18;
    m8 = x0_2;
}
}

namespace at_881fc0 {
struct C_881fc0_3;
struct C_881fc0;
struct C_881fc0_1;
struct C_881fc0_2;
struct C_881fc0_3 {
    void sub_0fcff80() noexcept;
};
struct C_881fc0 {
    void f_881fc0() noexcept;
    void* m0;
    C_881fc0_3 m8;
    char _9[0x14f];
    C_881fc0_1* m158;
    C_881fc0_2* m160;
};
struct C_881fc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
};
struct C_881fc0_2 {
    void sub_08825e0() noexcept;
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) noexcept __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
extern char data_1bc4cd8;
void C_881fc0::f_881fc0() noexcept {
    C_881fc0_1* x0_1;
    bool x0_3;
    C_881fc0_2* x20_3;
    C_881fc0_2* x20_4;
    auto cw_ = [&]() INLINE {
        m160->sub_08825e0();
        m8.sub_0fcff80();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = &data_1bc4cd8;
    x0_1 = m158;
    if (x0_1) {
        do {
            cw.on = true;
            x0_3 = x0_1->v3();
            cw.on = false;
            if (x0_3) {
                break;
            }
            lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(5000000);
            x0_1 = m158;
        } while (1);
        m158 = nullptr;
        x20_3 = m160;
        m160 = nullptr;
        if (x20_3) {
            ((Owner*)x20_3)->__release_shared();
tail2:;
            x20_4 = m160;
            if (x20_4) {
                ((Owner*)x20_4)->__release_shared();
            }
        }
    } else {
        goto tail2;
    }
    m8.sub_0fcff80();
}
}

namespace at_882110 {
struct C_882110_1;
struct C_882110;
struct C_882110_2;
struct C_882110_3;
struct C_882110_1 {
    void sub_0fcffd0(void*, unsigned, void*);
};
struct C_882110 {
    void f_882110(void* x1);
    char _0[0x8];
    C_882110_1 m8;
    char _9[0x14f];
    void* m158;
    Owner* m160;
};
struct C_882110_2 {
    void* m0;
    Owner* m8;
};
struct C_882110_3 {
    void sub_08822e0(void*);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void C_882110::f_882110(void* x1) {
    C_882110_1* x0_2;
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    void* x8_1;
    Owner* x9_1;
    C_882110_2 fr20;
    C_882110_3 fr0;
    fr0.sub_08822e0(x1);
    x8_1 = fr0.m0;
    x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x20_1 = m160;
    m158 = x8_1;
    m160 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_2 = &m8;
    x19_2 = m160;
    fr20.m0 = m158;
    fr20.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->sub_0fcffd0(&fr20, 0, &fr0);
    c4.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_882290 {
struct C_882290;
struct C_882290_1;
struct C_882290 {
    void f_882290();
    char _0[0x158];
    C_882290_1* m158;
};
struct C_882290_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_882290::f_882290() {
    C_882290_1* x0_1 = m158;
    if (x0_1) {
        x0_1->v3();
        return;
    }
}
}

namespace at_8822b0 {
struct C_8822b0;
struct C_8822b0_1;
struct C_8822b0_2;
struct C_8822b0 {
    unsigned f_8822b0(C_8822b0_2* x1);
    char _0[0x158];
    C_8822b0_1* m158;
};
struct C_8822b0_1 {
    char _0[0x438];
    unsigned char m438;
};
struct C_8822b0_2 {
    void* m0;
};
unsigned C_8822b0::f_8822b0(C_8822b0_2* x1) {
    C_8822b0_1* x8_1 = m158;
    if (x8_1) {
        x1->m0 = *(void**)((char*)x8_1 + 1084);
        return x8_1->m438 != 0;
    }
    return 0;
}
}

namespace at_882360 {
struct C_882360_2;
struct C_882360_3;
struct C_882360;
struct C_882360_1;
struct C_882360_2 {
};
struct C_882360_3 {
};
struct C_882360 {
    void f_882360(void* x1);
    void* m0;
    C_882360_2 m8;
    char _9[0x42f];
    unsigned char m438;
    char _439[0x3];
    unsigned m43c;
    unsigned m440;
    char _444[0x4];
    void* m448;
    void* m450;
    void* m458;
    void* m460;
    C_882360_1* m468;
    void* m470;
    unsigned long m478;
    C_882360_3 m480;
    char _481[0x1f];
    unsigned char m4a0;
};
struct C_882360_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bc4d70;
void C_882360::f_882360(void* x1) {
    m0 = &data_1bc4d70;
    (unsigned long)__builtin_memcpy(&m8, x1, 1072);
    m438 = 0;
    m43c = 0;
    m440 = 0;
    m448 = &data_1b59608;
    m458 = &m448;
    m450 = &data_1b59698;
    m460 = &m468;
    m468 = nullptr;
    m470 = nullptr;
    m478 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m468->sub_00b0b60();
        m448 = &data_1b59650;
        m450 = &data_1b59698;
        m458 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m480);
    cw.on = false;
    m448 = &data_1b596b0;
    m4a0 = 0;
}
}

namespace at_882490 {
struct C_882490_2;
struct C_882490_1;
struct C_882490;
struct C_882490_2 {
};
struct C_882490_1 {
};
struct C_882490 {
    void f_882490();
    char _0[0x8];
    C_882490_1 m8;
    char _9[0x42f];
    unsigned char m438;
    char _439[0x3];
    C_882490_2 m43c;
    char _43d[0x63];
    unsigned char m4a0;
};
void C_882490::f_882490() {
    if (m4a0 != 0) {
        return;
    }
    m438 = nn::hid::ShowControllerSupport((nn::hid::ControllerSupportResultInfo*)&m43c, *(nn::hid::ControllerSupportArg const*)&m8) == 0;
    m4a0 = 1;
}
}

namespace at_8824f0 {
struct C_8824f0;
struct C_8824f0_1;
struct C_8824f0 {
    void f_8824f0();
    void* m0;
    char _8[0x440];
    void* m448;
    void* m450;
    void* m458;
    char _460[0x8];
    C_8824f0_1* m468;
    char _470[0x10];
    std::__1::recursive_mutex m480;
};
struct C_8824f0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc4d70;
void C_8824f0::f_8824f0() {
    m0 = &data_1bc4d70;
    m448 = &data_1b59608;
    m480.~recursive_mutex();
    m468->sub_00b0b60();
    m448 = &data_1b59650;
    m450 = &data_1b59698;
    m458 = nullptr;
}
}

namespace at_8826d0 {
struct C_8826d0 {
    void f_8826d0();
    char _0[0x1cc];
    unsigned m1cc;
    unsigned m1d0;
};
void sub_0882710();
void lib__ZN2nn3hid18SetNpadJoyHoldTypeENS0_15NpadJoyHoldTypeE(unsigned) __asm__("_ZN2nn3hid18SetNpadJoyHoldTypeENS0_15NpadJoyHoldTypeE");
void lib__ZN2nn3hid24SetSupportedNpadStyleSetENS_4util10BitFlagSetILi32ENS0_12NpadStyleTagEEE(unsigned) __asm__("_ZN2nn3hid24SetSupportedNpadStyleSetENS_4util10BitFlagSetILi32ENS0_12NpadStyleTagEEE");
void C_8826d0::f_8826d0() {
    m1d0 = 0;
    lib__ZN2nn3hid24SetSupportedNpadStyleSetENS_4util10BitFlagSetILi32ENS0_12NpadStyleTagEEE(7);
    lib__ZN2nn3hid18SetNpadJoyHoldTypeENS0_15NpadJoyHoldTypeE(1);
    sub_0882710();
    m1cc = nn::hid::GetNpadJoyHoldType();
}
}

namespace at_882710 {
struct C_882710_1;
struct C_882710_2;
struct C_882710_3;
struct C_882710_4;
struct C_882710_5;
struct C_882710_6;
struct C_882710_7;
struct C_882710_8;
struct C_882710_0;
struct C_882710_1 {
};
struct C_882710_2 {
};
struct C_882710_3 {
};
struct C_882710_4 {
};
struct C_882710_5 {
};
struct C_882710_6 {
};
struct C_882710_7 {
};
struct C_882710_8 {
};
struct C_882710_0 {
    char _0[0x4];
    C_882710_1 m4;
    char _5[0x3];
    C_882710_2 m8;
    char _9[0x3];
    C_882710_3 mc;
    char _d[0x3];
    C_882710_4 m10;
    char _11[0x3];
    C_882710_5 m14;
    char _15[0x3];
    C_882710_6 m18;
    char _19[0x3];
    C_882710_7 m1c;
    char _1d[0x3];
    C_882710_8 m20;
};
extern C_882710_0 data_1701e90;
void f_882710() {
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m4);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m8);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.mc);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m10);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m14);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m18);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m1c);
    nn::hid::SetNpadJoyAssignmentModeDual(*(unsigned int const*)&data_1701e90.m20);
}
}

namespace at_882aa0 {
struct C_882aa0_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_882aa0_0() {}
    C_882aa0_0(const C_882aa0_0&);
};
C_882aa0_0 f_882aa0(void* x0, void* x1) {
    C_882aa0_0 result;
    result.sub_00081b0(4609, 65536, x1);
    return result;
}
}

namespace at_882ac0 {
struct C_882ac0_1;
struct C_882ac0;
struct C_882ac0_1 {
    void sub_0007b80();
};
struct C_882ac0 {
    void sub_0882c40();
    void f_882ac0();
    char _0[0x60];
    nn::hid::VibrationTarget m60;
    char _61[0x47];
    nn::hid::VibrationTarget ma8;
    char _a9[0x47];
    nn::hid::VibrationPlayer mf0;
    char _f1[0xbf];
    nn::hid::VibrationNodeConnection m1b0;
    char _1b1[0x3f];
    nn::hid::VibrationPlayer m1f0;
    char _1f1[0xbf];
    nn::hid::VibrationNodeConnection m2b0;
    char _2b1[0x3f];
    nn::hid::VibrationPlayer m2f0;
    char _2f1[0xbf];
    nn::hid::VibrationNodeConnection m3b0;
    char _3b1[0x3f];
    nn::hid::VibrationPlayer m3f0;
    char _3f1[0xbf];
    nn::hid::VibrationNodeConnection m4b0;
    char _4b1[0x3f];
    nn::hid::VibrationPlayer m4f0;
    char _4f1[0xbf];
    nn::hid::VibrationNodeConnection m5b0;
    char _5b1[0x3f];
    void* m5f0;
    void* m5f8;
    char _600[0x8];
    void* m608;
    void* m610;
    char _618[0x8];
    nn::hid::VibrationWriter m620;
    char _621[0x3f];
    nn::hid::VibrationMixer m660;
    char _661[0x3f];
    nn::hid::VibrationNodeConnection m6a0;
    char _6a1[0x37];
    nn::hid::VibrationNodeConnection m6d8;
    char _6d9[0x37];
    nn::hid::VibrationNodeConnection m710;
    char _711[0x3f];
    C_882ac0_1 m750;
    char _751[0x7f];
    Owner* m7d0;
    char _7d8[0x8];
    Owner* m7e0;
    char _7e8[0x44];
    unsigned char m82c;
};
void C_882ac0::f_882ac0() {
    if (m82c != 0) {
        sub_0882c40();
    }
    Owner* x20_1 = m7e0;
    m82c = 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m7d0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m750.sub_0007b80();
    nn::hid::VibrationNodeConnection* x20_3 = &m6d8;
    m710.~VibrationNodeConnection();
    x20_3->~VibrationNodeConnection();
    m6a0.~VibrationNodeConnection();
    m660.~VibrationMixer();
    m620.~VibrationWriter();
    void* x0_8 = m608;
    if (x0_8) {
        m610 = x0_8;
        ::operator delete(x0_8);
    }
    void* x0_9 = m5f0;
    if (x0_9) {
        m5f8 = x0_9;
        ::operator delete(x0_9);
    }
    nn::hid::VibrationPlayer* x20_4 = &mf0;
    nn::hid::VibrationPlayer* x21_1 = &m4f0;
    m5b0.~VibrationNodeConnection();
    x21_1->~VibrationPlayer();
    nn::hid::VibrationPlayer* x21_2 = &m3f0;
    m4b0.~VibrationNodeConnection();
    x21_2->~VibrationPlayer();
    nn::hid::VibrationPlayer* x21_3 = &m2f0;
    m3b0.~VibrationNodeConnection();
    x21_3->~VibrationPlayer();
    nn::hid::VibrationPlayer* x21_4 = &m1f0;
    m2b0.~VibrationNodeConnection();
    x21_4->~VibrationPlayer();
    m1b0.~VibrationNodeConnection();
    x20_4->~VibrationPlayer();
    nn::hid::VibrationTarget* x20_5 = &m60;
    ma8.~VibrationTarget();
    x20_5->~VibrationTarget();
}
}

namespace at_882da0 {
struct C_882da0_0 {
    nn::hid::VibrationPlayer* m0;
};
void f_882da0(C_882da0_0* x0, C_882da0_0* x1) {
    if (x0 != x1) {
        if (x0->m0->IsPlaying() >> 0 & 1) {
            x0->m0->Stop();
            x0->m0->Unload();
        }
        C_882da0_0* x20_2 = x0 + 1;
        while (x1 != x20_2) {
            if (x20_2->m0->IsPlaying() >> 0 & 1) {
                x20_2->m0->Stop();
                x20_2->m0->Unload();
            }
            x20_2 = x20_2 + 1;
        }
    }
}
}

namespace at_883930 {
struct C_883930_1;
struct C_883930;
struct C_883930_1 {
};
struct C_883930 {
    void f_883930();
    char _0[0x7e8];
    C_883930_1 m7e8;
    char _7e9[0x44];
    unsigned char m82d;
};
void lib__ZN2nn3hid13VibrationNode6UpdateEv() __asm__("_ZN2nn3hid13VibrationNode6UpdateEv");
void C_883930::f_883930() {
    while (m82d != 0) {
        nn::os::WaitTimerEvent((nn::os::TimerEventType*)&m7e8);
        lib__ZN2nn3hid13VibrationNode6UpdateEv();
    }
    nn::os::StopTimerEvent((nn::os::TimerEventType*)&m7e8);
    nn::os::FinalizeTimerEvent((nn::os::TimerEventType*)&m7e8);
}
}

namespace at_884390 {
struct C_884390_0;
struct C_884390_1;
struct C_884390_2;
struct C_884390_0 {
    char _0[0xfc];
    unsigned mfc;
};
struct C_884390_1 {
    C_884390_0* m0;
};
struct C_884390_2 {
    C_884390_1* m0;
    C_884390_1* m8;
};
extern C_884390_2 data_1cb2068;
void f_884390(unsigned p0) {
    C_884390_0* x0_3;
    C_884390_1* x20_1;
    C_884390_1* x21_1;
    x20_1 = data_1cb2068.m0;
    x21_1 = data_1cb2068.m8;
    if (x20_1 == x21_1) {
        goto L8843e0;
    }
n1:;
L8843b8:;
    if (!(((nn::hid::VibrationPlayer*)x20_1->m0)->nn::hid::VibrationPlayer::IsPlaying() >> 0 & 1)) {
        goto L8843d4;
    }
n2:;
    x0_3 = x20_1->m0;
    if (x0_3->mfc == p0) {
        goto L8843f0;
    }
L8843d4:;
    x20_1 = x20_1 + 1;
    if (x21_1 != x20_1) {
        goto L8843b8;
    }
L8843e0:;
    return;
L8843f0:;
    ((nn::hid::VibrationPlayer*)x0_3)->nn::hid::VibrationPlayer::Stop();
}
}

namespace at_8844e0 {
struct Own;
struct C_8844e0;
struct C_8844e0_1;
struct C_8844e0 {
    void sub_00da120() noexcept;
    void f_8844e0() noexcept;
    char _0[0x1c8];
    C_8844e0_1* m1c8;
    void* m1d0;
};
struct C_8844e0_1 {
    void sub_0fac040();
};
void C_8844e0::f_8844e0() noexcept {
    C_8844e0_1* x8_1 = m1c8;
    void* x20_1 = m1d0;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        m1c8->sub_0fac040();
    }
    sub_00da120();
}
}

namespace at_884b10 {
struct C_884b10 {
    void f_884b10();
    char _0[0x1c1];
    unsigned char m1c1;
};
unsigned sub_002b3c0();
void sub_08d2f50(unsigned, unsigned);
LOCAL void C_884b10::f_884b10() {
    [&]() INLINE noexcept { sub_08d2f50(m1c1, sub_002b3c0() & 1); }();
}
}

namespace at_884b40 {
struct C_884b40 {
    void* f_884b40();
    char _0[0x1c1];
    signed char m1c1;
};
extern char data_16fbeb4;
extern char data_1bcb240;
void* C_884b40::f_884b40() {
    unsigned long x8_1 = (long)m1c1;
    if (x8_1 <= 126) {
        return *(void**)((char*)&data_1bcb240 + (x8_1 << 3));
    }
    return &data_16fbeb4;
}
}

namespace at_886b00 {
struct C_886b00 {
    void sub_0fb5670(void*);
    void f_886b00(void* x1, float s0, float s1, float s2);
    void* m0;
    char _8[0x140];
    unsigned m148;
    unsigned short m14c;
    char _14e[0x2];
    float m150;
    float m154;
    float m158;
};
extern char data_1bc4f70;
void C_886b00::f_886b00(void* x1, float s0, float s1, float s2) {
    sub_0fb5670(x1);
    m0 = &data_1bc4f70;
    m148 = 0;
    m14c = 0;
    m150 = s0;
    m154 = s1;
    m158 = s2;
    if (s0 <= 0.0f || s1 <= 0.0f) {
        *(void**)((char*)this + 336) = (void*)0x461c4000461c4000ul;
    }
}
}

namespace at_887670 {
struct C_887670;
struct C_887670_1;
struct C_887670_2;
struct C_887670 {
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
    virtual unsigned v18(float);
    C_887670_1 f_887670();
    char _8[0x38];
    unsigned m40;
    char _44[0x108];
    unsigned char m14c;
    unsigned char m14d;
    char _14e[0xa];
    float m158;
};
struct C_887670_1 {
    C_887670_1() {}
    C_887670_1(const C_887670_1&);
    void* m0;
};
struct C_887670_2 {
    char _0[0x1d0];
    void* m1d0;
};
void sub_081c100();
void sub_081c430();
extern std::unique_ptr<Single<480>, void (*)(Single<480>*)> data_1cb24d8;
C_887670_1 C_887670::f_887670() {
    C_887670_1 result;
    if (!((C_887670_2*)single<480>(&data_1cb24d8, (void*)sub_081c100, (void*)sub_081c430))->m1d0 && (m40 & 1073741825) == 1 && m14c != 0) {
        if (m14d != 0) {
            float s0_1 = m158;
            if (!(v18(s0_1) >> 0 & 1)) {
                m14d = 0;
            }
        } else {
            if (v18(0.0f) >> 0 & 1) {
                v17();
                m14d = 1;
            }
        }
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_888040 {
struct C_888040;
struct C_888040_1;
struct C_888040 {
    Ret f_888040();
    char _0[0x8];
    C_888040_1* m8;
};
struct C_888040_1 {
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
    virtual Ret v16();
};
Ret C_888040::f_888040() {
    return m8->v16();
}
}

namespace at_8883d0 {
struct C_8883d0;
struct C_8883d0_1;
struct C_8883d0_2;
struct C_8883d0_3;
struct C_8883d0_4;
struct C_8883d0 {
    void f_8883d0(C_8883d0_3* x1);
    char _0[0x8];
    C_8883d0_1* m8;
    char _10[0x8];
    C_8883d0_4* m18;
};
struct C_8883d0_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x108];
    unsigned char m14c;
    unsigned char m14d;
};
struct C_8883d0_2 {
    unsigned m0;
};
struct C_8883d0_3 {
    C_8883d0_2* m0;
};
struct C_8883d0_4 {
    char _0[0xb0];
    unsigned mb0;
};
void C_8883d0::f_8883d0(C_8883d0_3* x1) {
    C_8883d0_2* x9_1 = x1->m0;
    C_8883d0_1* x8_1 = m8;
    if (x8_1->m40 & 1073741824) {
    } else if (x9_1) {
        x8_1->m14c = x9_1->m0 == m18->mb0;
        m8->m14d = 0;
    }
}
}

namespace at_889ff0 {
struct C_889ff0 {
    void sub_0890950();
    void f_889ff0();
    char _0[0x388];
    void* m388;
    Owner* m390;
};
void C_889ff0::f_889ff0() {
    m388 = nullptr;
    Owner* x0_1 = m390;
    m390 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_0890950();
}
}

namespace at_88a8d0 {
struct C_88a8d0_0;
struct C_88a8d0_1;
struct C_88a8d0_0 {
    C_88a8d0_0() {}
    C_88a8d0_0(const C_88a8d0_0&);
    C_88a8d0_1* m0;
    void* m8;
};
struct C_88a8d0_1 {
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
void sub_094e700();
void lib_placed_sub_094e700(void*, void*, unsigned, void*) __asm__("placed:sub_094e700");
C_88a8d0_0 f_88a8d0(void* x0, unsigned long x1, void* x2) {
    C_88a8d0_0 result;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned, unsigned long))sub_094e700)((unsigned long)x0, (unsigned)x1, (unsigned long)x2));
    C_88a8d0_1* x8_1 = result.m0;
    void* x20_1 = result.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return result;
    }
    C_88a8d0_1* x0_1 = result.m0;
    x0_1->v21(0);
    return result;
}
}

namespace at_88aca0 {
struct C_88aca0 {
    void sub_08c59f0();
    void f_88aca0();
    char _0[0x384];
    unsigned char m384;
};
void C_88aca0::f_88aca0() {
    if (m384 != 0) {
        return;
    }
    sub_08c59f0();
}
}

namespace at_88acb0 {
struct C_88acb0;
struct C_88acb0_1;
struct C_88acb0 {
    void sub_08918b0();
    void f_88acb0();
    char _0[0x40];
    unsigned char m40;
    char _41[0x197];
    C_88acb0_1* m1d8;
    char _1e0[0x1a4];
    unsigned char m384;
};
struct C_88acb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
};
void C_88acb0::f_88acb0() {
    C_88acb0_1* x0_1 = m1d8;
    if (!x0_1 || !(x0_1->v3() >> 0 & 1) || !(m40 >> 4 & 1) || m384 != 0) {
        return;
    }
    sub_08918b0();
}
}

namespace at_88ad20 {
struct C_88ad20 {
    unsigned long f_88ad20();
    char _0[0x381];
    unsigned char m381;
};
unsigned long C_88ad20::f_88ad20() {
    return (unsigned long)(m381 == 0);
}
}

namespace at_88afd0 {
struct C_88afd0 {
    unsigned long f_88afd0();
    char _0[0x2e5];
    unsigned char m2e5;
};
unsigned long C_88afd0::f_88afd0() {
    return (unsigned long)(m2e5 == 0);
}
}

namespace at_88b220 {
struct C_88b220;
struct C_88b220_1;
struct C_88b220_2;
struct C_88b220 {
    C_88b220_1 f_88b220();
    char _0[0x8];
    C_88b220_2* m8;
};
struct C_88b220_1 {
    C_88b220_1() {}
    C_88b220_1(const C_88b220_1&);
    void* m0;
};
struct C_88b220_2 {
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
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    char _8[0x38];
    unsigned m40;
};
C_88b220_1 C_88b220::f_88b220() {
    C_88b220_1 result;
    C_88b220_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v120();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_88b750 {
struct C_88b750;
struct C_88b750_1;
struct C_88b750_2;
struct C_88b750 {
    C_88b750_1 f_88b750();
    char _0[0x8];
    C_88b750_2* m8;
};
struct C_88b750_1 {
    C_88b750_1() {}
    C_88b750_1(const C_88b750_1&);
    void* m0;
};
struct C_88b750_2 {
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
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    char _8[0x38];
    unsigned m40;
};
C_88b750_1 C_88b750::f_88b750() {
    C_88b750_1 result;
    C_88b750_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v43();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_88cc80 {
struct C_88cc80;
struct C_88cc80_4;
struct C_88cc80_1;
struct C_88cc80_2;
struct C_88cc80_3;
struct C_88cc80 {
    void sub_088cd30(void*, unsigned);
    void f_88cc80(void* x1, C_88cc80_2* x2, C_88cc80_3* x3);
};
struct C_88cc80_4 {
    void sub_0031100(void*);
};
struct C_88cc80_1 {
    void sub_00319f0() noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
    char _28[0x8];
    C_88cc80_4 m30;
    char _31[0x1bf];
};
struct C_88cc80_2 {
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
};
struct C_88cc80_3 {
    unsigned char m0;
};
void C_88cc80::f_88cc80(void* x1, C_88cc80_2* x2, C_88cc80_3* x3) {
    Owner* x8_5;
    C_88cc80_1 fr0;
    fr0.m0 = x2->m0;
    fr0.m8 = x2->m8;
    fr0.m10 = x2->m10;
    fr0.m18 = x2->m18;
    x8_5 = x2->m20;
    fr0.m20 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    fr0.m30.sub_0031100(x1);
    {
    auto c5_ = [&]() INLINE {
        fr0.sub_00319f0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_088cd30(&fr0, x3->m0);
    c5.on = false;
    }
    fr0.sub_00319f0();
}
}

namespace at_88d860 {
struct C_88d860;
struct C_88d860_1;
struct C_88d860_3;
struct C_88d860_2;
struct C_88d860 {
    void sub_088d8f0(void*);
    void f_88d860(void* x1, void* x2);
};
struct C_88d860_1 {
    void* m0;
};
struct C_88d860_3 {
};
struct C_88d860_2 {
    void* m0;
    char _8[0x350];
    C_88d860_3 m358;
    char _359[0x1f];
    unsigned long m378;
    unsigned m380;
};
void sub_08c3f10(unsigned, void*, void*);
extern char data_1bc59c8;
void C_88d860::f_88d860(void* x1, void* x2) {
    C_88d860_1* ar0;
    C_88d860_1* el0;
    C_88d860_2* x0_2;
    x0_2 = (C_88d860_2*)::operator new(912);
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_08c3f10((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x0_2->m378 = 0x4170000000000000ul;
    ar0 = (C_88d860_1*)&x0_2->m358;
    el0 = ar0;
    do {
        el0->m0 = nullptr;
        el0 = el0 + 1;
    } while ((void*)el0 != (void*)(ar0 + 4));
    x0_2->m380 = 0;
    x0_2->m0 = &data_1bc59c8;
    sub_088d8f0(x0_2);
}
}

namespace at_88db80 {
struct C_88db80_0;
struct C_88db80_1;
struct C_88db80_2;
struct C_88db80_0 {
    unsigned long sub_088b270();
};
struct C_88db80_1 {
    unsigned char m0;
};
struct C_88db80_2 {
    void* m0;
};
void sub_088e130();
extern char data_1bc5278;
extern C_88db80_1 data_1cb2880;
extern C_88db80_2 data_1cb2888;
extern char data_1cb28c8;
unsigned long f_88db80(void* x0, C_88db80_0* x1) {
    sub_088e130();
    if ((void*)x1 != (void*)&data_1cb28c8) {
        if (!((unsigned long)__atomic_load_n(&data_1cb2880.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2880) != 0) {
            data_1cb2888.m0 = &data_1bc5278;
            __cxa_guard_release(&data_1cb2880);
        }
        if ((void*)x1 != (void*)&data_1cb2888) {
            return x1->sub_088b270();
        }
        return 1;
    }
    return 1;
}
}

}
// family 0x0880710 _ZN3per9at_8807108C_8807108f_880710Ev
// family 0x08809b0 _ZN3per9at_8809b08C_8809b08f_8809b0Ev
// family 0x0880e40 _ZN3per9at_880e408C_880e408f_880e40Ej
// family 0x0880ea0 _ZN3per9at_880ea08C_880ea08f_880ea0Ev
// family 0x0880ef0 _ZN3per9at_880ef08f_880ef0EPNS0_10C_880ef0_0E
// family 0x0880f40 _ZN3per9at_880f408C_880f408f_880f40EPNS0_10C_880f40_7E
// family 0x08812f0 _ZN3per9at_8812f08C_8812f08f_8812f0EPNS0_10C_8812f0_1E
// family 0x0881300 _ZN3per9at_8813008f_881300Ev
// family 0x08818a0 _ZN3per9at_8818a08C_8818a08f_8818a0EPNS0_10C_8818a0_1E
// family 0x0881a20 _ZN3per9at_881a208C_881a208f_881a20EPNS0_10C_881a20_1E
// family 0x0881ab0 _ZN3per9at_881ab08C_881ab08f_881ab0EPNS0_10C_881ab0_1E
// family 0x0881cd0 _ZN3per9at_881cd08C_881cd08f_881cd0Ev
// family 0x0881d70 _ZN3per9at_881d708C_881d708f_881d70Ev
// family 0x0881f40 _ZN3per9at_881f408C_881f408f_881f40Ev
// family 0x0881fc0 _ZN3per9at_881fc08C_881fc08f_881fc0Ev
// family 0x0882110 _ZN3per9at_8821108C_8821108f_882110EPv
// family 0x0882290 _ZN3per9at_8822908C_8822908f_882290Ev
// family 0x08822b0 _ZN3per9at_8822b08C_8822b08f_8822b0EPNS0_10C_8822b0_2E
// family 0x0882360 _ZN3per9at_8823608C_8823608f_882360EPv
// family 0x0882490 _ZN3per9at_8824908C_8824908f_882490Ev
// family 0x08824f0 _ZN3per9at_8824f08C_8824f08f_8824f0Ev
// family 0x08826d0 _ZN3per9at_8826d08C_8826d08f_8826d0Ev
// family 0x0882710 _ZN3per9at_8827108f_882710Ev
// family 0x0882aa0 _ZN3per9at_882aa08f_882aa0EPvS1_
// family 0x0882ac0 _ZN3per9at_882ac08C_882ac08f_882ac0Ev
// family 0x0882da0 _ZN3per9at_882da08f_882da0EPNS0_10C_882da0_0ES2_
// family 0x0883930 _ZN3per9at_8839308C_8839308f_883930Ev
// family 0x0884390 _ZN3per9at_8843908f_884390Ej
// family 0x08844e0 _ZN3per9at_8844e08C_8844e08f_8844e0Ev
// family 0x0884b10 _ZN3per9at_884b108C_884b108f_884b10Ev
// family 0x0884b40 _ZN3per9at_884b408C_884b408f_884b40Ev
// family 0x0886b00 _ZN3per9at_886b008C_886b008f_886b00EPvfff
// family 0x0887670 _ZN3per9at_8876708C_8876708f_887670Ev
// family 0x0888040 _ZN3per9at_8880408C_8880408f_888040Ev
// family 0x08883d0 _ZN3per9at_8883d08C_8883d08f_8883d0EPNS0_10C_8883d0_3E
// family 0x0889ff0 _ZN3per9at_889ff08C_889ff08f_889ff0Ev
// family 0x088a8d0 _ZN3per9at_88a8d08f_88a8d0EPvmS1_
// family 0x088aca0 _ZN3per9at_88aca08C_88aca08f_88aca0Ev
// family 0x088acb0 _ZN3per9at_88acb08C_88acb08f_88acb0Ev
// family 0x088ad20 _ZN3per9at_88ad208C_88ad208f_88ad20Ev
// family 0x088afd0 _ZN3per9at_88afd08C_88afd08f_88afd0Ev
// family 0x088b220 _ZN3per9at_88b2208C_88b2208f_88b220Ev
// family 0x088b750 _ZN3per9at_88b7508C_88b7508f_88b750Ev
// family 0x088cc80 _ZN3per9at_88cc808C_88cc808f_88cc80EPvPNS0_10C_88cc80_2EPNS0_10C_88cc80_3E
// family 0x088d860 _ZN3per9at_88d8608C_88d8608f_88d860EPvS2_
// family 0x088db80 _ZN3per9at_88db808f_88db80EPvPNS0_10C_88db80_0E
