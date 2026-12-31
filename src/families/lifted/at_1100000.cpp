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
namespace nn { namespace os { struct EventType; struct MessageQueueType; struct MutexType; }}
namespace nn { namespace os {
IMPORT void FinalizeEvent(nn::os::EventType*) noexcept;
IMPORT void FinalizeMessageQueue(nn::os::MessageQueueType*) noexcept;
IMPORT void FinalizeMutex(nn::os::MutexType*) noexcept;
IMPORT void LockMutex(nn::os::MutexType*) noexcept;
IMPORT void ReceiveMessageQueue(unsigned long*, nn::os::MessageQueueType*) noexcept;
IMPORT void SendMessageQueue(nn::os::MessageQueueType*, unsigned long) noexcept;
IMPORT void SignalEvent(nn::os::EventType*) noexcept;
IMPORT void UnlockMutex(nn::os::MutexType*) noexcept;
}}

namespace per {
namespace at_1102090 {
struct C_1102090_0 {
    char _0[0x10fc0];
    unsigned m10fc0;
};
void sub_1100910(void*);
void f_1102090(C_1102090_0* x0) {
    if (x0->m10fc0 != 0) {
        return;
    }
    sub_1100910(((char*)x0 - 192));
}
}

namespace at_1104b90 {
struct C_1104b90;
struct C_1104b90_1;
struct C_1104b90 {
    void f_1104b90(C_1104b90_1* x1, void* x2, unsigned p3);
    C_1104b90_1* m0;
    void* m8;
    void* m10;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
};
struct C_1104b90_1 {
    void sub_110b1d0(void*);
};
void C_1104b90::f_1104b90(C_1104b90_1* x1, void* x2, unsigned p3) {
    if (p3 != 0) {
        x1->sub_110b1d0(x2);
        m0 = x1;
        m8 = x2;
        m18 = p3;
        m1c = 0;
        m20 = 0;
        m10 = (void*)((unsigned long)x2 / (long)(int)p3 & 0xffffffffffffffc0ul);
    }
}
}

namespace at_1108140 {
struct C_1108140 {
    void f_1108140(unsigned long x1, void* x2, bool p3, bool p4, bool p5);
    char _0[0x3f0];
    unsigned long m3f0;
    unsigned long m3f8;
    void* m400;
    unsigned long m408;
    unsigned m410;
    unsigned char m414;
    char _415[0x3];
    void* m418;
    unsigned char m420;
    char _421[0x17];
    void* m438;
    char _440[0xe0];
    unsigned m520;
    char _524[0x4];
    void* m528;
    void* m530;
};
void sub_11081b0();
void sub_11081e0();
void C_1108140::f_1108140(unsigned long x1, void* x2, bool p3, bool p4, bool p5) {
    m414 = p3;
    m438 = nullptr;
    m410 = 0;
    m418 = (void*)(p4 ? (char*)(void*)sub_11081b0 : (char*)(void*)sub_11081e0);
    m420 = p5;
    __atomic_store_n(&m520, 0, __ATOMIC_RELEASE);
    unsigned long x8_9 = (unsigned long)x2 / 3;
    unsigned long x9_2 = x8_9 + x1;
    m408 = x8_9;
    m530 = nullptr;
    m528 = nullptr;
    m3f0 = x1;
    m3f8 = x9_2;
    m400 = (void*)((char*)x9_2 + x8_9);
}
}

namespace at_1108d60 {
struct C_1108d60_2;
struct C_1108d60_7;
struct C_1108d60_6;
struct C_1108d60_5;
struct C_1108d60_4;
struct C_1108d60_3;
struct C_1108d60;
struct C_1108d60_1;
struct C_1108d60_9;
struct C_1108d60_8;
struct C_1108d60_2 {
    void sub_11174e0();
};
struct C_1108d60_7 {
};
struct C_1108d60_6 {
};
struct C_1108d60_5 {
};
struct C_1108d60_4 {
};
struct C_1108d60_3 {
};
struct C_1108d60 {
    void f_1108d60();
    void* m0;
    C_1108d60_2 m8;
    char _9[0x1ef];
    C_1108d60_3 m1f8;
    char _1f9[0x14f];
    C_1108d60_4 m348;
    char _349[0x1f];
    C_1108d60_5 m368;
    char _369[0xe7];
    C_1108d60_6 m450;
    char _451[0xaf];
    C_1108d60_7 m500;
};
struct C_1108d60_1 {
    C_1108d60_8* m0;
};
struct C_1108d60_9 {
};
struct C_1108d60_8 {
    char _0[0x10];
    C_1108d60_9 m10;
};
extern C_1108d60_1 data_1c943a0;
void C_1108d60::f_1108d60() {
    m0 = &data_1c943a0.m0->m10;
    nn::os::FinalizeMutex((nn::os::MutexType*)&m500);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m450);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m368);
    nn::os::FinalizeMutex((nn::os::MutexType*)&m348);
    nn::os::FinalizeMessageQueue((nn::os::MessageQueueType*)&m1f8);
    m8.sub_11174e0();
    ::operator delete(this);
}
}

namespace at_1108e20 {
struct C_1108e20_2;
struct C_1108e20;
struct C_1108e20_1;
struct C_1108e20_4;
struct C_1108e20_3;
struct C_1108e20_2 {
};
struct C_1108e20 {
    void f_1108e20();
    void* m0;
    char _8[0x10];
    C_1108e20_2 m18;
};
struct C_1108e20_1 {
    C_1108e20_3* m0;
};
struct C_1108e20_4 {
};
struct C_1108e20_3 {
    char _0[0x10];
    C_1108e20_4 m10;
};
extern C_1108e20_1 data_1c943b0;
void C_1108e20::f_1108e20() {
    m0 = &data_1c943b0.m0->m10;
    nn::os::FinalizeEvent((nn::os::EventType*)&m18);
}
}

namespace at_1108f30 {
struct C_1108f30_1;
struct C_1108f30;
struct C_1108f30_1 {
    void sub_111a060(unsigned);
};
struct C_1108f30 {
    void f_1108f30(unsigned p1);
    char _0[0x1a0];
    C_1108f30_1 m1a0;
};
void C_1108f30::f_1108f30(unsigned p1) {
    m1a0.sub_111a060(p1 & 1);
}
}

namespace at_1108f40 {
struct C_1108f40_1;
struct C_1108f40;
struct C_1108f40_1 {
    void sub_111a060(unsigned);
    void sub_111a070();
};
struct C_1108f40 {
    void f_1108f40();
    char _0[0x1a0];
    C_1108f40_1 m1a0;
};
void C_1108f40::f_1108f40() {
    m1a0.sub_111a060(0);
    m1a0.sub_111a070();
}
}

namespace at_1109140 {
struct C_1109140_2;
struct C_1109140;
struct C_1109140_3;
struct C_1109140_1;
struct C_1109140_2 {
};
struct C_1109140 {
    C_1109140_1* sub_1108ff0();
    void f_1109140();
    char _0[0x1a0];
    C_1109140_2 m1a0;
};
struct C_1109140_3 {
};
struct C_1109140_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    char _8[0x10];
    C_1109140_3 m18;
    char _19[0x27];
    unsigned m40;
};
void C_1109140::f_1109140() {
    C_1109140_1* x0_5;
    C_1109140_1* x0_1 = sub_1108ff0();
    if (x0_1) {
        C_1109140_1* x21_1 = x0_1;
        do {
            x21_1->v2(&m1a0);
            x21_1->m40 = 3;
            nn::os::SignalEvent((nn::os::EventType*)&x21_1->m18);
            x0_5 = sub_1108ff0();
            x21_1 = x0_5;
        } while (x0_5);
    }
}
}

namespace at_1109340 {
struct C_1109340_2;
struct C_1109340;
struct C_1109340_1;
struct C_1109340_2 {
};
struct C_1109340 {
    void* sub_11090b0();
    void f_1109340();
    char _0[0x30];
    unsigned char m30;
    char _31[0x27];
    C_1109340_2 m58;
};
struct C_1109340_1 {
    void* m0;
};
void C_1109340::f_1109340() {
    C_1109340_1 fr8;
    m30 = 0;
L110935c:;
    if (sub_11090b0() || m30 != 0) {
        goto L1109384;
    }
n2:;
    nn::os::ReceiveMessageQueue((unsigned long*)&fr8, (nn::os::MessageQueueType*)&m58);
    if (fr8.m0) {
        goto L110935c;
    }
L1109384:;
}
}

namespace at_11093a0 {
struct C_11093a0_1;
struct C_11093a0;
struct C_11093a0_1 {
};
struct C_11093a0 {
    void f_11093a0();
    char _0[0x30];
    unsigned char m30;
    char _31[0x27];
    C_11093a0_1 m58;
};
void C_11093a0::f_11093a0() {
    m30 = 1;
    nn::os::SendMessageQueue((nn::os::MessageQueueType*)&m58, 0);
}
}

namespace at_11093c0 {
struct C_11093c0_1;
struct C_11093c0_4;
struct C_11093c0;
struct C_11093c0_2;
struct C_11093c0_3;
struct C_11093c0_6;
struct C_11093c0_5;
struct C_11093c0_1 {
    void sub_11174e0();
    void sub_11175e0();
    void sub_11175f0();
};
struct C_11093c0_4 {
};
struct C_11093c0 {
    void f_11093c0();
    void* m0;
    C_11093c0_1 m8;
    char _9[0x1ef];
    C_11093c0_4 m1f8;
    char _1f9[0x1f];
    unsigned char m218;
    unsigned char m219;
};
struct C_11093c0_2 {
    void sub_11093a0();
};
struct C_11093c0_3 {
    C_11093c0_5* m0;
};
struct C_11093c0_6 {
};
struct C_11093c0_5 {
    char _0[0x10];
    C_11093c0_6 m10;
};
C_11093c0_2* sub_1108e50();
extern C_11093c0_3 data_1c943c0;
void C_11093c0::f_11093c0() {
    C_11093c0_1* x20_1;
    m0 = &data_1c943c0.m0->m10;
    if (m219 != 0) {
        m218 = 1;
        sub_1108e50()->sub_11093a0();
        x20_1 = &m8;
        x20_1->sub_11175e0();
        x20_1->sub_11175f0();
        m219 = 0;
    } else {
        x20_1 = &m8;
    }
    nn::os::FinalizeMutex((nn::os::MutexType*)&m1f8);
    x20_1->sub_11174e0();
}
}

namespace at_1109430 {
struct C_1109430_2;
struct C_1109430;
struct C_1109430_1;
struct C_1109430_2 {
    void sub_11175e0();
    void sub_11175f0();
};
struct C_1109430 {
    void f_1109430();
    char _0[0x8];
    C_1109430_2 m8;
    char _9[0x20f];
    unsigned char m218;
    unsigned char m219;
};
struct C_1109430_1 {
    void sub_11093a0();
};
C_1109430_1* sub_1108e50();
void C_1109430::f_1109430() {
    if (m219 != 0) {
        m218 = 1;
        sub_1108e50()->sub_11093a0();
        m8.sub_11175e0();
        m8.sub_11175f0();
        m219 = 0;
    }
}
}

namespace at_1109480 {
struct C_1109480_1;
struct C_1109480_4;
struct C_1109480;
struct C_1109480_2;
struct C_1109480_3;
struct C_1109480_6;
struct C_1109480_5;
struct C_1109480_1 {
    void sub_11174e0();
    void sub_11175e0();
    void sub_11175f0();
};
struct C_1109480_4 {
};
struct C_1109480 {
    void f_1109480();
    void* m0;
    C_1109480_1 m8;
    char _9[0x1ef];
    C_1109480_4 m1f8;
    char _1f9[0x1f];
    unsigned char m218;
    unsigned char m219;
};
struct C_1109480_2 {
    void sub_11093a0();
};
struct C_1109480_3 {
    C_1109480_5* m0;
};
struct C_1109480_6 {
};
struct C_1109480_5 {
    char _0[0x10];
    C_1109480_6 m10;
};
C_1109480_2* sub_1108e50();
extern C_1109480_3 data_1c943c0;
void C_1109480::f_1109480() {
    C_1109480_1* x20_1;
    m0 = &data_1c943c0.m0->m10;
    if (m219 != 0) {
        m218 = 1;
        sub_1108e50()->sub_11093a0();
        x20_1 = &m8;
        x20_1->sub_11175e0();
        x20_1->sub_11175f0();
        m219 = 0;
    } else {
        x20_1 = &m8;
    }
    nn::os::FinalizeMutex((nn::os::MutexType*)&m1f8);
    x20_1->sub_11174e0();
    ::operator delete(this);
}
}

namespace at_11095e0 {
struct C_11095e0_2;
struct C_11095e0;
struct C_11095e0_1;
struct C_11095e0_2 {
};
struct C_11095e0 {
    unsigned f_11095e0();
    char _0[0x1f8];
    C_11095e0_2 m1f8;
    char _1f9[0x1f];
    unsigned char m218;
};
struct C_11095e0_1 {
    void sub_1106ef0();
};
C_11095e0_1* sub_1107de0();
unsigned long sub_1108e50();
void sub_1109140(unsigned long);
void sub_1109340(unsigned);
unsigned C_11095e0::f_11095e0() {
    if (m218 != 0) {
        goto L1109634;
    }
n1:;
L11095fc:;
    sub_1109340((unsigned)sub_1108e50());
    if (m218 != 0) {
        goto L1109634;
    }
n2:;
    nn::os::LockMutex((nn::os::MutexType*)&m1f8);
    sub_1109140(sub_1108e50());
    nn::os::UnlockMutex((nn::os::MutexType*)&m1f8);
    sub_1107de0()->sub_1106ef0();
    if (m218 == 0) {
        goto L11095fc;
    }
L1109634:;
    return 0;
}
}

namespace at_1109770 {
struct C_1109770 {
    void f_1109770(unsigned p1);
    char _0[0x10];
    unsigned m10;
};
extern char data_1707928;
void C_1109770::f_1109770(unsigned p1) {
    m10 = *(unsigned*)((char*)&data_1707928 + ((long)(int)p1 << 2));
}
}

namespace at_1109790 {
struct C_1109790 {
    void f_1109790(unsigned p1);
    char _0[0x14];
    unsigned short m14;
};
void C_1109790::f_1109790(unsigned p1) {
    m14 = (p1 + 1) * (p1 + 1) >> 2;
}
}

namespace at_11098e0 {
struct C_11098e0 {
    void f_11098e0(float s0);
    unsigned m0;
    float m4;
};
void C_11098e0::f_11098e0(float s0) {
    m4 = s0 * 10.0f;
    m0 = 0;
}
}

namespace at_1109900 {
struct C_1109900 {
    float f_1109900();
    unsigned m0;
    float m4;
    char _8[0x8];
    float m10;
};
float C_1109900::f_1109900() {
    if (m0 != 0 || m10 != 0.0f) {
        return m4 / 10.0f;
    }
    return 0.0f;
}
}

namespace at_1109a20 {
struct C_1109a20_1;
struct C_1109a20_0;
struct C_1109a20_1 {
};
struct C_1109a20_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_1109a20_1 m28;
};
void sub_1109a90();
void sub_1109ad0();
void sub_1109b00();
void sub_1109b10();
void sub_1109b30();
extern C_1109a20_0 data_1cd6e88;
void f_1109a20() {
    (unsigned long)__builtin_memset(&data_1cd6e88.m28, 0, 984);
    data_1cd6e88.m0 = (void*)sub_1109a90;
    data_1cd6e88.m8 = (void*)sub_1109ad0;
    data_1cd6e88.m10 = (void*)sub_1109b00;
    data_1cd6e88.m18 = (void*)sub_1109b10;
    data_1cd6e88.m20 = (void*)sub_1109b30;
}
}

namespace at_1109b10 {
float f_1109b10(float s0) {
    return (s0 < 0.5f ? 0.0f : 1.0f);
}
}

namespace at_1109b30 {
struct C_1109b30_0 {
    float m0;
};
unsigned sub_110af60();
extern C_1109b30_0 data_16afbbc;
float f_1109b30() {
    float s0_1 = (float)(sub_110af60() & 65535);
    return s0_1 / data_16afbbc.m0;
}
}

namespace at_1109b60 {
struct C_1109b60 {
    void f_1109b60();
    unsigned long m0;
    unsigned m8;
    unsigned short mc;
    unsigned char me;
};
void C_1109b60::f_1109b60() {
    m0 = 0x40c8000000000000ul;
    m8 = 0;
    mc = 1;
    me = 0;
}
}

namespace at_1109ce0 {
struct C_1109ce0 {
    void f_1109ce0();
    void* m0;
    void* m8;
    void* m10;
};
void C_1109ce0::f_1109ce0() {
    m0 = nullptr;
    m8 = &m8;
    m10 = &m8;
}
}

namespace at_1109cf0 {
struct C_1109cf0;
struct C_1109cf0_1;
struct C_1109cf0 {
    void sub_1109e40();
    void f_1109cf0();
    C_1109cf0_1* m0;
};
struct C_1109cf0_1 {
    void sub_11159e0();
    void sub_1115ae0(unsigned);
};
void C_1109cf0::f_1109cf0() {
    if (m0) {
        sub_1109e40();
        m0->sub_1115ae0(3);
        m0->sub_11159e0();
        m0 = nullptr;
    }
}
}

namespace at_110af60 {
struct C_110af60_0 {
    unsigned m0;
};
extern C_110af60_0 data_1c540b8;
unsigned long f_110af60() {
    unsigned x9_2 = data_1c540b8.m0 * 1664525 + 1013904223;
    data_1c540b8.m0 = x9_2;
    return (unsigned long)(x9_2 >> 16);
}
}

namespace at_110b0b0 {
struct C_110b0b0_0;
struct C_110b0b0_1;
struct C_110b0b0_2;
struct C_110b0b0_3;
struct C_110b0b0_4;
struct C_110b0b0_5;
struct C_110b0b0_0 {
    void sub_1110210(void*);
    void sub_1110370(void*, unsigned, unsigned);
    char _0[0x10];
};
struct C_110b0b0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned char mc;
    char _d[0xb];
};
struct C_110b0b0_2 {
    unsigned m0;
    char _4[0x4];
    unsigned char m8;
    char _9[0x7];
};
struct C_110b0b0_3 {
    void sub_10f02f0(void*, unsigned);
    void sub_10f0530(unsigned);
    char _0[0x20];
};
struct C_110b0b0_4 {
    void sub_10e2ae0(unsigned, void*);
};
struct C_110b0b0_5 {
    void* sub_10efc20(unsigned);
};
void f_110b0b0(void* x0, unsigned p1, C_110b0b0_4* x2, C_110b0b0_5* x3) {
    C_110b0b0_0 fr50;
    C_110b0b0_1 fr38;
    C_110b0b0_2 fr28;
    C_110b0b0_3 fr8;
    fr50.sub_1110210(x0);
    fr38.mc = 0;
    fr38.m8 = 0;
    fr50.sub_1110370(&fr38, p1, 0);
    void* x0_4 = x3->sub_10efc20(fr38.m0);
    if (x0_4) {
        unsigned x1_4 = fr38.m0;
        fr28.m0 = 0xffffffff;
        fr28.m8 = 0;
        x2->sub_10e2ae0(x1_4, &fr28);
        fr8.sub_10f02f0(x0_4, fr28.m8);
        fr8.sub_10f0530(fr38.m4);
    }
}
}

namespace at_110b1e0 {
struct C_110b1e0;
struct C_110b1e0_1;
struct C_110b1e0_2;
struct C_110b1e0 {
    void f_110b1e0(unsigned p1, unsigned p2, unsigned p3);
    char _0[0x608];
    C_110b1e0_2* m608;
};
struct C_110b1e0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
struct C_110b1e0_2 {
    char _0[0x300];
    unsigned m300;
};
void C_110b1e0::f_110b1e0(unsigned p1, unsigned p2, unsigned p3) {
    unsigned long x1;
    unsigned long x11_1;
    C_110b1e0_1* x11_2;
    unsigned x12_1;
    unsigned long x2;
    unsigned long x3;
    C_110b1e0_2* x8_1;
    x1 = p1;
    x2 = p2;
    x3 = p3;
    x8_1 = m608;
    if (!x8_1) {
        goto L110b22c;
    }
n1:;
    x11_1 = x8_1->m300;
L110b1f4:;
    if ((int)x11_1 > 63) {
        goto L110b22c;
    }
n2:;
    x11_2 = (C_110b1e0_1*)((unsigned long)x8_1 + (long)(int)x11_1 * 12);
    x11_2->m0 = (unsigned)x1;
    x11_2->m4 = (unsigned)x2;
    x11_2->m8 = (unsigned)x3;
    x12_1 = x8_1->m300 + 1;
    x1 = 2;
    x11_1 = 63;
    x2 = 0xffffffff;
    x3 = 0xffffffff;
    x8_1->m300 = x12_1;
    if (x12_1 == 63) {
        goto L110b1f4;
    }
L110b22c:;
}
}

namespace at_110b410 {
struct C_110b410_0 {
    void sub_10f70f0(void*);
};
C_110b410_0* sub_10f7070();
void f_110b410(void* x0) {
    sub_10f7070()->sub_10f70f0(x0);
}
}

namespace at_110bad0 {
struct C_110bad0;
struct C_110bad0_1;
struct C_110bad0 {
    void f_110bad0();
    char _0[0xc0];
    unsigned short mc0;
    char _c2[0xce];
    C_110bad0_1* m190;
};
struct C_110bad0_1 {
    void sub_110cae0();
    void sub_110cb70();
};
void C_110bad0::f_110bad0() {
    C_110bad0_1* x0_1 = m190;
    if (x0_1) {
        x0_1->sub_110cb70();
        m190->sub_110cae0();
        m190 = nullptr;
        mc0 = 0;
    }
}
}

namespace at_110bb30 {
struct C_110bb30;
struct C_110bb30_1;
struct C_110bb30 {
    void f_110bb30();
    char _0[0x20];
    unsigned m20;
    char _24[0x9c];
    unsigned char mc0;
    char _c1[0x3];
    unsigned char mc4;
    char _c5[0xcb];
    C_110bb30_1* m190;
};
struct C_110bb30_1 {
    void sub_110d560(unsigned);
};
void C_110bb30::f_110bb30() {
    if (m20 != 4) {
        C_110bb30_1* x0_1 = m190;
        if (x0_1 && mc4 == 0) {
            x0_1->sub_110d560(1);
        }
        m20 = 4;
    }
    mc0 = 0;
}
}

namespace at_110bb80 {
struct C_110bb80_4;
struct C_110bb80_5;
struct C_110bb80_6;
struct C_110bb80_7;
struct C_110bb80_3;
struct C_110bb80;
struct C_110bb80_1;
struct C_110bb80_2;
struct C_110bb80_8;
struct C_110bb80_9;
struct C_110bb80_4 {
    void sub_1109b80();
};
struct C_110bb80_5 {
    void sub_1109b80();
};
struct C_110bb80_6 {
    void sub_1109b80();
};
struct C_110bb80_7 {
    void sub_1109b80();
};
struct C_110bb80_3 {
    void sub_11098e0(float);
};
struct C_110bb80 {
    void sub_110bc40(void*, void*, unsigned);
    void f_110bb80(C_110bb80_1* x1, unsigned p2, void* x3, unsigned p4);
    char _0[0x20];
    C_110bb80_3 m20;
    char _21[0x1b];
    C_110bb80_4 m3c;
    char _3d[0x1f];
    C_110bb80_5 m5c;
    char _5d[0x1f];
    C_110bb80_6 m7c;
    char _7d[0x1f];
    C_110bb80_7 m9c;
    char _9d[0x24];
    unsigned char mc1;
    char _c2[0x7e];
    unsigned m140;
    char _144[0x20];
    unsigned m164;
    char _168[0xb];
    unsigned char m173;
    char _174[0x1c];
    C_110bb80_8* m190;
};
struct C_110bb80_1 {
    unsigned m0;
    char _4[0x8];
    unsigned mc;
};
struct C_110bb80_2 {
    C_110bb80_9* m0;
};
struct C_110bb80_8 {
    void sub_110cb50();
    void sub_110d3a0(unsigned);
    void sub_110d420(unsigned);
    void sub_110e790(unsigned);
};
struct C_110bb80_9 {
    float m0;
};
extern C_110bb80_2 data_1c94400;
void C_110bb80::f_110bb80(C_110bb80_1* x1, unsigned p2, void* x3, unsigned p4) {
    m164 = p2;
    m3c.sub_1109b80();
    m5c.sub_1109b80();
    m7c.sub_1109b80();
    m9c.sub_1109b80();
    m20.sub_11098e0(data_1c94400.m0->m0);
    m140 = 0;
    m190->sub_110d3a0(x1->m0);
    m190->sub_110d420(x1->mc);
    m190->sub_110e790(m173);
    sub_110bc40(x1, x3, p4 & 1);
    m190->sub_110cb50();
    mc1 = 1;
}
}

namespace at_110bf50 {
struct C_110bf50 {
    void f_110bf50(unsigned p1, unsigned p2, float s0);
    char _0[0xc3];
    unsigned char mc3;
    char _c4[0x78];
    float m13c;
    unsigned m140;
    unsigned m144;
};
void C_110bf50::f_110bf50(unsigned p1, unsigned p2, float s0) {
    m13c = s0;
    m144 = p1;
    mc3 = p2 & 1;
    m140 = 0;
}
}

namespace at_110bf70 {
struct C_110bf70;
struct C_110bf70_1;
struct C_110bf70 {
    void f_110bf70(unsigned p1);
    char _0[0x190];
    C_110bf70_1* m190;
};
struct C_110bf70_1 {
    char _0[0x278];
    unsigned m278;
};
void C_110bf70::f_110bf70(unsigned p1) {
    C_110bf70_1* x8_1 = m190;
    if (x8_1) {
        x8_1->m278 = p1;
    }
}
}

namespace at_110bf80 {
struct C_110bf80;
struct C_110bf80_1;
struct C_110bf80 {
    void f_110bf80(void* x1);
    char _0[0x190];
    C_110bf80_1* m190;
};
struct C_110bf80_1 {
    void sub_110dd40(void*);
};
void C_110bf80::f_110bf80(void* x1) {
    C_110bf80_1* x0_1 = m190;
    if (x0_1) {
        x0_1->sub_110dd40(x1);
        return;
    }
}
}

namespace at_110bf90 {
struct C_110bf90 {
    void f_110bf90(unsigned p1, float s0);
    char _0[0xc6];
    unsigned char mc6;
    char _c7[0xd];
    float md4;
};
void C_110bf90::f_110bf90(unsigned p1, float s0) {
    mc6 = p1;
    md4 = s0;
}
}

namespace at_110bfa0 {
struct C_110bfa0;
struct C_110bfa0_1;
struct C_110bfa0 {
    void f_110bfa0(void* x1);
    char _0[0x130];
    C_110bfa0_1* m130;
};
struct C_110bfa0_1 {
    void sub_10ebaa0(void*);
};
LOCAL void C_110bfa0::f_110bfa0(void* x1) {
    C_110bfa0_1* x0_1 = m130;
    if (x0_1) {
        x0_1->sub_10ebaa0(x1);
    }
}
}

namespace at_110c180 {
struct C_110c180 {
    void f_110c180();
    char _0[0x180];
    void* m180;
    void* m188;
};
void C_110c180::f_110c180() {
    m180 = nullptr;
    m188 = nullptr;
}
}

namespace at_110c3c0 {
struct C_110c3c0_0 {
    void* sub_10eb670();
};
unsigned long f_110c3c0(void* x0, unsigned p1, C_110c3c0_0* x2) {
    void* x0_2 = x2->sub_10eb670();
    return (unsigned long)(!x0_2 ? 1024 : (unsigned long)((char*)x0_2 + 1051) & 0xfffffffffffffffcul) * (long)(int)p1 + 112;
}
}

namespace at_110c940 {
struct C_110c940_0 {
    char _0[0x4];
    unsigned m4;
    char _8[0xd8];
};
void sub_110ff60(void*);
void sub_1110040(void*);
void f_110c940(C_110c940_0* x0) {
    if ((int)x0[2].m4 >= 1) {
        unsigned long x21_1 = 0;
        C_110c940_0* x20_1 = x0;
        do {
            sub_1110040(x20_1);
            x21_1 = x21_1 + 1;
            x20_1 = x20_1 + 1;
        } while ((long)x21_1 < (long)(int)x0[2].m4);
    }
    sub_110ff60(x0 + 1);
    sub_110ff60(x0);
}
}

namespace at_110cae0 {
struct C_110cae0;
struct C_110cae0_1;
struct C_110cae0 {
    void sub_1110040();
    void f_110cae0();
    char _0[0x4];
    unsigned m4;
    char _8[0x10];
    unsigned char m18;
    char _19[0xc7];
};
struct C_110cae0_1 {
    void sub_110ef40(void*);
};
C_110cae0_1* sub_110ea40();
void C_110cae0::f_110cae0() {
    if (this[2].m18 != 0) {
        if ((int)this[2].m4 >= 1) {
            unsigned long x21_1 = 0;
            C_110cae0* x20_1 = this;
            do {
                x20_1->sub_1110040();
                x21_1 = x21_1 + 1;
                x20_1 = x20_1 + 1;
            } while ((long)x21_1 < (long)(int)this[2].m4);
        }
        this[2].m4 = 0;
        sub_110ea40()->sub_110ef40(this);
        this[2].m18 = 0;
    }
}
}

namespace at_110cb50 {
struct C_110cb50 {
    void f_110cb50();
    char _0[0x1d9];
    unsigned char m1d9;
    char _1da[0x1];
    unsigned char m1db;
    char _1dc[0xc];
    unsigned short m1e8;
};
void C_110cb50::f_110cb50() {
    m1d9 = 1;
    unsigned x8_3 = m1e8 | 1;
    m1db = 0;
    m1e8 = x8_3;
}
}

namespace at_110cb70 {
struct C_110cb70 {
    void sub_11100a0(unsigned);
    void f_110cb70();
    char _0[0x4];
    unsigned m4;
    char _8[0x11];
    unsigned char m19;
    unsigned char m1a;
    char _1b[0xc5];
};
void C_110cb70::f_110cb70() {
    if (this[2].m1a != 0) {
        if ((int)this[2].m4 >= 1) {
            unsigned long x21_1 = 0;
            C_110cb70* x20_1 = this;
            do {
                x20_1->sub_11100a0(1);
                x21_1 = x21_1 + 1;
                x20_1 = x20_1 + 1;
            } while ((long)x21_1 < (long)(int)this[2].m4);
        }
        this[2].m1a = 0;
    }
    *(unsigned short*)((char*)this + 475) = 0;
    this[2].m19 = 0;
}
}

namespace at_110d420 {
struct C_110d420_1;
struct C_110d420;
struct C_110d420_1 {
    unsigned m0;
    char _4[0xdc];
};
struct C_110d420 {
    void f_110d420(unsigned p1);
    char _0[0x84];
    C_110d420_1 m84;
    char _164[0x60];
    unsigned m1c4;
};
void C_110d420::f_110d420(unsigned p1) {
    if ((int)m1c4 >= 1) {
        unsigned long x8_2 = 0;
        C_110d420_1* x9_1 = &m84;
        do {
            x9_1->m0 = p1;
            x9_1 = x9_1 + 1;
            x8_2 = x8_2 + 1;
        } while ((long)x8_2 < (long)(int)m1c4);
    }
}
}

namespace at_110d450 {
struct C_110d450 {
    void f_110d450(float s0);
    char _0[0x1e8];
    unsigned short m1e8;
    char _1ea[0x2];
    float m1ec;
};
void C_110d450::f_110d450(float s0) {
    float s0_1 = (s0 < 0.0f ? 0.0f : s0);
    if (s0_1 != m1ec) {
        unsigned x8_2 = m1e8 | 64;
        m1ec = s0_1;
        m1e8 = x8_2;
    }
}
}

namespace at_110d480 {
struct C_110d480 {
    void f_110d480(float s0);
    char _0[0x1e8];
    unsigned short m1e8;
    char _1ea[0x6];
    float m1f0;
};
void C_110d480::f_110d480(float s0) {
    if (m1f0 != s0) {
        unsigned x8_2 = m1e8 | 4;
        m1f0 = s0;
        m1e8 = x8_2;
    }
}
}

namespace at_110d4a0 {
struct C_110d4a0 {
    void f_110d4a0(unsigned p1);
    char _0[0x1e8];
    unsigned short m1e8;
    char _1ea[0xa];
    unsigned m1f4;
};
void C_110d4a0::f_110d4a0(unsigned p1) {
    unsigned long x1 = p1;
    if (m1f4 != (unsigned)x1) {
        unsigned x8_3 = m1e8 | 8;
        m1f4 = (unsigned)x1;
        m1e8 = x8_3;
    }
}
}

namespace at_110d4c0 {
struct C_110d4c0 {
    void f_110d4c0(unsigned p1);
    char _0[0x1e8];
    unsigned short m1e8;
    char _1ea[0xe];
    unsigned m1f8;
};
void C_110d4c0::f_110d4c0(unsigned p1) {
    unsigned long x1 = p1;
    if (m1f8 != (unsigned)x1) {
        unsigned x8_3 = m1e8 | 8;
        m1f8 = (unsigned)x1;
        m1e8 = x8_3;
    }
}
}

namespace at_110d4e0 {
struct C_110d4e0 {
    void f_110d4e0(float s0);
    char _0[0x1e8];
    unsigned short m1e8;
    char _1ea[0x12];
    float m1fc;
};
void C_110d4e0::f_110d4e0(float s0) {
    if (m1fc != s0) {
        unsigned x8_2 = m1e8 | 16;
        m1fc = s0;
        m1e8 = x8_2;
    }
}
}

namespace at_110d560 {
struct C_110d560;
struct C_110d560_1;
struct C_110d560 {
    void sub_1110080(unsigned);
    void f_110d560(unsigned p1);
    char _0[0x4];
    unsigned m4;
    char _8[0x3c];
    unsigned m44;
    char _48[0x98];
};
struct C_110d560_1 {
    void sub_110f150(void*);
};
C_110d560_1* sub_110ea40();
void C_110d560::f_110d560(unsigned p1) {
    this[2].m44 = p1;
    sub_110ea40()->sub_110f150(this);
    if ((int)this[2].m4 >= 1) {
        unsigned long x21_1 = 0;
        C_110d560* x20_1 = this;
        do {
            x20_1->sub_1110080(this[2].m44);
            x21_1 = x21_1 + 1;
            x20_1 = x20_1 + 1;
        } while ((long)x21_1 < (long)(int)this[2].m4);
    }
}
}

namespace at_110d5d0 {
struct C_110d5d0 {
    void f_110d5d0(unsigned p1);
    char _0[0x1e8];
    unsigned short m1e8;
    char _1ea[0x1e];
    unsigned m208;
};
void C_110d5d0::f_110d5d0(unsigned p1) {
    unsigned long x1 = p1;
    if (m208 != (unsigned)x1) {
        unsigned x8_3 = m1e8 | 8;
        m208 = (unsigned)x1;
        m1e8 = x8_3;
    }
}
}

namespace at_110dc80 {
struct C_110dc80_1;
struct C_110dc80;
struct C_110dc80_1 {
};
struct C_110dc80 {
    void sub_110d5f0(void*, void*);
    void f_110dc80(void* x1);
    char _0[0x20c];
    C_110dc80_1 m20c;
};
void C_110dc80::f_110dc80(void* x1) {
    sub_110d5f0(x1, &m20c);
}
}

namespace at_110e760 {
struct C_110e760 {
    void* sub_11101b0();
    void* f_110e760();
    char _0[0x1c4];
    unsigned m1c4;
};
void* C_110e760::f_110e760() {
    if ((int)m1c4 >= 1) {
        return sub_11101b0();
    }
    return nullptr;
}
}

namespace at_110e820 {
struct C_110e820_0 {
    char _0[0x1e0];
    void* m1e0;
};
void sub_1110130(unsigned long, void*);
void f_110e820(C_110e820_0* x0, unsigned p1, void* x2, unsigned p3) {
    sub_1110130((unsigned long)x0 + (long)(int)p1 * 224, x2);
    if (p3 >> 0 & 1) {
        x0->m1e0 = x2;
    }
}
}

namespace at_110e870 {
struct C_110e870_0;
struct C_110e870_1;
struct C_110e870_0 {
    char _0[0x88];
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
};
struct C_110e870_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void f_110e870(unsigned long x0, unsigned p1, C_110e870_1* x2) {
    void* x9_1 = x2->m0;
    void* x10_1 = x2->m8;
    void* x12_1 = x2->m18;
    C_110e870_0* x8_2 = (C_110e870_0*)(x0 + (long)(int)p1 * 224);
    x8_2->m98 = x2->m10;
    x8_2->ma0 = x12_1;
    x8_2->m88 = x9_1;
    x8_2->m90 = x10_1;
}
}

namespace at_110e890 {
struct C_110e890_0;
struct C_110e890_1;
struct C_110e890_0 {
    void* m0;
    void* m8;
    void* m10;
    unsigned m18;
    char _1c[0x4];
};
struct C_110e890_1 {
};
void sub_110e910(void*, void*, void*, void*, unsigned, void*);
void f_110e890(void* x0, void* x1, unsigned long x2, void* x3) {
    C_110e890_0 fr0;
    fr0.m18 = 0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.m10 = nullptr;
    C_110e890_1* x23_1 = nullptr;
    while ((long)(unsigned long)x23_1 < (long)x2) {
        sub_110e910(x23_1, x0, x1, x3, 14, &fr0);
        x23_1 = &(*(C_110e890_1*)((char*)x23_1 + 14));
    }
}
}

namespace at_110ea40 {
struct C_110ea40_0 {
    unsigned char m0;
    char _1[0x7];
    unsigned char m8;
    char _9[0x7];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
extern C_110ea40_0 data_1cd72e0;
extern char data_1cd72e8;
void* f_110ea40() {
    if (!((unsigned long)__atomic_load_n(&data_1cd72e0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cd72e0) != 0) {
        data_1cd72e0.m10 = &data_1cd72e0.m10;
        data_1cd72e0.m18 = &data_1cd72e0.m10;
        data_1cd72e0.m8 = 0;
        data_1cd72e0.m20 = &data_1cd72e0.m20;
        data_1cd72e0.m28 = &data_1cd72e0.m20;
        __cxa_guard_release(&data_1cd72e0);
    }
    return &data_1cd72e8;
}
}

namespace at_110ef40 {
struct C_110ef40_4;
struct C_110ef40;
struct C_110ef40_1;
struct C_110ef40_2;
struct C_110ef40_3;
struct C_110ef40_4 {
};
struct C_110ef40 {
    void f_110ef40(C_110ef40_3* x1);
    char _0[0x8];
    C_110ef40_4 m8;
    char _9[0xf];
    C_110ef40_1* m18;
};
struct C_110ef40_1 {
    char _0[0x8];
    C_110ef40_2* m8;
};
struct C_110ef40_2 {
    C_110ef40_1* m0;
};
struct C_110ef40_3 {
    char _0[0x288];
    C_110ef40_1* m288;
    C_110ef40_2* m290;
};
void C_110ef40::f_110ef40(C_110ef40_3* x1) {
    C_110ef40_1* x9_2;
    if ((void*)&x1->m288 != (void*)&m8) {
        C_110ef40_2* x10_1 = x1->m290;
        x9_2 = x10_1->m0;
        x1->m288->m8 = x10_1;
        x10_1->m0 = x1->m288;
        x9_2->m8 = (C_110ef40_2*)&x1->m288;
        x1->m288 = x9_2;
    } else {
        x9_2 = x1->m288;
    }
    x1->m288 = m18;
    x9_2->m8 = (C_110ef40_2*)&m18;
    m18->m8 = (C_110ef40_2*)&x1->m288;
    m18 = x9_2;
}
}

namespace at_110efa0 {
struct C_110efa0_0;
struct C_110efa0_2;
struct C_110efa0_1;
struct C_110efa0_0 {
    char _0[0x8];
    C_110efa0_0* m8;
};
struct C_110efa0_2 {
};
struct C_110efa0_1 {
    char _0[0x8];
    C_110efa0_2 m8;
    char _9[0x7];
    C_110efa0_0* m10;
};
void sub_110cbe0(void*);
void f_110efa0(C_110efa0_1* x0) {
    C_110efa0_0* x20_1p;
    C_110efa0_0* x8_1p = x0->m10;
    C_110efa0_0* x8_1 = x8_1p;
    if ((void*)&x0->m8 != (void*)x8_1p) {
        do {
            x20_1p = x8_1->m8;
            sub_110cbe0(((char*)x8_1 - 648));
            x8_1 = x20_1p;
        } while ((void*)&x0->m8 != (void*)x20_1p);
    }
}
}

namespace at_110f040 {
struct C_110f040_0;
struct C_110f040_2;
struct C_110f040_1;
struct C_110f040_0 {
    char _0[0x8];
    C_110f040_0* m8;
};
struct C_110f040_2 {
};
struct C_110f040_1 {
    char _0[0x8];
    C_110f040_2 m8;
    char _9[0x7];
    C_110f040_0* m10;
};
void sub_110cd20(void*);
void sub_110d0b0(void*);
void f_110f040(C_110f040_1* x0) {
    C_110f040_0* x19_2p;
    C_110f040_0* x21_1p;
    C_110f040_0* x8_1p = x0->m10;
    C_110f040_0* x8_1 = x8_1p;
    if ((void*)&x0->m8 != (void*)x8_1p) {
        do {
            x21_1p = x8_1->m8;
            sub_110cd20(((char*)x8_1 - 648));
            x8_1 = x21_1p;
        } while ((void*)&x0->m8 != (void*)x21_1p);
        x8_1 = x0->m10;
    }
    if ((void*)&x0->m8 != (void*)x8_1) {
        do {
            x19_2p = x8_1->m8;
            sub_110d0b0(((char*)x8_1 - 648));
            x8_1 = x19_2p;
        } while ((void*)&x0->m8 != (void*)x19_2p);
    }
}
}

namespace at_110f1e0 {
struct C_110f1e0_2;
struct C_110f1e0;
struct C_110f1e0_1;
struct C_110f1e0_2 {
};
struct C_110f1e0 {
    void f_110f1e0(unsigned p1);
    char _0[0x8];
    C_110f1e0_2 m8;
    char _9[0x7];
    C_110f1e0_1* m10;
};
struct C_110f1e0_1 {
    char _0[0x8];
    C_110f1e0_1* m8;
};
void C_110f1e0::f_110f1e0(unsigned p1) {
    C_110f1e0_1* x10_1;
    C_110f1e0_1* x9_1p = m10;
    C_110f1e0_1* x9_1 = x9_1p;
    if ((void*)&m8 != (void*)x9_1p) {
        do {
            x10_1 = x9_1->m8;
            if (*(unsigned char*)((char*)x9_1 - 176) != 0) {
                *(unsigned short*)((char*)x9_1 - 160) = *(unsigned short*)((char*)x9_1 - 160) | p1;
            }
            x9_1 = x10_1;
        } while ((void*)&m8 != (void*)x10_1);
    }
}
}

namespace at_110f220 {
struct C_110f220;
struct C_110f220_1;
struct C_110f220 {
    void f_110f220();
    char _0[0xc8];
    C_110f220_1* mc8;
    void* md0;
    void* md8;
};
struct C_110f220_1 {
    char _0[0x34];
    unsigned m34;
    C_110f220_1* m38;
};
void C_110f220::f_110f220() {
    C_110f220_1* x8_1 = mc8;
    if (x8_1) {
        do {
            x8_1->m34 = 3;
            x8_1 = x8_1->m38;
        } while (x8_1);
    }
    mc8 = nullptr;
    md8 = nullptr;
    md0 = nullptr;
}
}

namespace at_110fac0 {
struct C_110fac0 {
    void f_110fac0();
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
};
void C_110fac0::f_110fac0() {
    m10 = 0;
    m0 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m20 = nullptr;
}
}

namespace at_110fad0 {
unsigned long f_110fad0(unsigned p0) {
    unsigned long x0 = p0;
    return (64 | ((long)(int)x0 & 0xfffffffffffffful) << 8) + (long)(int)x0 * 12;
}
}

namespace at_110fbe0 {
struct C_110fbe0 {
    void f_110fbe0();
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    unsigned m20;
    unsigned m24;
};
void C_110fbe0::f_110fbe0() {
    m18 = nullptr;
    m20 = 0;
    m10 = 0;
    m0 = nullptr;
    m8 = nullptr;
    __atomic_store_n(&m24, 0, __ATOMIC_RELEASE);
}
}

namespace at_110ff70 {
struct C_110ff70;
struct C_110ff70_1;
struct C_110ff70 {
    void f_110ff70();
    char _0[0xd8];
    C_110ff70_1* md8;
};
struct C_110ff70_1 {
    void sub_110f250();
};
void C_110ff70::f_110ff70() {
    C_110ff70_1* x0_1 = md8;
    if (x0_1) {
        x0_1->sub_110f250();
        return;
    }
}
}

namespace at_110ff80 {
struct C_110ff80_0;
struct C_110ff80_1;
struct C_110ff80_2;
struct C_110ff80_0 {
    char _0[0xe0];
    C_110ff80_1* me0;
};
struct C_110ff80_1 {
    unsigned m0;
    unsigned m4;
    float m8;
    float mc;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    unsigned long m80;
    char _88[0x20];
    void* ma8;
    char _b0[0x8];
    void* mb8;
    char _c0[0x18];
    C_110ff80_0* md8;
};
struct C_110ff80_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
void* sub_10e4960();
void sub_110f290(void*, unsigned);
C_110ff80_0* sub_110fe10(void*);
extern C_110ff80_2 data_170a9d0;
void* f_110ff80(C_110ff80_1* x0, unsigned p1) {
    C_110ff80_0* x0_3 = sub_110fe10(((char*)sub_10e4960() + 1336));
    if (x0_3) {
        C_110ff80_0* x21_1 = x0_3;
        sub_110f290(x0_3, p1);
        x21_1->me0 = x0;
        x0->md8 = x21_1;
        x0->m0 = p1;
        x0->m4 = 1;
        x0->m8 = 1.0f;
        x0->mc = 1.0f;
        void* x8_3 = data_170a9d0.m0;
        void* x9_2 = data_170a9d0.m8;
        void* x12_1 = data_170a9d0.m18;
        x0_3 = (C_110ff80_0*)1;
        x0->m20 = data_170a9d0.m10;
        x0->m28 = x12_1;
        x0->m10 = x8_3;
        x0->m18 = x9_2;
        void* x8_4 = data_170a9d0.m20;
        void* x9_3 = data_170a9d0.m28;
        void* x12_2 = data_170a9d0.m38;
        x0->m40 = data_170a9d0.m30;
        x0->m48 = x12_2;
        x0->m30 = x8_4;
        x0->m38 = x9_3;
        void* x8_5 = data_170a9d0.m40;
        void* x9_4 = data_170a9d0.m48;
        void* x11_3 = data_170a9d0.m50;
        void* x10_3 = data_170a9d0.m58;
        *(void**)((char*)x0 + 119) = nullptr;
        x0->m50 = x8_5;
        x0->m58 = x9_4;
        x0->m60 = x11_3;
        x0->m68 = x10_3;
        x0->m70 = nullptr;
        x0->m80 = 0x7d0000000001ul;
        x0->ma8 = nullptr;
        x0->mb8 = nullptr;
    }
    return x0_3;
}
}

}
// family 0x1102090 _ZN3per10at_11020909f_1102090EPNS0_11C_1102090_0E
// family 0x1104b90 _ZN3per10at_1104b909C_1104b909f_1104b90EPNS0_11C_1104b90_1EPvj
// family 0x1108140 _ZN3per10at_11081409C_11081409f_1108140EmPvbbb
// family 0x1108d60 _ZN3per10at_1108d609C_1108d609f_1108d60Ev
// family 0x1108e20 _ZN3per10at_1108e209C_1108e209f_1108e20Ev
// family 0x1108f30 _ZN3per10at_1108f309C_1108f309f_1108f30Ej
// family 0x1108f40 _ZN3per10at_1108f409C_1108f409f_1108f40Ev
// family 0x1109140 _ZN3per10at_11091409C_11091409f_1109140Ev
// family 0x1109340 _ZN3per10at_11093409C_11093409f_1109340Ev
// family 0x11093a0 _ZN3per10at_11093a09C_11093a09f_11093a0Ev
// family 0x11093c0 _ZN3per10at_11093c09C_11093c09f_11093c0Ev
// family 0x1109430 _ZN3per10at_11094309C_11094309f_1109430Ev
// family 0x1109480 _ZN3per10at_11094809C_11094809f_1109480Ev
// family 0x11095e0 _ZN3per10at_11095e09C_11095e09f_11095e0Ev
// family 0x1109770 _ZN3per10at_11097709C_11097709f_1109770Ej
// family 0x1109790 _ZN3per10at_11097909C_11097909f_1109790Ej
// family 0x11098e0 _ZN3per10at_11098e09C_11098e09f_11098e0Ef
// family 0x1109900 _ZN3per10at_11099009C_11099009f_1109900Ev
// family 0x1109a20 _ZN3per10at_1109a209f_1109a20Ev
// family 0x1109b10 _ZN3per10at_1109b109f_1109b10Ef
// family 0x1109b30 _ZN3per10at_1109b309f_1109b30Ev
// family 0x1109b60 _ZN3per10at_1109b609C_1109b609f_1109b60Ev
// family 0x1109ce0 _ZN3per10at_1109ce09C_1109ce09f_1109ce0Ev
// family 0x1109cf0 _ZN3per10at_1109cf09C_1109cf09f_1109cf0Ev
// family 0x110af60 _ZN3per10at_110af609f_110af60Ev
// family 0x110b0b0 _ZN3per10at_110b0b09f_110b0b0EPvjPNS0_11C_110b0b0_4EPNS0_11C_110b0b0_5E
// family 0x110b1e0 _ZN3per10at_110b1e09C_110b1e09f_110b1e0Ejjj
// family 0x110b410 _ZN3per10at_110b4109f_110b410EPv
// family 0x110bad0 _ZN3per10at_110bad09C_110bad09f_110bad0Ev
// family 0x110bb30 _ZN3per10at_110bb309C_110bb309f_110bb30Ev
// family 0x110bb80 _ZN3per10at_110bb809C_110bb809f_110bb80EPNS0_11C_110bb80_1EjPvj
// family 0x110bf50 _ZN3per10at_110bf509C_110bf509f_110bf50Ejjf
// family 0x110bf70 _ZN3per10at_110bf709C_110bf709f_110bf70Ej
// family 0x110bf80 _ZN3per10at_110bf809C_110bf809f_110bf80EPv
// family 0x110bf90 _ZN3per10at_110bf909C_110bf909f_110bf90Ejf
// family 0x110bfa0 _ZN3per10at_110bfa09C_110bfa09f_110bfa0EPv
// family 0x110c180 _ZN3per10at_110c1809C_110c1809f_110c180Ev
// family 0x110c3c0 _ZN3per10at_110c3c09f_110c3c0EPvjPNS0_11C_110c3c0_0E
// family 0x110c940 _ZN3per10at_110c9409f_110c940EPNS0_11C_110c940_0E
// family 0x110cae0 _ZN3per10at_110cae09C_110cae09f_110cae0Ev
// family 0x110cb50 _ZN3per10at_110cb509C_110cb509f_110cb50Ev
// family 0x110cb70 _ZN3per10at_110cb709C_110cb709f_110cb70Ev
// family 0x110d420 _ZN3per10at_110d4209C_110d4209f_110d420Ej
// family 0x110d450 _ZN3per10at_110d4509C_110d4509f_110d450Ef
// family 0x110d480 _ZN3per10at_110d4809C_110d4809f_110d480Ef
// family 0x110d4a0 _ZN3per10at_110d4a09C_110d4a09f_110d4a0Ej
// family 0x110d4c0 _ZN3per10at_110d4c09C_110d4c09f_110d4c0Ej
// family 0x110d4e0 _ZN3per10at_110d4e09C_110d4e09f_110d4e0Ef
// family 0x110d560 _ZN3per10at_110d5609C_110d5609f_110d560Ej
// family 0x110d5d0 _ZN3per10at_110d5d09C_110d5d09f_110d5d0Ej
// family 0x110dc80 _ZN3per10at_110dc809C_110dc809f_110dc80EPv
// family 0x110e760 _ZN3per10at_110e7609C_110e7609f_110e760Ev
// family 0x110e820 _ZN3per10at_110e8209f_110e820EPNS0_11C_110e820_0EjPvj
// family 0x110e870 _ZN3per10at_110e8709f_110e870EmjPNS0_11C_110e870_1E
// family 0x110e890 _ZN3per10at_110e8909f_110e890EPvS1_mS1_
// family 0x110ea40 _ZN3per10at_110ea409f_110ea40Ev
// family 0x110ef40 _ZN3per10at_110ef409C_110ef409f_110ef40EPNS0_11C_110ef40_3E
// family 0x110efa0 _ZN3per10at_110efa09f_110efa0EPNS0_11C_110efa0_1E
// family 0x110f040 _ZN3per10at_110f0409f_110f040EPNS0_11C_110f040_1E
// family 0x110f1e0 _ZN3per10at_110f1e09C_110f1e09f_110f1e0Ej
// family 0x110f220 _ZN3per10at_110f2209C_110f2209f_110f220Ev
// family 0x110fac0 _ZN3per10at_110fac09C_110fac09f_110fac0Ev
// family 0x110fad0 _ZN3per10at_110fad09f_110fad0Ej
// family 0x110fbe0 _ZN3per10at_110fbe09C_110fbe09f_110fbe0Ev
// family 0x110ff70 _ZN3per10at_110ff709C_110ff709f_110ff70Ev
// family 0x110ff80 _ZN3per10at_110ff809f_110ff80EPNS0_11C_110ff80_1Ej
