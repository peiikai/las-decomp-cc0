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
namespace nn { namespace audio { struct CircularBufferSinkType; }}
namespace nn { namespace os { struct EventType; struct MutexType; }}
namespace nn { namespace audio {
IMPORT void* ReadCircularBufferSink(nn::audio::CircularBufferSinkType*, void*, unsigned long) noexcept;
}}
namespace nn { namespace os {
IMPORT void FinalizeEvent(nn::os::EventType*) noexcept;
IMPORT void FinalizeMutex(nn::os::MutexType*) noexcept;
IMPORT void LockMutex(nn::os::MutexType*) noexcept;
IMPORT void UnlockMutex(nn::os::MutexType*) noexcept;
}}

namespace per {
namespace at_10f00d0 {
struct C_10f00d0;
struct C_10f00d0_1;
struct C_10f00d0_2;
struct C_10f00d0 {
    unsigned long f_10f00d0(C_10f00d0_1* x1, void* x2, unsigned p3);
    C_10f00d0_1* m0;
    unsigned m8;
};
struct C_10f00d0_1 {
    unsigned char m0;
};
struct C_10f00d0_2 {
};
unsigned long C_10f00d0::f_10f00d0(C_10f00d0_1* x1, void* x2, unsigned p3) {
    unsigned long x3 = p3;
    m0 = x1;
    m8 = (unsigned)x3;
    if ((int)x3 >= 1) {
        x1->m0 = 0;
        if ((int)m8 >= 2) {
            C_10f00d0_2* x8_2 = (C_10f00d0_2*)1;
            do {
                *(unsigned char*)((char*)m0 + (unsigned long)x8_2) = 0;
                x8_2 = &(*(C_10f00d0_2*)((char*)x8_2 + 1));
            } while ((long)(unsigned long)x8_2 < (long)(int)m8);
        }
    }
    return 1;
}
}

namespace at_10f0120 {
struct C_10f0120 {
    void f_10f0120();
    unsigned long m0;
    unsigned m8;
    char _c[0x4];
    unsigned char m10;
    char _11[0x3];
    float m14;
};
void C_10f0120::f_10f0120() {
    if ((int)m8 >= 1) {
        unsigned long x8_2 = 0;
        do {
            *(unsigned char*)((char*)m0 + x8_2) = 0;
            x8_2 = x8_2 + 1;
        } while ((long)x8_2 < (long)(int)m8);
    }
    m10 = 0;
    m14 = 1.0f;
}
}

namespace at_10f0ab0 {
struct C_10f0ab0_0 {
    unsigned m0;
};
extern char data_1704180;
extern C_10f0ab0_0 data_1c533f0;
unsigned long f_10f0ab0(unsigned p0) {
    unsigned long x8_3;
    unsigned long x0 = p0;
    if ((unsigned)x0 <= 5) {
        x8_3 = *(unsigned*)((char*)&data_1704180 + ((long)(int)x0 << 2));
    } else {
        x8_3 = 0;
    }
    return (unsigned long)(((unsigned)x8_3 & ~data_1c533f0.m0) == 0);
}
}

namespace at_10f0ae0 {
unsigned f_10f0ae0(unsigned p0) {
    unsigned long x0 = p0;
    return ((unsigned)x0 == 2 ? 3 : ((unsigned)x0 == 1 ? 2 : 1));
}
}

namespace at_10f1180 {
struct C_10f1180_2;
struct C_10f1180;
struct C_10f1180_4;
struct C_10f1180_1;
struct C_10f1180_3;
struct C_10f1180_2 {
};
struct C_10f1180 {
    void f_10f1180();
    char _0[0xa08];
    C_10f1180_2 ma08;
    char _a09[0x7];
    unsigned ma10;
    char _a14[0x14];
    unsigned char ma28;
    char _a29[0x7];
    void* ma30;
    void* ma38;
    C_10f1180_3* ma40;
};
struct C_10f1180_4 {
};
struct C_10f1180_1 {
    char _0[0x968];
    C_10f1180_4 m968;
};
struct C_10f1180_3 {
    void sub_1119e00(void*, unsigned long);
};
C_10f1180_1* sub_10e4960();
void C_10f1180::f_10f1180() {
    if (!ma40 || ma10 != 1 || ma28 != 0) {
        return;
    }
    void* x20_1 = ma30;
    void* x21_1 = ma38;
    nn::os::LockMutex((nn::os::MutexType*)&sub_10e4960()->m968);
    unsigned long x21_2 = (unsigned long)nn::audio::ReadCircularBufferSink((nn::audio::CircularBufferSinkType*)&ma08, x20_1, (unsigned long)x21_1);
    nn::os::UnlockMutex((nn::os::MutexType*)&sub_10e4960()->m968);
    if (x21_2 != 0) {
        ma40->sub_1119e00(x20_1, x21_2 >> 1);
        return;
    }
}
}

namespace at_10f2370 {
struct C_10f2370_0;
struct C_10f2370_5;
struct C_10f2370_2;
struct C_10f2370_3;
struct C_10f2370_4;
struct C_10f2370_1;
struct C_10f2370_0 {
    char _0[0x8];
    C_10f2370_0* m8;
};
struct C_10f2370_5 {
};
struct C_10f2370_2 {
};
struct C_10f2370_3 {
};
struct C_10f2370_4 {
};
struct C_10f2370_1 {
    char _0[0xfc];
    unsigned mfc;
    unsigned m100;
    char _104[0x8];
    unsigned m10c;
    unsigned m110;
    char _114[0x49c];
    C_10f2370_2 m5b0;
    char _5b1[0xf7];
    C_10f2370_3 m6a8;
    char _6a9[0x1ef];
    C_10f2370_4 m898;
    char _899[0x7];
    C_10f2370_0* m8a0;
    char _8a8[0xb8];
    unsigned char m960;
    unsigned char m961;
    unsigned char m962;
    char _963[0x25];
    C_10f2370_5 m988;
    char _989[0xe3];
    unsigned char ma6c;
};
void* sub_10e4960();
void* sub_110ea40();
void sub_110f1e0(void*, unsigned);
unsigned sub_1117c40(void*, unsigned);
void sub_1118c70(void*);
void sub_1119680(void*, unsigned, unsigned);
void f_10f2370(C_10f2370_1* x0) {
    C_10f2370_0* x22_1pa;
    nn::os::LockMutex((nn::os::MutexType*)&x0->m988);
    if (x0->m960 != 0 && x0->m961 != 0 && x0->ma6c != 0) {
        sub_1119680(&x0->m5b0, 1, ~sub_1117c40(&x0->m5b0, 1) & 1);
        sub_1119680(&x0->m5b0, 2, ~sub_1117c40(&x0->m5b0, 2) & 1);
        sub_1119680(&x0->m5b0, 3, ~sub_1117c40(&x0->m5b0, 3) & 1);
        if (x0->m962 != 0) {
            sub_1119680(&x0->m6a8, 1, ~sub_1117c40(&x0->m6a8, 1) & 1);
            sub_1119680(&x0->m6a8, 2, ~sub_1117c40(&x0->m6a8, 2) & 1);
        }
    }
    nn::os::LockMutex((nn::os::MutexType*)((char*)sub_10e4960() + 2216));
    C_10f2370_0* x22_1p = x0->m8a0;
    C_10f2370_0* x22_1 = x22_1p;
    if ((void*)x22_1p != (void*)&x0->m898) {
        do {
            sub_1118c70(((char*)x22_1 - 64));
            x22_1pa = x22_1->m8;
            x22_1 = x22_1pa;
        } while ((void*)x22_1pa != (void*)&x0->m898);
    }
    nn::os::UnlockMutex((nn::os::MutexType*)((char*)sub_10e4960() + 2216));
    unsigned x8_10 = x0->m100;
    if ((int)x8_10 < (int)x0->mfc) {
        x0->m100 = x8_10 + 1;
        sub_110f1e0(sub_110ea40(), 64);
    }
    unsigned x8_12 = x0->m110;
    if ((int)x8_12 < (int)x0->m10c) {
        x0->m110 = x8_12 + 1;
        sub_110f1e0(sub_110ea40(), 64);
    }
    nn::os::UnlockMutex((nn::os::MutexType*)&x0->m988);
}
}

namespace at_10f24f0 {
struct C_10f24f0_0;
struct C_10f24f0_3;
struct C_10f24f0_2;
struct C_10f24f0_1;
struct C_10f24f0_0 {
    char _0[0x8];
    C_10f24f0_0* m8;
};
struct C_10f24f0_3 {
};
struct C_10f24f0_2 {
};
struct C_10f24f0_1 {
    char _0[0x560];
    C_10f24f0_2 m560;
    char _561[0x337];
    C_10f24f0_3 m898;
    char _899[0x7];
    C_10f24f0_0* m8a0;
    char _8a8[0xb8];
    unsigned char m960;
};
void* sub_10e4960();
void sub_1117e00(void*);
void f_10f24f0(C_10f24f0_1* x0) {
    C_10f24f0_0* x21_1pa;
    if (x0->m960 != 0) {
        nn::os::LockMutex((nn::os::MutexType*)((char*)sub_10e4960() + 2216));
        C_10f24f0_0* x21_1p = x0->m8a0;
        C_10f24f0_0* x21_1 = x21_1p;
        if ((void*)x21_1p != (void*)&x0->m898) {
            do {
                sub_1117e00(((char*)x21_1 - 64));
                x21_1pa = x21_1->m8;
                x21_1 = x21_1pa;
            } while ((void*)x21_1pa != (void*)&x0->m898);
        }
        nn::os::UnlockMutex((nn::os::MutexType*)((char*)sub_10e4960() + 2216));
        sub_1117e00(&x0->m560);
        return;
    }
}
}

namespace at_10f3a60 {
struct C_10f3a60_3;
struct C_10f3a60;
struct C_10f3a60_1;
struct C_10f3a60_2;
struct C_10f3a60_6;
struct C_10f3a60_4;
struct C_10f3a60_7;
struct C_10f3a60_5;
struct C_10f3a60_3 {
    void sub_10f3d00();
};
struct C_10f3a60 {
    void f_10f3a60();
    void* m0;
    char _8[0xf4];
    unsigned mfc;
    char _100[0x138];
    C_10f3a60_3 m238;
};
struct C_10f3a60_1 {
    C_10f3a60_4* m0;
};
struct C_10f3a60_2 {
    C_10f3a60_5* m0;
};
struct C_10f3a60_6 {
};
struct C_10f3a60_4 {
    char _0[0x10];
    C_10f3a60_6 m10;
};
struct C_10f3a60_7 {
};
struct C_10f3a60_5 {
    char _0[0x10];
    C_10f3a60_7 m10;
};
extern C_10f3a60_1 data_1c941f0;
extern C_10f3a60_2 data_1c94280;
void C_10f3a60::f_10f3a60() {
    m0 = &data_1c94280.m0->m10;
    m238.sub_10f3d00();
    m0 = &data_1c941f0.m0->m10;
    mfc = 3;
}
}

namespace at_10f3ab0 {
struct C_10f3ab0_2;
struct C_10f3ab0;
struct C_10f3ab0_1;
struct C_10f3ab0_4;
struct C_10f3ab0_3;
struct C_10f3ab0_2 {
    void sub_10f3d00();
};
struct C_10f3ab0 {
    void f_10f3ab0();
    void* m0;
    char _8[0x230];
    C_10f3ab0_2 m238;
};
struct C_10f3ab0_1 {
    C_10f3ab0_3* m0;
};
struct C_10f3ab0_4 {
};
struct C_10f3ab0_3 {
    char _0[0x10];
    C_10f3ab0_4 m10;
};
extern C_10f3ab0_1 data_1c94280;
void C_10f3ab0::f_10f3ab0() {
    m0 = &data_1c94280.m0->m10;
    m238.sub_10f3d00();
    ::operator delete(this);
}
}

namespace at_10f3d60 {
struct C_10f3d60_0;
struct C_10f3d60_1;
struct C_10f3d60_2;
struct C_10f3d60_0 {
    void* m0;
    char _8[0x10];
    void* m18;
};
struct C_10f3d60_1 {
    void* m0;
};
struct C_10f3d60_2 {
    void* m0;
};
void sub_10f4050(void*);
extern C_10f3d60_1 data_1c94200;
extern C_10f3d60_2 data_1c94290;
void f_10f3d60(C_10f3d60_0* x0) {
    void* x8_2 = data_1c94290.m0;
    *(void**)((char*)x0 - 192) = ((char*)x8_2 + 16);
    x0->m0 = ((char*)x8_2 + 136);
    x0->m18 = ((char*)x8_2 + 176);
    sub_10f4050(((char*)x0 - 192));
    *(void**)((char*)x0 - 192) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 184));
}
}

namespace at_10f3dc0 {
struct C_10f3dc0_0;
struct C_10f3dc0_1;
struct C_10f3dc0_2;
struct C_10f3dc0_0 {
    void* m0;
};
struct C_10f3dc0_1 {
    void* m0;
};
struct C_10f3dc0_2 {
    void* m0;
};
void sub_10f4050(void*);
extern C_10f3dc0_1 data_1c94200;
extern C_10f3dc0_2 data_1c94290;
void f_10f3dc0(C_10f3dc0_0* x0) {
    void* x8_2 = data_1c94290.m0;
    *(void**)((char*)x0 - 216) = ((char*)x8_2 + 16);
    *(void**)((char*)x0 - 24) = ((char*)x8_2 + 136);
    x0->m0 = ((char*)x8_2 + 176);
    sub_10f4050(((char*)x0 - 216));
    *(void**)((char*)x0 - 216) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 208));
}
}

namespace at_10f3e20 {
struct C_10f3e20_3;
struct C_10f3e20;
struct C_10f3e20_1;
struct C_10f3e20_2;
struct C_10f3e20_3 {
};
struct C_10f3e20 {
    void sub_10f4050();
    void f_10f3e20();
    void* m0;
    C_10f3e20_3 m8;
    char _9[0xb7];
    void* mc0;
    char _c8[0x10];
    void* md8;
};
struct C_10f3e20_1 {
    void* m0;
};
struct C_10f3e20_2 {
    void* m0;
};
extern C_10f3e20_1 data_1c94200;
extern C_10f3e20_2 data_1c94290;
void C_10f3e20::f_10f3e20() {
    void* x8_2 = data_1c94290.m0;
    m0 = ((char*)x8_2 + 16);
    mc0 = ((char*)x8_2 + 136);
    md8 = ((char*)x8_2 + 176);
    sub_10f4050();
    m0 = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)&m8);
    ::operator delete(this);
}
}

namespace at_10f3e80 {
struct C_10f3e80_0;
struct C_10f3e80_1;
struct C_10f3e80_2;
struct C_10f3e80_0 {
    void* m0;
    char _8[0x10];
    void* m18;
};
struct C_10f3e80_1 {
    void* m0;
};
struct C_10f3e80_2 {
    void* m0;
};
void sub_10f4050(void*);
extern C_10f3e80_1 data_1c94200;
extern C_10f3e80_2 data_1c94290;
void f_10f3e80(C_10f3e80_0* x0) {
    void* x8_2 = data_1c94290.m0;
    *(void**)((char*)x0 - 192) = ((char*)x8_2 + 16);
    x0->m0 = ((char*)x8_2 + 136);
    x0->m18 = ((char*)x8_2 + 176);
    sub_10f4050(((char*)x0 - 192));
    *(void**)((char*)x0 - 192) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 184));
    ::operator delete(((char*)x0 - 192));
}
}

namespace at_10f3ef0 {
struct C_10f3ef0_0;
struct C_10f3ef0_1;
struct C_10f3ef0_2;
struct C_10f3ef0_0 {
    void* m0;
};
struct C_10f3ef0_1 {
    void* m0;
};
struct C_10f3ef0_2 {
    void* m0;
};
void sub_10f4050(void*);
extern C_10f3ef0_1 data_1c94200;
extern C_10f3ef0_2 data_1c94290;
void f_10f3ef0(C_10f3ef0_0* x0) {
    void* x8_2 = data_1c94290.m0;
    *(void**)((char*)x0 - 216) = ((char*)x8_2 + 16);
    *(void**)((char*)x0 - 24) = ((char*)x8_2 + 136);
    x0->m0 = ((char*)x8_2 + 176);
    sub_10f4050(((char*)x0 - 216));
    *(void**)((char*)x0 - 216) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 208));
    ::operator delete(((char*)x0 - 216));
}
}

namespace at_10f64e0 {
struct C_10f64e0_0 {
    char _0[0x288];
    unsigned m288;
};
void sub_10f5260(void*, void*);
void f_10f64e0(C_10f64e0_0* x0, void* x1) {
    if (x0->m288 != 0) {
        return;
    }
    sub_10f5260(((char*)x0 - 216), x1);
}
}

namespace at_10fc5c0 {
struct C_10fc5c0_3;
struct C_10fc5c0;
struct C_10fc5c0_1;
struct C_10fc5c0_2;
struct C_10fc5c0_6;
struct C_10fc5c0_4;
struct C_10fc5c0_7;
struct C_10fc5c0_5;
struct C_10fc5c0_3 {
    void sub_10fdc50();
};
struct C_10fc5c0 {
    void f_10fc5c0();
    void* m0;
    char _8[0xf4];
    unsigned mfc;
    char _100[0x200];
    C_10fc5c0_3 m300;
};
struct C_10fc5c0_1 {
    C_10fc5c0_4* m0;
};
struct C_10fc5c0_2 {
    C_10fc5c0_5* m0;
};
struct C_10fc5c0_6 {
};
struct C_10fc5c0_4 {
    char _0[0x10];
    C_10fc5c0_6 m10;
};
struct C_10fc5c0_7 {
};
struct C_10fc5c0_5 {
    char _0[0x10];
    C_10fc5c0_7 m10;
};
extern C_10fc5c0_1 data_1c941f0;
extern C_10fc5c0_2 data_1c94308;
void C_10fc5c0::f_10fc5c0() {
    m0 = &data_1c94308.m0->m10;
    m300.sub_10fdc50();
    m0 = &data_1c941f0.m0->m10;
    mfc = 3;
}
}

namespace at_10fc610 {
struct C_10fc610_2;
struct C_10fc610;
struct C_10fc610_1;
struct C_10fc610_4;
struct C_10fc610_3;
struct C_10fc610_2 {
    void sub_10fdc50();
};
struct C_10fc610 {
    void f_10fc610();
    void* m0;
    char _8[0x2f8];
    C_10fc610_2 m300;
};
struct C_10fc610_1 {
    C_10fc610_3* m0;
};
struct C_10fc610_4 {
};
struct C_10fc610_3 {
    char _0[0x10];
    C_10fc610_4 m10;
};
extern C_10fc610_1 data_1c94308;
void C_10fc610::f_10fc610() {
    m0 = &data_1c94308.m0->m10;
    m300.sub_10fdc50();
    ::operator delete(this);
}
}

namespace at_10fdcb0 {
struct C_10fdcb0_3;
struct C_10fdcb0_0;
struct C_10fdcb0_1;
struct C_10fdcb0_2;
struct C_10fdcb0_3 {
};
struct C_10fdcb0_0 {
    void* m0;
    char _8[0x11940];
    C_10fdcb0_3 m11948;
};
struct C_10fdcb0_1 {
    void* m0;
};
struct C_10fdcb0_2 {
    void* m0;
};
void sub_10fee90(void*);
extern C_10fdcb0_1 data_1c94200;
extern C_10fdcb0_2 data_1c94310;
void f_10fdcb0(C_10fdcb0_0* x0) {
    void* x8_2 = data_1c94310.m0;
    *(void**)((char*)x0 - 192) = ((char*)x8_2 + 16);
    x0->m0 = ((char*)x8_2 + 120);
    sub_10fee90(((char*)x0 - 192));
    nn::os::FinalizeMutex((nn::os::MutexType*)&x0->m11948);
    *(void**)((char*)x0 - 192) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 184));
}
}

namespace at_10fdd20 {
struct C_10fdd20_4;
struct C_10fdd20_3;
struct C_10fdd20;
struct C_10fdd20_1;
struct C_10fdd20_2;
struct C_10fdd20_4 {
};
struct C_10fdd20_3 {
};
struct C_10fdd20 {
    void sub_10fee90();
    void f_10fdd20();
    void* m0;
    C_10fdd20_3 m8;
    char _9[0xb7];
    void* mc0;
    char _c8[0x11940];
    C_10fdd20_4 m11a08;
};
struct C_10fdd20_1 {
    void* m0;
};
struct C_10fdd20_2 {
    void* m0;
};
extern C_10fdd20_1 data_1c94200;
extern C_10fdd20_2 data_1c94310;
void C_10fdd20::f_10fdd20() {
    void* x8_2 = data_1c94310.m0;
    m0 = ((char*)x8_2 + 16);
    mc0 = ((char*)x8_2 + 120);
    sub_10fee90();
    nn::os::FinalizeMutex((nn::os::MutexType*)&m11a08);
    m0 = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)&m8);
    ::operator delete(this);
}
}

namespace at_10fdd90 {
struct C_10fdd90_3;
struct C_10fdd90_0;
struct C_10fdd90_1;
struct C_10fdd90_2;
struct C_10fdd90_3 {
};
struct C_10fdd90_0 {
    void* m0;
    char _8[0x11940];
    C_10fdd90_3 m11948;
};
struct C_10fdd90_1 {
    void* m0;
};
struct C_10fdd90_2 {
    void* m0;
};
void sub_10fee90(void*);
extern C_10fdd90_1 data_1c94200;
extern C_10fdd90_2 data_1c94310;
void f_10fdd90(C_10fdd90_0* x0) {
    void* x8_2 = data_1c94310.m0;
    *(void**)((char*)x0 - 192) = ((char*)x8_2 + 16);
    x0->m0 = ((char*)x8_2 + 120);
    sub_10fee90(((char*)x0 - 192));
    nn::os::FinalizeMutex((nn::os::MutexType*)&x0->m11948);
    *(void**)((char*)x0 - 192) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 184));
    ::operator delete(((char*)x0 - 192));
}
}

}
// family 0x10f00d0 _ZN3per10at_10f00d09C_10f00d09f_10f00d0EPNS0_11C_10f00d0_1EPvj
// family 0x10f0120 _ZN3per10at_10f01209C_10f01209f_10f0120Ev
// family 0x10f0ab0 _ZN3per10at_10f0ab09f_10f0ab0Ej
// family 0x10f0ae0 _ZN3per10at_10f0ae09f_10f0ae0Ej
// family 0x10f1180 _ZN3per10at_10f11809C_10f11809f_10f1180Ev
// family 0x10f2370 _ZN3per10at_10f23709f_10f2370EPNS0_11C_10f2370_1E
// family 0x10f24f0 _ZN3per10at_10f24f09f_10f24f0EPNS0_11C_10f24f0_1E
// family 0x10f3a60 _ZN3per10at_10f3a609C_10f3a609f_10f3a60Ev
// family 0x10f3ab0 _ZN3per10at_10f3ab09C_10f3ab09f_10f3ab0Ev
// family 0x10f3d60 _ZN3per10at_10f3d609f_10f3d60EPNS0_11C_10f3d60_0E
// family 0x10f3dc0 _ZN3per10at_10f3dc09f_10f3dc0EPNS0_11C_10f3dc0_0E
// family 0x10f3e20 _ZN3per10at_10f3e209C_10f3e209f_10f3e20Ev
// family 0x10f3e80 _ZN3per10at_10f3e809f_10f3e80EPNS0_11C_10f3e80_0E
// family 0x10f3ef0 _ZN3per10at_10f3ef09f_10f3ef0EPNS0_11C_10f3ef0_0E
// family 0x10f64e0 _ZN3per10at_10f64e09f_10f64e0EPNS0_11C_10f64e0_0EPv
// family 0x10fc5c0 _ZN3per10at_10fc5c09C_10fc5c09f_10fc5c0Ev
// family 0x10fc610 _ZN3per10at_10fc6109C_10fc6109f_10fc610Ev
// family 0x10fdcb0 _ZN3per10at_10fdcb09f_10fdcb0EPNS0_11C_10fdcb0_0E
// family 0x10fdd20 _ZN3per10at_10fdd209C_10fdd209f_10fdd20Ev
// family 0x10fdd90 _ZN3per10at_10fdd909f_10fdd90EPNS0_11C_10fdd90_0E
