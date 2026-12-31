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
#include "actor/copies.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace os { struct EventType; struct MessageQueueType; struct SystemEventType; struct ThreadType; }}
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void* Allocate(unsigned long, unsigned long) noexcept; };
}}
namespace nn { namespace os {
IMPORT unsigned TryWaitEvent(nn::os::EventType*) noexcept;
IMPORT void DestroySystemEvent(nn::os::SystemEventType*) noexcept;
IMPORT void DestroyThread(nn::os::ThreadType*) noexcept;
IMPORT void SendMessageQueue(nn::os::MessageQueueType*, unsigned long) noexcept;
IMPORT void SetThreadName(nn::os::ThreadType*, char const*) noexcept;
IMPORT void SignalEvent(nn::os::EventType*) noexcept;
IMPORT void StartThread(nn::os::ThreadType*) noexcept;
IMPORT void WaitThread(nn::os::ThreadType*) noexcept;
}}
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; ~mutex(); };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_9104d0 {
struct C_9104d0_4;
struct C_9104d0;
struct C_9104d0_1;
struct C_9104d0_2;
struct C_9104d0_3;
struct C_9104d0_4 {
};
struct C_9104d0 {
    void f_9104d0() noexcept;
    char _0[0x10];
    C_9104d0_3* m10;
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
    char _1b[0x2d];
    void* m48;
    void* m50;
    C_9104d0_4 m58;
    char _59[0x1e7];
    void* m240;
    void* m248;
    char _250[0x8];
    C_9104d0_1* m258;
    C_9104d0_1* m260;
    char _268[0x8];
    C_9104d0_2* m270;
    C_9104d0_2* m278;
};
struct C_9104d0_1 {
    char _0[0x40];
};
struct C_9104d0_2 {
    char _0[0x40];
};
struct C_9104d0_3 {
    void sub_090eda0() noexcept;
};
void lib__ZN5movie6BufferD1Ev(void*) noexcept __asm__("_ZN5movie6BufferD1Ev");
void C_9104d0::f_9104d0() noexcept {
    m19 = 1;
    if (m1a != 0) {
        if (m18 != 0) {
            nn::os::WaitThread((nn::os::ThreadType*)&m58);
            m18 = 0;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)&m58);
        m1a = 0;
    }
    void* x0_3 = m48;
    m48 = nullptr;
    if (x0_3) {
        ((void (*)(unsigned long))m50)((unsigned long)x0_3);
    }
    m248 = m240;
    C_9104d0_1* x21_1 = m258;
    C_9104d0_1* x8_5 = m260;
    if (x8_5 != x21_1) {
        C_9104d0_1* x20_2 = x8_5 - 1;
        lib__ZN5movie6BufferD1Ev(x20_2);
        if (x20_2 != x21_1) {
            do {
                x20_2 = x20_2 - 1;
                lib__ZN5movie6BufferD1Ev(x20_2);
            } while (x21_1 != x20_2);
        }
    }
    m260 = x21_1;
    C_9104d0_2* x21_2 = m270;
    C_9104d0_2* x8_6 = m278;
    if (x8_6 != x21_2) {
        C_9104d0_2* x20_3 = x8_6 - 1;
        lib__ZN5movie6BufferD1Ev(x20_3);
        if (x20_3 != x21_2) {
            do {
                x20_3 = x20_3 - 1;
                lib__ZN5movie6BufferD1Ev(x20_3);
            } while (x21_2 != x20_3);
        }
    }
    C_9104d0_3* x20_4 = m10;
    m278 = x21_2;
    m10 = nullptr;
    if (!x20_4) {
        return;
    }
    x20_4->sub_090eda0();
    ::operator delete(x20_4);
}
}

namespace at_911170 {
struct C_911170;
struct C_911170_1;
struct C_911170_2;
struct C_911170_3;
struct C_911170 {
    void f_911170(unsigned p1, C_911170_3* x2);
    C_911170_1* m0;
    char _8[0xbb8];
    void* mbc0;
};
struct C_911170_1 {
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
    virtual unsigned v10(void*);
    virtual void v11();
    virtual void v12(void*);
};
struct C_911170_2 {
    char _0[0x40];
};
struct C_911170_3 {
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
    virtual unsigned v10(unsigned, void*);
    virtual void v11(unsigned, unsigned, unsigned, void*, unsigned);
};
void lib__ZN5movie6Buffer8SetRangeEii(void*, unsigned, unsigned) __asm__("_ZN5movie6Buffer8SetRangeEii");
void lib__ZN5movie6BufferC1Ev(void*) __asm__("_ZN5movie6BufferC1Ev");
void lib__ZN5movie6BufferD1Ev(void*) noexcept __asm__("_ZN5movie6BufferD1Ev");
unsigned lib__ZNK5movie6Buffer4SizeEv(void*) __asm__("_ZNK5movie6Buffer4SizeEv");
unsigned lib__ZNK5movie6Buffer6OffsetEv(void*) __asm__("_ZNK5movie6Buffer6OffsetEv");
void C_911170::f_911170(unsigned p1, C_911170_3* x2) {
    unsigned x0_13;
    C_911170_1* x0_15;
    C_911170_1* x0_5;
    unsigned x0_8;
    C_911170_1* x0_9;
    unsigned x22_1;
    unsigned x23_1;
    void* x4_1;
    C_911170_2 fr0;
    lib__ZN5movie6BufferC1Ev(&fr0);
    if (x2->v10(p1, &fr0) != 0) {
        goto L911250;
    }
n1:;
    {
    auto c10_ = [&]() INLINE {
        lib__ZN5movie6BufferD1Ev(&fr0);
    };
    lib__ZN5movie6Buffer8SetRangeEii(&fr0, 0, 0);
    Guard<decltype(c10_)> c10{c10_, true};
    c10.on = false;
    }
    x0_5 = m0;
    if (x0_5->v10(&fr0) != 0) {
        goto L911270;
    }
n2:;
    {
    auto c11_ = [&]() INLINE {
        lib__ZN5movie6BufferD1Ev(&fr0);
    };
    x0_8 = lib__ZNK5movie6Buffer4SizeEv(&fr0);
    Guard<decltype(c11_)> c11{c11_, true};
    c11.on = false;
    }
    if ((int)x0_8 > 0) {
        goto n3;
    }
L911270:;
    x22_1 = 4;
    goto L9111f4;
n3:;
    x22_1 = 0;
L9111f4:;
    x0_9 = m0;
    x0_9->v12(&mbc0);
    {
    auto c12_ = [&]() INLINE {
        lib__ZN5movie6BufferD1Ev(&fr0);
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x23_1 = lib__ZNK5movie6Buffer6OffsetEv(&fr0);
    x0_13 = lib__ZNK5movie6Buffer4SizeEv(&fr0);
    c12.on = false;
    }
    x4_1 = mbc0;
    x2->v11(p1, x23_1, x0_13, x4_1, x22_1);
    x0_15 = m0;
    x0_15->v11();
L911250:;
    lib__ZN5movie6BufferD1Ev(&fr0);
}
}

namespace at_912400 {
struct C_912400_1;
struct C_912400;
struct C_912400_1 {
};
struct C_912400 {
    unsigned f_912400() noexcept;
    char _0[0x470];
    void* m470;
    unsigned long m478;
    void* m480;
    unsigned char m488;
    unsigned char m489;
    char _48a[0x6];
    C_912400_1 m490;
};
void sub_0910d70();
unsigned lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(void*, void*, void*, unsigned long, void*, unsigned, unsigned) noexcept __asm__("_ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii");
extern char data_16c65ea;
extern nn::mem::StandardAllocator data_1cab190;
unsigned C_912400::f_912400() noexcept {
    unsigned long x0_4;
    unsigned x0_8;
    unsigned long x3_1;
    void* x4_1;
    x3_1 = (unsigned long)data_1cab190.Allocate((unsigned long)m470, 4096);
    x0_4 = m478;
    m478 = x3_1;
    if (x0_4 != 0) {
        goto L912494;
    }
n1:;
    if (x3_1 == 0) {
        goto L9124a4;
    }
L91243c:;
    x4_1 = m470;
    m488 = 0;
    if (lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(&m490, (void*)sub_0910d70, this, x3_1, x4_1, 12, 1) != 0) {
        goto L9124ac;
    }
n3:;
    nn::os::SetThreadName((nn::os::ThreadType*)&m490, (char const*)&data_16c65ea);
    x0_8 = 0;
    m489 = 1;
L912484:;
    return x0_8;
L912494:;
    ((void (*)(unsigned))m480)((unsigned)x0_4);
    x3_1 = m478;
    if (x3_1 != 0) {
        goto L91243c;
    }
L9124a4:;
    x0_8 = 4098;
    goto L912484;
L9124ac:;
    x0_8 = 4109;
    goto L912484;
}
}

namespace at_9124c0 {
struct C_9124c0_1;
struct C_9124c0;
struct C_9124c0_1 {
};
struct C_9124c0 {
    unsigned f_9124c0() noexcept;
    char _0[0x470];
    void* m470;
    char _478[0x1d8];
    unsigned long m650;
    void* m658;
    unsigned char m660;
    char _661[0x7];
    C_9124c0_1 m668;
};
void sub_0911290();
unsigned lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(void*, void*, void*, unsigned long, void*, unsigned, unsigned) noexcept __asm__("_ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii");
extern char data_16ba140;
extern nn::mem::StandardAllocator data_1cab190;
unsigned C_9124c0::f_9124c0() noexcept {
    unsigned long x0_4;
    unsigned x0_8;
    unsigned long x3_1;
    x3_1 = (unsigned long)data_1cab190.Allocate((unsigned long)m470, 4096);
    x0_4 = m650;
    m650 = x3_1;
    if (x0_4 != 0) {
        goto L912550;
    }
n1:;
    if (x3_1 == 0) {
        goto L912560;
    }
L9124fc:;
    if (lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(&m668, (void*)sub_0911290, this, x3_1, m470, 12, 1) != 0) {
        goto L912568;
    }
n3:;
    nn::os::SetThreadName((nn::os::ThreadType*)&m668, (char const*)&data_16ba140);
    x0_8 = 0;
    m660 = 1;
L912540:;
    return x0_8;
L912550:;
    ((void (*)(unsigned))m658)((unsigned)x0_4);
    x3_1 = m650;
    if (x3_1 != 0) {
        goto L9124fc;
    }
L912560:;
    x0_8 = 4098;
    goto L912540;
L912568:;
    x0_8 = 4109;
    goto L912540;
}
}

namespace at_912580 {
struct C_912580_1;
struct C_912580;
struct C_912580_1 {
};
struct C_912580 {
    unsigned f_912580() noexcept;
    char _0[0x470];
    void* m470;
    char _478[0x3b0];
    unsigned long m828;
    void* m830;
    unsigned char m838;
    char _839[0x7];
    C_912580_1 m840;
};
void sub_09114b0();
unsigned lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(void*, void*, void*, unsigned long, void*, unsigned, unsigned) noexcept __asm__("_ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii");
extern char data_16c0be5;
extern nn::mem::StandardAllocator data_1cab190;
unsigned C_912580::f_912580() noexcept {
    unsigned long x0_4;
    unsigned x0_8;
    unsigned long x3_1;
    x3_1 = (unsigned long)data_1cab190.Allocate((unsigned long)m470, 4096);
    x0_4 = m828;
    m828 = x3_1;
    if (x0_4 != 0) {
        goto L912610;
    }
n1:;
    if (x3_1 == 0) {
        goto L912620;
    }
L9125bc:;
    if (lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(&m840, (void*)sub_09114b0, this, x3_1, m470, 12, 1) != 0) {
        goto L912628;
    }
n3:;
    nn::os::SetThreadName((nn::os::ThreadType*)&m840, (char const*)&data_16c0be5);
    x0_8 = 0;
    m838 = 1;
L912600:;
    return x0_8;
L912610:;
    ((void (*)(unsigned))m830)((unsigned)x0_4);
    x3_1 = m828;
    if (x3_1 != 0) {
        goto L9125bc;
    }
L912620:;
    x0_8 = 4098;
    goto L912600;
L912628:;
    x0_8 = 4109;
    goto L912600;
}
}

namespace at_9128f0 {
struct C_9128f0_1;
struct C_9128f0_2;
struct C_9128f0;
struct C_9128f0_1 {
};
struct C_9128f0_2 {
};
struct C_9128f0 {
    void f_9128f0();
    char _0[0x488];
    unsigned char m488;
    unsigned char m489;
    unsigned char m48a;
    char _48b[0x5];
    C_9128f0_1 m490;
    char _491[0x5ef];
    C_9128f0_2 ma80;
};
void C_9128f0::f_9128f0() {
    void* x20_1;
    if (m489 != 0) {
        m488 = 1;
        if (m48a != 0) {
            nn::os::SendMessageQueue((nn::os::MessageQueueType*)&ma80, 2);
            x20_1 = &m490;
            nn::os::WaitThread((nn::os::ThreadType*)x20_1);
        } else {
            x20_1 = &m490;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)x20_1);
        m489 = 0;
    }
}
}

namespace at_912950 {
struct C_912950_1;
struct C_912950_2;
struct C_912950;
struct C_912950_1 {
};
struct C_912950_2 {
};
struct C_912950 {
    void f_912950();
    char _0[0x660];
    unsigned char m660;
    unsigned char m661;
    char _662[0x6];
    C_912950_1 m668;
    char _669[0x467];
    C_912950_2 mad0;
};
void C_912950::f_912950() {
    void* x20_1;
    if (m660 != 0) {
        if (m661 != 0) {
            nn::os::SendMessageQueue((nn::os::MessageQueueType*)&mad0, 4);
            x20_1 = &m668;
            nn::os::WaitThread((nn::os::ThreadType*)x20_1);
        } else {
            x20_1 = &m668;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)x20_1);
        m660 = 0;
    }
}
}

namespace at_9129b0 {
struct C_9129b0;
struct C_9129b0_1;
struct C_9129b0_2;
struct C_9129b0 {
    void f_9129b0();
    char _0[0x430];
    C_9129b0_1* m430;
    C_9129b0_2* m438;
};
struct C_9129b0_1 {
    void sub_09104d0();
    void sub_09109d0();
    void sub_0910ae0();
    void sub_0912a40();
};
struct C_9129b0_2 {
    void sub_0912bb0();
    void sub_0915a40();
    void sub_0915b50();
};
void C_9129b0::f_9129b0() {
    C_9129b0_1* x0_1 = m430;
    if (x0_1) {
        x0_1->sub_09109d0();
        m430->sub_0910ae0();
        m430->sub_09104d0();
    }
    C_9129b0_2* x0_4 = m438;
    if (x0_4) {
        x0_4->sub_0915b50();
        m438->sub_0915a40();
    }
    C_9129b0_1* x20_1 = m430;
    m430 = nullptr;
    if (x20_1) {
        x20_1->sub_0912a40();
        ::operator delete(x20_1);
    }
    C_9129b0_2* x20_2 = m438;
    m438 = nullptr;
    if (!x20_2) {
        return;
    }
    x20_2->sub_0912bb0();
    ::operator delete(x20_2);
}
}

namespace at_912a40 {
struct C_912a40;
struct C_912a40_1;
struct C_912a40_2;
struct C_912a40_3;
struct C_912a40 {
    void f_912a40() noexcept;
    char _0[0x10];
    C_912a40_3* m10;
    char _18[0x30];
    void* m48;
    void* m50;
    char _58[0x1c8];
    void* m220;
    char _228[0x18];
    void* m240;
    void* m248;
    char _250[0x8];
    C_912a40_2* m258;
    C_912a40_2* m260;
    char _268[0x8];
    C_912a40_1* m270;
    C_912a40_1* m278;
    char _280[0x8];
    void* m288;
    char _290[0x10];
    std::__1::mutex m2a0;
    char _2a1[0x4f];
    void* m2f0;
    void* m2f8;
};
struct C_912a40_1 {
    char _0[0x40];
};
struct C_912a40_2 {
    char _0[0x40];
};
struct C_912a40_3 {
    void sub_090eda0() noexcept;
};
void lib__ZN5movie6BufferD1Ev(void*) noexcept __asm__("_ZN5movie6BufferD1Ev");
void C_912a40::f_912a40() noexcept {
    void* x0_1 = m2f0;
    m2f0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m2f8)((unsigned long)x0_1);
    }
    m2a0.~mutex();
    void* x20_1 = m288;
    m288 = nullptr;
    if (x20_1) {
        lib__ZN5movie6BufferD1Ev(x20_1);
        ::operator delete(x20_1);
    }
    C_912a40_1* x21_1 = m270;
    if (x21_1) {
        C_912a40_1* x8_1 = m278;
        C_912a40_1* x0_5 = x21_1;
        if (x8_1 != x21_1) {
            C_912a40_1* x20_2 = x8_1 - 1;
            lib__ZN5movie6BufferD1Ev(x20_2);
            if (x20_2 != x21_1) {
                do {
                    x20_2 = x20_2 - 1;
                    lib__ZN5movie6BufferD1Ev(x20_2);
                } while (x21_1 != x20_2);
            }
            x0_5 = m270;
        }
        m278 = x21_1;
        ::operator delete(x0_5);
    }
    C_912a40_2* x21_2 = m258;
    if (x21_2) {
        C_912a40_2* x8_2 = m260;
        C_912a40_2* x0_8 = x21_2;
        if (x8_2 != x21_2) {
            C_912a40_2* x20_3 = x8_2 - 1;
            lib__ZN5movie6BufferD1Ev(x20_3);
            if (x20_3 != x21_2) {
                do {
                    x20_3 = x20_3 - 1;
                    lib__ZN5movie6BufferD1Ev(x20_3);
                } while (x21_2 != x20_3);
            }
            x0_8 = m258;
        }
        m260 = x21_2;
        ::operator delete(x0_8);
    }
    void* x0_9 = m240;
    if (x0_9) {
        m248 = x0_9;
        ::operator delete(x0_9);
    }
    void* x0_10 = m220;
    m220 = nullptr;
    if (x0_10) {
        delete[] (char*)x0_10;
    }
    void* x0_11 = m48;
    m48 = nullptr;
    if (x0_11) {
        ((void (*)(unsigned long))m50)((unsigned long)x0_11);
    }
    C_912a40_3* x20_4 = m10;
    m10 = nullptr;
    if (!x20_4) {
        return;
    }
    x20_4->sub_090eda0();
    ::operator delete(x20_4);
}
}

namespace at_912bb0 {
struct C_912bb0_1;
struct C_912bb0;
struct C_912bb0_1 {
    void sub_0912c70() noexcept;
};
struct C_912bb0 {
    void f_912bb0() noexcept;
    char _0[0x10];
    C_912bb0_1 m10;
    char _11[0x4f];
    void* m60;
    void* m68;
    char _70[0x8];
    std::__1::mutex m78;
    char _79[0x237];
    void* m2b0;
    void* m2b8;
};
void C_912bb0::f_912bb0() noexcept {
    void* x0_1 = m2b0;
    m2b0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m2b8)((unsigned long)x0_1);
    }
    m78.~mutex();
    void* x0_3 = m60;
    if (x0_3) {
        m68 = x0_3;
        ::operator delete(x0_3);
    }
    m10.sub_0912c70();
}
}

namespace at_912c10 {
struct C_912c10_2;
struct C_912c10_1;
struct C_912c10;
struct C_912c10_2 {
};
struct C_912c10_1 {
};
struct C_912c10 {
    void f_912c10();
    char _0[0x18];
    C_912c10_1 m18;
    char _19[0x81f];
    unsigned char m838;
    unsigned char m839;
    char _83a[0x6];
    C_912c10_2 m840;
};
void C_912c10::f_912c10() {
    void* x20_1;
    if (m838 != 0) {
        if (m839 != 0) {
            nn::os::SignalEvent((nn::os::EventType*)&m18);
            x20_1 = &m840;
            nn::os::WaitThread((nn::os::ThreadType*)x20_1);
        } else {
            x20_1 = &m840;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)x20_1);
        m838 = 0;
    }
}
}

namespace at_912cb0 {
struct C_912cb0 {
    unsigned f_912cb0();
    char _0[0x430];
    unsigned long m430;
    unsigned long m438;
    char _440[0x6e0];
    unsigned char mb20;
    unsigned char mb21;
};
void sub_090e960(unsigned);
void sub_0912a40(unsigned long);
void sub_0912bb0(unsigned long);
void sub_0915010(unsigned);
unsigned C_912cb0::f_912cb0() {
    unsigned long x0_2;
    unsigned long x0_4;
    unsigned x0_5;
    unsigned long x20_1;
    unsigned long x20_2;
    unsigned long x21_2;
    if (mb20 == 0) {
        goto L912ce8;
    }
n1:;
    x0_2 = (unsigned long)::operator new(800);
    sub_090e960((unsigned)x0_2);
    x20_1 = m430;
    m430 = x0_2;
    if (x20_1 != 0) {
        goto L912d30;
    }
L912ce8:;
    if (mb21 == 0) {
        goto L912d28;
    }
n3:;
    x0_4 = (unsigned long)::operator new(712);
    x20_2 = x0_4;
    sub_0915010((unsigned)x0_4);
    x21_2 = m438;
    m438 = x20_2;
    if (x21_2 != 0) {
        goto L912d50;
    }
L912d0c:;
    x0_5 = (x20_2 == 0 ? 4098 : 0);
L912d18:;
    return x0_5;
L912d28:;
    x0_5 = 0;
    goto L912d18;
L912d30:;
    sub_0912a40(x20_1);
    ::operator delete((void*)x20_1);
    if (m430 != 0) {
        goto L912ce8;
    }
n5:;
    x0_5 = 4098;
    goto L912d18;
L912d50:;
    sub_0912bb0(x21_2);
    ::operator delete((void*)x21_2);
    x20_2 = m438;
    goto L912d0c;
}
}

namespace at_913620 {
struct C_913620_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_913620_0() {}
    C_913620_0(const C_913620_0&);
};
C_913620_0 f_913620(void* x0, void* x1) {
    C_913620_0 result;
    result.sub_00081b0(3073, 65536, x1);
    return result;
}
}

namespace at_913640 {
struct C_913640_3;
struct C_913640;
struct C_913640_1;
struct C_913640_2;
struct C_913640_3 {
    void sub_0913810() noexcept;
};
struct C_913640 {
    void f_913640() noexcept;
    char _0[0x430];
    C_913640_2* m430;
    C_913640_1* m438;
    char _440[0x38];
    void* m478;
    void* m480;
    char _488[0x1c8];
    void* m650;
    void* m658;
    char _660[0x1c8];
    void* m828;
    void* m830;
    char _838[0x1c8];
    void* ma00;
    void* ma08;
    char _a10[0x8];
    void* ma18;
    void* ma20;
    char _a28[0x8];
    std::__1::mutex ma30;
    char _a31[0x1f];
    std::__1::mutex ma50;
    char _a51[0x27];
    void* ma78;
    char _a80[0x48];
    void* mac8;
    char _ad0[0x58];
    C_913640_3 mb28;
    char _b29[0x1f];
    std::__1::mutex* mb48;
};
struct C_913640_1 {
    void sub_0912bb0() noexcept;
};
struct C_913640_2 {
    void sub_0912a40() noexcept;
};
void C_913640::f_913640() noexcept {
    std::__1::mutex* x20_1 = mb48;
    mb48 = nullptr;
    if (x20_1) {
        x20_1->~mutex();
        ::operator delete(x20_1);
    }
    mb28.sub_0913810();
    void* x0_2 = mac8;
    mac8 = nullptr;
    if (x0_2) {
        delete[] (char*)x0_2;
    }
    void* x0_3 = ma78;
    ma78 = nullptr;
    if (x0_3) {
        delete[] (char*)x0_3;
    }
    ma50.~mutex();
    ma30.~mutex();
    void* x0_6 = ma18;
    if (x0_6) {
        ma20 = x0_6;
        ::operator delete(x0_6);
    }
    void* x0_7 = ma00;
    if (x0_7) {
        ma08 = x0_7;
        ::operator delete(x0_7);
    }
    void* x0_8 = m828;
    m828 = nullptr;
    if (x0_8) {
        ((void (*)(unsigned long))m830)((unsigned long)x0_8);
    }
    void* x0_9 = m650;
    m650 = nullptr;
    if (x0_9) {
        ((void (*)(unsigned long))m658)((unsigned long)x0_9);
    }
    void* x0_10 = m478;
    m478 = nullptr;
    if (x0_10) {
        ((void (*)(unsigned long))m480)((unsigned long)x0_10);
    }
    C_913640_1* x20_2 = m438;
    m438 = nullptr;
    if (x20_2) {
        x20_2->sub_0912bb0();
        ::operator delete(x20_2);
    }
    C_913640_2* x20_3 = m430;
    m430 = nullptr;
    if (!x20_3) {
        return;
    }
    x20_3->sub_0912a40();
    ::operator delete(x20_3);
}
}

namespace at_913780 {
struct C_913780;
struct C_913780_1;
struct C_913780 {
    void f_913780() noexcept;
    C_913780_1* m0;
    C_913780_1* m8;
};
struct C_913780_1 {
    void* m0;
};
void C_913780::f_913780() noexcept {
    C_913780_1* x20_1 = m0;
    if (x20_1) {
        C_913780_1* x8_1 = m8;
        C_913780_1* x21_1 = x8_1;
        while (x21_1 != x20_1) {
            x21_1 = (C_913780_1*)((char*)x21_1 - 16);
            void* x0_1 = x21_1->m0;
            x21_1->m0 = nullptr;
            if (x0_1) {
                ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_1);
            }
            x8_1 = x21_1;
        }
        C_913780_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_913810 {
struct C_913810;
struct C_913810_1;
struct C_913810 {
    void f_913810();
    C_913810_1* m0;
    C_913810_1* m8;
};
struct C_913810_1 {
    char _0[0x8];
};
void lib__ZN5movie9MediaDataD1Ev(void*) __asm__("_ZN5movie9MediaDataD1Ev");
void C_913810::f_913810() {
    C_913810_1* x21_1 = m0;
    if (x21_1) {
        C_913810_1* x8_1 = m8;
        C_913810_1* x0_3 = x21_1;
        if (x8_1 != x21_1) {
            C_913810_1* x20_1 = x8_1 - 1;
            lib__ZN5movie9MediaDataD1Ev(x20_1);
            if (x20_1 != x21_1) {
                do {
                    x20_1 = x20_1 - 1;
                    lib__ZN5movie9MediaDataD1Ev(x20_1);
                } while (x21_1 != x20_1);
            }
            x0_3 = m0;
        }
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_913890 {
struct C_913890_2;
struct C_913890;
struct C_913890_1;
struct C_913890_2 {
    void sub_0007b80() noexcept;
};
struct C_913890 {
    void sub_0913780() noexcept;
    void sub_0913930();
    void f_913890() noexcept;
    char _0[0x18];
    C_913890_1* m18;
    C_913890_2 m20;
    char _21[0x78];
    unsigned char m99;
};
struct C_913890_1 {
    void sub_0913640() noexcept;
};
void C_913890::f_913890() noexcept {
    C_913890_1* x20_1;
    auto cw_ = [&]() INLINE {
        m20.sub_0007b80();
        C_913890_1* x21_1e = m18;
        m18 = nullptr;
        if (x21_1e) {
            x21_1e->sub_0913640();
            ::operator delete(x21_1e);
        }
        sub_0913780();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m99 != 0) {
        cw.on = true;
        sub_0913930();
        cw.on = false;
    }
    m99 = 0;
    m20.sub_0007b80();
    x20_1 = m18;
    m18 = nullptr;
    if (x20_1) {
        x20_1->sub_0913640();
        ::operator delete(x20_1);
    }
    sub_0913780();
}
}

namespace at_913930 {
struct C_913930;
struct C_913930_1;
struct C_913930_2;
struct C_913930 {
    void f_913930() noexcept;
    C_913930_2* m0;
    C_913930_2* m8;
    char _10[0x8];
    C_913930_1* m18;
    char _20[0x78];
    unsigned char m98;
    unsigned char m99;
    unsigned char m9a;
};
struct C_913930_1 {
    void sub_0912640() noexcept;
    void sub_0913640() noexcept;
};
struct C_913930_2 {
    void* m0;
};
void C_913930::f_913930() noexcept {
    if (m99 != 0) {
        if (m98 == 2) {
            if (m9a != 0) {
                m9a = 0;
            }
            m18->sub_0912640();
            C_913930_1* x20_2 = m18;
            m18 = nullptr;
            if (x20_2) {
                x20_2->sub_0913640();
                ::operator delete(x20_2);
            }
            m98 = 3;
        }
        C_913930_2* x20_1 = m0;
        C_913930_2* x8_3 = m8;
        if (x8_3 != x20_1) {
            C_913930_2* x21_1 = x8_3;
            do {
                x21_1 = (C_913930_2*)((char*)x21_1 - 16);
                void* x0_1 = x21_1->m0;
                x21_1->m0 = nullptr;
                if (x0_1) {
                    ((void (*)(unsigned long))*(void**)((char*)x8_3 - 8))((unsigned long)x0_1);
                }
                x8_3 = x21_1;
            } while (x20_1 != x21_1);
        }
        m8 = x20_1;
        m99 = 0;
    }
}
}

namespace at_914070 {
struct C_914070;
struct C_914070_1;
struct C_914070_2;
struct C_914070_3;
struct C_914070 {
    void f_914070();
    void* m0;
    void* m8;
};
struct C_914070_1 {
    void sub_09140d0(void*);
    char _0[0x8];
};
struct C_914070_2 {
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
    char _19[0x7];
};
struct C_914070_3 {
    unsigned char m0;
};
void lib__ZNSt3__16futureIvED1Ev(void*) __asm__("_ZNSt3__16futureIvED1Ev");
extern char data_1cb26d8;
extern C_914070_3 data_1cb2771;
void C_914070::f_914070() {
    C_914070_1 fr28;
    C_914070_2 fr8;
    if (data_1cb2771.m0 != 0) {
        fr8.m0 = &data_1cb26d8;
        fr8.m8 = m0;
        fr8.m10 = m8;
        fr8.m18 = 0;
        fr28.sub_09140d0(&fr8);
        lib__ZNSt3__16futureIvED1Ev(&fr28);
    }
}
}

namespace at_9146f0 {
struct C_9146f0;
struct C_9146f0_1;
struct C_9146f0_2;
struct C_9146f0 {
    void f_9146f0(C_9146f0_2* x1);
    char _0[0x20];
    C_9146f0_1* m20;
};
struct C_9146f0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};
struct C_9146f0_2 {
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
};
extern char data_1bdace0;
void C_9146f0::f_9146f0(C_9146f0_2* x1) {
    m20 = nullptr;
    C_9146f0_1* x0_2 = (C_9146f0_1*)::operator new(48);
    x0_2->m0 = &data_1bdace0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    m20 = x0_2;
}
}

namespace at_914760 {
struct C_914760;
struct C_914760_1;
struct C_914760 {
    void f_914760(C_914760_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};
struct C_914760_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};
extern char data_1bdace0;
void C_914760::f_914760(C_914760_1* x1) {
    x1->m0 = &data_1bdace0;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    x1->m20 = m20;
}
}

namespace at_9147b0 {
struct C_9147b0_2;
struct C_9147b0;
struct C_9147b0_1;
struct C_9147b0_2 {
};
struct C_9147b0 {
    void f_9147b0();
    char _0[0x8];
    C_9147b0_1* m8;
    C_9147b0_2 m10;
    char _11[0xf];
    unsigned char m20;
};
struct C_9147b0_1 {
    void sub_09147d0(void*, unsigned);
};
void C_9147b0::f_9147b0() {
    m8->sub_09147d0(&m10, m20);
}
}

namespace at_914f10 {
struct C_914f10;
struct C_914f10_1;
struct C_914f10_2;
struct C_914f10_3;
struct C_914f10 {
    void* f_914f10(C_914f10_2* x1, unsigned long x2, void* x3, void* x4);
    char _0[0x8];
    C_914f10_3* m8;
};
struct C_914f10_1 {
    void* m0;
};
struct C_914f10_2 {
    void* m0;
};
struct C_914f10_3 {
    void* m0;
};
void lib__ZN2nn2fs8ReadFileEPmNS0_10FileHandleElPvm(void*, void*, unsigned long, void*, void*) noexcept __asm__("_ZN2nn2fs8ReadFileEPmNS0_10FileHandleElPvm");
void* C_914f10::f_914f10(C_914f10_2* x1, unsigned long x2, void* x3, void* x4) {
    C_914f10_1 fr8;
    void* x0_2 = nullptr;
    fr8.m0 = nullptr;
    if (!(x2 >> 63 & 1) && x1 && x3 && x4) {
        void* x1_1 = x1->m0;
        if (x1_1 == m8->m0) {
            lib__ZN2nn2fs8ReadFileEPmNS0_10FileHandleElPvm(&fr8, x1_1, x2, x3, x4);
            x0_2 = fr8.m0;
        } else {
            x0_2 = nullptr;
        }
    }
    return x0_2;
}
}

namespace at_914f70 {
struct C_914f70;
struct C_914f70_1;
struct C_914f70_2;
struct C_914f70 {
    unsigned f_914f70(C_914f70_2* x1);
    char _0[0x8];
    C_914f70_1* m8;
};
struct C_914f70_1 {
    void* m0;
};
struct C_914f70_2 {
    void* m0;
};
void lib__ZN2nn2fs9CloseFileENS0_10FileHandleE(void*, void*) __asm__("_ZN2nn2fs9CloseFileENS0_10FileHandleE");
unsigned C_914f70::f_914f70(C_914f70_2* x1) {
    void* x0_1;
    C_914f70_1* x0_2;
    unsigned x0_3;
    if (!x1) {
        goto L914fb8;
    }
n1:;
    x0_1 = x1->m0;
    if (x0_1 != m8->m0) {
        goto L914fb8;
    }
n2:;
    lib__ZN2nn2fs9CloseFileENS0_10FileHandleE(x0_1, x1);
    x0_2 = m8;
    if (!x0_2) {
        goto L914fa8;
    }
n3:;
    ::operator delete(x0_2);
L914fa8:;
    x0_3 = 1;
L914fac:;
    return x0_3;
L914fb8:;
    x0_3 = 0;
    goto L914fac;
}
}

namespace at_914fc0 {
struct C_914fc0;
struct C_914fc0_1;
struct C_914fc0_2;
struct C_914fc0_3;
struct C_914fc0 {
    void f_914fc0(C_914fc0_1* x1, C_914fc0_2* x2);
    char _0[0x8];
    C_914fc0_3* m8;
    void* m10;
};
struct C_914fc0_1 {
    void* m0;
};
struct C_914fc0_2 {
    void* m0;
};
struct C_914fc0_3 {
    void* m0;
};
void C_914fc0::f_914fc0(C_914fc0_1* x1, C_914fc0_2* x2) {
    if ((x1 || x2) && (void*)x1->m0 == (void*)m8->m0) {
        x2->m0 = m10;
    }
}
}

namespace at_9150b0 {
struct C_9150b0_1;
struct C_9150b0_2;
struct C_9150b0;
struct C_9150b0_1 {
    void sub_09151c0() noexcept;
};
struct C_9150b0_2 {
};
struct C_9150b0 {
    unsigned f_9150b0(void* x1, void* x2) noexcept;
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
    void* m20;
    void* m28;
    char _30[0x28];
    void* m58;
    C_9150b0_1 m60;
    char _61[0x37];
    void* m98;
    void* ma0;
    unsigned char ma8;
    char _a9[0x7];
    void* mb0;
    void* mb8;
    void* mc0;
    unsigned char mc8;
    char _c9[0x7];
    void* md0;
    unsigned char md8;
    char _d9[0x7];
    void* me0;
    void* me8;
    C_9150b0_2 mf0;
    char _f1[0x1bf];
    unsigned long m2b0;
    void* m2b8;
    unsigned short m2c0;
    unsigned char m2c2;
};
void sub_0915280();
unsigned lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(void*, void*, void*, unsigned long, unsigned, unsigned, unsigned) noexcept __asm__("_ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii");
extern char data_16d0a20;
extern nn::mem::StandardAllocator data_1cab190;
unsigned C_9150b0::f_9150b0(void* x1, void* x2) noexcept {
    unsigned long x0_5;
    unsigned x0_7;
    unsigned x0_9;
    unsigned long x3_1;
    void* x8_2;
    m10 = x2;
    m18 = 0xfffffffffffffffful;
    x8_2 = m20;
    m0 = nullptr;
    m8 = nullptr;
    m58 = nullptr;
    m28 = x8_2;
    m60.sub_09151c0();
    m98 = nullptr;
    ma8 = 0;
    ma0 = nullptr;
    mb0 = x1;
    mb8 = nullptr;
    mc0 = nullptr;
    mc8 = 1;
    md0 = nullptr;
    md8 = 0;
    me0 = nullptr;
    m2c0 = 0;
    m2c2 = 0;
    me8 = nullptr;
    x3_1 = (unsigned long)data_1cab190.Allocate(262144, 4096);
    x0_5 = m2b0;
    m2b0 = x3_1;
    if (x0_5 != 0) {
        goto L915190;
    }
n1:;
    if (x3_1 == 0) {
        goto L9151a0;
    }
L91513c:;
    x0_7 = lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(&mf0, (void*)sub_0915280, this, x3_1, 262144, 12, 1);
    *(unsigned char*)((char*)this + 704) = 1;
    if (x0_7 != 0) {
        goto L9151a8;
    }
n3:;
    nn::os::SetThreadName((nn::os::ThreadType*)&mf0, (char const*)&data_16d0a20);
    x0_9 = 0;
L915180:;
    return x0_9;
L915190:;
    ((void (*)(unsigned))m2b8)((unsigned)x0_5);
    x3_1 = m2b0;
    if (x3_1 != 0) {
        goto L91513c;
    }
L9151a0:;
    x0_9 = 4098;
    goto L915180;
L9151a8:;
    x0_9 = 4096;
    goto L915180;
}
}

namespace at_915a40 {
struct C_915a40_1;
struct C_915a40;
struct C_915a40_1 {
};
struct C_915a40 {
    void f_915a40() noexcept;
    char _0[0xf0];
    C_915a40_1 mf0;
    char _f1[0x1bf];
    void* m2b0;
    void* m2b8;
    unsigned char m2c0;
    unsigned char m2c1;
    unsigned char m2c2;
};
void C_915a40::f_915a40() noexcept {
    if (m2c0 != 0) {
        if (m2c1 != 0) {
            m2c2 = 1;
            nn::os::WaitThread((nn::os::ThreadType*)&mf0);
            *(unsigned short*)((char*)this + 705) = 0;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)&mf0);
        m2c0 = 0;
    }
    void* x0_3 = m2b0;
    m2b0 = nullptr;
    if (x0_3) {
        ((void (*)(unsigned long))m2b8)((unsigned long)x0_3);
    }
}
}

namespace at_915ac0 {
struct C_915ac0_1;
struct C_915ac0_2;
struct C_915ac0;
struct C_915ac0_1 {
    void sub_0915d70(unsigned, unsigned);
};
struct C_915ac0_2 {
};
struct C_915ac0 {
    void f_915ac0(unsigned p1, unsigned p2);
    char _0[0x10];
    C_915ac0_1 m10;
    char _11[0x47];
    void* m58;
    char _60[0x18];
    std::__1::mutex m78;
    char _79[0x27];
    unsigned ma0;
    unsigned ma4;
    unsigned char ma8;
    char _a9[0x1f];
    unsigned char mc8;
    char _c9[0x7];
    void* md0;
    char _d8[0x18];
    C_915ac0_2 mf0;
    char _f1[0x1d0];
    unsigned char m2c1;
};
void C_915ac0::f_915ac0(unsigned p1, unsigned p2) {
    m78.lock();
    ma0 = p1;
    ma4 = p2;
    m58 = nullptr;
    mc8 = 1;
    ma8 = 0;
    md0 = nullptr;
    auto cw_ = [&]() INLINE {
        m78.unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m10.sub_0915d70(p1, p2);
    cw.on = false;
    if (m2c1 == 0) {
        nn::os::StartThread((nn::os::ThreadType*)&mf0);
        m2c1 = 1;
    }
    m78.unlock();
}
}

namespace at_915e70 {
unsigned f_915e70(float s0, float s1, float s2, float s3) {
    unsigned x8_5;
    float s1_1 = s0 + s1;
    float s3_1 = s2 + s3;
    if (vabds_f32(s3_1, s1_1) < 9.999999747378752e-05f) {
        x8_5 = (s0 == s2 ? 0 : (s0 < s2 ? 0xffffffff : 1));
    } else {
        if (s1_1 == s3_1) {
            x8_5 = 0;
        } else {
            x8_5 = (s1_1 < s3_1 ? 0xffffffff : 1);
        }
    }
    return (int)x8_5 > 0;
}
}

namespace at_915f60 {
struct C_915f60_3;
struct C_915f60;
struct C_915f60_1;
struct C_915f60_2;
struct C_915f60_3 {
};
struct C_915f60 {
    void f_915f60();
    char _0[0xd8];
    C_915f60_3 md8;
    char _d9[0xf];
    C_915f60_2* me8;
    void* mf0;
};
struct C_915f60_1 {
    void sub_0915fd0(void*);
    void sub_09160f0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    float m20;
    char _24[0x4];
};
struct C_915f60_2 {
    C_915f60_2* m0;
    char _8[0x10];
    void* m18;
};
void C_915f60::f_915f60() {
    C_915f60_1 fr8;
    if (mf0) {
        C_915f60_2* x20_1 = me8;
        if (x20_1) {
            do {
                void* x0_1 = x20_1->m18;
                if (x0_1) {
                    ::operator delete(x0_1);
                }
                x20_1 = x20_1->m0;
            } while (x20_1);
        }
        fr8.m10 = nullptr;
        fr8.m18 = nullptr;
        fr8.m20 = 1.0f;
        fr8.m0 = nullptr;
        fr8.m8 = nullptr;
        fr8.sub_0915fd0(&md8);
        fr8.sub_09160f0();
    }
}
}

namespace at_915fd0 {
struct C_915fd0;
struct C_915fd0_1;
struct C_915fd0_2;
struct C_915fd0 {
    void f_915fd0(C_915fd0_2* x1);
    unsigned long m0;
    unsigned long m8;
    C_915fd0_1* m10;
    void* m18;
    unsigned m20;
};
struct C_915fd0_1 {
    char _0[0x8];
    unsigned long m8;
};
struct C_915fd0_2 {
    unsigned long m0;
    unsigned long m8;
    C_915fd0_1* m10;
    void* m18;
    unsigned m20;
};
void C_915fd0::f_915fd0(C_915fd0_2* x1) {
    unsigned long x21_1 = m0;
    m0 = 0;
    unsigned long x8_1 = x1->m0;
    x1->m0 = 0;
    unsigned long x0_1 = m0;
    m0 = x8_1;
    if (x0_1 != 0) {
        ::operator delete((void*)x0_1);
    }
    unsigned long x0_2 = x1->m0;
    x1->m0 = x21_1;
    if (x0_2 != 0) {
        ::operator delete((void*)x0_2);
    }
    unsigned long x8_2 = m8;
    m8 = x1->m8;
    x1->m8 = x8_2;
    C_915fd0_1* x10_1 = m10;
    m10 = x1->m10;
    x1->m10 = x10_1;
    void* x10_2 = m18;
    m18 = x1->m18;
    x1->m18 = x10_2;
    unsigned x10_3 = m20;
    m20 = x1->m20;
    x1->m20 = x10_3;
    if (m18) {
        unsigned long x10_6 = m10->m8;
        unsigned long x11_4 = m8;
        unsigned long x12_1 = x11_4 - 1;
        if ((x12_1 & x11_4) != 0) {
            if (x10_6 >= x11_4) {
                x10_6 = x10_6 - x10_6 / x11_4 * x11_4;
            }
        } else {
            x10_6 = x12_1 & x10_6;
        }
        *(void**)((char*)m0 + (x10_6 << 3)) = &m10;
    }
    if (x1->m18) {
        unsigned long x9_6 = x1->m10->m8;
        unsigned long x10_7 = x1->m8;
        unsigned long x11_6 = x10_7 - 1;
        if ((x11_6 & x10_7) != 0) {
            if (x9_6 >= x10_7) {
                x9_6 = x9_6 - x9_6 / x10_7 * x10_7;
            }
        } else {
            x9_6 = x11_6 & x9_6;
        }
        *(void**)((char*)x1->m0 + (x9_6 << 3)) = &x1->m10;
    }
}
}

namespace at_9173b0 {
struct C_9173b0 {
    void sub_0915ed0(unsigned);
    void f_9173b0();
    char _0[0x38];
    unsigned m38;
};
void C_9173b0::f_9173b0() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) != 0) {
        sub_0915ed0(2);
        return;
    }
}
}

namespace at_9173d0 {
struct C_9173d0 {
    unsigned long f_9173d0();
    char _0[0x13a];
    unsigned char m13a;
};
unsigned long C_9173d0::f_9173d0() {
    return (unsigned long)(m13a == 2);
}
}

namespace at_917420 {
struct C_917420_0 {
    void* m0;
};
unsigned long f_917420(C_917420_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 56)) + 314);
}
}

namespace at_917440 {
struct C_917440_0;
struct C_917440_1;
struct C_917440_0 {
    char _0[0x38];
    unsigned m38;
};
struct C_917440_1 {
    void* m0;
};
void sub_0915ed0(void*, unsigned);
void f_917440(C_917440_1* x0) {
    C_917440_0* x0_1 = (C_917440_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (__atomic_load_n(&x0_1->m38, __ATOMIC_ACQUIRE) != 0) {
        sub_0915ed0(x0_1, 2);
        return;
    }
}
}

namespace at_917470 {
struct C_917470_0 {
    void* m0;
};
unsigned long f_917470(C_917470_0* x0) {
    return (unsigned long)(*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 314) == 2);
}
}

namespace at_917490 {
struct C_917490_4;
struct C_917490_3;
struct C_917490;
struct C_917490_1;
struct C_917490_2;
struct C_917490_4 {
    void sub_09160f0();
};
struct C_917490_3 {
};
struct C_917490 {
    void sub_0915f60();
    void f_917490();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_917490_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x5f];
    C_917490_3 ma0;
    char _a1[0x1f];
    C_917490_1* mc0;
    char _c8[0x10];
    C_917490_4 md8;
    char _d9[0x27];
    void* m100;
    void* m108;
    char _110[0x10];
    void* m120;
    void* m128;
    char _130[0x10];
    void* m140;
    void* m148;
    void* m150;
};
struct C_917490_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_917490_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bdadb8;
void C_917490::f_917490() {
    m0 = &data_1bdadb8;
    m140 = ((char*)&data_1bdadb8 + 144);
    m148 = ((char*)&data_1bdadb8 + 240);
    m150 = ((char*)&data_1bdadb8 + 312);
    sub_0915f60();
    void* x0_1 = m120;
    if (x0_1) {
        m128 = x0_1;
        ::operator delete(x0_1);
    }
    void* x0_2 = m100;
    if (x0_2) {
        m108 = x0_2;
        ::operator delete(x0_2);
    }
    md8.sub_09160f0();
    C_917490_1* x0_4p = mc0;
    if ((void*)&ma0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_9177f0 {
struct C_9177f0;
struct C_9177f0_1;
struct C_9177f0 {
    void sub_0918450(unsigned long);
    void f_9177f0(unsigned long x1);
    C_9177f0_1* m0;
    C_9177f0_1* m8;
    void* m10;
};
struct C_9177f0_1 {
    void* m0;
    void* m8;
};
void C_9177f0::f_9177f0(unsigned long x1) {
    C_9177f0_1* x8_1;
    C_9177f0_1* x8_3;
    unsigned long x9_1;
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
    auto cw_ = [&]() INLINE {
        C_9177f0_1* x0_2e = m0;
        if (x0_2e) {
            m8 = x0_2e;
            ::operator delete(x0_2e);
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 != 0) {
        cw.on = true;
        sub_0918450(x1);
        cw.on = false;
        x8_1 = m8;
        if (!(x1 >> 0 & 1)) {
            x9_1 = x1;
        } else {
            x8_1->m0 = nullptr;
            x8_1 = &(*(C_9177f0_1*)((char*)m8 + 8));
            x9_1 = x1 - 1;
            m8 = x8_1;
        }
        if (x1 != 1) {
            do {
                x8_1->m0 = nullptr;
                x8_3 = m8;
                m8 = &(*(C_9177f0_1*)((char*)x8_3 + 8));
                x8_3->m8 = nullptr;
                x8_1 = &(*(C_9177f0_1*)((char*)m8 + 8));
                x9_1 = x9_1 - 2;
                m8 = x8_1;
            } while (x9_1 != 0);
        }
    }
}
}

namespace at_9183f0 {
struct C_9183f0_0;
struct C_9183f0_1;
struct C_9183f0_2;
struct C_9183f0_3;
struct C_9183f0_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_9183f0_1 {
    void* m0;
};
struct C_9183f0_2 {
    C_9183f0_3* m0;
};
struct C_9183f0_3 {
    char _0[0x30];
    void* m30;
};
C_9183f0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_9183f0(C_9183f0_2* x0, void* x1, unsigned p2) {
    unsigned char frc_; C_9183f0_0& frc = *(C_9183f0_0*)&frc_;
    frc.m0 = p2;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)x1, (unsigned long)&frc) & 1;
    }
    C_9183f0_1* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_918450 {
struct C_918450 {
    unsigned long f_918450(unsigned long x1);
    unsigned long m0;
    unsigned long m8;
    void* m10;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv");
unsigned long C_918450::f_918450(unsigned long x1) {
    if (x1 >> 61 == 0) {
        unsigned long x20_1 = x1 << 3;
        unsigned long x0_2 = (unsigned long)::operator new(x20_1);
        m0 = x0_2;
        m8 = x0_2;
        m10 = (void*)((char*)x0_2 + x20_1);
        return x0_2;
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(this);
}
}

namespace at_918d30 {
struct C_918d30_5;
struct C_918d30_6;
struct C_918d30_7;
struct C_918d30_8;
struct C_918d30;
struct C_918d30_1;
struct C_918d30_2;
struct C_918d30_3;
struct C_918d30_4;
struct C_918d30_5 {
};
struct C_918d30_6 {
};
struct C_918d30_7 {
};
struct C_918d30_8 {
};
struct C_918d30 {
    void f_918d30();
    unsigned long m0;
    float m8;
    unsigned short mc;
    unsigned char me;
    char _f[0x1];
    C_918d30_5 m10;
    char _11[0x1f];
    C_918d30_1* m30;
    char _38[0x8];
    C_918d30_6 m40;
    char _41[0x1f];
    C_918d30_2* m60;
    char _68[0x8];
    C_918d30_7 m70;
    char _71[0x1f];
    C_918d30_3* m90;
    char _98[0x8];
    C_918d30_8 ma0;
    char _a1[0x1f];
    C_918d30_4* mc0;
};
struct C_918d30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_918d30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_918d30_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_918d30_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_918d30::f_918d30() {
    m0 = 0x400000003f000000ul;
    mc = 0;
    me = 0;
    m8 = 1.0f;
    void* x8_4 = &m10;
    C_918d30_1* x0_1p = m30;
    m30 = nullptr;
    if ((void*)x8_4 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    C_918d30_2* x0_2p = m60;
    m60 = nullptr;
    if ((void*)&m40 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    C_918d30_3* x0_3p = m90;
    m90 = nullptr;
    if ((void*)&m70 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    C_918d30_4* x0_4p = mc0;
    mc0 = nullptr;
    if ((void*)&ma0 != (void*)x0_4p) {
        if (!x0_4p) {
            return;
        }
        x0_4p->v5();
        return;
    }
    x0_4p->v4();
}
}

namespace at_918ee0 {
struct C_918ee0;
struct C_918ee0_1;
struct C_918ee0 {
    void f_918ee0();
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_918ee0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_918ee0_1 {
    void sub_0918e40();
};
extern char data_1bdafb8;
extern char data_1bdafd0;
extern char data_1bdb018;
void C_918ee0::f_918ee0() {
    m0 = &data_1bdafd0;
    m38.~recursive_mutex();
    m20->sub_0918e40();
    m0 = &data_1bdb018;
    m8 = &data_1bdafb8;
    m10 = nullptr;
}
}

namespace at_918f30 {
struct C_918f30;
struct C_918f30_1;
struct C_918f30 {
    void f_918f30();
    void* m0;
    char _8[0x18];
    C_918f30_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_918f30_1 {
    void sub_0918e40();
};
extern char data_1bdafd0;
void C_918f30::f_918f30() {
    m0 = &data_1bdafd0;
    m38.~recursive_mutex();
    m20->sub_0918e40();
    ::operator delete(this);
}
}

namespace at_919df0 {
struct C_919df0 {
    void f_919df0();
    char _0[0x90];
    float m90;
    float m94;
    char _98[0x28];
    void* mc0;
    char _c8[0x28];
    void* mf0;
    char _f8[0x28];
    void* m120;
};
void C_919df0::f_919df0() {
    if (!mc0 || !mf0 || !m120 || m90 <= 1.1920928955078125e-07f) {
        return;
    }
    float s0_2 = m94;
    if ((bits<unsigned>(s0_2) & 2139095040) == 2139095040 || !(s0_2 <= 0.0f)) {
        return;
    }
    m94 = 0;
}
}

namespace at_919fe0 {
struct C_919fe0;
struct C_919fe0_1;
struct C_919fe0_2;
struct C_919fe0 {
    void f_919fe0();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_919fe0_1 {
    void sub_091c390(void*);
};
struct C_919fe0_2 {
    void sub_091acc0(void*, void*);
    char _0[0x8];
    Owner* m8;
};
C_919fe0_1* sub_091c240();
void C_919fe0::f_919fe0() {
    Owner* x19_2;
    C_919fe0_1* x20_1;
    C_919fe0_2 fr0;
    x20_1 = sub_091c240();
    fr0.sub_091acc0(m8, m10);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->sub_091c390(&fr0);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_91a0b0 {
struct C_91a0b0;
struct C_91a0b0_1;
struct C_91a0b0_2;
struct C_91a0b0 {
    void f_91a0b0();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_91a0b0_1 {
    void sub_091acc0(void*, void*);
    char _0[0x8];
    Owner* m8;
};
struct C_91a0b0_2 {
    void sub_091c9b0(void*);
};
C_91a0b0_2* sub_091c240();
void C_91a0b0::f_91a0b0() {
    C_91a0b0_1 fr0;
    C_91a0b0_2* x20_1 = sub_091c240();
    fr0.sub_091acc0(m8, m10);
    x20_1->sub_091c9b0(&fr0);
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_91a550 {
struct C_91a550;
struct C_91a550_1;
struct C_91a550_2;
struct C_91a550_3;
struct C_91a550 {
    void sub_091a600();
    void sub_091aa60();
    V4 sub_091aba0();
    void f_91a550();
    char _0[0x60];
    C_91a550_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0x9f];
    C_91a550_3* m120;
    char _128[0x38];
    unsigned char m160;
    unsigned char m161;
};
struct C_91a550_1 {
    V4 m0;
};
struct C_91a550_2 {
    void sub_0917290();
    char _0[0x38];
    unsigned m38;
};
struct C_91a550_3 {
    void sub_091abc0(void*, void*);
};
void C_91a550::f_91a550() {
    if (m80 != 0 && m160 == 0 && m161 == 0) {
        sub_091a600();
    }
    C_91a550_2* x8_3 = m60;
    if (x8_3 && __atomic_load_n(&x8_3->m38, __ATOMIC_ACQUIRE) != 0) {
        m60->sub_0917290();
    }
    if (m160 == 1) {
        sub_091aa60();
        return;
    }
    C_91a550_1 fr0;
    fr0.m0 = sub_091aba0();
    m120->sub_091abc0(&nn::util::Vector3f::ConstantZero, &fr0);
}
}

namespace at_91aa60 {
struct C_91aa60;
struct C_91aa60_1;
struct C_91aa60_2;
struct C_91aa60_3;
struct C_91aa60 {
    V4 sub_091aba0() noexcept;
    V4 sub_091ac00(void*) noexcept;
    void f_91aa60() noexcept;
    char _0[0x120];
    C_91aa60_3* m120;
    char _128[0x38];
    unsigned char m160;
    char _161[0x7];
    unsigned long m168;
    unsigned long m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    unsigned long m188;
};
struct C_91aa60_1 {
    V4 m0;
};
struct C_91aa60_2 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_91aa60_3 {
    V4 sub_091abc0(void*, void*);
};
void C_91aa60::f_91aa60() noexcept {
    V4 q0;
    C_91aa60_1 fr0;
    unsigned long x8_1 = m168;
    unsigned long x9_3 = (long)(m170 - x8_1) >> 5;
    if (x9_3 <= 1) {
        fr0.m0 = sub_091aba0();
        q0 = m120->sub_091abc0(&nn::util::Vector3f::ConstantZero, &fr0);
    } else {
        unsigned long x10_1 = m188;
        if (x10_1 < x9_3) {
            C_91aa60_2* x20_1 = (C_91aa60_2*)((char*)x8_1 + (x10_1 << 5));
            *(void**)((char*)&fr0 + 8) = x20_1->m8;
            *(void**)&fr0 = x20_1->m0;
            V4 q0_2 = sub_091aba0();
            V4 q0_3 = vSub(q0_2, fr0.m0);
            V4 q0_4 = vMul(q0_3, q0_3);
            V4 q0_5 = vMix2(q0_4, q0_4, 0, 2);
            if (!(vGet(vPair2(q0_5, q0_5), 0) <= 0.02250000089406967f)) {
                q0 = sub_091ac00(&fr0);
            } else {
                unsigned long x9_4 = m188 + 1;
                m188 = x9_4;
                unsigned long x8_7 = m168;
                if (x9_4 < (unsigned long)((long)(m170 - x8_7) >> 5)) {
                    if (x20_1->m10 != 0) {
                        m160 = 2;
                    }
                } else {
                    m170 = x8_7;
                    unsigned x8_10 = m160;
                    m180 = 0;
                    m188 = 0;
                    if (x8_10 != 0) {
                        m160 = 0;
                    }
                }
                q0 = m120->sub_091abc0(&nn::util::Vector3f::ConstantZero, &fr0);
            }
        } else {
            m170 = x8_1;
            unsigned x8_5 = m160;
            m180 = 0;
            m188 = 0;
            if (x8_5 != 0) {
                m160 = 0;
            }
        }
    }
}
}

namespace at_91aba0 {
struct C_91aba0;
struct C_91aba0_1;
struct C_91aba0 {
    V4 f_91aba0() noexcept;
    char _0[0xc0];
    C_91aba0_1* mc0;
};
struct C_91aba0_1 {
    V4 sub_00e5d50();
};
V4 C_91aba0::f_91aba0() noexcept {
    return mc0->sub_00e5d50();
}
}

namespace at_91ac00 {
struct C_91ac00;
struct C_91ac00_1;
struct C_91ac00_2;
struct C_91ac00_3;
struct C_91ac00 {
    V4 sub_091aba0() noexcept;
    void f_91ac00(C_91ac00_2* x1) noexcept;
    char _0[0x98];
    float m98;
    char _9c[0x84];
    C_91ac00_3* m120;
};
struct C_91ac00_1 {
    V4 m0;
};
struct C_91ac00_2 {
    V4 m0;
};
struct C_91ac00_3 {
    void sub_091abc0(void*, void*);
};
void C_91ac00::f_91ac00(C_91ac00_2* x1) noexcept {
    C_91ac00_1 fr0;
    V4 q0_1 = sub_091aba0();
    V4 q0_3 = vMix(vSub(x1->m0, q0_1), vOne(0.0f), 0, 4, 2, 3);
    V4 q0_5 = vUnit(q0_3);
    fr0.m0 = q0_5;
    if (vGet(vDot(q0_3, q0_3), 0) == 0.0f) {
        put16(*(Wide*)&fr0.m0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        q0_5 = fr0.m0;
    }
    fr0.m0 = vMul(q0_5, vDup(vOne(m98), 0));
    m120->sub_091abc0(&fr0, x1);
}
}

namespace at_91b380 {
struct C_91b380;
struct C_91b380_1;
struct C_91b380 {
    void f_91b380(C_91b380_1* x1);
    void* m0;
    void* m8;
    void* m10;
};
struct C_91b380_1 {
    void* m0;
    void* m8;
    void* m10;
};
void C_91b380::f_91b380(C_91b380_1* x1) {
    void* x0_1 = m0;
    if (x0_1) {
        m8 = x0_1;
        ::operator delete(x0_1);
        m0 = nullptr;
        m10 = nullptr;
        m8 = nullptr;
    }
    m0 = x1->m0;
    m8 = x1->m8;
    m10 = x1->m10;
    x1->m0 = nullptr;
    x1->m10 = nullptr;
    x1->m8 = nullptr;
}
}

namespace at_91b450 {
struct C_91b450;
struct C_91b450_1;
struct C_91b450_2;
struct C_91b450 {
    void f_91b450();
    char _0[0x8];
    C_91b450_1* m8;
};
struct C_91b450_1 {
    char _0[0x184];
    unsigned char m184;
    char _185[0xb];
    C_91b450_2* m190;
};
struct C_91b450_2 {
    char _0[0x30];
    void* m30;
};
void C_91b450::f_91b450() {
    C_91b450_1* x8_1 = m8;
    void* x2_1 = x8_1->m190->m30;
    ((void (*)(unsigned long, unsigned))x2_1)((unsigned long)&x8_1->m190, x8_1->m184);
}
}

namespace at_91b560 {
struct C_91b560;
struct C_91b560_1;
struct C_91b560_2;
struct C_91b560 {
    void f_91b560(void* x1, C_91b560_1* x2);
    char _0[0x8];
    C_91b560_2* m8;
};
struct C_91b560_1 {
    unsigned char m0;
};
struct C_91b560_2 {
    void sub_091b570(void*, unsigned, unsigned);
};
void C_91b560::f_91b560(void* x1, C_91b560_1* x2) {
    m8->sub_091b570(x1, x2->m0, 0);
}
}

namespace at_91bbc0 {
struct C_91bbc0_0;
struct C_91bbc0_1;
struct C_91bbc0_2;
struct C_91bbc0_3;
struct C_91bbc0_4;
struct C_91bbc0_5;
struct C_91bbc0_6;
struct C_91bbc0_0 {
    char _0[0x38];
    unsigned m38;
};
struct C_91bbc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_91bbc0_2 {
    V4 m0;
    unsigned char m10;
    char _11[0xf];
    V4 m20;
    unsigned char m30;
};
struct C_91bbc0_3 {
    V4 m0;
};
struct C_91bbc0_4 {
    void* m0;
    C_91bbc0_5* m8;
    char _10[0x10];
    C_91bbc0_1* m20;
    char _28[0x8];
};
struct C_91bbc0_5 {
    char _0[0x60];
    C_91bbc0_0* m60;
    char _68[0x8];
    void* m70;
    void* m78;
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    unsigned char m161;
    char _162[0x6];
    C_91bbc0_2* m168;
    unsigned long m170;
    char _178[0x8];
    float m180;
    unsigned char m184;
    char _185[0x3];
    unsigned long m188;
};
struct C_91bbc0_6 {
    void* m0;
    void* m8;
};
void sub_0915ed0(void*, unsigned);
void sub_091a600(void*);
V4 sub_091aba0(void*);
void sub_091bdb0(void*);
unsigned sub_091cde0(void*, void*, void*, void*);
extern char data_1bdb1b8;
void f_91bbc0(C_91bbc0_5* x0, C_91bbc0_6* x1) {
    V4 q0_1;
    V4 q0_13;
    V4 q0_14;
    V4 q0_15;
    V4 q0_16;
    V4 q0_17;
    V4 q0_2;
    V4 q0_7;
    float s0_10;
    float s0_9;
    unsigned long t6;
    C_91bbc0_0* x0_10;
    C_91bbc0_1* x0_5p;
    unsigned x20_3;
    C_91bbc0_0* x8_11;
    C_91bbc0_2* x8_12;
    C_91bbc0_2* x8_14;
    C_91bbc0_2* x8_15;
    void* x8_801;
    void* x9_1;
    C_91bbc0_3 fr40;
    C_91bbc0_4 fr10;
    x8_801 = x1->m0;
    x9_1 = x1->m8;
    x0->m70 = x8_801;
    x0->m78 = x9_1;
    x0->m80 = 1;
    q0_1 = sub_091aba0(x0);
    q0_2 = vSub(q0_1, *(V4*)x1);
    q0_7 = vSqrt(vDots(q0_2, q0_2));
    s0_9 = vGet(((V4 (*)(unsigned long, V4))sub_091aba0)((unsigned long)x0, q0_7), 1);
    s0_10 = s0_9 - *(float*)((char*)x0 + 116);
    if ((s0_10 > 0.0f ? s0_10 : -s0_10) / vGet(q0_7, 0) >= 1.190000057220459f) {
        goto L91bca8;
    }
n1:;
    q0_13 = sub_091aba0(x0);
    fr10.m0 = &data_1bdb1b8;
    fr10.m8 = x0;
    fr10.m20 = (C_91bbc0_1*)&fr10;
    fr40.m0 = q0_13;
    x20_3 = sub_091cde0(&fr40, &x0->m70, &fr10, nullptr);
    x0_5p = fr10.m20;
    if ((void*)&fr10 != (void*)x0_5p) {
        goto L91bd68;
    }
n2:;
    x0_5p->v4();
L91bca4:;
    if (!(x20_3 >> 0 & 1)) {
        goto L91bcc4;
    }
L91bca8:;
    if (x0->m160 != 0 || x0->m161 != 0) {
        goto L91bd54;
    }
n5:;
    sub_091a600(x0);
    goto L91bd54;
L91bcc4:;
    if (x0->m161 == 0) {
        goto L91bcd8;
    }
n6:;
    x8_11 = x0->m60;
    if (x8_11 && __atomic_load_n(&x8_11->m38, __ATOMIC_ACQUIRE) != 0) {
        goto n10;
    }
L91bcd4:;
    x0->m80 = 0;
L91bcd8:;
    x8_12 = x0->m168;
    t6 = x0->m170 - (unsigned long)x8_12;
    x0->m80 = 0;
    x0->m184 = 0;
    if (t6 == 64) {
        goto L91bcf8;
    }
n8:;
    [&]() INLINE noexcept { sub_091bdb0(&x0->m168); }();
L91bcf8:;
    q0_14 = sub_091aba0(x0);
    x8_14 = x0->m168;
    x8_14->m10 = 0;
    x8_14->m0 = q0_14;
    q0_15 = *(V4*)((char*)x0 + 112);
    x8_15 = x0->m168;
    x8_15->m30 = 0;
    x8_15->m20 = q0_15;
    x0->m188 = 1;
    q0_16 = sub_091aba0(x0);
    q0_17 = vSub(q0_16, *(V4*)((char*)x0 + 112));
    x0->m160 = 1;
    x0->m180 = vGet(vSqrt(vDots(q0_17, q0_17)), 0);
L91bd54:;
    return;
L91bd68:;
    if (!x0_5p) {
        goto L91bca4;
    }
n9:;
    x0_5p->v5();
    goto L91bca4;
n10:;
    x0_10 = x0->m60;
    if (__atomic_load_n(&x0_10->m38, __ATOMIC_ACQUIRE) == 0) {
        goto L91bcd4;
    }
n11:;
    sub_0915ed0(x0_10, 2);
    goto L91bcd4;
}
}

namespace at_91bdb0 {
struct C_91bdb0 {
    void sub_091bdf0(unsigned long);
    void f_91bdb0();
    unsigned long m0;
    unsigned long m8;
};
void C_91bdb0::f_91bdb0() {
    unsigned long x8_1 = m0;
    unsigned long x10_1 = m8 - x8_1;
    unsigned long x9_2 = (long)x10_1 >> 5;
    if (x9_2 <= 1) {
        sub_091bdf0(2 - x9_2);
        return;
    }
    if (x10_1 != 64) {
        m8 = x8_1 + 64;
    }
}
}

namespace at_91c040 {
struct C_91c040;
struct C_91c040_1;
struct C_91c040_2;
struct C_91c040 {
    void f_91c040(void* x1, C_91c040_1* x2);
    char _0[0x8];
    C_91c040_2* m8;
};
struct C_91c040_1 {
    unsigned char m0;
};
struct C_91c040_2 {
    void sub_091b570(void*, unsigned, unsigned);
};
void C_91c040::f_91c040(void* x1, C_91c040_1* x2) {
    m8->sub_091b570(x1, x2->m0, 1);
}
}

namespace at_91c050 {
struct C_91c050 {
    V4 sub_091aba0();
    V4 f_91c050();
    char _0[0x168];
    unsigned long m168;
    unsigned long m170;
    char _178[0x10];
    unsigned long m188;
};
LOCAL V4 C_91c050::f_91c050() {
    unsigned long x8_1 = m188;
    auto v_3_ = m170;
    unsigned long x9_1 = m168;
    if (x8_1 < (unsigned long)((long)(v_3_ - x9_1) >> 5)) {
        return *(V4*)((char*)x9_1 + (x8_1 << 5));
    }
    return sub_091aba0();
}
}

namespace at_91c090 {
struct C_91c090_0 {
    char _0[0x160];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    unsigned long m188;
};
V4 sub_091aba0(unsigned);
float sub_091c050(void*);
unsigned f_91c090(C_91c090_0* x0) {
    unsigned x0_2;
    if (x0->m160 == 2) {
        V4 q1_1 = sub_091aba0((unsigned)(unsigned long)x0);
        V4 q0_3 = vSub(q1_1, vOne(sub_091c050(x0)));
        V4 q0_4 = vMul(q0_3, q0_3);
        V4 q0_5 = vMix2(q0_4, q0_4, 0, 2);
        if (!(vGet(vPair2(q0_5, q0_5), 0) >= 0.0625f)) {
            unsigned long x8_4 = x0->m188 + 1;
            x0_2 = 1;
            x0->m160 = x0_2;
            x0->m188 = x8_4;
        } else {
            x0->m170 = x0->m168;
            unsigned x8_6 = x0->m160;
            x0_2 = 0;
            x0->m180 = 0;
            x0->m188 = 0;
            if (x8_6 != 0) {
                x0_2 = 0;
                x0->m160 = 0;
            }
        }
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_91c1c0 {
struct C_91c1c0_0 {
    C_91c1c0_0* m0;
    char _8[0x10];
    Owner* m18;
};
void f_91c1c0(C_91c1c0_0* x0) {
    if (x0) {
        C_91c1c0_0* x19_1 = x0;
        do {
            C_91c1c0_0* x20_1 = x19_1;
            x19_1 = x19_1->m0;
            Owner* x21_1 = x20_1->m18;
            if (x21_1) {
                x21_1->__release_shared();
            }
            ::operator delete(x20_1);
        } while (x19_1);
    }
}
}

namespace at_91c240 {
struct C_91c240_0;
struct C_91c240_1;
struct C_91c240_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    float m20;
};
struct C_91c240_1 {
    C_91c240_0* m0;
};
extern C_91c240_1 data_1cb2e10;
void* f_91c240() noexcept {
    C_91c240_0* x0_1 = data_1cb2e10.m0;
    if (!x0_1) {
        x0_1 = (C_91c240_0*)::operator new(40);
        x0_1->m0 = nullptr;
        x0_1->m18 = nullptr;
        x0_1->m8 = nullptr;
        x0_1->m10 = nullptr;
        x0_1->m20 = 1.0f;
        data_1cb2e10.m0 = x0_1;
    }
    return x0_1;
}
}

namespace at_91c290 {
struct C_91c290_0;
struct C_91c290_1;
struct C_91c290_0 {
    void sub_091c180();
};
struct C_91c290_1 {
    C_91c290_0* m0;
};
extern C_91c290_1 data_1cb2e10;
void f_91c290() {
    C_91c290_0* x19_1 = data_1cb2e10.m0;
    data_1cb2e10.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_091c180();
    ::operator delete(x19_1);
}
}

namespace at_91cb00 {
struct C_91cb00_0;
struct C_91cb00_1;
struct C_91cb00_0 {
    void sub_091cb90(void*, void*);
    C_91cb00_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_91cb00_1 {
    char _0[0x18];
    Owner* m18;
};
void f_91cb00(void* x0, void* x1) {
    C_91cb00_0 fr8;
    fr8.sub_091cb90(x0, x1);
    C_91cb00_1* x19_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x19_1) {
        if (fr8.m10 != 0) {
            Owner* x20_1 = x19_1->m18;
            if (x20_1) {
                x20_1->__release_shared();
            }
        }
        ::operator delete(x19_1);
    }
}
}

namespace at_91cd60 {
struct C_91cd60_0;
struct C_91cd60_1;
struct C_91cd60_2;
struct C_91cd60_0 {
    void sub_091dcd0(void*);
    void* m0;
    unsigned short m8;
    char _a[0x16];
    C_91cd60_1* m20;
    char _28[0x8];
};
struct C_91cd60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_91cd60_2 {
    unsigned short m0;
};
extern char data_1bdb200;
void f_91cd60(void* x0, C_91cd60_2* x1) {
    C_91cd60_0 fr0;
    unsigned x9_1 = x1->m0;
    fr0.m0 = &data_1bdb200;
    fr0.m20 = (C_91cd60_1*)&fr0;
    fr0.m8 = x9_1;
    fr0.sub_091dcd0(x0);
    C_91cd60_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_91daf0 {
struct C_91daf0_0;
struct C_91daf0_1;
struct C_91daf0_2;
struct C_91daf0_3;
struct C_91daf0_4;
struct C_91daf0_0 {
    void sub_001b730(void*) noexcept;
    C_91daf0_3* m0;
    Owner* m8;
};
struct C_91daf0_1 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_91daf0_2 {
    char _0[0x90];
    unsigned short m90;
};
struct C_91daf0_3 {
    char _0[0x208];
    C_91daf0_4* m208;
};
struct C_91daf0_4 {
    char _0[0x228];
    C_91daf0_2* m228;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_91daf0() {
    C_91daf0_0 fr10;
    [&]() INLINE noexcept { fr10.sub_001b730(((C_91daf0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8); }();
    Owner* x19_2 = fr10.m8;
    C_91daf0_2* x20_1 = fr10.m0->m208->m228;
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_1->m90;
}
}

namespace at_91dbe0 {
struct C_91dbe0_0;
struct C_91dbe0_1;
struct C_91dbe0_2;
struct C_91dbe0_3;
struct C_91dbe0_4;
struct C_91dbe0_0 {
    void sub_001b730(void*) noexcept;
    C_91dbe0_3* m0;
    Owner* m8;
};
struct C_91dbe0_1 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_91dbe0_2 {
    char _0[0x92];
    unsigned short m92;
};
struct C_91dbe0_3 {
    char _0[0x208];
    C_91dbe0_4* m208;
};
struct C_91dbe0_4 {
    char _0[0x228];
    C_91dbe0_2* m228;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_91dbe0() {
    C_91dbe0_0 fr10;
    [&]() INLINE noexcept { fr10.sub_001b730(((C_91dbe0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8); }();
    Owner* x19_2 = fr10.m8;
    C_91dbe0_2* x20_1 = fr10.m0->m208->m228;
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_1->m92;
}
}

namespace at_91ee80 {
struct C_91ee80_1;
struct C_91ee80_2;
struct C_91ee80;
struct C_91ee80_1 {
    void* m0;
};
struct C_91ee80_2 {
    unsigned char m0;
    char _1[0x2f];
};
struct C_91ee80 {
    void* f_91ee80();
    char _0[0x10];
    void* m10;
    unsigned m18;
    unsigned short m1c;
    unsigned char m1e;
    char _1f[0x21];
    void* m40;
    char _48[0x8];
    void* m50;
    char _58[0x4e0];
    void* m538;
    unsigned m540;
    char _544[0x4];
    C_91ee80_1 m548;
    char _550[0x100];
    void* m650;
    char _658[0xe0];
    C_91ee80_2 m738;
    char _768[0x4e0];
    void* mc48;
    char _c50[0x48];
    void* mc98;
    char _ca0[0x20];
    unsigned char mcc0;
    char _cc1[0x7];
    unsigned short mcc8;
    unsigned char mcca;
    char _ccb[0x5];
    unsigned mcd0;
    unsigned short mcd4;
    unsigned char mcd6;
};
extern char data_1bdb248;
extern char data_1bdb278;
void* C_91ee80::f_91ee80() {
    m10 = &data_1bdb248;
    m1c = 65280;
    m1e = 255;
    m538 = &data_1bdb278;
    m18 = 0;
    m40 = nullptr;
    m50 = nullptr;
    m540 = 0;
    C_91ee80_1* ar0 = &m548;
    C_91ee80_1* el0 = ar0 + 26;
    do {
        el0 = el0 - 1;
        el0->m0 = nullptr;
    } while (el0 != ar0);
    m650 = nullptr;
    C_91ee80_2* ar1 = &m738;
    C_91ee80_2* el1 = ar1;
    do {
        el1->m0 = 0;
        el1 = el1 + 1;
    } while ((void*)el1 != (void*)(ar1 + 18));
    mc48 = nullptr;
    mc98 = nullptr;
    mcc0 = 0;
    mcc8 = 0;
    mcca = 0;
    mcd0 = 1;
    mcd4 = 1;
    mcd6 = 0;
    return this;
}
}

namespace at_91f0c0 {
struct C_91f0c0_7;
struct C_91f0c0_6;
struct C_91f0c0_5;
struct C_91f0c0_4;
struct C_91f0c0;
struct C_91f0c0_1;
struct C_91f0c0_2;
struct C_91f0c0_3;
struct C_91f0c0_7 {
    void sub_091f2d0();
};
struct C_91f0c0_6 {
    void sub_091f2d0();
};
struct C_91f0c0_5 {
};
struct C_91f0c0_4 {
};
struct C_91f0c0 {
    void sub_091f1b0();
    void f_91f0c0();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_91f0c0_4 m20;
    char _21[0x1f];
    C_91f0c0_3* m40;
    char _48[0x5e8];
    C_91f0c0_5 m630;
    char _631[0x1f];
    C_91f0c0_2* m650;
    char _658[0xb8];
    C_91f0c0_6 m710;
    char _711[0x1af];
    C_91f0c0_7 m8c0;
    char _8c1[0x387];
    void* mc48;
    char _c50[0x48];
    C_91f0c0_1* mc98;
    char _ca0[0x31];
    unsigned char mcd1;
};
struct C_91f0c0_1 {
    char _0[0x28];
    unsigned char m28;
};
struct C_91f0c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_91f0c0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
void C_91f0c0::f_91f0c0() {
    if (mcd1 != 0) {
        sub_091f1b0();
    }
    C_91f0c0_1* x20_1 = mc98;
    mcd1 = 0;
    mc98 = nullptr;
    if (x20_1) {
        if (x20_1->m28 != 0) {
            nn::os::DestroySystemEvent((nn::os::SystemEventType*)x20_1);
        }
        ::operator delete(x20_1);
    }
    void* x0_4 = mc48;
    mc48 = nullptr;
    if (x0_4) {
        delete[] (char*)x0_4;
    }
    m8c0.sub_091f2d0();
    m710.sub_091f2d0();
    C_91f0c0_2* x0_7p = m650;
    if ((void*)&m630 == (void*)x0_7p) {
        x0_7p->v4();
    } else {
        if (x0_7p) {
            x0_7p->v5();
        }
    }
    C_91f0c0_3* x0_8p = m40;
    m10 = &data_1b52ef0;
    if ((void*)&m20 != (void*)x0_8p) {
        if (!x0_8p) {
            return;
        }
        x0_8p->v5();
        return;
    }
    x0_8p->v4();
}
}

namespace at_91f2d0 {
struct C_91f2d0_8;
struct C_91f2d0_7;
struct C_91f2d0_6;
struct C_91f2d0_5;
struct C_91f2d0_4;
struct C_91f2d0_3;
struct C_91f2d0_2;
struct C_91f2d0_1;
struct C_91f2d0;
struct C_91f2d0_8 {
};
struct C_91f2d0_7 {
};
struct C_91f2d0_6 {
};
struct C_91f2d0_5 {
};
struct C_91f2d0_4 {
};
struct C_91f2d0_3 {
};
struct C_91f2d0_2 {
};
struct C_91f2d0_1 {
};
struct C_91f2d0 {
    void f_91f2d0();
    char _0[0x28];
    unsigned char m28;
    char _29[0x7];
    C_91f2d0_1 m30;
    char _31[0x27];
    unsigned char m58;
    char _59[0x7];
    C_91f2d0_2 m60;
    char _61[0x27];
    unsigned char m88;
    char _89[0x7];
    C_91f2d0_3 m90;
    char _91[0x27];
    unsigned char mb8;
    char _b9[0x7];
    C_91f2d0_4 mc0;
    char _c1[0x27];
    unsigned char me8;
    char _e9[0x7];
    C_91f2d0_5 mf0;
    char _f1[0x27];
    unsigned char m118;
    char _119[0x7];
    C_91f2d0_6 m120;
    char _121[0x27];
    unsigned char m148;
    char _149[0x7];
    C_91f2d0_7 m150;
    char _151[0x27];
    unsigned char m178;
    char _179[0x7];
    C_91f2d0_8 m180;
    char _181[0x27];
    unsigned char m1a8;
};
void C_91f2d0::f_91f2d0() {
    if (m1a8 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m180);
    }
    if (m178 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m150);
    }
    if (m148 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m120);
    }
    if (m118 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&mf0);
    }
    if (me8 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&mc0);
    }
    if (mb8 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m90);
    }
    if (m88 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m60);
    }
    if (m58 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)&m30);
    }
    if (m28 != 0) {
        nn::os::DestroySystemEvent((nn::os::SystemEventType*)this);
        return;
    }
}
}

namespace at_91f3d0 {
struct C_91f3d0_1;
struct C_91f3d0_2;
struct C_91f3d0;
struct C_91f3d0_3;
struct C_91f3d0_4;
struct C_91f3d0_1 {
    char _0[0x28];
    unsigned char m28;
    char _29[0x7];
};
struct C_91f3d0_2 {
    char _0[0x28];
    unsigned char m28;
    char _29[0x7];
};
struct C_91f3d0 {
    void f_91f3d0();
    char _0[0x6a4];
    unsigned char m6a4;
    char _6a5[0x47];
    unsigned char m6ec;
    char _6ed[0x1b];
    unsigned m708;
    char _70c[0x4];
    C_91f3d0_1 m710;
    char _740[0x180];
    C_91f3d0_2 m8c0;
};
struct C_91f3d0_3 {
    void* m0;
};
struct C_91f3d0_4 {
    void* m0;
};
void C_91f3d0::f_91f3d0() {
    unsigned x8_1 = m708;
    if ((int)x8_1 >= 1) {
        unsigned long x21_1 = 0;
        C_91f3d0_1* x20_1 = &m710;
        do {
            if (x20_1->m28 != 0) {
                nn::os::DestroySystemEvent((nn::os::SystemEventType*)x20_1);
                x8_1 = m708;
            }
            x21_1 = x21_1 + 1;
            x20_1 = x20_1 + 1;
        } while ((long)x21_1 < (long)(int)x8_1);
        unsigned long x21_2 = 0;
        C_91f3d0_2* x20_2 = &m8c0;
        while ((long)x21_2 < (long)(int)x8_1) {
            if (x20_2->m28 != 0) {
                nn::os::DestroySystemEvent((nn::os::SystemEventType*)x20_2);
                x8_1 = m708;
            }
            x21_2 = x21_2 + 1;
            x20_2 = x20_2 + 1;
        }
    }
    C_91f3d0_3* x8_2 = &(*(C_91f3d0_3*)((char*)this + 1692));
    *(void**)((char*)this + 1800) = nullptr;
    x8_2->m0 = nullptr;
    m6a4 = 0;
    m6ec = 0;
    C_91f3d0_4* x8_3 = &(*(C_91f3d0_4*)((char*)this + 1764));
    x8_3->m0 = nullptr;
}
}

namespace at_91fae0 {
struct C_91fae0_2;
struct C_91fae0_3;
struct C_91fae0;
struct C_91fae0_1;
struct C_91fae0_2 {
    void sub_091f390(unsigned);
};
struct C_91fae0_3 {
};
struct C_91fae0 {
    void f_91fae0();
    char _0[0x10];
    C_91fae0_2 m10;
    char _11[0x65f];
    C_91fae0_3 m670;
    char _671[0x64f];
    unsigned char mcc0;
    char _cc1[0x11];
    unsigned char mcd2;
};
struct C_91fae0_1 {
    unsigned m0;
};
extern C_91fae0_1 data_1cb3278;
void C_91fae0::f_91fae0() {
    if (nn::os::TryWaitEvent((nn::os::EventType*)&m670) >> 0 & 1) {
        mcc0 = 0;
        if (data_1cb3278.m0 != 0) {
            m10.sub_091f390(0);
            return;
        }
        mcd2 = 1;
        m10.sub_091f390(2);
        return;
    }
}
}

namespace at_91ff20 {
struct C_91ff20_1;
struct C_91ff20_3;
struct C_91ff20;
struct C_91ff20_2;
struct C_91ff20_1 {
    void sub_091f390(unsigned);
};
struct C_91ff20_3 {
};
struct C_91ff20 {
    void f_91ff20();
    char _0[0x10];
    C_91ff20_1 m10;
    char _11[0xc];
    unsigned char m1d;
    char _1e[0x602];
    unsigned char m620;
    unsigned char m621;
    char _622[0x3e];
    unsigned m660;
    char _664[0xc];
    C_91ff20_3 m670;
    char _671[0x64f];
    unsigned char mcc0;
    char _cc1[0x3];
    unsigned mcc4;
    char _cc8[0x4];
    unsigned mccc;
};
struct C_91ff20_2 {
    unsigned m0;
};
extern C_91ff20_2 data_1cb3278;
void C_91ff20::f_91ff20() {
    if (nn::os::TryWaitEvent((nn::os::EventType*)&m670) >> 0 & 1) {
        unsigned long x8_2 = data_1cb3278.m0;
        mccc = (unsigned)x8_2;
        if ((unsigned)x8_2 != 0) {
            unsigned x8_3 = (unsigned)x8_2 & 4194303;
            if (x8_3 == 98419) {
                C_91ff20_1* x0_3 = &m10;
                unsigned x8_4 = m1d;
                mcc0 = 10;
                m660 = 0;
                m621 = 19;
                m620 = x8_4;
                x0_3->sub_091f390(8);
                return;
            }
            if (x8_3 == 41075) {
                mcc0 = 3;
                m10.sub_091f390(24);
                return;
            }
            mcc0 = 14;
            C_91ff20_1* x0_4 = &m10;
            x0_4->sub_091f390(24);
            mcc4 = mccc;
            return;
        }
        m10.sub_091f390(9);
        return;
    }
}
}

namespace at_91fff0 {
struct C_91fff0_1;
struct C_91fff0_2;
struct C_91fff0;
struct C_91fff0_1 {
    void sub_091f390(unsigned);
};
struct C_91fff0_2 {
};
struct C_91fff0 {
    void f_91fff0();
    char _0[0x10];
    C_91fff0_1 m10;
    char _11[0x610];
    unsigned char m621;
    char _622[0x3e];
    unsigned m660;
    char _664[0xc];
    C_91fff0_2 m670;
    char _671[0x653];
    unsigned mcc4;
    char _cc8[0x8];
    unsigned char mcd0;
};
void C_91fff0::f_91fff0() {
    if (nn::os::TryWaitEvent((nn::os::EventType*)&m670) >> 0 & 1) {
        unsigned x1_1 = m621;
        mcd0 = 1;
        m10.sub_091f390(x1_1);
        mcc4 = m660;
    }
}
}

}
// family 0x09104d0 _ZN3per9at_9104d08C_9104d08f_9104d0Ev
// family 0x0911170 _ZN3per9at_9111708C_9111708f_911170EjPNS0_10C_911170_3E
// family 0x0912400 _ZN3per9at_9124008C_9124008f_912400Ev
// family 0x09124c0 _ZN3per9at_9124c08C_9124c08f_9124c0Ev
// family 0x0912580 _ZN3per9at_9125808C_9125808f_912580Ev
// family 0x09128f0 _ZN3per9at_9128f08C_9128f08f_9128f0Ev
// family 0x0912950 _ZN3per9at_9129508C_9129508f_912950Ev
// family 0x09129b0 _ZN3per9at_9129b08C_9129b08f_9129b0Ev
// family 0x0912a40 _ZN3per9at_912a408C_912a408f_912a40Ev
// family 0x0912bb0 _ZN3per9at_912bb08C_912bb08f_912bb0Ev
// family 0x0912c10 _ZN3per9at_912c108C_912c108f_912c10Ev
// family 0x0912cb0 _ZN3per9at_912cb08C_912cb08f_912cb0Ev
// family 0x0913620 _ZN3per9at_9136208f_913620EPvS1_
// family 0x0913640 _ZN3per9at_9136408C_9136408f_913640Ev
// family 0x0913780 _ZN3per9at_9137808C_9137808f_913780Ev
// family 0x0913810 _ZN3per9at_9138108C_9138108f_913810Ev
// family 0x0913890 _ZN3per9at_9138908C_9138908f_913890Ev
// family 0x0913930 _ZN3per9at_9139308C_9139308f_913930Ev
// family 0x0914070 _ZN3per9at_9140708C_9140708f_914070Ev
// family 0x09146f0 _ZN3per9at_9146f08C_9146f08f_9146f0EPNS0_10C_9146f0_2E
// family 0x0914760 _ZN3per9at_9147608C_9147608f_914760EPNS0_10C_914760_1E
// family 0x09147b0 _ZN3per9at_9147b08C_9147b08f_9147b0Ev
// family 0x0914f10 _ZN3per9at_914f108C_914f108f_914f10EPNS0_10C_914f10_2EmPvS4_
// family 0x0914f70 _ZN3per9at_914f708C_914f708f_914f70EPNS0_10C_914f70_2E
// family 0x0914fc0 _ZN3per9at_914fc08C_914fc08f_914fc0EPNS0_10C_914fc0_1EPNS0_10C_914fc0_2E
// family 0x09150b0 _ZN3per9at_9150b08C_9150b08f_9150b0EPvS2_
// family 0x0915a40 _ZN3per9at_915a408C_915a408f_915a40Ev
// family 0x0915ac0 _ZN3per9at_915ac08C_915ac08f_915ac0Ejj
// family 0x0915e70 _ZN3per9at_915e708f_915e70Effff
// family 0x0915f60 _ZN3per9at_915f608C_915f608f_915f60Ev
// family 0x0915fd0 _ZN3per9at_915fd08C_915fd08f_915fd0EPNS0_10C_915fd0_2E
// family 0x09173b0 _ZN3per9at_9173b08C_9173b08f_9173b0Ev
// family 0x09173d0 _ZN3per9at_9173d08C_9173d08f_9173d0Ev
// family 0x0917420 _ZN3per9at_9174208f_917420EPNS0_10C_917420_0E
// family 0x0917440 _ZN3per9at_9174408f_917440EPNS0_10C_917440_1E
// family 0x0917470 _ZN3per9at_9174708f_917470EPNS0_10C_917470_0E
// family 0x0917490 _ZN3per9at_9174908C_9174908f_917490Ev
// family 0x09177f0 _ZN3per9at_9177f08C_9177f08f_9177f0Em
// family 0x09183f0 _ZN3per9at_9183f08f_9183f0EPNS0_10C_9183f0_2EPvj
// family 0x0918450 _ZN3per9at_9184508C_9184508f_918450Em
// family 0x0918d30 _ZN3per9at_918d308C_918d308f_918d30Ev
// family 0x0918ee0 _ZN3per9at_918ee08C_918ee08f_918ee0Ev
// family 0x0918f30 _ZN3per9at_918f308C_918f308f_918f30Ev
// family 0x0919df0 _ZN3per9at_919df08C_919df08f_919df0Ev
// family 0x0919fe0 _ZN3per9at_919fe08C_919fe08f_919fe0Ev
// family 0x091a0b0 _ZN3per9at_91a0b08C_91a0b08f_91a0b0Ev
// family 0x091a550 _ZN3per9at_91a5508C_91a5508f_91a550Ev
// family 0x091aa60 _ZN3per9at_91aa608C_91aa608f_91aa60Ev
// family 0x091aba0 _ZN3per9at_91aba08C_91aba08f_91aba0Ev
// family 0x091ac00 _ZN3per9at_91ac008C_91ac008f_91ac00EPNS0_10C_91ac00_2E
// family 0x091b380 _ZN3per9at_91b3808C_91b3808f_91b380EPNS0_10C_91b380_1E
// family 0x091b450 _ZN3per9at_91b4508C_91b4508f_91b450Ev
// family 0x091b560 _ZN3per9at_91b5608C_91b5608f_91b560EPvPNS0_10C_91b560_1E
// family 0x091bbc0 _ZN3per9at_91bbc08f_91bbc0EPNS0_10C_91bbc0_5EPNS0_10C_91bbc0_6E
// family 0x091bdb0 _ZN3per9at_91bdb08C_91bdb08f_91bdb0Ev
// family 0x091c040 _ZN3per9at_91c0408C_91c0408f_91c040EPvPNS0_10C_91c040_1E
// family 0x091c050 _ZN3per9at_91c0508C_91c0508f_91c050Ev
// family 0x091c090 _ZN3per9at_91c0908f_91c090EPNS0_10C_91c090_0E
// family 0x091c1c0 _ZN3per9at_91c1c08f_91c1c0EPNS0_10C_91c1c0_0E
// family 0x091c240 _ZN3per9at_91c2408f_91c240Ev
// family 0x091c290 _ZN3per9at_91c2908f_91c290Ev
// family 0x091cb00 _ZN3per9at_91cb008f_91cb00EPvS1_
// family 0x091cd60 _ZN3per9at_91cd608f_91cd60EPvPNS0_10C_91cd60_2E
// family 0x091daf0 _ZN3per9at_91daf08f_91daf0Ev
// family 0x091dbe0 _ZN3per9at_91dbe08f_91dbe0Ev
// family 0x091ee80 _ZN3per9at_91ee808C_91ee808f_91ee80Ev
// family 0x091f0c0 _ZN3per9at_91f0c08C_91f0c08f_91f0c0Ev
// family 0x091f2d0 _ZN3per9at_91f2d08C_91f2d08f_91f2d0Ev
// family 0x091f3d0 _ZN3per9at_91f3d08C_91f3d08f_91f3d0Ev
// family 0x091fae0 _ZN3per9at_91fae08C_91fae08f_91fae0Ev
// family 0x091ff20 _ZN3per9at_91ff208C_91ff208f_91ff20Ev
// family 0x091fff0 _ZN3per9at_91fff08C_91fff08f_91fff0Ev
