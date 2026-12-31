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
namespace nn { namespace audio { struct AudioRendererConfig; struct FinalMixType; }}
namespace nn { namespace os { struct EventType; struct MutexType; struct ThreadType; }}
namespace nn { namespace audio {
IMPORT void ReleaseFinalMix(nn::audio::AudioRendererConfig*, nn::audio::FinalMixType*) noexcept;
}}
namespace nn { namespace detail {
IMPORT void UnexpectedDefaultImpl(char const*, char const*, int) noexcept;
}}
namespace nn { namespace diag { namespace detail {
IMPORT void AbortImpl(char const*, char const*, char const*, int) noexcept;
}}}
namespace nn { namespace os {
IMPORT void FinalizeEvent(nn::os::EventType*) noexcept;
IMPORT void InitializeMutex(nn::os::MutexType*, bool, int) noexcept;
IMPORT void SetThreadNamePointer(nn::os::ThreadType*, char const*) noexcept;
}}
namespace nn { namespace util {
struct IMPORT BinaryFileHeader { unsigned IsRelocated() const noexcept; void GetAlignment() const noexcept; void GetRelocationTable() noexcept; void SetRelocated(bool) noexcept; };
IMPORT void ConvertCharacterUtf8ToUtf32(unsigned int*, char const*) noexcept;
}}

namespace per {
namespace at_1110080 {
struct C_1110080;
struct C_1110080_1;
struct C_1110080 {
    void f_1110080(unsigned p1);
    unsigned m0;
    char _4[0xd4];
    C_1110080_1* md8;
};
struct C_1110080_1 {
    void sub_110f290(unsigned);
};
void C_1110080::f_1110080(unsigned p1) {
    unsigned long x1 = p1;
    m0 = (unsigned)x1;
    C_1110080_1* x0_1 = md8;
    if (x0_1) {
        x0_1->sub_110f290((unsigned)x1);
        return;
    }
}
}

namespace at_11100a0 {
struct C_11100a0;
struct C_11100a0_1;
struct C_11100a0 {
    void f_11100a0(unsigned p1);
    char _0[0x4];
    unsigned m4;
    char _8[0x78];
    unsigned m80;
    unsigned m84;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    char _b0[0x28];
    C_11100a0_1* md8;
};
struct C_11100a0_1 {
    void sub_110f220();
    void sub_110f410(unsigned);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8c];
    unsigned mac;
    unsigned mb0;
    char _b4[0xc];
    void* mc0;
};
void C_11100a0::f_11100a0(unsigned p1) {
    unsigned long x1 = p1;
    m4 = (unsigned)x1;
    C_11100a0_1* x0_1 = md8;
    if (x0_1) {
        unsigned x19_1 = (unsigned)x1;
        if ((unsigned)x1 != 1) {
            if (x19_1 == 0) {
                unsigned x8_1 = m84;
                x0_1->mac = x8_1;
                C_11100a0_1* x8_2 = md8;
                unsigned x9_1 = m80;
                x8_2->mb0 = x9_1;
                C_11100a0_1* x8_3 = md8;
                void* x9_2 = m88;
                void* x10_1 = m90;
                void* x11_1 = m98;
                void* x12_1 = ma0;
                x8_3->m10 = x11_1;
                x8_3->m18 = x12_1;
                x8_3->m0 = x9_2;
                x8_3->m8 = x10_1;
                C_11100a0_1* x8_4 = md8;
                x8_4->mc0 = ma8;
            }
        } else {
            x0_1->sub_110f220();
        }
        md8->sub_110f410(x19_1);
        return;
    }
}
}

namespace at_1110140 {
struct C_1110140 {
    void f_1110140();
    char _0[0x8];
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
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    char _80[0x58];
    void* md8;
};
void C_1110140::f_1110140() {
    void* x8_1 = md8;
    if (x8_1) {
        void* x9_1 = m8;
        void* x10_1 = m10;
        *(void**)((char*)x8_1 + 60) = m18;
        *(void**)((char*)x8_1 + 52) = x10_1;
        *(void**)((char*)x8_1 + 44) = x9_1;
        void* x9_2 = m20;
        void* x10_2 = m28;
        void* x11_2 = m30;
        *(void**)((char*)x8_1 + 92) = m38;
        *(void**)((char*)x8_1 + 84) = x11_2;
        *(void**)((char*)x8_1 + 76) = x10_2;
        *(void**)((char*)x8_1 + 68) = x9_2;
        void* x9_3 = m40;
        void* x10_3 = m48;
        void* x11_3 = m50;
        *(void**)((char*)x8_1 + 124) = m58;
        *(void**)((char*)x8_1 + 116) = x11_3;
        *(void**)((char*)x8_1 + 108) = x10_3;
        *(void**)((char*)x8_1 + 100) = x9_3;
        void* x9_4 = m60;
        void* x10_4 = m68;
        void* x11_4 = m70;
        *(void**)((char*)x8_1 + 156) = m78;
        *(void**)((char*)x8_1 + 148) = x11_4;
        *(void**)((char*)x8_1 + 140) = x10_4;
        *(void**)((char*)x8_1 + 132) = x9_4;
    }
}
}

namespace at_11101b0 {
struct C_11101b0;
struct C_11101b0_1;
struct C_11101b0 {
    void* f_11101b0();
    char _0[0xd8];
    C_11101b0_1* md8;
};
struct C_11101b0_1 {
    char _0[0xb8];
    void* mb8;
};
void* C_11101b0::f_11101b0() {
    C_11101b0_1* x8_1 = md8;
    if (x8_1) {
        return x8_1->mb8;
    }
    return nullptr;
}
}

namespace at_11101d0 {
struct C_11101d0 {
    void f_11101d0(unsigned p1, unsigned p2);
    char _0[0x70];
    unsigned char m70;
    char _71[0xb];
    unsigned short m7c;
};
void C_11101d0::f_11101d0(unsigned p1, unsigned p2) {
    unsigned long x1 = p1;
    m70 = (unsigned)x1 & 1;
    if (x1 >> 0 & 1) {
        m7c = p2;
    }
}
}

namespace at_11101f0 {
struct C_11101f0;
struct C_11101f0_1;
struct C_11101f0 {
    void f_11101f0(unsigned p1, C_11101f0_1* x2);
    char _0[0x71];
    unsigned char m71;
    char _72[0x8];
    unsigned short m7a;
};
struct C_11101f0_1 {
    void* m0;
    unsigned short m8;
};
void C_11101f0::f_11101f0(unsigned p1, C_11101f0_1* x2) {
    unsigned long x1 = p1;
    m71 = (unsigned)x1 & 1;
    if (x1 >> 0 & 1) {
        void* x8_2 = x2->m0;
        m7a = x2->m8;
        *(void**)((char*)this + 114) = x8_2;
    }
}
}

namespace at_1110290 {
struct C_1110290;
struct C_1110290_1;
struct C_1110290_2;
struct C_1110290_6;
struct C_1110290_7;
struct C_1110290_3;
struct C_1110290_4;
struct C_1110290_5;
struct C_1110290_8;
struct C_1110290 {
    bool f_1110290(C_1110290_3* x1, unsigned p2);
    C_1110290_4* m0;
    C_1110290_5* m8;
};
struct C_1110290_1 {
    unsigned sub_1110570();
    unsigned sub_1110590();
    float sub_11105b0();
    void sub_11105d0(void*, void*, unsigned);
    C_1110290_2* sub_11106b0();
    unsigned sub_1110730();
    unsigned sub_1110760();
    unsigned sub_1110790();
};
struct C_1110290_2 {
    unsigned m0;
    unsigned char m4;
};
struct C_1110290_6 {
};
struct C_1110290_7 {
};
struct C_1110290_3 {
    float m0;
    unsigned m4;
    unsigned char m8;
    unsigned char m9;
    unsigned char ma;
    C_1110290_6 mb;
    C_1110290_7 mc;
    char _d[0x2];
    unsigned char mf;
    unsigned char m10;
    unsigned char m11;
};
struct C_1110290_4 {
    char _0[0x8];
    unsigned m8;
};
struct C_1110290_5 {
    C_1110290_8* sub_11104b0(unsigned);
};
struct C_1110290_8 {
    C_1110290_1* sub_1110510();
};
bool C_1110290::f_1110290(C_1110290_3* x1, unsigned p2) {
    unsigned x0_16;
    C_1110290_1* x0_3 = m8->sub_11104b0(p2)->sub_1110510();
    x1->m0 = x0_3->sub_11105b0();
    x1->m9 = x0_3->sub_1110570();
    x1->ma = x0_3->sub_1110590();
    x0_3->sub_11105d0(&x1->mb, &x1->mc, 3);
    C_1110290_2* x0_10 = x0_3->sub_11106b0();
    unsigned x8_1 = x0_10->m0;
    x1->m8 = x0_10->m4;
    x1->m4 = x8_1;
    if (m0->m8 >> 8 >= 257) {
        x1->mf = x0_3->sub_1110730();
        x1->m10 = x0_3->sub_1110760();
        x0_16 = x0_3->sub_1110790();
    } else {
        x0_16 = 0;
        *(unsigned short*)((char*)x1 + 15) = 64;
    }
    x1->m11 = x0_16;
    return 1;
}
}

namespace at_1110500 {
struct C_1110500_0 {
    char _0[0x4];
    int m4;
};
unsigned long f_1110500(C_1110500_0* x0) {
    return (unsigned long)((unsigned long)((char*)x0 + (long)x0->m4));
}
}

namespace at_1110570 {
struct C_1110570 {
    unsigned long f_1110570();
    unsigned char m0;
    char _1[0x3];
    unsigned m4;
};
unsigned long C_1110570::f_1110570() {
    if (!(m0 >> 0 & 1)) {
        return 64;
    }
    return (unsigned long)m4;
}
}

namespace at_1110590 {
struct C_1110590 {
    unsigned f_1110590();
    unsigned char m0;
    char _1[0x3];
    unsigned m4;
};
unsigned C_1110590::f_1110590() {
    if (!(m0 >> 0 & 1)) {
        return 0;
    }
    return m4 >> 8;
}
}

namespace at_11107c0 {
struct C_11107c0 {
    unsigned long f_11107c0();
    char _0[0x4];
    unsigned char m4;
    char _5[0x3];
    unsigned m8;
};
unsigned long C_11107c0::f_11107c0() {
    if (!(m4 >> 0 & 1)) {
        return 64;
    }
    return (unsigned long)m8;
}
}

namespace at_11109a0 {
struct C_11109a0_3;
struct C_11109a0;
struct C_11109a0_1;
struct C_11109a0_2;
struct C_11109a0_3 {
};
struct C_11109a0 {
    void sub_1110c90();
    void f_11109a0();
    void* m0;
    C_11109a0_3 m8;
    char _9[0xb7];
    void* mc0;
    char _c8[0x10];
    void* md8;
};
struct C_11109a0_1 {
    void* m0;
};
struct C_11109a0_2 {
    void* m0;
};
extern C_11109a0_1 data_1c94200;
extern C_11109a0_2 data_1c94410;
void C_11109a0::f_11109a0() {
    void* x8_2 = data_1c94410.m0;
    m0 = ((char*)x8_2 + 16);
    mc0 = ((char*)x8_2 + 128);
    md8 = ((char*)x8_2 + 168);
    sub_1110c90();
    m0 = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)&m8);
}
}

namespace at_1110a00 {
struct C_1110a00_0;
struct C_1110a00_1;
struct C_1110a00_2;
struct C_1110a00_0 {
    void* m0;
    char _8[0x10];
    void* m18;
};
struct C_1110a00_1 {
    void* m0;
};
struct C_1110a00_2 {
    void* m0;
};
void sub_1110c90(void*);
extern C_1110a00_1 data_1c94200;
extern C_1110a00_2 data_1c94410;
void f_1110a00(C_1110a00_0* x0) {
    void* x8_2 = data_1c94410.m0;
    *(void**)((char*)x0 - 192) = ((char*)x8_2 + 16);
    x0->m0 = ((char*)x8_2 + 128);
    x0->m18 = ((char*)x8_2 + 168);
    sub_1110c90(((char*)x0 - 192));
    *(void**)((char*)x0 - 192) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 184));
}
}

namespace at_1110a60 {
struct C_1110a60_0;
struct C_1110a60_1;
struct C_1110a60_2;
struct C_1110a60_0 {
    void* m0;
};
struct C_1110a60_1 {
    void* m0;
};
struct C_1110a60_2 {
    void* m0;
};
void sub_1110c90(void*);
extern C_1110a60_1 data_1c94200;
extern C_1110a60_2 data_1c94410;
void f_1110a60(C_1110a60_0* x0) {
    void* x8_2 = data_1c94410.m0;
    *(void**)((char*)x0 - 216) = ((char*)x8_2 + 16);
    *(void**)((char*)x0 - 24) = ((char*)x8_2 + 128);
    x0->m0 = ((char*)x8_2 + 168);
    sub_1110c90(((char*)x0 - 216));
    *(void**)((char*)x0 - 216) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 208));
}
}

namespace at_1110ac0 {
struct C_1110ac0_3;
struct C_1110ac0;
struct C_1110ac0_1;
struct C_1110ac0_2;
struct C_1110ac0_3 {
};
struct C_1110ac0 {
    void sub_1110c90();
    void f_1110ac0();
    void* m0;
    C_1110ac0_3 m8;
    char _9[0xb7];
    void* mc0;
    char _c8[0x10];
    void* md8;
};
struct C_1110ac0_1 {
    void* m0;
};
struct C_1110ac0_2 {
    void* m0;
};
extern C_1110ac0_1 data_1c94200;
extern C_1110ac0_2 data_1c94410;
void C_1110ac0::f_1110ac0() {
    void* x8_2 = data_1c94410.m0;
    m0 = ((char*)x8_2 + 16);
    mc0 = ((char*)x8_2 + 128);
    md8 = ((char*)x8_2 + 168);
    sub_1110c90();
    m0 = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)&m8);
    ::operator delete(this);
}
}

namespace at_1110b20 {
struct C_1110b20_0;
struct C_1110b20_1;
struct C_1110b20_2;
struct C_1110b20_0 {
    void* m0;
    char _8[0x10];
    void* m18;
};
struct C_1110b20_1 {
    void* m0;
};
struct C_1110b20_2 {
    void* m0;
};
void sub_1110c90(void*);
extern C_1110b20_1 data_1c94200;
extern C_1110b20_2 data_1c94410;
void f_1110b20(C_1110b20_0* x0) {
    void* x8_2 = data_1c94410.m0;
    *(void**)((char*)x0 - 192) = ((char*)x8_2 + 16);
    x0->m0 = ((char*)x8_2 + 128);
    x0->m18 = ((char*)x8_2 + 168);
    sub_1110c90(((char*)x0 - 192));
    *(void**)((char*)x0 - 192) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 184));
    ::operator delete(((char*)x0 - 192));
}
}

namespace at_1110b90 {
struct C_1110b90_0;
struct C_1110b90_1;
struct C_1110b90_2;
struct C_1110b90_0 {
    void* m0;
};
struct C_1110b90_1 {
    void* m0;
};
struct C_1110b90_2 {
    void* m0;
};
void sub_1110c90(void*);
extern C_1110b90_1 data_1c94200;
extern C_1110b90_2 data_1c94410;
void f_1110b90(C_1110b90_0* x0) {
    void* x8_2 = data_1c94410.m0;
    *(void**)((char*)x0 - 216) = ((char*)x8_2 + 16);
    *(void**)((char*)x0 - 24) = ((char*)x8_2 + 128);
    x0->m0 = ((char*)x8_2 + 168);
    sub_1110c90(((char*)x0 - 216));
    *(void**)((char*)x0 - 216) = ((char*)data_1c94200.m0 + 16);
    nn::os::FinalizeEvent((nn::os::EventType*)((char*)x0 - 208));
    ::operator delete(((char*)x0 - 216));
}
}

namespace at_1110c00 {
struct C_1110c00_1;
struct C_1110c00;
struct C_1110c00_2;
struct C_1110c00_1 {
    void sub_1109b60();
};
struct C_1110c00 {
    void sub_10ead00(void*);
    void f_1110c00(void* x1);
    char _0[0xf0];
    unsigned char mf0;
    char _f1[0x2];
    unsigned char mf3;
    float mf4;
    void* mf8;
    void* m100;
    unsigned m108;
    char _10c[0xc];
    unsigned m118;
    char _11c[0x1c];
    C_1110c00_1 m138;
    char _139[0xf];
    float m148;
    char _14c[0x5];
    unsigned char m151;
    char _152[0x4];
    unsigned char m156;
    char _157[0x9];
    void* m160;
    unsigned m168;
    unsigned short m16c;
    unsigned char m16e;
};
struct C_1110c00_2 {
    unsigned m0;
};
void C_1110c00::f_1110c00(void* x1) {
    sub_10ead00(x1);
    *(unsigned short*)((char*)this + 241) = 16384;
    mf4 = 1.0f;
    mf8 = nullptr;
    m100 = nullptr;
    C_1110c00_1* x0_1 = &m138;
    m108 = 0xffffffff;
    m148 = 1.0f;
    m151 = 64;
    C_1110c00_2* x8_4 = &(*(C_1110c00_2*)((char*)this + 338));
    m118 = 0;
    m168 = 0;
    x8_4->m0 = 32512;
    m156 = 0;
    x0_1->sub_1109b60();
    mf0 = 0;
    mf3 = 255;
    m160 = nullptr;
    m16c = 256;
    m16e = 0;
}
}

namespace at_1110da0 {
struct C_1110da0_6;
struct C_1110da0_5;
struct C_1110da0;
struct C_1110da0_1;
struct C_1110da0_2;
struct C_1110da0_3;
struct C_1110da0_4;
struct C_1110da0_6 {
};
struct C_1110da0_5 {
};
struct C_1110da0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(unsigned);
    void f_1110da0(C_1110da0_1* x1, C_1110da0_2* x2);
    char _8[0x30];
    unsigned char m38;
    unsigned char m39;
    char _3a[0x1];
    unsigned char m3b;
    char _3c[0x84];
    C_1110da0_5 mc0;
    char _c1[0x17];
    C_1110da0_6 md8;
    char _d9[0x1a];
    unsigned char mf3;
    char _f4[0x4];
    void* mf8;
    void* m100;
    unsigned m108;
    unsigned m10c;
    void* m110;
    unsigned m118;
    unsigned m11c;
    unsigned m120;
    unsigned char m124;
    char _125[0x3];
    void* m128;
    void* m130;
    char _138[0x30];
    unsigned m168;
    unsigned char m16c;
    char _16d[0x1];
    unsigned char m16e;
};
struct C_1110da0_1 {
    unsigned m0;
    unsigned m4;
    int m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned char m1c;
    char _1d[0x3];
    void* m20;
    void* m28;
    unsigned m30;
};
struct C_1110da0_2 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_1110da0_3 {
    void sub_10f70d0(void*);
};
struct C_1110da0_4 {
    void sub_11083a0(void*);
    void sub_11083d0(void*);
};
C_1110da0_3* sub_10f7070();
C_1110da0_4* sub_1107ed0();
void C_1110da0::f_1110da0(C_1110da0_1* x1, C_1110da0_2* x2) {
    if (m38 != 0) {
        m3b = 1;
        if (m16e != 0) {
            sub_1107ed0()->sub_11083d0(&md8);
            m16e = 0;
        }
        if (m39 != 0) {
            m39 = 0;
        }
    }
    m108 = x1->m0;
    m10c = x1->m4;
    m110 = (void*)(long)x1->m8;
    unsigned long x8_8 = x1->m10;
    if ((unsigned)x8_8 == 0) {
        x8_8 = (unsigned long)x1->mc * 0xcccccccd >> 34;
    }
    m118 = (unsigned)x8_8;
    unsigned x8_11 = x1->m14;
    m120 = x8_11;
    m11c = x1->m18;
    m124 = x1->m1c & (unsigned)((int)(x8_11 << 30) >> 31);
    void* x9_5 = x1->m28;
    m128 = x1->m20;
    m130 = x9_5;
    m168 = x1->m30;
    mf8 = x2->m0;
    m100 = x2->m8;
    mf3 = x2->m10;
    m16c = 3;
    v7(1);
    sub_10f7070()->sub_10f70d0(&mc0);
    sub_1107ed0()->sub_11083a0(&md8);
    m16e = 1;
}
}

namespace at_1110f90 {
struct C_1110f90_2;
struct C_1110f90;
struct C_1110f90_1;
struct C_1110f90_2 {
};
struct C_1110f90 {
    void f_1110f90();
    char _0[0x39];
    unsigned char m39;
    char _3a[0x1];
    unsigned char m3b;
    char _3c[0x9c];
    C_1110f90_2 md8;
    char _d9[0x95];
    unsigned char m16e;
};
struct C_1110f90_1 {
    void sub_11083d0(void*);
};
C_1110f90_1* sub_1107ed0();
void C_1110f90::f_1110f90() {
    m3b = 1;
    if (m16e != 0) {
        sub_1107ed0()->sub_11083d0(&md8);
        m16e = 0;
    }
    if (m39 != 0) {
        m39 = 0;
    }
}
}

namespace at_1111030 {
struct C_1111030 {
    void f_1111030(unsigned p1);
    char _0[0xf1];
    unsigned char mf1;
};
void C_1111030::f_1111030(unsigned p1) {
    mf1 = p1 & 1;
}
}

namespace at_1111040 {
struct C_1111040_2;
struct C_1111040;
struct C_1111040_1;
struct C_1111040_2 {
};
struct C_1111040 {
    void f_1111040(unsigned long x1, unsigned long x2);
    char _0[0x38];
    unsigned char m38;
    unsigned char m39;
    char _3a[0x1];
    unsigned char m3b;
    char _3c[0x9c];
    C_1111040_2 md8;
    char _d9[0x1f];
    unsigned long mf8;
    char _100[0x6e];
    unsigned char m16e;
};
struct C_1111040_1 {
    void sub_11083d0(void*);
};
C_1111040_1* sub_1107ed0();
void C_1111040::f_1111040(unsigned long x1, unsigned long x2) {
    if (m38 != 0) {
        unsigned long x8_2 = mf8;
        if (x8_2 >= x1 && x8_2 <= x2) {
            m3b = 1;
            if (m16e != 0) {
                sub_1107ed0()->sub_11083d0(&md8);
                m16e = 0;
            }
            if (m39 != 0) {
                m39 = 0;
            }
        }
    }
}
}

namespace at_11116e0 {
struct C_11116e0_0 {
    char _0[0x160];
    void* m160;
};
void f_11116e0(void* x0, void* x1, C_11116e0_0* x2) {
    x2->m160 = nullptr;
}
}

namespace at_1111700 {
struct C_1111700 {
    void sub_1111110();
    void f_1111700();
    char _0[0x168];
    unsigned m168;
};
void C_1111700::f_1111700() {
    if (m168 != 0) {
        return;
    }
    sub_1111110();
}
}

namespace at_1111730 {
struct C_1111730_0 {
    char _0[0x90];
    unsigned m90;
};
void sub_1111110(void*);
void f_1111730(C_1111730_0* x0) {
    if (x0->m90 != 0) {
        return;
    }
    sub_1111110(((char*)x0 - 216));
}
}

namespace at_1111840 {
struct C_1111840_2;
struct C_1111840;
struct C_1111840_1;
struct C_1111840_2 {
};
struct C_1111840 {
    void f_1111840();
    char _0[0x88];
    void* m88;
    char _90[0x10];
    C_1111840_2 ma0;
    char _a1[0x77];
    void* m118;
};
struct C_1111840_1 {
    void sub_1108f70(void*, unsigned);
};
C_1111840_1* sub_1108e50();
void C_1111840::f_1111840() {
    void* x19_1 = &ma0;
    m118 = m88;
    sub_1108e50()->sub_1108f70(x19_1, 1);
}
}

namespace at_1111a70 {
struct C_1111a70;
struct C_1111a70_1;
struct C_1111a70_2;
struct C_1111a70_3;
struct C_1111a70 {
    void f_1111a70();
    char _0[0x58];
    C_1111a70_2* m58;
    char _60[0x18];
    C_1111a70_1* m78;
    C_1111a70_3* m80;
};
struct C_1111a70_1 {
    void sub_10ebf00();
};
struct C_1111a70_2 {
    void sub_10e6430(void*);
};
struct C_1111a70_3 {
    void sub_10f6640();
};
void C_1111a70::f_1111a70() {
    C_1111a70_1* x0_1 = m78;
    if (x0_1) {
        x0_1->sub_10ebf00();
        m58->sub_10e6430(m78);
    }
    m80->sub_10f6640();
}
}

namespace at_1111b10 {
struct C_1111b10;
struct C_1111b10_1;
struct C_1111b10 {
    void f_1111b10();
    void* m0;
    void* m8;
    char _10[0x8];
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
    void* m78;
    void* m80;
};
struct C_1111b10_1 {
    void* m0;
};
extern C_1111b10_1 data_1c94420;
void C_1111b10::f_1111b10() {
    void* x8_2 = data_1c94420.m0;
    m18 = &m18;
    m20 = &m18;
    m28 = &m28;
    m30 = &m28;
    m48 = &m40;
    m50 = nullptr;
    m0 = nullptr;
    m8 = nullptr;
    m38 = ((char*)x8_2 + 16);
    m40 = &m40;
    m58 = nullptr;
    m60 = &m60;
    m68 = &m60;
    m70 = &m70;
    m78 = &m70;
    m80 = nullptr;
}
}

namespace at_1112090 {
struct C_1112090_3;
struct C_1112090;
struct C_1112090_1;
struct C_1112090_2;
struct C_1112090_3 {
};
struct C_1112090 {
    void f_1112090(C_1112090_2* x1, unsigned long x2);
    char _0[0x28];
    C_1112090_3 m28;
    char _29[0x7];
    C_1112090_1* m30;
};
struct C_1112090_1 {
    char _0[0x8];
    C_1112090_1* m8;
};
struct C_1112090_2 {
    unsigned long m0;
};
void C_1112090::f_1112090(C_1112090_2* x1, unsigned long x2) {
    C_1112090_1* x10_1pa;
    unsigned long x8_1 = x1->m0;
    C_1112090_1* x10_1p = m30;
    C_1112090_1* x10_1 = x10_1p;
    if ((void*)x10_1p != (void*)&m28) {
        do {
            *(unsigned long*)((char*)x10_1 - 72) = x8_1;
            *(unsigned long*)((char*)((char*)x10_1 - 72) + 8) = x2;
            x10_1pa = x10_1->m8;
            x10_1 = x10_1pa;
            x8_1 = x8_1 + x2;
        } while ((void*)x10_1pa != (void*)&m28);
    }
    x1->m0 = x8_1;
}
}

namespace at_1112770 {
struct C_1112770;
struct C_1112770_1;
struct C_1112770 {
    C_1112770_1* sub_1112bc0(unsigned, unsigned, void*);
    void* f_1112770(unsigned p1, unsigned p2, unsigned p3, void* x4, void* x5);
};
struct C_1112770_1 {
    void sub_10e9860(unsigned);
    void sub_10eab70(void*);
};
void* C_1112770::f_1112770(unsigned p1, unsigned p2, unsigned p3, void* x4, void* x5) {
    C_1112770_1* x0_1 = sub_1112bc0(p2, p3, x5);
    if (x0_1) {
        x0_1->sub_10e9860(p1);
        if (x4) {
            x0_1->sub_10eab70(x4);
        }
    }
    return x0_1;
}
}

namespace at_1113270 {
struct C_1113270_3;
struct C_1113270;
struct C_1113270_1;
struct C_1113270_2;
struct C_1113270_6;
struct C_1113270_4;
struct C_1113270_7;
struct C_1113270_5;
struct C_1113270_3 {
    void sub_11109a0();
};
struct C_1113270 {
    void f_1113270();
    void* m0;
    char _8[0xf4];
    unsigned mfc;
    char _100[0x140];
    C_1113270_3 m240;
};
struct C_1113270_1 {
    C_1113270_4* m0;
};
struct C_1113270_2 {
    C_1113270_5* m0;
};
struct C_1113270_6 {
};
struct C_1113270_4 {
    char _0[0x10];
    C_1113270_6 m10;
};
struct C_1113270_7 {
};
struct C_1113270_5 {
    char _0[0x10];
    C_1113270_7 m10;
};
extern C_1113270_1 data_1c941f0;
extern C_1113270_2 data_1c94438;
void C_1113270::f_1113270() {
    m0 = &data_1c94438.m0->m10;
    m240.sub_11109a0();
    m0 = &data_1c941f0.m0->m10;
    mfc = 3;
}
}

namespace at_11132c0 {
struct C_11132c0_2;
struct C_11132c0;
struct C_11132c0_1;
struct C_11132c0_4;
struct C_11132c0_3;
struct C_11132c0_2 {
    void sub_11109a0();
};
struct C_11132c0 {
    void f_11132c0();
    void* m0;
    char _8[0x238];
    C_11132c0_2 m240;
};
struct C_11132c0_1 {
    C_11132c0_3* m0;
};
struct C_11132c0_4 {
};
struct C_11132c0_3 {
    char _0[0x10];
    C_11132c0_4 m10;
};
extern C_11132c0_1 data_1c94438;
void C_11132c0::f_11132c0() {
    m0 = &data_1c94438.m0->m10;
    m240.sub_11109a0();
    ::operator delete(this);
}
}

namespace at_1115960 {
struct C_1115960_1;
struct C_1115960_0;
struct C_1115960_1 {
};
struct C_1115960_0 {
    C_1115960_0* m0;
    C_1115960_0* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    void* m28;
    void* m30;
    char _38[0x8];
    void* m40;
    void* m48;
    void* m50;
    C_1115960_1 m58;
};
void sub_1115d40(void*, unsigned, void*, unsigned long, unsigned);
void* f_1115960(unsigned long x0, unsigned long x1, unsigned p2) {
    C_1115960_0* x0_2 = nullptr;
    unsigned long x3_1 = (unsigned long)((unsigned long)((char*)x0 + x1) & 0xfffffffffffffffcul);
    C_1115960_0* x19_1 = (C_1115960_0*)(x0 + 3 & 0xfffffffffffffffcul);
    if (x19_1 <= (__typeof__(x19_1))x3_1 && x3_1 - (unsigned long)x19_1 >= 88) {
        x19_1->m0 = x19_1;
        x19_1->m8 = x19_1;
        x19_1->m28 = &x19_1->m28;
        x19_1->m30 = &x19_1->m28;
        sub_1115d40(x19_1, 1179798856, &x19_1->m58, x3_1, p2);
        void* x9_2 = x19_1->m18;
        x0_2 = x19_1;
        x19_1->m40 = x19_1->m10;
        x19_1->m48 = x9_2;
        x19_1->m50 = nullptr;
    }
    return x0_2;
}
}

namespace at_11159e0 {
struct C_11159e0 {
    void sub_1115dd0();
    void* f_11159e0();
};
void* C_11159e0::f_11159e0() {
    sub_1115dd0();
    return this;
}
}

namespace at_1115a10 {
struct C_1115a10;
struct C_1115a10_2;
struct C_1115a10_1;
struct C_1115a10 {
    void sub_1115e50();
    void sub_1115e80(unsigned long, unsigned);
    unsigned long f_1115a10(C_1115a10_1* x1, unsigned p2);
    char _0[0x40];
    unsigned long m40;
    unsigned long m48;
};
struct C_1115a10_2 {
};
struct C_1115a10_1 {
    char _0[0x3];
    C_1115a10_2 m3;
};
void sub_1115e40();
unsigned long C_1115a10::f_1115a10(C_1115a10_1* x1, unsigned p2) {
    unsigned long x20_1;
    unsigned long x22_1 = (!x1 ? 4 : (unsigned long)&x1->m3 & 0xfffffffffffffffcul);
    sub_1115e40();
    if (!(p2 >> 31 & 1)) {
        unsigned long x1_1 = m40;
        x20_1 = x1_1 + (long)(int)(p2 - 1) & (long)(int)-p2;
        unsigned long x21_2 = x20_1 + x22_1;
        if (x21_2 > m48) {
            x20_1 = 0;
        } else {
            sub_1115e80(x1_1, (unsigned)x21_2 - (unsigned)x1_1);
            m40 = x21_2;
        }
    } else {
        unsigned long x8_5 = m48;
        unsigned long x21_3 = x8_5 + (unsigned long)((long)-(x22_1 << 32) >> 32) & (long)(int)p2;
        x20_1 = 0;
        if (x21_3 >= m40) {
            sub_1115e80(x21_3, (unsigned)x8_5 - (unsigned)x21_3);
            x20_1 = x21_3;
            m48 = x21_3;
        }
    }
    sub_1115e50();
    return x20_1;
}
}

namespace at_1115eb0 {
struct C_1115eb0_1;
struct C_1115eb0;
struct C_1115eb0_1 {
    void sub_1116b70(void*, void*, void*, void*, void*);
};
struct C_1115eb0 {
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
    virtual unsigned v16(void*, void*, void*);
    void sub_1116300(void*, void*, void*);
    void f_1115eb0(void* x1, void* x2, void* x3);
    char _8[0x20];
    C_1115eb0_1 m28;
    char _29[0x4f];
    void* m78;
};
void C_1115eb0::f_1115eb0(void* x1, void* x2, void* x3) {
    if (v16(x1, x2, x3) >> 0 & 1) {
        m28.sub_1116b70(x1, x2, x3, m78, this);
        return;
    }
    sub_1116300(x1, x2, x3);
}
}

namespace at_1115f30 {
struct C_1115f30_1;
struct C_1115f30;
struct C_1115f30_1 {
    void sub_1117000(void*, void*, void*);
};
struct C_1115f30 {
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
    virtual unsigned v16(void*, void*, void*);
    void sub_1116390(void*, void*, void*);
    void f_1115f30(void* x1, void* x2, void* x3);
    char _8[0x20];
    C_1115f30_1 m28;
};
void C_1115f30::f_1115f30(void* x1, void* x2, void* x3) {
    if (v16(x1, x2, x3) >> 0 & 1) {
        m28.sub_1117000(x1, x2, x3);
        return;
    }
    sub_1116390(x1, x2, x3);
}
}

namespace at_1116040 {
struct C_1116040_2;
struct C_1116040_3;
struct C_1116040;
struct C_1116040_1;
struct C_1116040_2 {
};
struct C_1116040_3 {
};
struct C_1116040 {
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
    virtual unsigned v17();
    void f_1116040(unsigned long x1, unsigned long x2);
    char _8[0x20];
    C_1116040_2 m28;
    char _29[0x7];
    void* m30;
    char _38[0x8];
    void* m40;
    void* m48;
    char _50[0x18];
    C_1116040_3 m68;
};
struct C_1116040_1 {
    void sub_1116b30(void*, unsigned long, unsigned long);
    void sub_1116b50();
};
void C_1116040::f_1116040(unsigned long x1, unsigned long x2) {
    C_1116040_1* ad0 = (C_1116040_1*)&m28;
    if (m30 && m40 && m48) {
        ad0->sub_1116b50();
    }
    unsigned long x8_6 = (long)(int)v17();
    unsigned long x2_1 = x1 + x8_6 - 1 & -x8_6;
    ad0->sub_1116b30(&m68, x2_1, (unsigned long)((unsigned long)((char*)x1 + x2) - x2_1));
}
}

namespace at_11161f0 {
struct C_11161f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    void f_11161f0();
    void* m8;
    unsigned char m10;
    char _11[0xf];
    void* m20;
};
void lib__ZN2nn2fs9CloseFileENS0_10FileHandleE(void*) __asm__("_ZN2nn2fs9CloseFileENS0_10FileHandleE");
void C_11161f0::f_11161f0() {
    if (v3() >> 0 & 1) {
        m20 = nullptr;
        m10 = 0;
        lib__ZN2nn2fs9CloseFileENS0_10FileHandleE(m8);
        return;
    }
}
}

namespace at_1116240 {
struct C_1116240 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    void f_1116240();
    void* m8;
};
void lib__ZN2nn2fs9FlushFileENS0_10FileHandleE(void*) __asm__("_ZN2nn2fs9FlushFileENS0_10FileHandleE");
void C_1116240::f_1116240() {
    if (v3() >> 0 & 1) {
        lib__ZN2nn2fs9FlushFileENS0_10FileHandleE(m8);
        return;
    }
}
}

namespace at_1116290 {
struct C_1116290;
struct C_1116290_1;
struct C_1116290 {
    void* f_1116290();
    char _0[0x8];
    void* m8;
    char _10[0x8];
    void* m18;
};
struct C_1116290_1 {
    void* m0;
};
unsigned lib__ZN2nn2fs11GetFileSizeEPlNS0_10FileHandleE(void*, void*) __asm__("_ZN2nn2fs11GetFileSizeEPlNS0_10FileHandleE");
extern char data_16e565c;
void* C_1116290::f_1116290() {
    void* x0_1 = m18;
    if ((unsigned long)x0_1 != 0xffffffff) {
        return x0_1;
    }
    C_1116290_1 frh;
    if (lib__ZN2nn2fs11GetFileSizeEPlNS0_10FileHandleE(&frh, m8) != 0) {
        nn::diag::detail::AbortImpl((char const*)&data_16e565c, (char const*)&data_16e565c, (char const*)&data_16e565c, 0);
        __builtin_unreachable();
    }
    x0_1 = frh.m0;
    m18 = x0_1;
    return x0_1;
}
}

namespace at_1116560 {
struct C_1116560 {
    unsigned f_1116560();
    char _0[0x30];
    void* m30;
    char _38[0x8];
    void* m40;
    void* m48;
};
unsigned C_1116560::f_1116560() {
    if (m30) {
        if (m40) {
            return (m48 != nullptr);
        }
        return 0;
    }
    return 0;
}
}

namespace at_1116850 {
struct C_1116850;
struct C_1116850_1;
struct C_1116850 {
    void* f_1116850();
    char _0[0x8];
    C_1116850_1* m8;
};
struct C_1116850_1 {
    char _0[0x20];
    void* m20;
};
void* C_1116850::f_1116850() {
    return m8->m20;
}
}

namespace at_11168a0 {
struct C_11168a0;
struct C_11168a0_1;
struct C_11168a0_3;
struct C_11168a0_2;
struct C_11168a0 {
    void f_11168a0(void* x1, void* x2, void* x3);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_11168a0_1 {
    C_11168a0_2* m0;
};
struct C_11168a0_3 {
};
struct C_11168a0_2 {
    char _0[0x10];
    C_11168a0_3 m10;
};
extern C_11168a0_1 data_1c94480;
void C_11168a0::f_11168a0(void* x1, void* x2, void* x3) {
    void* x8_3 = &data_1c94480.m0->m10;
    m10 = x2;
    m18 = x3;
    m0 = x8_3;
    m8 = x1;
}
}

namespace at_11168c0 {
struct C_11168c0;
struct C_11168c0_1;
struct C_11168c0_3;
struct C_11168c0_2;
struct C_11168c0 {
    void f_11168c0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_11168c0_1 {
    C_11168c0_2* m0;
};
struct C_11168c0_3 {
};
struct C_11168c0_2 {
    char _0[0x10];
    C_11168c0_3 m10;
};
extern C_11168c0_1 data_1c94480;
void C_11168c0::f_11168c0() {
    void* x8_3 = &data_1c94480.m0->m10;
    m8 = nullptr;
    m18 = nullptr;
    m0 = x8_3;
    m10 = nullptr;
}
}

namespace at_11168f0 {
struct C_11168f0;
struct C_11168f0_1;
struct C_11168f0 {
    unsigned long f_11168f0();
    char _0[0x8];
    C_11168f0_1* m8;
};
struct C_11168f0_1 {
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
    virtual unsigned long v12();
};
unsigned long C_11168f0::f_11168f0() {
    return m8->v12() & 0xffffffff;
}
}

namespace at_1116990 {
struct C_1116990;
struct C_1116990_1;
struct C_1116990 {
    void f_1116990(void* x1, void* x2, void* x3);
    char _0[0x8];
    C_1116990_1* m8;
};
struct C_1116990_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*, void*);
};
void C_1116990::f_1116990(void* x1, void* x2, void* x3) {
    m8->v4(x1, x2, x3);
}
}

namespace at_11169a0 {
struct C_11169a0;
struct C_11169a0_1;
struct C_11169a0 {
    void f_11169a0(void* x1, void* x2, void* x3);
    char _0[0x8];
    C_11169a0_1* m8;
};
struct C_11169a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*, void*, void*);
};
void C_11169a0::f_11169a0(void* x1, void* x2, void* x3) {
    m8->v5(x1, x2, x3);
}
}

namespace at_1116a80 {
struct C_1116a80;
struct C_1116a80_1;
struct C_1116a80 {
    void f_1116a80(void* x1, void* x2);
    char _0[0x8];
    C_1116a80_1* m8;
};
struct C_1116a80_1 {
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
    virtual void v14(void*, void*);
};
void C_1116a80::f_1116a80(void* x1, void* x2) {
    m8->v14(x1, x2);
}
}

namespace at_1116ad0 {
struct C_1116ad0;
struct C_1116ad0_1;
struct C_1116ad0 {
    void f_1116ad0(void* x1);
    char _0[0x8];
    C_1116ad0_1* m8;
};
struct C_1116ad0_1 {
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
    virtual void v19(void*);
};
void C_1116ad0::f_1116ad0(void* x1) {
    m8->v19(x1);
}
}

namespace at_1116b00 {
struct C_1116b00;
struct C_1116b00_1;
struct C_1116b00 {
    void f_1116b00();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
    void* m30;
    unsigned char m38;
};
struct C_1116b00_1 {
    void* m0;
};
extern C_1116b00_1 data_1c94488;
void C_1116b00::f_1116b00() {
    void* x8_2 = data_1c94488.m0;
    m8 = nullptr;
    m18 = nullptr;
    m10 = nullptr;
    m20 = nullptr;
    m28 = 0xffffffff;
    m0 = ((char*)x8_2 + 16);
    m30 = nullptr;
    m38 = 0;
}
}

namespace at_1116b30 {
struct C_1116b30 {
    void f_1116b30(void* x1, void* x2, void* x3);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
    void* m30;
    unsigned char m38;
};
void C_1116b30::f_1116b30(void* x1, void* x2, void* x3) {
    m8 = x1;
    m10 = nullptr;
    m18 = x2;
    m20 = x3;
    m38 = 0;
    m28 = 0xffffffff;
    m30 = nullptr;
}
}

namespace at_1116b50 {
struct C_1116b50 {
    void f_1116b50();
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
    void* m30;
    unsigned char m38;
};
void C_1116b50::f_1116b50() {
    m8 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m20 = nullptr;
    m28 = 0xffffffff;
    m30 = nullptr;
    m38 = 0;
}
}

namespace at_11174b0 {
struct C_11174b0 {
    void f_11174b0();
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
    unsigned long m20;
    void* m28;
    void* m30;
};
extern char data_16e565c;
void C_11174b0::f_11174b0() {
    m0 = &data_16e565c;
    m8 = nullptr;
    m10 = nullptr;
    m18 = 0xffffffff;
    m28 = nullptr;
    m30 = nullptr;
    m20 = 0x100000010ul;
}
}

namespace at_11175f0 {
struct C_11175f0 {
    void sub_1117760();
    void f_11175f0();
    unsigned m0;
};
void C_11175f0::f_11175f0() {
    if (m0 == 2) {
        sub_1117760();
        m0 = 3;
    }
}
}

namespace at_1117650 {
struct C_1117650 {
    void f_1117650();
    unsigned m0;
    char _4[0x1c4];
    unsigned long m1c8;
    unsigned m1d0;
    char _1d4[0xc];
    void* m1e0;
    unsigned char m1e8;
};
void C_1117650::f_1117650() {
    m0 = 0;
    m1c8 = 0xffffffff;
    m1d0 = 16;
    m1e0 = nullptr;
    m1e8 = 0;
}
}

namespace at_11176f0 {
struct C_11176f0;
struct C_11176f0_1;
struct C_11176f0 {
    void sub_1117630();
    void* sub_1117640();
    void* f_11176f0();
    char _0[0x1d4];
    unsigned m1d4;
    void* m1d8;
    C_11176f0_1* m1e0;
    unsigned char m1e8;
};
struct C_11176f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
void lib__ZN2nn2fs26SetPriorityOnCurrentThreadENS0_8PriorityE(unsigned) __asm__("_ZN2nn2fs26SetPriorityOnCurrentThreadENS0_8PriorityE");
extern char data_16e565c;
void* C_11176f0::f_11176f0() {
    m1e8 = 0;
    sub_1117630();
    unsigned x0_1 = m1d4;
    if (x0_1 >= 3) {
        nn::detail::UnexpectedDefaultImpl((char const*)&data_16e565c, (char const*)&data_16e565c, 0);
        __builtin_unreachable();
    }
    lib__ZN2nn2fs26SetPriorityOnCurrentThreadENS0_8PriorityE(x0_1);
    m1e0->v2(m1d8);
    void* x0_4 = sub_1117640();
    m1e8 = 1;
    return x0_4;
}
}

namespace at_1117770 {
struct C_1117770_1;
struct C_1117770_0;
struct C_1117770_1 {
};
struct C_1117770_0 {
    char _0[0x8];
    C_1117770_1 m8;
};
extern char data_16e565c;
void f_1117770(C_1117770_0* x0, void* x1) {
    nn::os::SetThreadNamePointer((nn::os::ThreadType*)&x0->m8, (char const*)(!x1 ? &data_16e565c : x1));
}
}

namespace at_11177c0 {
void sub_1117a80(unsigned, unsigned);
void f_11177c0(unsigned p0) {
    sub_1117a80(1, p0 & 1);
}
}

namespace at_11178b0 {
struct C_11178b0_1;
struct C_11178b0;
struct C_11178b0_1 {
};
struct C_11178b0 {
    void sub_1117c30();
    void f_11178b0(void* x1);
    char _0[0x40];
    C_11178b0_1 m40;
};
void C_11178b0::f_11178b0(void* x1) {
    nn::audio::ReleaseFinalMix((nn::audio::AudioRendererConfig*)x1, (nn::audio::FinalMixType*)&m40);
    sub_1117c30();
}
}

namespace at_1117910 {
void f_1117910(void* x0, unsigned p1) {
    __atomic_fetch_add((unsigned*)((char*)x0 + 72), p1, __ATOMIC_ACQ_REL);
}
}

namespace at_1119e60 {
struct C_1119e60_0 {
    char _0[0x1f514];
    int m1f514;
};
void f_1119e60(C_1119e60_0* x0, void* x1) {
    (unsigned long)__builtin_memcpy((void*)((long)x0->m1f514 * 4008 + (unsigned long)x0 + 16), x1, 4008);
    unsigned x8_3 = (unsigned)x0->m1f514;
    x0->m1f514 = ((int)x8_3 > 30 ? 0 : x8_3 + 1);
}
}

namespace at_1119eb0 {
struct C_1119eb0;
struct C_1119eb0_1;
struct C_1119eb0_2;
struct C_1119eb0_3;
struct C_1119eb0 {
    void f_1119eb0(C_1119eb0_1* x1, C_1119eb0_2* x2, C_1119eb0_3* x3);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_1119eb0_1 {
    void* m0;
};
struct C_1119eb0_2 {
    void* m0;
};
struct C_1119eb0_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void C_1119eb0::f_1119eb0(C_1119eb0_1* x1, C_1119eb0_2* x2, C_1119eb0_3* x3) {
    m0 = x1->m0;
    m8 = x2->m0;
    m10 = x3->m0;
    m18 = x3->m8;
    m20 = x3->m10;
    m28 = x3->m18;
}
}

namespace at_1119ef0 {
struct C_1119ef0;
struct C_1119ef0_1;
struct C_1119ef0_2;
struct C_1119ef0_3;
struct C_1119ef0_4;
struct C_1119ef0 {
    void f_1119ef0(C_1119ef0_1* x1, C_1119ef0_2* x2, C_1119ef0_3* x3, C_1119ef0_4* x4);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    unsigned m40;
    char _44[0x4];
    void* m48;
};
struct C_1119ef0_1 {
    void* m0;
};
struct C_1119ef0_2 {
    void* m0;
};
struct C_1119ef0_3 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1119ef0_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void C_1119ef0::f_1119ef0(C_1119ef0_1* x1, C_1119ef0_2* x2, C_1119ef0_3* x3, C_1119ef0_4* x4) {
    m0 = x1->m0;
    m8 = x2->m0;
    m28 = x3->m0;
    m30 = x3->m10;
    m38 = x3->m18;
    m40 = x3->m8;
    m10 = x4->m0;
    m18 = x4->m8;
    m20 = x4->m10;
    m48 = x4->m18;
}
}

namespace at_1119f50 {
struct C_1119f50_1;
struct C_1119f50;
struct C_1119f50_1 {
};
struct C_1119f50 {
    void f_1119f50();
    C_1119f50* m0;
    C_1119f50* m8;
    C_1119f50_1 m10;
    char _11[0x1f];
    unsigned char m30;
};
void C_1119f50::f_1119f50() {
    m0 = this;
    m8 = this;
    nn::os::InitializeMutex((nn::os::MutexType*)&m10, 1, 0);
    m30 = 0;
}
}

namespace at_111a060 {
struct C_111a060 {
    void f_111a060(unsigned p1);
    char _0[0x30];
    unsigned char m30;
};
void C_111a060::f_111a060(unsigned p1) {
    m30 = p1 & 1;
}
}

namespace at_111a170 {
struct C_111a170;
struct C_111a170_1;
struct C_111a170 {
    float f_111a170();
    char _0[0xc];
    float mc;
    char _10[0x18];
    C_111a170_1* m28;
};
struct C_111a170_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
float C_111a170::f_111a170() {
    float s0_1 = (float)(int)m28->v4();
    return mc * s0_1;
}
}

namespace at_111a1b0 {
struct C_111a1b0;
struct C_111a1b0_1;
struct C_111a1b0 {
    float f_111a1b0();
    char _0[0x10];
    float m10;
    char _14[0x14];
    C_111a1b0_1* m28;
};
struct C_111a1b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
float C_111a1b0::f_111a1b0() {
    float s0_1 = (float)(int)m28->v5();
    return m10 * s0_1;
}
}

namespace at_111a1f0 {
struct C_111a1f0;
struct C_111a1f0_1;
struct C_111a1f0 {
    float f_111a1f0();
    char _0[0x10];
    float m10;
    char _14[0x14];
    C_111a1f0_1* m28;
};
struct C_111a1f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
float C_111a1f0::f_111a1f0() {
    float s0_1 = (float)(int)m28->v6();
    return m10 * s0_1;
}
}

namespace at_111a510 {
struct C_111a510;
struct C_111a510_1;
struct C_111a510 {
    void f_111a510();
    char _0[0x30];
    C_111a510_1* m30;
};
struct C_111a510_1 {
    char _0[0x9c];
    unsigned m9c;
};
void C_111a510::f_111a510() {
    m30->m9c = 0;
}
}

namespace at_111a530 {
struct C_111a530 {
    void f_111a530();
    void* m0;
    unsigned m8;
    char _c[0x4];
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
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
};
void C_111a530::f_111a530() {
    m0 = nullptr;
    m8 = 0;
    m10 = nullptr;
    mb8 = nullptr;
    m20 = nullptr;
    ma8 = nullptr;
    m30 = nullptr;
    m98 = nullptr;
    m40 = nullptr;
    m88 = nullptr;
    m50 = nullptr;
    m78 = nullptr;
    m60 = nullptr;
    m68 = nullptr;
    m70 = nullptr;
    m58 = nullptr;
    m80 = nullptr;
    m48 = nullptr;
    m90 = nullptr;
    m38 = nullptr;
    ma0 = nullptr;
    m28 = nullptr;
    mb0 = nullptr;
    m18 = nullptr;
}
}

namespace at_111a580 {
struct C_111a580;
struct C_111a580_1;
struct C_111a580 {
    unsigned f_111a580(void* x1, C_111a580_1* x2);
    char _0[0x98];
    unsigned m98;
    unsigned m9c;
    unsigned long ma0;
    void* ma8;
    void* mb0;
    unsigned char mb8;
    unsigned char mb9;
    unsigned char mba;
    unsigned char mbb;
};
struct C_111a580_1 {
    unsigned long m0;
    void* m8;
    unsigned m10;
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
};
unsigned C_111a580::f_111a580(void* x1, C_111a580_1* x2) {
    if ((int)m98 > 0) {
        return 0;
    }
    unsigned x9_1 = x2->m10;
    if ((int)x9_1 >= 1) {
        unsigned long x8_2 = x2->m0;
        if (x8_2 != 0) {
            m98 = x9_1;
            m9c = 0;
            ma0 = x8_2;
            ma8 = (void*)((long)(int)x2->m10 * 56 + x8_2);
            mb8 = x2->m14;
            mb9 = x2->m15;
            mba = x2->m16;
            mbb = x2->m17;
            mb0 = x2->m8;
            return 1;
        }
        return 0;
    }
    return 0;
}
}

namespace at_111a600 {
struct C_111a600 {
    void f_111a600();
    char _0[0x98];
    unsigned m98;
};
void C_111a600::f_111a600() {
    if ((int)m98 >= 1) {
        m98 = 0;
    }
}
}

namespace at_111a620 {
struct C_111a620 {
    unsigned long f_111a620();
    char _0[0x10];
    int m10;
};
unsigned long C_111a620::f_111a620() {
    return (long)m10 * 57;
}
}

namespace at_111b780 {
struct C_111b780 {
    void f_111b780(void* x1, unsigned p2, unsigned p3, unsigned p4, unsigned p5, unsigned p6);
    char _0[0x8];
    void* m8;
    unsigned short m10;
    unsigned short m12;
    unsigned short m14;
    unsigned char m16;
    unsigned char m17;
    unsigned char m18;
};
void C_111b780::f_111b780(void* x1, unsigned p2, unsigned p3, unsigned p4, unsigned p5, unsigned p6) {
    m17 = p6 & 1;
    m8 = x1;
    m14 = p2;
    m12 = p3;
    m10 = p4;
    m16 = p5;
    m18 = 1;
}
}

namespace at_111b7b0 {
struct C_111b7b0;
struct C_111b7b0_1;
struct C_111b7b0_3;
struct C_111b7b0_2;
struct C_111b7b0 {
    void f_111b7b0();
    void* m0;
    unsigned short m8;
};
struct C_111b7b0_1 {
    C_111b7b0_2* m0;
};
struct C_111b7b0_3 {
};
struct C_111b7b0_2 {
    char _0[0x10];
    C_111b7b0_3 m10;
};
extern C_111b7b0_1 data_1c94498;
void C_111b7b0::f_111b7b0() {
    m0 = &data_1c94498.m0->m10;
    m8 = 257;
}
}

namespace at_111b860 {
struct C_111b860;
struct C_111b860_1;
struct C_111b860_2;
struct C_111b860 {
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
    virtual unsigned v23();
    C_111b860_1 f_111b860();
};
struct C_111b860_1 {
    C_111b860_1() {}
    C_111b860_1(const C_111b860_1&);
    void* m0;
    unsigned long m8;
    void* m10;
};
struct C_111b860_2 {
    void* m0;
};
extern C_111b860_2 data_1c944b8;
C_111b860_1 C_111b860::f_111b860() {
    C_111b860_1 result;
    unsigned t1 = v23();
    unsigned long x8_5 = (unsigned long)((t1 == 1 ? (char*)data_1c944b8.m0 : (char*)0));
    result.m0 = nullptr;
    result.m8 = x8_5;
    result.m10 = nullptr;
    return result;
}
}

namespace at_111b930 {
struct C_111b930_0;
struct C_111b930_1;
struct C_111b930_0 {
    unsigned m0;
};
struct C_111b930_1 {
    char _0[0x4];
};
void lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(void*, void*) __asm__("_ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc");
unsigned f_111b930(void* x0) {
    unsigned frc_; C_111b930_0& frc = *(C_111b930_0*)&frc_;
    C_111b930_1 fr8;
    lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(&fr8, x0);
    frc.m0 = 0;
    nn::util::ConvertCharacterUtf8ToUtf32((unsigned int*)&frc, (char const*)&fr8);
    return (unsigned long)frc.m0;
}
}

namespace at_111b970 {
struct C_111b970;
struct C_111b970_2;
struct C_111b970_1;
struct C_111b970 {
    unsigned f_111b970();
    C_111b970_1* m0;
};
struct C_111b970_2 {
};
struct C_111b970_1 {
    unsigned short m0;
    C_111b970_2 m2;
};
unsigned C_111b970::f_111b970() {
    C_111b970_1* x9_1 = m0;
    unsigned x8_1 = x9_1->m0;
    m0 = (C_111b970_1*)&x9_1->m2;
    return x8_1;
}
}

namespace at_111b990 {
struct C_111b990;
struct C_111b990_2;
struct C_111b990_1;
struct C_111b990 {
    unsigned f_111b990();
    C_111b990_1* m0;
};
struct C_111b990_2 {
};
struct C_111b990_1 {
    unsigned char m0;
    C_111b990_2 m1;
};
unsigned C_111b990::f_111b990() {
    C_111b990_1* x9_1 = m0;
    unsigned x8_1 = x9_1->m0;
    m0 = (C_111b990_1*)&x9_1->m1;
    return x8_1;
}
}

namespace at_111ba00 {
extern nn::util::BinaryFileHeader data_1c55000;
void f_111ba00() {
    data_1c55000.GetAlignment();
}
}

namespace at_111bbe0 {
struct C_111bbe0_2;
struct C_111bbe0_3;
struct C_111bbe0_4;
struct C_111bbe0_5;
struct C_111bbe0_6;
struct C_111bbe0_7;
struct C_111bbe0_8;
struct C_111bbe0_9;
struct C_111bbe0_10;
struct C_111bbe0_11;
struct C_111bbe0_12;
struct C_111bbe0_13;
struct C_111bbe0;
struct C_111bbe0_1;
struct C_111bbe0_2 {
    void sub_1146900();
};
struct C_111bbe0_3 {
    void sub_1146900();
};
struct C_111bbe0_4 {
    void sub_1146900();
};
struct C_111bbe0_5 {
    void sub_1146900();
};
struct C_111bbe0_6 {
    void sub_1146900();
};
struct C_111bbe0_7 {
    void sub_1146900();
};
struct C_111bbe0_8 {
    void sub_1140590();
};
struct C_111bbe0_9 {
    void sub_113e3e0();
};
struct C_111bbe0_10 {
    void sub_113e3e0();
};
struct C_111bbe0_11 {
    void sub_113e3e0();
};
struct C_111bbe0_12 {
    void sub_113e3e0();
};
struct C_111bbe0_13 {
    void sub_1144fa0();
};
struct C_111bbe0 {
    void f_111bbe0();
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0x78];
    unsigned m8c;
    C_111bbe0_2 m90;
    char _91[0x1f];
    C_111bbe0_3 mb0;
    char _b1[0x1f];
    C_111bbe0_4 md0;
    char _d1[0x1f];
    C_111bbe0_5 mf0;
    char _f1[0x1f];
    C_111bbe0_6 m110;
    char _111[0x1f];
    C_111bbe0_7 m130;
    char _131[0x1f];
    C_111bbe0_8 m150;
    char _151[0x11f];
    C_111bbe0_9 m270;
    char _271[0x47];
    C_111bbe0_10 m2b8;
    char _2b9[0x47];
    C_111bbe0_11 m300;
    char _301[0x47];
    C_111bbe0_12 m348;
    char _349[0x47];
    C_111bbe0_13 m390;
    char _391[0x77];
    unsigned long m408;
    void* m410;
};
struct C_111bbe0_1 {
    void* m0;
};
extern C_111bbe0_1 data_1c944d0;
void C_111bbe0::f_111bbe0() {
    void* x8_2 = data_1c944d0.m0;
    m8 = nullptr;
    m10 = 0;
    m0 = ((char*)x8_2 + 16);
    m8c = 0;
    m90.sub_1146900();
    mb0.sub_1146900();
    md0.sub_1146900();
    mf0.sub_1146900();
    m110.sub_1146900();
    m130.sub_1146900();
    m150.sub_1140590();
    m270.sub_113e3e0();
    m2b8.sub_113e3e0();
    m300.sub_113e3e0();
    m348.sub_113e3e0();
    m390.sub_1144fa0();
    m408 = 0xfffffffffffffffful;
    m410 = nullptr;
}
}

namespace at_111bf60 {
void f_111bf60(void* x0, void* x1, void* x2) {
    ((void (*)(unsigned long, unsigned long, unsigned long))x1)((unsigned long)((char*)x0 + 1032), (unsigned long)((char*)x0 + 912), (unsigned long)x2);
}
}

namespace at_111bf80 {
struct C_111bf80_1;
struct C_111bf80;
struct C_111bf80_1 {
};
struct C_111bf80 {
    void f_111bf80(void* x1);
    char _0[0x390];
    C_111bf80_1 m390;
    char _391[0x77];
    unsigned long m408;
};
void C_111bf80::f_111bf80(void* x1) {
    ((void (*)(unsigned long, unsigned long))x1)((unsigned long)&m408, (unsigned long)&m390);
    m408 = 0xfffffffffffffffful;
}
}

namespace at_111cbd0 {
struct C_111cbd0;
struct C_111cbd0_1;
struct C_111cbd0_3;
struct C_111cbd0_2;
struct C_111cbd0 {
    void sub_111d010();
    void f_111cbd0();
    void* m0;
};
struct C_111cbd0_1 {
    C_111cbd0_2* m0;
};
struct C_111cbd0_3 {
};
struct C_111cbd0_2 {
    char _0[0x10];
    C_111cbd0_3 m10;
};
extern C_111cbd0_1 data_1c944e0;
void C_111cbd0::f_111cbd0() {
    sub_111d010();
    m0 = &data_1c944e0.m0->m10;
}
}

namespace at_111cc00 {
struct C_111cc00;
struct C_111cc00_1;
struct C_111cc00_3;
struct C_111cc00_2;
struct C_111cc00 {
    void sub_111d0f0();
    void f_111cc00();
    void* m0;
};
struct C_111cc00_1 {
    C_111cc00_2* m0;
};
struct C_111cc00_3 {
};
struct C_111cc00_2 {
    char _0[0x10];
    C_111cc00_3 m10;
};
extern C_111cc00_1 data_1c944e0;
void C_111cc00::f_111cc00() {
    m0 = &data_1c944e0.m0->m10;
    sub_111d0f0();
}
}

namespace at_111cc20 {
struct C_111cc20;
struct C_111cc20_1;
struct C_111cc20_3;
struct C_111cc20_2;
struct C_111cc20 {
    void sub_111d0f0();
    void f_111cc20();
    void* m0;
};
struct C_111cc20_1 {
    C_111cc20_2* m0;
};
struct C_111cc20_3 {
};
struct C_111cc20_2 {
    char _0[0x10];
    C_111cc20_3 m10;
};
extern C_111cc20_1 data_1c944e0;
void C_111cc20::f_111cc20() {
    m0 = &data_1c944e0.m0->m10;
    sub_111d0f0();
    ::operator delete(this);
}
}

namespace at_111cc60 {
struct C_111cc60 {
    void sub_111d1f0();
    void sub_111db20(void*);
    void f_111cc60(void* x1);
    char _0[0x10];
    void* m10;
};
void C_111cc60::f_111cc60(void* x1) {
    if (m10) {
        sub_111db20(x1);
        sub_111d1f0();
        return;
    }
}
}

namespace at_111ce80 {
struct C_111ce80_0;
struct C_111ce80_1;
struct C_111ce80_0 {
    unsigned m0;
    char _4[0x10];
    unsigned m14;
};
struct C_111ce80_1 {
    char _0[0x6];
    unsigned short m6;
};
void lib__ZN2nn4util15RelocationTable10UnrelocateEv() __asm__("_ZN2nn4util15RelocationTable10UnrelocateEv");
void f_111ce80(C_111ce80_1* x0) {
    nn::util::BinaryFileHeader* x19_1;
    C_111ce80_0* x8_2;
    x8_2 = (C_111ce80_0*)((char*)x0 + (unsigned long)x0->m6);
    if (x8_2->m0 != 1179535686) {
        goto L111cee4;
    }
n1:;
    x19_1 = (nn::util::BinaryFileHeader*)((char*)x0 + (unsigned long)*(unsigned*)((char*)((char*)x0 + (unsigned long)x8_2->m14) + 20));
    if (!(x19_1->IsRelocated() >> 0 & 1)) {
        goto L111cee8;
    }
n2:;
    x19_1->GetRelocationTable();
    lib__ZN2nn4util15RelocationTable10UnrelocateEv();
    x19_1->SetRelocated(0);
    return;
L111cee4:;
    goto L111cee4;
L111cee8:;
}
}

namespace at_111cff0 {
struct C_111cff0;
struct C_111cff0_1;
struct C_111cff0 {
    unsigned long f_111cff0();
    char _0[0x20];
    C_111cff0_1* m20;
};
struct C_111cff0_1 {
    unsigned char m0;
};
unsigned long C_111cff0::f_111cff0() {
    return (unsigned long)(m20->m0 == 2);
}
}

namespace at_111d1d0 {
struct C_111d1d0 {
    void f_111d1d0(void* x1, void* x2, void* x3, void* x4, void* x5, void* x6);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    void* m20;
    char _28[0x38];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};
void C_111d1d0::f_111d1d0(void* x1, void* x2, void* x3, void* x4, void* x5, void* x6) {
    m10 = x1;
    m20 = x2;
    m60 = x3;
    m68 = x4;
    m70 = x5;
    m78 = x6;
}
}

namespace at_111d1f0 {
struct C_111d1f0 {
    void* f_111d1f0();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    void* m20;
    char _28[0x38];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};
void* C_111d1f0::f_111d1f0() {
    void* x8_1 = m10;
    m10 = nullptr;
    m20 = nullptr;
    m60 = nullptr;
    m78 = nullptr;
    m70 = nullptr;
    m68 = nullptr;
    return x8_1;
}
}

namespace at_111d210 {
struct C_111d210_1;
struct C_111d210;
struct C_111d210_2;
struct C_111d210_1 {
};
struct C_111d210 {
    void f_111d210(void* x1, void* x2);
    char _0[0x48];
    C_111d210_1 m48;
    char _49[0x7];
    C_111d210_2* m50;
};
struct C_111d210_2 {
    char _0[0x88];
    void* m88;
};
void C_111d210::f_111d210(void* x1, void* x2) {
    ((void (*)(unsigned long, unsigned long, unsigned long))x1)((unsigned long)&m48, (unsigned long)m50->m88, (unsigned long)x2);
}
}

namespace at_111d230 {
struct C_111d230;
struct C_111d230_1;
struct C_111d230 {
    void* f_111d230();
    char _0[0x28];
    C_111d230_1* m28;
};
struct C_111d230_1 {
    char _0[0x88];
    void* m88;
};
void* C_111d230::f_111d230() {
    return m28->m88;
}
}

namespace at_111d260 {
struct C_111d260;
struct C_111d260_1;
struct C_111d260 {
    unsigned long f_111d260();
    char _0[0x20];
    C_111d260_1* m20;
};
struct C_111d260_1 {
    char _0[0x2];
    unsigned char m2;
};
unsigned long C_111d260::f_111d260() {
    return (unsigned long)m20->m2;
}
}

namespace at_111d270 {
struct C_111d270;
struct C_111d270_1;
struct C_111d270 {
    unsigned long f_111d270();
    char _0[0x20];
    C_111d270_1* m20;
};
struct C_111d270_1 {
    char _0[0x1];
    unsigned char m1;
};
unsigned long C_111d270::f_111d270() {
    return (unsigned long)m20->m1;
}
}

namespace at_111d280 {
struct C_111d280;
struct C_111d280_1;
struct C_111d280 {
    unsigned long f_111d280();
    char _0[0x20];
    C_111d280_1* m20;
};
struct C_111d280_1 {
    char _0[0x3];
    unsigned char m3;
};
unsigned long C_111d280::f_111d280() {
    return (unsigned long)m20->m3;
}
}

namespace at_111d290 {
struct C_111d290;
struct C_111d290_1;
struct C_111d290 {
    unsigned f_111d290();
    char _0[0x20];
    C_111d290_1* m20;
};
struct C_111d290_1 {
    char _0[0x1];
    unsigned char m1;
    char _2[0x1];
    unsigned char m3;
};
unsigned C_111d290::f_111d290() {
    C_111d290_1* x8_1 = m20;
    return (unsigned long)(x8_1->m1 - x8_1->m3);
}
}

namespace at_111d2b0 {
struct C_111d2b0;
struct C_111d2b0_1;
struct C_111d2b0 {
    unsigned f_111d2b0();
    char _0[0x18];
    unsigned long m18;
    C_111d2b0_1* m20;
};
struct C_111d2b0_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned C_111d2b0::f_111d2b0() {
    return (unsigned)*(short*)((char*)(m18 + (unsigned long)m20->mc) + 8);
}
}

namespace at_111d2d0 {
struct C_111d2d0;
struct C_111d2d0_1;
struct C_111d2d0 {
    unsigned long f_111d2d0();
    char _0[0x18];
    unsigned long m18;
    C_111d2d0_1* m20;
};
struct C_111d2d0_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned long C_111d2d0::f_111d2d0() {
    return (unsigned long)*(unsigned char*)((char*)(m18 + (unsigned long)m20->mc) + 1);
}
}

namespace at_111d2f0 {
struct C_111d2f0;
struct C_111d2f0_1;
struct C_111d2f0 {
    unsigned long f_111d2f0();
    char _0[0x18];
    unsigned long m18;
    C_111d2f0_1* m20;
};
struct C_111d2f0_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned long C_111d2f0::f_111d2f0() {
    return (unsigned long)*(unsigned char*)((char*)m18 + (unsigned long)m20->mc);
}
}

namespace at_111d300 {
struct C_111d300;
struct C_111d300_1;
struct C_111d300 {
    unsigned long f_111d300();
    char _0[0x18];
    unsigned long m18;
    C_111d300_1* m20;
};
struct C_111d300_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned long C_111d300::f_111d300() {
    return (unsigned long)*(unsigned char*)((char*)(m18 + (unsigned long)m20->mc) + 3);
}
}

namespace at_111d330 {
struct C_111d330;
struct C_111d330_1;
struct C_111d330 {
    unsigned f_111d330();
    char _0[0x18];
    unsigned long m18;
    C_111d330_1* m20;
};
struct C_111d330_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned C_111d330::f_111d330() {
    return *(unsigned short*)((char*)(m18 + (unsigned long)m20->mc) + 10) & 16383;
}
}

namespace at_111d350 {
struct C_111d350;
struct C_111d350_1;
struct C_111d350 {
    unsigned f_111d350();
    char _0[0x20];
    C_111d350_1* m20;
};
struct C_111d350_1 {
    char _0[0x4];
    short m4;
};
unsigned C_111d350::f_111d350() {
    return (unsigned)m20->m4;
}
}

namespace at_111d360 {
struct C_111d360;
struct C_111d360_1;
struct C_111d360 {
    unsigned long f_111d360();
    char _0[0x20];
    C_111d360_1* m20;
};
struct C_111d360_1 {
    char _0[0x8];
    unsigned short m8;
    unsigned char ma;
};
unsigned long C_111d360::f_111d360() {
    C_111d360_1* x8_1 = m20;
    return ((unsigned long)x8_1->ma & 255) << 16 | (unsigned long)x8_1->m8 & 0xffffffffff00fffful;
}
}

namespace at_111d380 {
struct C_111d380;
struct C_111d380_1;
struct C_111d380_2;
struct C_111d380 {
    void f_111d380(C_111d380_2* x1);
    char _0[0x20];
    C_111d380_1* m20;
};
struct C_111d380_1 {
    char _0[0x8];
    unsigned short m8;
    unsigned char ma;
};
struct C_111d380_2 {
    unsigned short m0;
    unsigned char m2;
};
void C_111d380::f_111d380(C_111d380_2* x1) {
    C_111d380_1* x8_1 = m20;
    unsigned x9_1 = x1->m0;
    x8_1->ma = x1->m2;
    x8_1->m8 = x9_1;
}
}

namespace at_111d510 {
struct C_111d510;
struct C_111d510_1;
struct C_111d510 {
    void f_111d510(unsigned p1);
    char _0[0x20];
    C_111d510_1* m20;
};
struct C_111d510_1 {
    char _0[0x4];
    unsigned short m4;
};
void C_111d510::f_111d510(unsigned p1) {
    m20->m4 = (unsigned)(signed char)(unsigned long)p1;
}
}

namespace at_111d520 {
struct C_111d520_0;
struct C_111d520_1;
struct C_111d520_0 {
    C_111d520_1* m0;
};
struct C_111d520_1 {
    char _0[0x88];
    void* m88;
};
unsigned long f_111d520(C_111d520_0* x0) {
    return (unsigned long)(((unsigned (*)(unsigned))x0->m0->m88)((unsigned)(unsigned long)x0) >> 16 & 255);
}
}

namespace at_111d780 {
unsigned sub_111d3f0(unsigned, void*);
unsigned long f_111d780(unsigned p0, void* x1) {
    return (unsigned long)((65535 & ~sub_111d3f0(p0, x1)) != 0);
}
}

namespace at_111d930 {
struct C_111d930;
struct C_111d930_1;
struct C_111d930 {
    unsigned long f_111d930();
    char _0[0x20];
    C_111d930_1* m20;
};
struct C_111d930_1 {
    char _0[0xb];
    unsigned char mb;
};
unsigned long C_111d930::f_111d930() {
    return (unsigned long)m20->mb;
}
}

namespace at_111d990 {
struct C_111d990 {
    void f_111d990(bool p1, bool p2);
    char _0[0x58];
    unsigned m58;
};
void C_111d990::f_111d990(bool p1, bool p2) {
    m58 = (unsigned)((unsigned long)((p2 & 1) << 1) | (unsigned long)(p1 << 2 & 0xfffffffffffffffdul));
}
}

namespace at_111d9b0 {
struct C_111d9b0 {
    unsigned f_111d9b0();
    char _0[0x58];
    unsigned char m58;
};
unsigned C_111d9b0::f_111d9b0() {
    return m58 >> 2 & 1;
}
}

namespace at_111d9c0 {
struct C_111d9c0 {
    unsigned f_111d9c0();
    char _0[0x58];
    unsigned char m58;
};
unsigned C_111d9c0::f_111d9c0() {
    return m58 >> 1 & 1;
}
}

namespace at_111d9f0 {
struct C_111d9f0 {
    void f_111d9f0(unsigned p1);
    char _0[0x3f];
    unsigned char m3f;
};
void C_111d9f0::f_111d9f0(unsigned p1) {
    m3f = p1 & 1;
}
}

namespace at_111da20 {
struct C_111da20;
struct C_111da20_1;
struct C_111da20 {
    unsigned long f_111da20();
    char _0[0x18];
    unsigned long m18;
    C_111da20_1* m20;
};
struct C_111da20_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned long C_111da20::f_111da20() {
    return (unsigned long)*(unsigned char*)((char*)(m18 + (unsigned long)m20->mc) + 2);
}
}

namespace at_111db20 {
struct C_111db20_0 {
    void sub_111db30(void*, void*);
};
void f_111db20(void* x0, void* x1) {
    C_111db20_0* undef;
    undef->sub_111db30(x1, ((char*)x0 + 40));
}
}

namespace at_111db30 {
struct C_111db30_0;
struct C_111db30_1;
struct C_111db30_2;
struct C_111db30_3;
struct C_111db30_4;
struct C_111db30_5;
struct C_111db30_6;
struct C_111db30_0 {
    char _0[0x40];
    void* m40;
    C_111db30_2* m48;
};
struct C_111db30_1 {
    char _0[0x80];
    C_111db30_4* m80;
    C_111db30_5* m88;
};
struct C_111db30_2 {
    void sub_1140650(void*);
};
struct C_111db30_3 {
    void sub_111b780(void*, unsigned, unsigned, unsigned, unsigned, unsigned);
    char _0[0x8];
    C_111db30_6* m8;
    char _10[0x8];
    unsigned char m18;
    char _19[0x7];
    unsigned long m20;
    C_111db30_1* m28;
};
struct C_111db30_4 {
    void sub_1147900(void*);
};
struct C_111db30_5 {
    void sub_1147ab0(void*);
};
struct C_111db30_6 {
    C_111db30_0* sub_113df50();
};
void f_111db30(void* x0, void* x1, C_111db30_3* x2) {
    if (x2->m18 != 0) {
        C_111db30_0* x0_2 = x2->m8->sub_113df50();
        if (x0_2->m48) {
            C_111db30_1* x22_1 = x2->m28;
            x22_1->m80->sub_1147900(x1);
            x22_1->m88->sub_1147ab0(x1);
            C_111db30_2* x0_5 = x0_2->m48;
            if ((void*)x0_5 == (void*)x0_2->m40) {
                x0_5->sub_1140650(x1);
            }
            x0_2->m48 = nullptr;
        }
        x2->sub_111b780(nullptr, 12, 0, 0, 0, 1);
        x2->m20 = 0xfffffffffffffffful;
        x2->m18 = 0;
    }
}
}

namespace at_111dd40 {
struct C_111dd40;
struct C_111dd40_1;
struct C_111dd40 {
    void sub_111d640(void*, unsigned);
    void f_111dd40(void* x1);
    char _0[0x20];
    C_111dd40_1* m20;
};
struct C_111dd40_1 {
    char _0[0x6];
    unsigned short m6;
};
void C_111dd40::f_111dd40(void* x1) {
    sub_111d640(x1, m20->m6);
}
}

namespace at_111de00 {
struct C_111de00;
struct C_111de00_1;
struct C_111de00_3;
struct C_111de00_2;
struct C_111de00 {
    void sub_111b780(void*, unsigned, unsigned, unsigned, unsigned, unsigned);
    void f_111de00();
    void* m0;
};
struct C_111de00_1 {
    C_111de00_2* m0;
};
struct C_111de00_3 {
};
struct C_111de00_2 {
    char _0[0x10];
    C_111de00_3 m10;
};
extern C_111de00_1 data_1c94510;
void C_111de00::f_111de00() {
    m0 = &data_1c94510.m0->m10;
    sub_111b780(nullptr, 12, 0, 0, 0, 1);
    ::operator delete(this);
}
}

namespace at_111de60 {
struct C_111de60;
struct C_111de60_1;
struct C_111de60_3;
struct C_111de60_2;
struct C_111de60 {
    void sub_111b780(void*, unsigned, unsigned, unsigned, unsigned, unsigned);
    void f_111de60();
    void* m0;
    char _8[0x10];
    unsigned char m18;
    char _19[0x7];
    unsigned long m20;
};
struct C_111de60_1 {
    C_111de60_2* m0;
};
struct C_111de60_3 {
};
struct C_111de60_2 {
    char _0[0x10];
    C_111de60_3 m10;
};
extern C_111de60_1 data_1c94510;
void C_111de60::f_111de60() {
    m0 = &data_1c94510.m0->m10;
    sub_111b780(nullptr, 12, 0, 0, 0, 1);
    m20 = 0xfffffffffffffffful;
    m18 = 0;
}
}

namespace at_111ded0 {
struct C_111ded0 {
    void f_111ded0();
    void* m0;
    unsigned long m8;
    unsigned long m10;
    unsigned char m18;
};
void C_111ded0::f_111ded0() {
    m0 = nullptr;
    m8 = 40;
    m10 = 63;
    m18 = 0;
}
}

namespace at_111def0 {
struct C_111def0;
struct C_111def0_1;
struct C_111def0_3;
struct C_111def0_2;
struct C_111def0 {
    void sub_111b7b0();
    void f_111def0();
    void* m0;
    char _8[0x8];
    void* m10;
    unsigned long m18;
    unsigned long m20;
    unsigned long m28;
    unsigned char m30;
    char _31[0x1];
    unsigned short m32;
    unsigned m34;
};
struct C_111def0_1 {
    C_111def0_2* m0;
};
struct C_111def0_3 {
};
struct C_111def0_2 {
    char _0[0x10];
    C_111def0_3 m10;
};
extern C_111def0_1 data_1c94520;
void C_111def0::f_111def0() {
    sub_111b7b0();
    m30 = 0;
    m0 = &data_1c94520.m0->m10;
    m10 = nullptr;
    m18 = 0x3200000028ul;
    m20 = 0x2800000028ul;
    m28 = 0x228280000000032ul;
    m32 = 0;
    m34 = 63;
}
}

namespace at_111e090 {
struct C_111e090;
struct C_111e090_1;
struct C_111e090_2;
struct C_111e090 {
    void f_111e090();
    char _0[0x10];
    C_111e090_1* m10;
    unsigned m18;
    char _1c[0x13];
    unsigned char m2f;
    unsigned char m30;
    char _31[0x1];
    unsigned short m32;
    unsigned m34;
};
struct C_111e090_1 {
    void sub_1120fb0(unsigned, unsigned, unsigned, unsigned, unsigned);
    C_111e090_2* sub_1122c50(unsigned, unsigned, unsigned);
};
struct C_111e090_2 {
    char _0[0x38];
    unsigned char m38;
};
void C_111e090::f_111e090() {
    unsigned x1_1 = m34;
    C_111e090_1* x0_1 = m10;
    unsigned x2_1 = m18;
    unsigned x5_1 = m30;
    unsigned x3_1 = m32;
    x0_1->sub_1120fb0(x1_1, x2_1, x3_1, 0xffffffff, x5_1);
    C_111e090_1* x0_2 = m10;
    unsigned x1_2 = m34;
    unsigned x2_2 = m18;
    unsigned x3_2 = m32;
    C_111e090_2* x0_3 = x0_2->sub_1122c50(x1_2, x2_2, x3_2);
    unsigned x8_1 = x0_3->m38;
    x0_3->m38 = x8_1 | 32;
    if (m2f == 1) {
        C_111e090_1* x0_4 = m10;
        unsigned x2_3 = m18;
        unsigned x5_2 = m30;
        unsigned x3_3 = m32;
        x0_4->sub_1120fb0(32, x2_3, x3_3, 0xffffffff, x5_2);
        if (m10->sub_1122c50(32, m18, m32)) {
            C_111e090_1* x0_7 = m10;
            unsigned x2_5 = m18;
            unsigned x3_5 = m32;
            C_111e090_2* x0_8 = x0_7->sub_1122c50(32, x2_5, x3_5);
            x0_8->m38 = x0_8->m38 | 32;
        }
    }
}
}

namespace at_111e180 {
struct C_111e180 {
    unsigned long f_111e180();
    char _0[0x1c];
    unsigned m1c;
    unsigned m20;
};
unsigned long C_111e180::f_111e180() {
    return (unsigned long)(m1c - m20);
}
}

namespace at_111e1d0 {
struct C_111e1d0 {
    unsigned long f_111e1d0();
    char _0[0x2c];
    unsigned short m2c;
    unsigned char m2e;
};
unsigned long C_111e1d0::f_111e1d0() {
    return ((unsigned long)m2e & 255) << 16 | (unsigned long)m2c & 0xffffffffff00fffful;
}
}

namespace at_111e1f0 {
struct C_111e1f0;
struct C_111e1f0_1;
struct C_111e1f0 {
    void f_111e1f0(C_111e1f0_1* x1);
    char _0[0x2c];
    unsigned short m2c;
    unsigned char m2e;
};
struct C_111e1f0_1 {
    unsigned short m0;
    unsigned char m2;
};
void C_111e1f0::f_111e1f0(C_111e1f0_1* x1) {
    unsigned x8_1 = x1->m0;
    m2e = x1->m2;
    m2c = x8_1;
}
}

namespace at_111e290 {
struct C_111e290;
struct C_111e290_1;
struct C_111e290_2;
struct C_111e290 {
    unsigned long f_111e290(unsigned p1);
    char _0[0x10];
    C_111e290_2* m10;
    unsigned m18;
    char _1c[0x13];
    unsigned char m2f;
    unsigned char m30;
    char _31[0x1];
    unsigned short m32;
    unsigned m34;
};
struct C_111e290_1 {
    char _0[0x38];
    unsigned char m38;
    char _39[0x13];
    unsigned short m4c;
};
struct C_111e290_2 {
    unsigned sub_11220c0(unsigned, unsigned);
    unsigned long sub_1122310(unsigned, unsigned, unsigned);
    C_111e290_1* sub_1122c50(unsigned, unsigned, unsigned);
};
unsigned long C_111e290::f_111e290(unsigned p1) {
    unsigned x20_1 = (m30 != 0 && p1 == 8209 ? 45 : p1);
    C_111e290_1* x0_2 = m10->sub_1122c50(x20_1, m18, m32);
    if (!x0_2 || (x0_2->m38 & 66) != 0) {
        if (m2f == 2 || !(m10->sub_11220c0(x20_1, m32) >> 0 & 1)) {
            x0_2 = m10->sub_1122c50(m34, m18, m32);
            return (unsigned long)x0_2->m4c;
        }
        return m10->sub_1122310(x20_1, m18, m32);
    }
    return (unsigned long)x0_2->m4c;
}
}

namespace at_111e7a0 {
struct C_111e7a0;
struct C_111e7a0_1;
struct C_111e7a0 {
    void f_111e7a0();
    char _0[0x10];
    C_111e7a0_1* m10;
    char _18[0x1a];
    unsigned short m32;
};
struct C_111e7a0_1 {
    void sub_11221f0(unsigned);
};
void C_111e7a0::f_111e7a0() {
    C_111e7a0_1* x0_1 = m10;
    if (x0_1) {
        x0_1->sub_11221f0(m32);
        return;
    }
}
}

namespace at_111eee0 {
struct C_111eee0;
struct C_111eee0_1;
struct C_111eee0_3;
struct C_111eee0_2;
struct C_111eee0 {
    void f_111eee0();
    void* m0;
};
struct C_111eee0_1 {
    C_111eee0_2* m0;
};
struct C_111eee0_3 {
};
struct C_111eee0_2 {
    char _0[0x10];
    C_111eee0_3 m10;
};
extern C_111eee0_1 data_1c94558;
void C_111eee0::f_111eee0() {
    m0 = &data_1c94558.m0->m10;
}
}

namespace at_111ef20 {
struct C_111ef20_0;
struct C_111ef20_1;
struct C_111ef20_2;
struct C_111ef20_3;
struct C_111ef20_0 {
    float sub_111a170();
    char _0[0x14];
    unsigned m14;
    float m18;
    char _1c[0x4];
    float m20;
    char _24[0x14];
    unsigned char m38;
    char _39[0x13];
    unsigned m4c;
};
struct C_111ef20_1 {
    char _0[0x28];
    void* m28;
};
struct C_111ef20_2 {
    C_111ef20_1* m0;
};
struct C_111ef20_3 {
    C_111ef20_0* m0;
    char _8[0x10];
    unsigned m18;
};
unsigned f_111ef20(C_111ef20_2* x0, unsigned p1, C_111ef20_3* x2) {
    float s0_3;
    unsigned x0_2;
    unsigned long x1 = p1;
    if ((unsigned)x1 != 9) {
        if ((unsigned)x1 == 10) {
            C_111ef20_0* x20_1 = x2->m0;
            C_111ef20_1* x8_1 = x0->m0;
            float s8_1 = x20_1->m18;
            void* x8_2 = x8_1->m28;
            unsigned long x19_2 = x2->m18;
            float s0_2 = s8_1 + ((float (*)(unsigned, unsigned long))x8_2)((unsigned)(unsigned long)x0, (unsigned long)x20_1);
            x20_1->m14 = (unsigned)x19_2;
            x20_1->m18 = s0_2;
            x0_2 = 3;
        } else {
            x0_2 = 0;
        }
    } else {
        C_111ef20_0* x20_2 = x2->m0;
        unsigned x21_1 = x20_2->m4c;
        if ((int)x21_1 >= 1) {
            if (x20_2->m38 != 0) {
                s0_3 = x20_2->m20;
            } else {
                s0_3 = x20_2->sub_111a170();
            }
            float s1_1 = *(float*)&x20_2->m14;
            float s2_1 = *(float*)&x2->m18;
            float s0_4 = s0_3 * (float)(int)x21_1;
            *(float*)&x20_2->m14 = s2_1 + s0_4 * (float)(int)((unsigned)(int)((s1_1 - s2_1) / s0_4) + 1);
        }
        x0_2 = 1;
    }
    return x0_2;
}
}

namespace at_111f240 {
struct C_111f240_0;
struct C_111f240_1;
struct C_111f240_2;
struct C_111f240_0 {
    void* m0;
};
struct C_111f240_1 {
    unsigned m0;
};
struct C_111f240_2 {
    unsigned char m0;
};
void lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(void*, void*, void*) __asm__("_ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc");
void* f_111f240(void* x0, C_111f240_2* x1, void* x2) {
    C_111f240_0 frh;
    unsigned frc_; C_111f240_1& frc = *(C_111f240_1*)&frc_;
    frh.m0 = x2;
    frc.m0 = 0;
    lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(&frc, &frh, x2);
    x1->m0 = 1;
    return frh.m0;
}
}

namespace at_111f290 {
struct C_111f290;
struct C_111f290_1;
struct C_111f290_3;
struct C_111f290_2;
struct C_111f290 {
    void f_111f290();
    void* m0;
};
struct C_111f290_1 {
    C_111f290_2* m0;
};
struct C_111f290_3 {
};
struct C_111f290_2 {
    char _0[0x10];
    C_111f290_3 m10;
};
extern C_111f290_1 data_1c94560;
void C_111f290::f_111f290() {
    m0 = &data_1c94560.m0->m10;
}
}

namespace at_111f5f0 {
struct C_111f5f0_0 {
    unsigned char m0;
};
void* f_111f5f0(void* x0, C_111f5f0_0* x1, void* x2) {
    x1->m0 = 1;
    return ((char*)x2 + 2);
}
}

namespace at_111fa80 {
struct C_111fa80_4;
struct C_111fa80_3;
struct C_111fa80_2;
struct C_111fa80_1;
struct C_111fa80;
struct C_111fa80_4 {
    void sub_111b780(void*, unsigned, unsigned, unsigned, unsigned, unsigned);
    void* m0;
};
struct C_111fa80_3 {
    void sub_11405b0();
};
struct C_111fa80_2 {
    void sub_1147960();
};
struct C_111fa80_1 {
    void sub_1147730();
};
struct C_111fa80 {
    void f_111fa80();
    void* m0;
    char _8[0x1c48];
    C_111fa80_1 m1c50;
    char _1c51[0xd7];
    C_111fa80_2 m1d28;
    char _1d29[0x47];
    C_111fa80_3 m1d70;
    char _1d71[0x12f];
    C_111fa80_4 m1ea0;
    char _1ea8[0x10];
    unsigned char m1eb8;
    char _1eb9[0x7];
    unsigned long m1ec0;
};
extern __attribute__((visibility("default"))) char slot_1c94510;
extern __attribute__((visibility("default"))) char slot_1c94568;
void C_111fa80::f_111fa80() {
    m0 = ((char*)&slot_1c94568 + 16);
    m1ea0.m0 = ((char*)&slot_1c94510 + 16);
    m1ea0.sub_111b780(nullptr, 12, 0, 0, 0, 1);
    m1ec0 = 0xfffffffffffffffful;
    m1eb8 = 0;
    m1d70.sub_11405b0();
    m1d28.sub_1147960();
    m1c50.sub_1147730();
    ::operator delete(this);
}
}

namespace at_111fb20 {
struct C_111fb20 {
    void sub_113dee0();
    void f_111fb20();
    unsigned m0;
};
void C_111fb20::f_111fb20() {
    sub_113dee0();
    m0 = 34;
}
}

}
// family 0x1110080 _ZN3per10at_11100809C_11100809f_1110080Ej
// family 0x11100a0 _ZN3per10at_11100a09C_11100a09f_11100a0Ej
// family 0x1110140 _ZN3per10at_11101409C_11101409f_1110140Ev
// family 0x11101b0 _ZN3per10at_11101b09C_11101b09f_11101b0Ev
// family 0x11101d0 _ZN3per10at_11101d09C_11101d09f_11101d0Ejj
// family 0x11101f0 _ZN3per10at_11101f09C_11101f09f_11101f0EjPNS0_11C_11101f0_1E
// family 0x1110290 _ZN3per10at_11102909C_11102909f_1110290EPNS0_11C_1110290_3Ej
// family 0x1110500 _ZN3per10at_11105009f_1110500EPNS0_11C_1110500_0E
// family 0x1110570 _ZN3per10at_11105709C_11105709f_1110570Ev
// family 0x1110590 _ZN3per10at_11105909C_11105909f_1110590Ev
// family 0x11107c0 _ZN3per10at_11107c09C_11107c09f_11107c0Ev
// family 0x11109a0 _ZN3per10at_11109a09C_11109a09f_11109a0Ev
// family 0x1110a00 _ZN3per10at_1110a009f_1110a00EPNS0_11C_1110a00_0E
// family 0x1110a60 _ZN3per10at_1110a609f_1110a60EPNS0_11C_1110a60_0E
// family 0x1110ac0 _ZN3per10at_1110ac09C_1110ac09f_1110ac0Ev
// family 0x1110b20 _ZN3per10at_1110b209f_1110b20EPNS0_11C_1110b20_0E
// family 0x1110b90 _ZN3per10at_1110b909f_1110b90EPNS0_11C_1110b90_0E
// family 0x1110c00 _ZN3per10at_1110c009C_1110c009f_1110c00EPv
// family 0x1110da0 _ZN3per10at_1110da09C_1110da09f_1110da0EPNS0_11C_1110da0_1EPNS0_11C_1110da0_2E
// family 0x1110f90 _ZN3per10at_1110f909C_1110f909f_1110f90Ev
// family 0x1111030 _ZN3per10at_11110309C_11110309f_1111030Ej
// family 0x1111040 _ZN3per10at_11110409C_11110409f_1111040Emm
// family 0x11116e0 _ZN3per10at_11116e09f_11116e0EPvS1_PNS0_11C_11116e0_0E
// family 0x1111700 _ZN3per10at_11117009C_11117009f_1111700Ev
// family 0x1111730 _ZN3per10at_11117309f_1111730EPNS0_11C_1111730_0E
// family 0x1111840 _ZN3per10at_11118409C_11118409f_1111840Ev
// family 0x1111a70 _ZN3per10at_1111a709C_1111a709f_1111a70Ev
// family 0x1111b10 _ZN3per10at_1111b109C_1111b109f_1111b10Ev
// family 0x1112090 _ZN3per10at_11120909C_11120909f_1112090EPNS0_11C_1112090_2Em
// family 0x1112770 _ZN3per10at_11127709C_11127709f_1112770EjjjPvS2_
// family 0x1113270 _ZN3per10at_11132709C_11132709f_1113270Ev
// family 0x11132c0 _ZN3per10at_11132c09C_11132c09f_11132c0Ev
// family 0x1115960 _ZN3per10at_11159609f_1115960Emmj
// family 0x11159e0 _ZN3per10at_11159e09C_11159e09f_11159e0Ev
// family 0x1115a10 _ZN3per10at_1115a109C_1115a109f_1115a10EPNS0_11C_1115a10_1Ej
// family 0x1115eb0 _ZN3per10at_1115eb09C_1115eb09f_1115eb0EPvS2_S2_
// family 0x1115f30 _ZN3per10at_1115f309C_1115f309f_1115f30EPvS2_S2_
// family 0x1116040 _ZN3per10at_11160409C_11160409f_1116040Emm
// family 0x11161f0 _ZN3per10at_11161f09C_11161f09f_11161f0Ev
// family 0x1116240 _ZN3per10at_11162409C_11162409f_1116240Ev
// family 0x1116290 _ZN3per10at_11162909C_11162909f_1116290Ev
// family 0x1116560 _ZN3per10at_11165609C_11165609f_1116560Ev
// family 0x1116850 _ZN3per10at_11168509C_11168509f_1116850Ev
// family 0x11168a0 _ZN3per10at_11168a09C_11168a09f_11168a0EPvS2_S2_
// family 0x11168c0 _ZN3per10at_11168c09C_11168c09f_11168c0Ev
// family 0x11168f0 _ZN3per10at_11168f09C_11168f09f_11168f0Ev
// family 0x1116990 _ZN3per10at_11169909C_11169909f_1116990EPvS2_S2_
// family 0x11169a0 _ZN3per10at_11169a09C_11169a09f_11169a0EPvS2_S2_
// family 0x1116a80 _ZN3per10at_1116a809C_1116a809f_1116a80EPvS2_
// family 0x1116ad0 _ZN3per10at_1116ad09C_1116ad09f_1116ad0EPv
// family 0x1116b00 _ZN3per10at_1116b009C_1116b009f_1116b00Ev
// family 0x1116b30 _ZN3per10at_1116b309C_1116b309f_1116b30EPvS2_S2_
// family 0x1116b50 _ZN3per10at_1116b509C_1116b509f_1116b50Ev
// family 0x11174b0 _ZN3per10at_11174b09C_11174b09f_11174b0Ev
// family 0x11175f0 _ZN3per10at_11175f09C_11175f09f_11175f0Ev
// family 0x1117650 _ZN3per10at_11176509C_11176509f_1117650Ev
// family 0x11176f0 _ZN3per10at_11176f09C_11176f09f_11176f0Ev
// family 0x1117770 _ZN3per10at_11177709f_1117770EPNS0_11C_1117770_0EPv
// family 0x11177c0 _ZN3per10at_11177c09f_11177c0Ej
// family 0x11178b0 _ZN3per10at_11178b09C_11178b09f_11178b0EPv
// family 0x1117910 _ZN3per10at_11179109f_1117910EPvj
// family 0x1119e60 _ZN3per10at_1119e609f_1119e60EPNS0_11C_1119e60_0EPv
// family 0x1119eb0 _ZN3per10at_1119eb09C_1119eb09f_1119eb0EPNS0_11C_1119eb0_1EPNS0_11C_1119eb0_2EPNS0_11C_1119eb0_3E
// family 0x1119ef0 _ZN3per10at_1119ef09C_1119ef09f_1119ef0EPNS0_11C_1119ef0_1EPNS0_11C_1119ef0_2EPNS0_11C_1119ef0_3EPNS0_11C_1119ef0_4E
// family 0x1119f50 _ZN3per10at_1119f509C_1119f509f_1119f50Ev
// family 0x111a060 _ZN3per10at_111a0609C_111a0609f_111a060Ej
// family 0x111a170 _ZN3per10at_111a1709C_111a1709f_111a170Ev
// family 0x111a1b0 _ZN3per10at_111a1b09C_111a1b09f_111a1b0Ev
// family 0x111a1f0 _ZN3per10at_111a1f09C_111a1f09f_111a1f0Ev
// family 0x111a510 _ZN3per10at_111a5109C_111a5109f_111a510Ev
// family 0x111a530 _ZN3per10at_111a5309C_111a5309f_111a530Ev
// family 0x111a580 _ZN3per10at_111a5809C_111a5809f_111a580EPvPNS0_11C_111a580_1E
// family 0x111a600 _ZN3per10at_111a6009C_111a6009f_111a600Ev
// family 0x111a620 _ZN3per10at_111a6209C_111a6209f_111a620Ev
// family 0x111b780 _ZN3per10at_111b7809C_111b7809f_111b780EPvjjjjj
// family 0x111b7b0 _ZN3per10at_111b7b09C_111b7b09f_111b7b0Ev
// family 0x111b860 _ZN3per10at_111b8609C_111b8609f_111b860Ev
// family 0x111b930 _ZN3per10at_111b9309f_111b930EPv
// family 0x111b970 _ZN3per10at_111b9709C_111b9709f_111b970Ev
// family 0x111b990 _ZN3per10at_111b9909C_111b9909f_111b990Ev
// family 0x111ba00 _ZN3per10at_111ba009f_111ba00Ev
// family 0x111bbe0 _ZN3per10at_111bbe09C_111bbe09f_111bbe0Ev
// family 0x111bf60 _ZN3per10at_111bf609f_111bf60EPvS1_S1_
// family 0x111bf80 _ZN3per10at_111bf809C_111bf809f_111bf80EPv
// family 0x111cbd0 _ZN3per10at_111cbd09C_111cbd09f_111cbd0Ev
// family 0x111cc00 _ZN3per10at_111cc009C_111cc009f_111cc00Ev
// family 0x111cc20 _ZN3per10at_111cc209C_111cc209f_111cc20Ev
// family 0x111cc60 _ZN3per10at_111cc609C_111cc609f_111cc60EPv
// family 0x111ce80 _ZN3per10at_111ce809f_111ce80EPNS0_11C_111ce80_1E
// family 0x111cff0 _ZN3per10at_111cff09C_111cff09f_111cff0Ev
// family 0x111d1d0 _ZN3per10at_111d1d09C_111d1d09f_111d1d0EPvS2_S2_S2_S2_S2_
// family 0x111d1f0 _ZN3per10at_111d1f09C_111d1f09f_111d1f0Ev
// family 0x111d210 _ZN3per10at_111d2109C_111d2109f_111d210EPvS2_
// family 0x111d230 _ZN3per10at_111d2309C_111d2309f_111d230Ev
// family 0x111d260 _ZN3per10at_111d2609C_111d2609f_111d260Ev
// family 0x111d270 _ZN3per10at_111d2709C_111d2709f_111d270Ev
// family 0x111d280 _ZN3per10at_111d2809C_111d2809f_111d280Ev
// family 0x111d290 _ZN3per10at_111d2909C_111d2909f_111d290Ev
// family 0x111d2b0 _ZN3per10at_111d2b09C_111d2b09f_111d2b0Ev
// family 0x111d2d0 _ZN3per10at_111d2d09C_111d2d09f_111d2d0Ev
// family 0x111d2f0 _ZN3per10at_111d2f09C_111d2f09f_111d2f0Ev
// family 0x111d300 _ZN3per10at_111d3009C_111d3009f_111d300Ev
// family 0x111d330 _ZN3per10at_111d3309C_111d3309f_111d330Ev
// family 0x111d350 _ZN3per10at_111d3509C_111d3509f_111d350Ev
// family 0x111d360 _ZN3per10at_111d3609C_111d3609f_111d360Ev
// family 0x111d380 _ZN3per10at_111d3809C_111d3809f_111d380EPNS0_11C_111d380_2E
// family 0x111d510 _ZN3per10at_111d5109C_111d5109f_111d510Ej
// family 0x111d520 _ZN3per10at_111d5209f_111d520EPNS0_11C_111d520_0E
// family 0x111d780 _ZN3per10at_111d7809f_111d780EjPv
// family 0x111d930 _ZN3per10at_111d9309C_111d9309f_111d930Ev
// family 0x111d990 _ZN3per10at_111d9909C_111d9909f_111d990Ebb
// family 0x111d9b0 _ZN3per10at_111d9b09C_111d9b09f_111d9b0Ev
// family 0x111d9c0 _ZN3per10at_111d9c09C_111d9c09f_111d9c0Ev
// family 0x111d9f0 _ZN3per10at_111d9f09C_111d9f09f_111d9f0Ej
// family 0x111da20 _ZN3per10at_111da209C_111da209f_111da20Ev
// family 0x111db20 _ZN3per10at_111db209f_111db20EPvS1_
// family 0x111db30 _ZN3per10at_111db309f_111db30EPvS1_PNS0_11C_111db30_3E
// family 0x111dd40 _ZN3per10at_111dd409C_111dd409f_111dd40EPv
// family 0x111de00 _ZN3per10at_111de009C_111de009f_111de00Ev
// family 0x111de60 _ZN3per10at_111de609C_111de609f_111de60Ev
// family 0x111ded0 _ZN3per10at_111ded09C_111ded09f_111ded0Ev
// family 0x111def0 _ZN3per10at_111def09C_111def09f_111def0Ev
// family 0x111e090 _ZN3per10at_111e0909C_111e0909f_111e090Ev
// family 0x111e180 _ZN3per10at_111e1809C_111e1809f_111e180Ev
// family 0x111e1d0 _ZN3per10at_111e1d09C_111e1d09f_111e1d0Ev
// family 0x111e1f0 _ZN3per10at_111e1f09C_111e1f09f_111e1f0EPNS0_11C_111e1f0_1E
// family 0x111e290 _ZN3per10at_111e2909C_111e2909f_111e290Ej
// family 0x111e7a0 _ZN3per10at_111e7a09C_111e7a09f_111e7a0Ev
// family 0x111eee0 _ZN3per10at_111eee09C_111eee09f_111eee0Ev
// family 0x111ef20 _ZN3per10at_111ef209f_111ef20EPNS0_11C_111ef20_2EjPNS0_11C_111ef20_3E
// family 0x111f240 _ZN3per10at_111f2409f_111f240EPvPNS0_11C_111f240_2ES1_
// family 0x111f290 _ZN3per10at_111f2909C_111f2909f_111f290Ev
// family 0x111f5f0 _ZN3per10at_111f5f09f_111f5f0EPvPNS0_11C_111f5f0_0ES1_
// family 0x111fa80 _ZN3per10at_111fa809C_111fa809f_111fa80Ev
// family 0x111fb20 _ZN3per10at_111fb209C_111fb209f_111fb20Ev
