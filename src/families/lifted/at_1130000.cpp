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
struct IMPORT BinaryFileHeader { unsigned IsRelocated() const noexcept; void GetRelocationTable() noexcept; void IsEndianReverse() const noexcept; };
IMPORT void ReferSymbol(void const*) noexcept;
}}

namespace per {
namespace at_1132970 {
struct C_1132970 {
    unsigned long f_1132970(unsigned p1, unsigned p2);
    char _0[0x48];
    unsigned long m48;
};
unsigned long C_1132970::f_1132970(unsigned p1, unsigned p2) {
    unsigned long x8_1 = m48;
    if (x8_1 != 0) {
        unsigned long x8_2 = *(unsigned long*)((char*)x8_1 + ((long)(int)p1 << 3));
        if (x8_2 != 0) {
            return x8_2 + (long)(int)p2 * 72;
        }
        return 0;
    }
    return 0;
}
}

namespace at_113c0d0 {
struct C_113c0d0 {
    unsigned f_113c0d0(unsigned long x1);
    char _0[0x1e];
    unsigned char m1e;
    unsigned char m1f;
    unsigned m20;
};
unsigned C_113c0d0::f_113c0d0(unsigned long x1) {
    return (*(unsigned*)((char*)x1 + ((unsigned long)m1e << 2)) & m20) >> m1f;
}
}

namespace at_113c0f0 {
struct C_113c0f0 {
    void f_113c0f0(unsigned long x1, unsigned p2);
    char _0[0x1d];
    unsigned char m1d;
    unsigned char m1e;
    unsigned char m1f;
    unsigned m20;
};
void C_113c0f0::f_113c0f0(unsigned long x1, unsigned p2) {
    unsigned long x8_1 = m1e;
    unsigned long x9_1 = m1d;
    unsigned long x8_3 = x8_1 - x9_1 << 2;
    unsigned x9_2 = *(unsigned*)((char*)x1 + x8_3);
    unsigned x10_1 = m20;
    *(unsigned*)((char*)x1 + x8_3) = ~x10_1 & x9_2 | p2 << m1f;
}
}

namespace at_113cab0 {
struct C_113cab0;
struct C_113cab0_1;
struct C_113cab0 {
    void f_113cab0(void* x1);
    char _0[0x10];
    unsigned long m10;
    char _18[0x18];
    C_113cab0_1* m30;
    char _38[0x8];
    unsigned short m40;
    unsigned short m42;
};
struct C_113cab0_1 {
    char _0[0x20];
};
void sub_113c120(unsigned long, void*);
void C_113cab0::f_113cab0(void* x1) {
    unsigned long x8_1 = m40;
    C_113cab0_1* x21_1 = m30;
    unsigned long x22_1 = 0;
    while (x22_1 != x8_1) {
        sub_113c120((unsigned long)((unsigned long)((char*)m10 + x22_1 * 256)), x1);
        if (m30) {
            nn::os::FinalizeMutex((nn::os::MutexType*)x21_1);
            x21_1 = x21_1 + 1;
        }
        x22_1 = x22_1 + 1;
    }
    unsigned x8_5 = m42 & 0xffffff7f;
    m30 = nullptr;
    m42 = x8_5;
}
}

namespace at_113cb40 {
struct C_113cb40;
struct C_113cb40_1;
struct C_113cb40 {
    void f_113cb40();
    char _0[0x20];
    C_113cb40_1* m20;
};
struct C_113cb40_1 {
    char _0[0x10];
    unsigned long m10;
    char _18[0x28];
    unsigned short m40;
};
void lib__ZN2nn4util15RelocationTable10UnrelocateEv() noexcept __asm__("_ZN2nn4util15RelocationTable10UnrelocateEv");
void C_113cb40::f_113cb40() {
    C_113cb40_1* x21_1 = m20;
    unsigned long x8_1 = x21_1->m40;
    unsigned long x22_1 = 0;
    while (x22_1 != x8_1) {
        nn::util::BinaryFileHeader* x20_1 = *(nn::util::BinaryFileHeader**)((char*)((char*)x21_1->m10 + x22_1 * 256) + 168);
        if (x20_1->IsRelocated() >> 0 & 1) {
            x20_1->GetRelocationTable();
            lib__ZN2nn4util15RelocationTable10UnrelocateEv();
        }
        x22_1 = x22_1 + 1;
    }
    if (((nn::util::BinaryFileHeader*)this)->nn::util::BinaryFileHeader::IsRelocated() >> 0 & 1) {
        ((nn::util::BinaryFileHeader*)this)->nn::util::BinaryFileHeader::GetRelocationTable();
        lib__ZN2nn4util15RelocationTable10UnrelocateEv();
        return;
    }
}
}

namespace at_113cbe0 {
struct C_113cbe0;
struct C_113cbe0_1;
struct C_113cbe0 {
    void* f_113cbe0();
    char _0[0x20];
    C_113cbe0_1* m20;
};
struct C_113cbe0_1 {
    char _0[0x10];
    unsigned long m10;
    char _18[0x28];
    unsigned short m40;
};
void lib__ZN2nn4util15RelocationTable8RelocateEv() __asm__("_ZN2nn4util15RelocationTable8RelocateEv");
void* C_113cbe0::f_113cbe0() {
    if (!(((nn::util::BinaryFileHeader*)this)->nn::util::BinaryFileHeader::IsRelocated() >> 0 & 1)) {
        ((nn::util::BinaryFileHeader*)this)->nn::util::BinaryFileHeader::GetRelocationTable();
        lib__ZN2nn4util15RelocationTable8RelocateEv();
    }
    C_113cbe0_1* x21_1 = m20;
    unsigned long x8_1 = x21_1->m40;
    unsigned long x22_1 = 0;
    while (x22_1 != x8_1) {
        nn::util::BinaryFileHeader* x20_1 = *(nn::util::BinaryFileHeader**)((char*)((char*)x21_1->m10 + x22_1 * 256) + 168);
        if (!(x20_1->IsRelocated() >> 0 & 1)) {
            x20_1->GetRelocationTable();
            lib__ZN2nn4util15RelocationTable8RelocateEv();
        }
        x22_1 = x22_1 + 1;
    }
    ((nn::util::BinaryFileHeader*)this)->nn::util::BinaryFileHeader::IsEndianReverse();
    return this;
}
}

namespace at_113ced0 {
struct C_113ced0;
struct C_113ced0_1;
struct C_113ced0_2;
struct C_113ced0_3;
struct C_113ced0 {
    void* f_113ced0(C_113ced0_3* x1);
    C_113ced0_2* m0;
};
struct C_113ced0_1 {
    void sub_113dea0();
    void* m0;
    void* m8;
};
struct C_113ced0_2 {
    char _0[0x58];
    unsigned long m58;
    char _60[0x93];
    signed char mf3;
};
struct C_113ced0_3 {
    void* sub_113e2b0(void*);
};
void* C_113ced0::f_113ced0(C_113ced0_3* x1) {
    unsigned x20_1;
    C_113ced0_1 fr0;
    C_113ced0_2* x8_1 = m0;
    unsigned long x9_1 = (long)x8_1->mf3;
    if (!(x9_1 >> 63 & 1)) {
        x20_1 = *(unsigned short*)((char*)((char*)x8_1->m58 + (x9_1 << 5)) + 26);
    } else {
        x20_1 = 0;
    }
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.sub_113dea0();
    *(unsigned*)&fr0 = x20_1;
    *(unsigned*)((char*)&fr0 + 4) = 16;
    return x1->sub_113e2b0(&fr0);
}
}

namespace at_113cf40 {
struct C_113cf40;
struct C_113cf40_1;
struct C_113cf40_2;
struct C_113cf40_3;
struct C_113cf40 {
    unsigned long f_113cf40(C_113cf40_3* x1);
    C_113cf40_2* m0;
    char _8[0x48];
    unsigned char m50;
};
struct C_113cf40_1 {
    void sub_113dea0();
    void* m0;
    void* m8;
};
struct C_113cf40_2 {
    char _0[0x58];
    unsigned long m58;
    char _60[0x93];
    signed char mf3;
};
struct C_113cf40_3 {
    unsigned long sub_113e2b0(void*);
};
unsigned long C_113cf40::f_113cf40(C_113cf40_3* x1) {
    C_113cf40_1 fr0;
    C_113cf40_2* x8_1 = m0;
    unsigned long x9_1 = (long)x8_1->mf3;
    if (!(x9_1 >> 63 & 1)) {
        unsigned long x21_1 = *(unsigned short*)((char*)((char*)x8_1->m58 + (x9_1 << 5)) + 26);
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        fr0.sub_113dea0();
        *(unsigned*)&fr0 = (unsigned)x21_1;
        *(unsigned*)((char*)&fr0 + 4) = 16;
        unsigned long x0_3 = x1->sub_113e2b0(&fr0);
        return (x21_1 + x0_3 - 1 & -x0_3) * (unsigned long)m50;
    }
    return 0;
}
}

namespace at_113d290 {
struct C_113d290;
struct C_113d290_1;
struct C_113d290_2;
struct C_113d290_3;
struct C_113d290 {
    void sub_113cfd0(void*, void*, void*);
    unsigned f_113d290(C_113d290_3* x1, void* x2, void* x3, unsigned long x4);
    C_113d290_1* m0;
    char _8[0x28];
    void* m30;
    void* m38;
    char _40[0x10];
    unsigned char m50;
};
struct C_113d290_1 {
    char _0[0x58];
    unsigned long m58;
    char _60[0x93];
    signed char mf3;
};
struct C_113d290_2 {
    void sub_113dea0();
    void* m0;
    void* m8;
};
struct C_113d290_3 {
    unsigned long sub_113e2b0(void*);
};
unsigned C_113d290::f_113d290(C_113d290_3* x1, void* x2, void* x3, unsigned long x4) {
    unsigned long x0_3;
    unsigned x0_5;
    unsigned long x24_1;
    C_113d290_1* x8_1;
    unsigned long x8_8;
    unsigned long x9_1;
    C_113d290_2 fr0;
    x8_1 = m0;
    x9_1 = (long)x8_1->mf3;
    if (x9_1 >> 63 & 1) {
        goto L113d338;
    }
n1:;
    x24_1 = *(unsigned short*)((char*)((char*)x8_1->m58 + (x9_1 << 5)) + 26);
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.sub_113dea0();
    *(unsigned*)&fr0 = (unsigned)x24_1;
    *(unsigned*)((char*)&fr0 + 4) = 16;
    x0_3 = x1->sub_113e2b0(&fr0);
    x8_8 = (x24_1 + x0_3 - 1 & -x0_3) * (unsigned long)m50;
    if (x8_8 <= x4) {
        goto L113d31c;
    }
n2:;
    x0_5 = 0;
    goto L113d33c;
L113d31c:;
    if (x8_8 == 0) {
        goto L113d338;
    }
n3:;
    m30 = x2;
    m38 = x3;
    sub_113cfd0(x1, x2, x3);
L113d338:;
    x0_5 = 1;
L113d33c:;
    return x0_5;
}
}

namespace at_113d9c0 {
struct C_113d9c0;
struct C_113d9c0_1;
struct C_113d9c0_2;
struct C_113d9c0_3;
struct C_113d9c0 {
    void f_113d9c0(unsigned p1, void* x2);
    C_113d9c0_2* m0;
    void* m8;
    void* m10;
};
struct C_113d9c0_1 {
    char _0[0x1c];
    unsigned char m1c;
};
struct C_113d9c0_2 {
    C_113d9c0_3* m0;
};
struct C_113d9c0_3 {
    char _0[0x18];
    unsigned long m18;
};
void sub_113c0f0(void*, void*, void*);
void C_113d9c0::f_113d9c0(unsigned p1, void* x2) {
    C_113d9c0_1* x8_4 = (C_113d9c0_1*)(m0->m0->m18 + (long)(int)p1 * 40);
    if (!(x8_4->m1c >> 0 & 1)) {
        sub_113c0f0(x8_4, m8, x2);
        return;
    }
    sub_113c0f0(x8_4, m10, x2);
}
}

namespace at_113deb0 {
struct C_113deb0 {
    void f_113deb0();
    unsigned char m0;
    char _1[0x1];
    unsigned short m2;
};
void C_113deb0::f_113deb0() {
    m0 = 0;
    m2 = 7;
}
}

namespace at_113dec0 {
struct C_113dec0 {
    void f_113dec0();
    unsigned char m0;
    char _1[0x3];
    unsigned m4;
};
void C_113dec0::f_113dec0() {
    m0 = 0;
    m4 = 0;
}
}

namespace at_113dee0 {
struct C_113dee0 {
    void f_113dee0();
    unsigned long m0;
    void* m8;
};
void C_113dee0::f_113dee0() {
    m0 = 34;
    m8 = nullptr;
}
}

namespace at_113df10 {
void lib__ZN2nn4util15RelocationTable8RelocateEv() __asm__("_ZN2nn4util15RelocationTable8RelocateEv");
void* f_113df10(nn::util::BinaryFileHeader* x0) {
    if (!(x0->IsRelocated() >> 0 & 1)) {
        x0->GetRelocationTable();
        lib__ZN2nn4util15RelocationTable8RelocateEv();
    }
    return x0;
}
}

namespace at_113e030 {
struct C_113e030 {
    void f_113e030();
    unsigned char m0;
    char _1[0x6];
    unsigned char m7;
};
void C_113e030::f_113e030() {
    *(unsigned*)((char*)this + 1) = 16777217;
    m0 = m0 & 254;
    *(unsigned short*)((char*)this + 5) = 0;
    m7 = 15;
}
}

namespace at_113e090 {
struct C_113e090 {
    void f_113e090();
    unsigned m0;
    unsigned char m4;
};
void C_113e090::f_113e090() {
    m0 = 117440512;
    m4 = 0;
}
}

namespace at_113e0a0 {
struct C_113e0a0 {
    void* f_113e0a0();
    unsigned short m0;
    unsigned char m2;
    char _3[0x1];
    unsigned short m4;
    char _6[0x2];
    unsigned m8;
    unsigned char mc;
    char _d[0xb];
    unsigned m18;
    unsigned char m1c;
};
void* C_113e0a0::f_113e0a0() {
    m0 = 65281;
    unsigned x8_2 = m4;
    m2 = 255;
    m8 = 117440512;
    mc = 0;
    m4 = x8_2 & 65520;
    m18 = 117440512;
    m1c = 0;
    return this;
}
}

namespace at_113e0e0 {
struct C_113e0e0 {
    void f_113e0e0();
    unsigned char m0;
    char _1[0x7];
    void* m8;
    void* m10;
};
void C_113e0e0::f_113e0e0() {
    m0 = 0;
    *(unsigned*)((char*)this + 2) = 65535;
    m8 = nullptr;
    m10 = nullptr;
}
}

namespace at_113e110 {
struct C_113e110 {
    void f_113e110();
    unsigned m0;
    char _4[0x4];
    void* m8;
    void* m10;
};
void C_113e110::f_113e110() {
    m0 = 0;
    m8 = nullptr;
    m10 = nullptr;
}
}

namespace at_113e120 {
struct C_113e120 {
    void f_113e120();
    void* m0;
    void* m8;
    unsigned long m10;
};
void C_113e120::f_113e120() {
    m0 = nullptr;
    m8 = nullptr;
    m10 = 0x3f80000000000000ul;
}
}

namespace at_113e130 {
struct C_113e130 {
    void f_113e130();
    void* m0;
    void* m8;
};
void C_113e130::f_113e130() {
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_113e140 {
struct C_113e140 {
    void f_113e140();
    unsigned char m0;
    char _1[0x7];
    void* m8;
    void* m10;
};
void C_113e140::f_113e140() {
    unsigned x8_2 = m0 & 254;
    *(unsigned*)((char*)this + 2) = 0;
    m8 = nullptr;
    m10 = nullptr;
    m0 = x8_2;
}
}

namespace at_113e160 {
struct C_113e160 {
    void f_113e160();
    unsigned char m0;
    char _1[0x3];
    unsigned m4;
    unsigned m8;
    unsigned mc;
    char _10[0x8];
    void* m18;
};
void C_113e160::f_113e160() {
    m0 = 2;
    m4 = 2817;
    m8 = 1280;
    mc = 720;
    m18 = nullptr;
}
}

namespace at_113e1b0 {
struct C_113e1b0 {
    void f_113e1b0();
    char _0[0x1];
    unsigned char m1;
    char _2[0xa];
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
};
void C_113e1b0::f_113e1b0() {
    m1 = 2;
    *(void**)((char*)this + 2) = (void*)0x1000100000000ul;
    m14 = 1;
    m18 = 1;
    mc = 0;
    m10 = 0;
    m1c = 1;
    m20 = 0;
}
}

namespace at_113e1e0 {
struct C_113e1e0 {
    void f_113e1e0();
    unsigned short m0;
    char _2[0x2];
    unsigned m4;
    unsigned m8;
    char _c[0x4];
    unsigned m10;
    char _14[0xc];
    unsigned long m20;
    char _28[0x8];
    void* m30;
};
void C_113e1e0::f_113e1e0() {
    m0 = 1;
    m4 = 0;
    m8 = 84148994;
    m10 = 65536;
    m20 = 0x100000000ul;
    m30 = nullptr;
}
}

namespace at_113e210 {
struct C_113e210 {
    void f_113e210();
    unsigned char m0;
    char _1[0x1];
    unsigned short m2;
    unsigned m4;
    unsigned m8;
    unsigned mc;
    char _10[0x8];
    void* m18;
};
void C_113e210::f_113e210() {
    m0 = 1;
    m4 = 0;
    m8 = 0;
    m2 = 0;
    mc = 1;
    m18 = nullptr;
}
}

namespace at_113e230 {
struct C_113e230 {
    void f_113e230();
    unsigned char m0;
    char _1[0x1];
    unsigned short m2;
    char _4[0x4];
    unsigned long m8;
    char _10[0x8];
    void* m18;
};
void C_113e230::f_113e230() {
    m0 = 1;
    m2 = 0;
    m8 = 0x100000000ul;
    m18 = nullptr;
}
}

namespace at_113e250 {
struct C_113e250 {
    void f_113e250();
    unsigned short m0;
    char _2[0x2];
    unsigned m4;
};
void C_113e250::f_113e250() {
    m0 = 0;
    m4 = 0;
}
}

namespace at_113e260 {
struct C_113e260 {
    void f_113e260();
    void* m0;
    unsigned long m8;
    unsigned long m10;
    unsigned short m18;
    char _1a[0x2];
    unsigned m1c;
    unsigned m20;
};
void C_113e260::f_113e260() {
    m0 = nullptr;
    m8 = 0x100000000ul;
    m10 = 0x100000001ul;
    m18 = 0;
    m1c = 0;
    m20 = 1;
}
}

namespace at_113e280 {
struct C_113e280 {
    void f_113e280();
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
    unsigned m20;
    unsigned short m24;
    char _26[0x2];
    unsigned long m28;
};
void C_113e280::f_113e280() {
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    m18 = 0x100000001ul;
    m20 = 1;
    m24 = 0;
    m28 = 0x100000000ul;
}
}

namespace at_113e2b0 {
struct C_113e2b0;
struct C_113e2b0_1;
struct C_113e2b0 {
    void sub_113e2c0(unsigned);
    void f_113e2b0(C_113e2b0_1* x1);
};
struct C_113e2b0_1 {
    char _0[0x4];
    unsigned m4;
};
void C_113e2b0::f_113e2b0(C_113e2b0_1* x1) {
    sub_113e2c0(x1->m4);
}
}

namespace at_113e3e0 {
struct C_113e3e0 {
    void f_113e3e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
void C_113e3e0::f_113e3e0() {
    m0 = nullptr;
    m40 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m30 = nullptr;
    m28 = nullptr;
    m20 = nullptr;
    m38 = nullptr;
    m10 = nullptr;
}
}

namespace at_113e410 {
struct C_113e410_10;
struct C_113e410;
struct C_113e410_1;
struct C_113e410_2;
struct C_113e410_3;
struct C_113e410_4;
struct C_113e410_5;
struct C_113e410_6;
struct C_113e410_7;
struct C_113e410_8;
struct C_113e410_9;
struct C_113e410_10 {
};
struct C_113e410 {
    void f_113e410(C_113e410_2* x1, C_113e410_3* x2, C_113e410_4* x3, void* x4);
    unsigned char m0;
    unsigned char m1;
    char _2[0x6];
    void* m8;
    C_113e410_10 m10;
};
struct C_113e410_1 {
    char _0[0x40];
};
struct C_113e410_2 {
    void* m0;
};
struct C_113e410_3 {
    unsigned m0;
};
struct C_113e410_4 {
    void* m0;
};
struct C_113e410_5 {
    void* m0;
};
struct C_113e410_6 {
    void* m0;
};
struct C_113e410_7 {
    void* m0;
};
struct C_113e410_8 {
    void* m0;
};
struct C_113e410_9 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e410_5 slot_1c946f0;
extern __attribute__((visibility("default"))) C_113e410_6 slot_1c946f8;
extern __attribute__((visibility("default"))) C_113e410_7 slot_1c94700;
extern __attribute__((visibility("default"))) C_113e410_8 slot_1c94708;
extern __attribute__((visibility("default"))) C_113e410_9 slot_1c94710;
void C_113e410::f_113e410(C_113e410_2* x1, C_113e410_3* x2, C_113e410_4* x3, void* x4) {
    C_113e410_1 fr0;
    void* x8_3 = slot_1c946f0.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned, unsigned long))x8_3)((unsigned long)&fr0, (unsigned long)x1, (unsigned long)x2, (unsigned)(unsigned long)x3, (unsigned long)x4);
    void* x1_1 = x1->m0;
    void* x8_6 = slot_1c946f8.m0;
    ((void (*)(unsigned long, unsigned long))x8_6)((unsigned long)&fr0, (unsigned long)x1_1);
    void* x1_2 = x3->m0;
    unsigned x3_1 = x2->m0;
    void* x8_9 = slot_1c94700.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned))x8_9)((unsigned long)&fr0, (unsigned long)x1_2, (unsigned long)x4, x3_1);
    m8 = &m10;
    void* x8_12 = slot_1c94708.m0;
    ((void (*)(unsigned long, unsigned long))x8_12)((unsigned long)&m10, (unsigned long)&fr0);
    void* x0_5 = x3->m0;
    void* x8_15 = slot_1c94710.m0;
    unsigned x0_6 = ((unsigned (*)(unsigned long))x8_15)((unsigned long)x0_5);
    unsigned x8_16 = m1;
    m1 = ((x0_6 & 4) == 0 ? x8_16 & 252 : x8_16 | 2) & 254;
    m0 = 1;
}
}

namespace at_113e500 {
struct C_113e500;
struct C_113e500_1;
struct C_113e500 {
    void f_113e500();
    unsigned char m0;
    char _1[0x7];
    void* m8;
};
struct C_113e500_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e500_1 slot_1c94718;
void C_113e500::f_113e500() {
    void* x0_1 = m8;
    ((void (*)(unsigned long))slot_1c94718.m0)((unsigned long)x0_1);
    m8 = nullptr;
    m0 = 0;
}
}

namespace at_113e540 {
struct C_113e540;
struct C_113e540_1;
struct C_113e540_2;
struct C_113e540 {
    void f_113e540();
    char _0[0x8];
    void* m8;
};
struct C_113e540_1 {
    void* m0;
};
struct C_113e540_2 {
    C_113e540_1* m0;
};
extern C_113e540_2 data_1c94720;
void C_113e540::f_113e540() {
    C_113e540_1* x8_2 = data_1c94720.m0;
    void* x0_1 = m8;
    ((void (*)(unsigned long))x8_2->m0)((unsigned long)x0_1);
}
}

namespace at_113e570 {
struct C_113e570;
struct C_113e570_1;
struct C_113e570 {
    void f_113e570(void* x1, void* x2);
    char _0[0x1];
    unsigned char m1;
    char _2[0x6];
    void* m8;
};
struct C_113e570_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e570_1 slot_1c94728;
void C_113e570::f_113e570(void* x1, void* x2) {
    if (!(m1 >> 1 & 1)) {
        return;
    }
    void* x0_1 = m8;
    ((void (*)(unsigned long, unsigned long, unsigned long))slot_1c94728.m0)((unsigned long)x0_1, (unsigned long)x1, (unsigned long)x2);
}
}

namespace at_113e590 {
struct C_113e590;
struct C_113e590_1;
struct C_113e590 {
    void f_113e590(void* x1, void* x2);
    char _0[0x1];
    unsigned char m1;
    char _2[0x6];
    void* m8;
};
struct C_113e590_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e590_1 slot_1c94730;
void C_113e590::f_113e590(void* x1, void* x2) {
    if (!(m1 >> 1 & 1)) {
        return;
    }
    void* x0_1 = m8;
    ((void (*)(unsigned long, unsigned long, unsigned long))slot_1c94730.m0)((unsigned long)x0_1, (unsigned long)x1, (unsigned long)x2);
}
}

namespace at_113e5b0 {
struct C_113e5b0;
struct C_113e5b0_1;
struct C_113e5b0_2;
struct C_113e5b0 {
    void f_113e5b0(C_113e5b0_1* x1);
    char _0[0x8];
    void* m8;
};
struct C_113e5b0_1 {
    void* m0;
    void* m8;
};
struct C_113e5b0_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e5b0_2 slot_1c94738;
void C_113e5b0::f_113e5b0(C_113e5b0_1* x1) {
    x1->m0 = (void*)((unsigned long (*)(unsigned long, unsigned long))slot_1c94738.m0)((unsigned long)m8, (unsigned long)x1);
    x1->m8 = nullptr;
}
}

namespace at_113e600 {
void sub_1148610(unsigned long);
void f_113e600(unsigned long x0, unsigned long x1) {
    sub_1148610(x1 - x0);
}
}

namespace at_113e690 {
struct C_113e690 {
    void f_113e690();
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
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
};
void C_113e690::f_113e690() {
    m0 = nullptr;
    me0 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    md0 = nullptr;
    m28 = nullptr;
    mc0 = nullptr;
    m38 = nullptr;
    mb0 = nullptr;
    m48 = nullptr;
    ma0 = nullptr;
    m58 = nullptr;
    m90 = nullptr;
    m68 = nullptr;
    m80 = nullptr;
    m78 = nullptr;
    m70 = nullptr;
    m88 = nullptr;
    m60 = nullptr;
    m98 = nullptr;
    m50 = nullptr;
    ma8 = nullptr;
    m40 = nullptr;
    mb8 = nullptr;
    m30 = nullptr;
    mc8 = nullptr;
    m20 = nullptr;
    md8 = nullptr;
    m10 = nullptr;
}
}

namespace at_113e6e0 {
struct C_113e6e0_5;
struct C_113e6e0;
struct C_113e6e0_1;
struct C_113e6e0_2;
struct C_113e6e0_3;
struct C_113e6e0_4;
struct C_113e6e0_5 {
};
struct C_113e6e0 {
    void f_113e6e0(C_113e6e0_1* x1);
    unsigned char m0;
    unsigned char m1;
    char _2[0x6];
    C_113e6e0_1* m8;
    char _10[0x8];
    C_113e6e0_5 m18;
    char _19[0x9f];
    void* mb8;
    void* mc0;
    char _c8[0x8];
    void* md0;
    void* md8;
};
struct C_113e6e0_1 {
    void* m0;
    char _8[0x3004];
    unsigned m300c;
};
struct C_113e6e0_2 {
    void* m0;
};
struct C_113e6e0_3 {
    void* m0;
};
struct C_113e6e0_4 {
    void* m0;
};
void sub_113e790();
extern __attribute__((visibility("default"))) C_113e6e0_2 slot_1c94740;
extern __attribute__((visibility("default"))) C_113e6e0_3 slot_1c94748;
extern __attribute__((visibility("default"))) C_113e6e0_4 slot_1c94750;
void C_113e6e0::f_113e6e0(C_113e6e0_1* x1) {
    m8 = x1;
    void* x1_1 = x1->m0;
    mb8 = &m18;
    void* x8_3 = slot_1c94740.m0;
    ((void (*)(unsigned long, unsigned long))x8_3)((unsigned long)&m18, (unsigned long)x1_1);
    md0 = nullptr;
    md8 = nullptr;
    void* x0_2 = mb8;
    void* x8_6 = slot_1c94748.m0;
    ((void (*)(unsigned long, unsigned long))x8_6)((unsigned long)x0_2, (unsigned long)(void*)sub_113e790);
    void* x0_3 = mb8;
    void* x8_9 = slot_1c94750.m0;
    ((void (*)(unsigned long, unsigned long))x8_9)((unsigned long)x0_3, (unsigned long)this);
    mc0 = nullptr;
    unsigned x8_10 = x1->m300c;
    unsigned x9_1 = m1;
    m1 = ((x8_10 & 8) == 0 ? x9_1 & 252 : x9_1 | 2) & 254;
    m0 = 1;
}
}

namespace at_113e7f0 {
struct C_113e7f0;
struct C_113e7f0_1;
struct C_113e7f0_2;
struct C_113e7f0_3;
struct C_113e7f0 {
    void f_113e7f0();
    unsigned char m0;
    char _1[0x7];
    C_113e7f0_3* m8;
    char _10[0xa8];
    void* mb8;
    void* mc0;
};
struct C_113e7f0_1 {
    void* m0;
};
struct C_113e7f0_2 {
    void* m0;
};
struct C_113e7f0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e7f0_1 slot_1c94758;
extern __attribute__((visibility("default"))) C_113e7f0_2 slot_1c94760;
void C_113e7f0::f_113e7f0() {
    void* x1_1 = mc0;
    if (x1_1) {
        void* x0_1 = m8->m0;
        ((void (*)(unsigned long, unsigned long))slot_1c94758.m0)((unsigned long)x0_1, (unsigned long)x1_1);
        mc0 = nullptr;
    }
    void* x0_2 = mb8;
    ((void (*)(unsigned long))slot_1c94760.m0)((unsigned long)x0_2);
    m0 = 0;
}
}

namespace at_113e850 {
struct C_113e850;
struct C_113e850_1;
struct C_113e850_2;
struct C_113e850 {
    void f_113e850(C_113e850_1* x1, void* x2, void* x3);
    char _0[0xb8];
    void* mb8;
};
struct C_113e850_1 {
    void* m0;
};
struct C_113e850_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e850_2 slot_1c94768;
void C_113e850::f_113e850(C_113e850_1* x1, void* x2, void* x3) {
    void* x0_1 = mb8;
    void* x1_1 = x1->m0;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long))slot_1c94768.m0)((unsigned long)x0_1, (unsigned long)x1_1, (unsigned long)x2, (unsigned long)x3);
}
}

namespace at_113e870 {
struct C_113e870;
struct C_113e870_1;
struct C_113e870 {
    void* f_113e870(void* x1, void* x2);
    char _0[0xb8];
    void* mb8;
};
struct C_113e870_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e870_1 slot_1c94770;
void* C_113e870::f_113e870(void* x1, void* x2) {
    void* x0_1 = mb8;
    return (void*)((unsigned long (*)(unsigned long, unsigned long, unsigned long))slot_1c94770.m0)((unsigned long)x0_1, (unsigned long)x1, (unsigned long)x2);
}
}

namespace at_113e8a0 {
struct C_113e8a0;
struct C_113e8a0_1;
struct C_113e8a0_2;
struct C_113e8a0_3;
struct C_113e8a0 {
    void* f_113e8a0();
    unsigned char m0;
    char _1[0x7];
    C_113e8a0_3* m8;
    char _10[0xa8];
    void* mb8;
    void* mc0;
};
struct C_113e8a0_1 {
    void* m0;
};
struct C_113e8a0_2 {
    void* m0;
};
struct C_113e8a0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e8a0_1 slot_1c94758;
extern __attribute__((visibility("default"))) C_113e8a0_2 slot_1c94778;
void* C_113e8a0::f_113e8a0() {
    void* x1_1 = mc0;
    if (x1_1) {
        void* x0_1 = m8->m0;
        ((void (*)(unsigned long, unsigned long))slot_1c94758.m0)((unsigned long)x0_1, (unsigned long)x1_1);
        mc0 = nullptr;
    }
    void* x0_2 = mb8;
    void* x0_3 = (void*)((unsigned long (*)(unsigned long))slot_1c94778.m0)((unsigned long)x0_2);
    m0 = 2;
    return x0_3;
}
}

namespace at_113e900 {
struct C_113e900;
struct C_113e900_1;
struct C_113e900 {
    void f_113e900();
    unsigned char m0;
    char _1[0xb7];
    void* mb8;
    void* mc0;
};
struct C_113e900_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113e900_1 slot_1c94780;
void C_113e900::f_113e900() {
    void* x0_1 = mb8;
    mc0 = (void*)((unsigned long (*)(unsigned long))slot_1c94780.m0)((unsigned long)x0_1);
    m0 = 1;
}
}

namespace at_113e940 {
struct C_113e940;
struct C_113e940_1;
struct C_113e940_2;
struct C_113e940 {
    void f_113e940(void* x1, void* x2, void* x3);
    char _0[0xb8];
    void* mb8;
};
struct C_113e940_1 {
    void* m0;
};
struct C_113e940_2 {
    C_113e940_1* m0;
};
extern C_113e940_2 data_1c94788;
void C_113e940::f_113e940(void* x1, void* x2, void* x3) {
    C_113e940_1* x8_2 = data_1c94788.m0;
    void* x0_1 = mb8;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long))x8_2->m0)((unsigned long)x0_1, (unsigned long)x1, (unsigned long)x2, (unsigned long)x3);
}
}

namespace at_113e960 {
struct C_113e960;
struct C_113e960_1;
struct C_113e960 {
    void f_113e960(unsigned p1, unsigned p2, unsigned p3);
    char _0[0xb8];
    void* mb8;
};
struct C_113e960_1 {
    void* m0;
};
unsigned sub_11440d0(unsigned);
extern __attribute__((visibility("default"))) C_113e960_1 slot_1c94790;
void C_113e960::f_113e960(unsigned p1, unsigned p2, unsigned p3) {
    void* x21_1 = mb8;
    unsigned x1_1 = sub_11440d0(p1);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned))slot_1c94790.m0)((unsigned long)x21_1, x1_1, p3, p2);
}
}

namespace at_113e9b0 {
struct C_113e9b0;
struct C_113e9b0_1;
struct C_113e9b0 {
    void f_113e9b0(unsigned p1, unsigned p2, unsigned p3, unsigned p4, unsigned p5);
    char _0[0xb8];
    void* mb8;
};
struct C_113e9b0_1 {
    void* m0;
};
unsigned sub_11440d0(unsigned);
extern __attribute__((visibility("default"))) C_113e9b0_1 slot_1c94798;
void C_113e9b0::f_113e9b0(unsigned p1, unsigned p2, unsigned p3, unsigned p4, unsigned p5) {
    void* x23_1 = mb8;
    unsigned x1_1 = sub_11440d0(p1);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned, unsigned, unsigned))slot_1c94798.m0)((unsigned long)x23_1, x1_1, p3, p2, p5, p4);
}
}

namespace at_113ea20 {
struct C_113ea20;
struct C_113ea20_1;
struct C_113ea20_2;
struct C_113ea20_3;
struct C_113ea20 {
    void f_113ea20(unsigned p1, unsigned p2, C_113ea20_1* x3, unsigned p4, unsigned p5);
    char _0[0xb8];
    void* mb8;
};
struct C_113ea20_1 {
    C_113ea20_3* m0;
    void* m8;
};
struct C_113ea20_2 {
    void* m0;
};
struct C_113ea20_3 {
    void* sub_1144150(void*);
};
unsigned sub_11440d0(unsigned);
unsigned sub_1144130(unsigned);
extern __attribute__((visibility("default"))) C_113ea20_2 slot_1c947a0;
void C_113ea20::f_113ea20(unsigned p1, unsigned p2, C_113ea20_1* x3, unsigned p4, unsigned p5) {
    void* x23_1 = mb8;
    unsigned x24_1 = sub_11440d0(p1);
    unsigned x2_1 = sub_1144130(p2);
    void* x4_1 = x3->m0->sub_1144150(x3->m8);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned, unsigned long, unsigned))slot_1c947a0.m0)((unsigned long)x23_1, x24_1, x2_1, p4, (unsigned long)x4_1, p5);
}
}

namespace at_113eaa0 {
struct C_113eaa0;
struct C_113eaa0_1;
struct C_113eaa0_2;
struct C_113eaa0_3;
struct C_113eaa0 {
    void f_113eaa0(unsigned p1, unsigned p2, C_113eaa0_1* x3, unsigned p4, unsigned p5, unsigned p6, unsigned p7);
    char _0[0xb8];
    void* mb8;
};
struct C_113eaa0_1 {
    C_113eaa0_3* m0;
    void* m8;
};
struct C_113eaa0_2 {
    void* m0;
};
struct C_113eaa0_3 {
    void* sub_1144150(void*);
};
unsigned sub_11440d0(unsigned);
unsigned sub_1144130(unsigned);
extern __attribute__((visibility("default"))) C_113eaa0_2 slot_1c947a8;
void C_113eaa0::f_113eaa0(unsigned p1, unsigned p2, C_113eaa0_1* x3, unsigned p4, unsigned p5, unsigned p6, unsigned p7) {
    void* x25_1 = mb8;
    unsigned x26_1 = sub_11440d0(p1);
    unsigned x2_1 = sub_1144130(p2);
    void* x4_1 = x3->m0->sub_1144150(x3->m8);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned, unsigned long, unsigned, unsigned, unsigned))slot_1c947a8.m0)((unsigned long)x25_1, x26_1, x2_1, p4, (unsigned long)x4_1, p5, p7, p6);
}
}

namespace at_113ecf0 {
struct C_113ecf0;
struct C_113ecf0_1;
struct C_113ecf0_2;
struct C_113ecf0_3;
struct C_113ecf0_4;
struct C_113ecf0_5;
struct C_113ecf0_6;
struct C_113ecf0 {
    void f_113ecf0(C_113ecf0_1* x1);
    char _0[0xb8];
    void* mb8;
};
struct C_113ecf0_1 {
    char _0[0x8];
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    char _18[0x2];
    unsigned char m1a;
};
struct C_113ecf0_2 {
    void* m0;
};
struct C_113ecf0_3 {
    void* m0;
};
struct C_113ecf0_4 {
    void* m0;
};
struct C_113ecf0_5 {
    void* m0;
};
struct C_113ecf0_6 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113ecf0_2 slot_1c94808;
extern __attribute__((visibility("default"))) C_113ecf0_3 slot_1c94810;
extern __attribute__((visibility("default"))) C_113ecf0_4 slot_1c94818;
extern __attribute__((visibility("default"))) C_113ecf0_5 slot_1c94820;
extern __attribute__((visibility("default"))) C_113ecf0_6 slot_1c94828;
void C_113ecf0::f_113ecf0(C_113ecf0_1* x1) {
    void* x0_1 = mb8;
    void* x8_3 = slot_1c94808.m0;
    ((void (*)(unsigned long, unsigned))x8_3)((unsigned long)x0_1, (unsigned)(unsigned long)x1);
    void* x0_2 = mb8;
    unsigned x2_1 = x1->m8;
    void* x8_6 = slot_1c94810.m0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_6)((unsigned long)x0_2, 3, x2_1);
    void* x0_3 = mb8;
    unsigned x2_2 = x1->mc;
    void* x8_9 = slot_1c94818.m0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_9)((unsigned long)x0_3, 3, x2_2);
    void* x0_4 = mb8;
    unsigned x2_3 = x1->m10;
    void* x8_10 = slot_1c94820.m0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_10)((unsigned long)x0_4, 2, x2_3);
    void* x0_5 = mb8;
    unsigned x2_4 = x1->m14;
    void* x8_11 = slot_1c94820.m0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_11)((unsigned long)x0_5, 1, x2_4);
    if (x1->m1a >> 3 & 1) {
        return;
    }
    void* x0_6 = mb8;
    ((void (*)(unsigned long, unsigned, float, float))slot_1c94828.m0)((unsigned long)x0_6, 0, 0.0f, 1.0f);
}
}

namespace at_113edd0 {
struct C_113edd0;
struct C_113edd0_1;
struct C_113edd0_2;
struct C_113edd0_3;
struct C_113edd0 {
    void f_113edd0(C_113edd0_1* x1);
    char _0[0xb8];
    void* mb8;
};
struct C_113edd0_1 {
    char _0[0x4];
    unsigned m4;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_113edd0_2 {
    void* m0;
};
struct C_113edd0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113edd0_2 slot_1c94830;
extern __attribute__((visibility("default"))) C_113edd0_3 slot_1c94838;
void C_113edd0::f_113edd0(C_113edd0_1* x1) {
    void* x0_1 = mb8;
    unsigned long x1_1 = x1->m8;
    void* x2_1 = x1->m18;
    void* x8_3 = slot_1c94830.m0;
    ((void (*)(unsigned long, unsigned, unsigned long))x8_3)((unsigned long)x0_1, (unsigned)x1_1, (unsigned long)x2_1);
    void* x0_2 = mb8;
    unsigned x1_2 = x1->m4;
    void* x2_2 = x1->m10;
    ((void (*)(unsigned long, unsigned, unsigned long))slot_1c94838.m0)((unsigned long)x0_2, x1_2, (unsigned long)x2_2);
}
}

namespace at_113ee30 {
struct C_113ee30;
struct C_113ee30_1;
struct C_113ee30_2;
struct C_113ee30 {
    void f_113ee30(C_113ee30_1* x1, unsigned p2);
    char _0[0xb8];
    void* mb8;
};
struct C_113ee30_1 {
    char _0[0x1];
    unsigned char m1;
    char _2[0x2];
    unsigned m4;
    void* m8;
};
struct C_113ee30_2 {
    void* m0;
};
unsigned sub_11440f0(unsigned);
extern __attribute__((visibility("default"))) C_113ee30_2 slot_1c94840;
void C_113ee30::f_113ee30(C_113ee30_1* x1, unsigned p2) {
    void* x0_3;
    void* x20_1;
    unsigned x2_1;
    if (!x1) {
        goto L113ee58;
    }
n1:;
    x20_1 = x1->m8;
    if (x1->m1 >> 0 & 1) {
        goto L113ee5c;
    }
n2:;
    x2_1 = x1->m4;
    goto L113ee68;
L113ee58:;
    x20_1 = nullptr;
L113ee5c:;
    x2_1 = sub_11440f0(p2);
L113ee68:;
    x0_3 = mb8;
    ((void (*)(unsigned long, unsigned long, unsigned))slot_1c94840.m0)((unsigned long)x0_3, (unsigned long)x20_1, x2_1);
}
}

namespace at_113ef40 {
struct C_113ef40;
struct C_113ef40_1;
struct C_113ef40_2;
struct C_113ef40_3;
struct C_113ef40 {
    void f_113ef40(unsigned p1, C_113ef40_1* x2, void* x3, void* x4);
    char _0[0xb8];
    void* mb8;
};
struct C_113ef40_1 {
    C_113ef40_3* m0;
    void* m8;
};
struct C_113ef40_2 {
    void* m0;
};
struct C_113ef40_3 {
    void* sub_1144150(void*);
};
extern __attribute__((visibility("default"))) C_113ef40_2 slot_1c94850;
void C_113ef40::f_113ef40(unsigned p1, C_113ef40_1* x2, void* x3, void* x4) {
    void* x21_1 = mb8;
    void* x2_1 = x2->m0->sub_1144150(x2->m8);
    ((void (*)(unsigned long, unsigned, unsigned long, unsigned long))slot_1c94850.m0)((unsigned long)x21_1, p1, (unsigned long)x2_1, (unsigned long)x4);
}
}

namespace at_113f7a0 {
struct C_113f7a0;
struct C_113f7a0_1;
struct C_113f7a0 {
    void sub_113f7d0(void*, void*, void*);
    void f_113f7a0(void* x1, void* x2, float s0, float s1, float s2, float s3);
};
struct C_113f7a0_1 {
    float m0;
    float m4;
    float m8;
    float mc;
};
void C_113f7a0::f_113f7a0(void* x1, void* x2, float s0, float s1, float s2, float s3) {
    C_113f7a0_1 fr0;
    fr0.m0 = s0;
    fr0.m4 = s1;
    fr0.m8 = s2;
    fr0.mc = s3;
    sub_113f7d0(x1, &fr0, x2);
}
}

namespace at_113fb00 {
struct C_113fb00;
struct C_113fb00_1;
struct C_113fb00_2;
struct C_113fb00_3;
struct C_113fb00 {
    void f_113fb00(C_113fb00_1* x1, void* x2, void* x3, C_113fb00_2* x4);
    char _0[0xb8];
    void* mb8;
};
struct C_113fb00_1 {
    char _0[0x8];
    void* m8;
};
struct C_113fb00_2 {
    char _0[0x8];
    void* m8;
};
struct C_113fb00_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113fb00_3 slot_1c94908;
void C_113fb00::f_113fb00(C_113fb00_1* x1, void* x2, void* x3, C_113fb00_2* x4) {
    void* x8_1 = x4->m8;
    void* x0_1 = mb8;
    void* x2_1 = x1->m8;
    ((void (*)(unsigned long, unsigned long, unsigned long))slot_1c94908.m0)((unsigned long)x0_1, (unsigned long)x8_1, (unsigned long)x2_1);
}
}

namespace at_113fb20 {
struct C_113fb20;
struct C_113fb20_1;
struct C_113fb20 {
    void f_113fb20(unsigned p1);
    char _0[0xb8];
    void* mb8;
};
struct C_113fb20_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113fb20_1 slot_1c94910;
void C_113fb20::f_113fb20(unsigned p1) {
    if ((p1 & 18880) == 0) {
        return;
    }
    void* x0_1 = mb8;
    ((void (*)(unsigned long, unsigned))slot_1c94910.m0)((unsigned long)x0_1, 1);
}
}

namespace at_113fba0 {
struct C_113fba0;
struct C_113fba0_1;
struct C_113fba0_2;
struct C_113fba0_3;
struct C_113fba0 {
    void f_113fba0(C_113fba0_2* x1);
    char _0[0xb8];
    void* mb8;
};
struct C_113fba0_1 {
    void* m0;
};
struct C_113fba0_2 {
    char _0[0xc0];
    void* mc0;
};
struct C_113fba0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113fba0_3 slot_1c94918;
void C_113fba0::f_113fba0(C_113fba0_2* x1) {
    C_113fba0_1 fr8;
    void* x8_1 = x1->mc0;
    fr8.m0 = x8_1;
    void* x0_1 = mb8;
    ((void (*)(unsigned long, unsigned, unsigned long))slot_1c94918.m0)((unsigned long)x0_1, 1, (unsigned long)&fr8);
}
}

namespace at_113fbe0 {
struct C_113fbe0;
struct C_113fbe0_1;
struct C_113fbe0_2;
struct C_113fbe0_3;
struct C_113fbe0 {
    void f_113fbe0(C_113fbe0_1* x1);
    char _0[0xb8];
    void* mb8;
};
struct C_113fbe0_1 {
    char _0[0x1];
    unsigned char m1;
    char _2[0xe];
    void* m10;
};
struct C_113fbe0_2 {
    void* m0;
};
struct C_113fbe0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_113fbe0_2 slot_1c94920;
extern __attribute__((visibility("default"))) C_113fbe0_3 slot_1c94928;
void C_113fbe0::f_113fbe0(C_113fbe0_1* x1) {
    unsigned x8_1 = x1->m1;
    if (x8_1 != 2) {
        if (x8_1 == 1) {
            void* x0_1 = mb8;
            void* x1_1 = x1->m10;
            ((void (*)(unsigned long, unsigned long))slot_1c94920.m0)((unsigned long)x0_1, (unsigned long)x1_1);
            return;
        }
        return;
    }
    void* x0_2 = mb8;
    void* x1_2 = x1->m10;
    ((void (*)(unsigned long, unsigned long))slot_1c94928.m0)((unsigned long)x0_2, (unsigned long)x1_2);
}
}

namespace at_113fc30 {
struct C_113fc30;
struct C_113fc30_1;
struct C_113fc30_2;
struct C_113fc30_3;
struct C_113fc30 {
    void f_113fc30(C_113fc30_1* x1);
    char _0[0xb8];
    void* mb8;
};
struct C_113fc30_1 {
    C_113fc30_3* m0;
    void* m8;
};
struct C_113fc30_2 {
    void* m0;
};
struct C_113fc30_3 {
    void* sub_1144150(void*);
};
extern __attribute__((visibility("default"))) C_113fc30_2 slot_1c94930;
void C_113fc30::f_113fc30(C_113fc30_1* x1) {
    void* x19_1 = mb8;
    void* x2_1 = x1->m0->sub_1144150(x1->m8);
    ((void (*)(unsigned long, unsigned, unsigned long))slot_1c94930.m0)((unsigned long)x19_1, 0, (unsigned long)x2_1);
}
}

namespace at_113fdc0 {
struct C_113fdc0;
struct C_113fdc0_1;
struct C_113fdc0_2;
struct C_113fdc0_3;
struct C_113fdc0_4;
struct C_113fdc0_5;
struct C_113fdc0 {
    void f_113fdc0(unsigned p1, unsigned p2, C_113fdc0_1* x3, C_113fdc0_2* x4);
    char _0[0x8];
    C_113fdc0_5* m8;
    char _10[0xa8];
    void* mb8;
};
struct C_113fdc0_1 {
    unsigned m0;
};
struct C_113fdc0_2 {
    unsigned m0;
};
struct C_113fdc0_3 {
    void* m0;
};
struct C_113fdc0_4 {
    void* m0;
};
struct C_113fdc0_5 {
    void* m0;
};
unsigned sub_11440e0(unsigned);
extern __attribute__((visibility("default"))) C_113fdc0_3 slot_1c94938;
extern __attribute__((visibility("default"))) C_113fdc0_4 slot_1c94940;
void C_113fdc0::f_113fdc0(unsigned p1, unsigned p2, C_113fdc0_1* x3, C_113fdc0_2* x4) {
    void* x0_1 = m8->m0;
    unsigned x1_1 = x3->m0;
    unsigned x2_1 = x4->m0;
    void* x8_4 = slot_1c94938.m0;
    void* x0_2 = (void*)((unsigned long (*)(unsigned long, unsigned, unsigned, unsigned long, unsigned long))x8_4)((unsigned long)x0_1, x1_1, x2_1, (unsigned long)x3, (unsigned long)x4);
    void* x20_2 = mb8;
    unsigned x1_2 = sub_11440e0(p2);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned long))slot_1c94940.m0)((unsigned long)x20_2, x1_2, p1, (unsigned long)x0_2);
}
}

namespace at_113fe40 {
struct C_113fe40;
struct C_113fe40_1;
struct C_113fe40_2;
struct C_113fe40_3;
struct C_113fe40 {
    void f_113fe40(unsigned p1, unsigned p2, C_113fe40_1* x3, void* x4);
    char _0[0xb8];
    void* mb8;
};
struct C_113fe40_1 {
    C_113fe40_3* m0;
    void* m8;
};
struct C_113fe40_2 {
    void* m0;
};
struct C_113fe40_3 {
    void* sub_1144150(void*);
};
unsigned sub_11440e0(unsigned);
extern __attribute__((visibility("default"))) C_113fe40_2 slot_1c94948;
void C_113fe40::f_113fe40(unsigned p1, unsigned p2, C_113fe40_1* x3, void* x4) {
    void* x22_1 = mb8;
    unsigned x23_1 = sub_11440e0(p2);
    void* x3_1 = x3->m0->sub_1144150(x3->m8);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned long, unsigned long))slot_1c94948.m0)((unsigned long)x22_1, x23_1, p1, (unsigned long)x3_1, (unsigned long)x4);
}
}

namespace at_113feb0 {
struct C_113feb0;
struct C_113feb0_1;
struct C_113feb0_2;
struct C_113feb0_3;
struct C_113feb0 {
    void f_113feb0(unsigned p1, unsigned p2, C_113feb0_1* x3, void* x4);
    char _0[0xb8];
    void* mb8;
};
struct C_113feb0_1 {
    C_113feb0_3* m0;
    void* m8;
};
struct C_113feb0_2 {
    void* m0;
};
struct C_113feb0_3 {
    void* sub_1144150(void*);
};
unsigned sub_11440e0(unsigned);
extern __attribute__((visibility("default"))) C_113feb0_2 slot_1c94950;
void C_113feb0::f_113feb0(unsigned p1, unsigned p2, C_113feb0_1* x3, void* x4) {
    void* x22_1 = mb8;
    unsigned x23_1 = sub_11440e0(p2);
    void* x3_1 = x3->m0->sub_1144150(x3->m8);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned long, unsigned long))slot_1c94950.m0)((unsigned long)x22_1, x23_1, p1, (unsigned long)x3_1, (unsigned long)x4);
}
}

namespace at_113ff20 {
extern char data_1b4f32a;
void f_113ff20() {
    nn::util::ReferSymbol((void const*)&data_1b4f32a);
}
}

}
// family 0x1132970 _ZN3per10at_11329709C_11329709f_1132970Ejj
// family 0x113c0d0 _ZN3per10at_113c0d09C_113c0d09f_113c0d0Em
// family 0x113c0f0 _ZN3per10at_113c0f09C_113c0f09f_113c0f0Emj
// family 0x113cab0 _ZN3per10at_113cab09C_113cab09f_113cab0EPv
// family 0x113cb40 _ZN3per10at_113cb409C_113cb409f_113cb40Ev
// family 0x113cbe0 _ZN3per10at_113cbe09C_113cbe09f_113cbe0Ev
// family 0x113ced0 _ZN3per10at_113ced09C_113ced09f_113ced0EPNS0_11C_113ced0_3E
// family 0x113cf40 _ZN3per10at_113cf409C_113cf409f_113cf40EPNS0_11C_113cf40_3E
// family 0x113d290 _ZN3per10at_113d2909C_113d2909f_113d290EPNS0_11C_113d290_3EPvS4_m
// family 0x113d9c0 _ZN3per10at_113d9c09C_113d9c09f_113d9c0EjPv
// family 0x113deb0 _ZN3per10at_113deb09C_113deb09f_113deb0Ev
// family 0x113dec0 _ZN3per10at_113dec09C_113dec09f_113dec0Ev
// family 0x113dee0 _ZN3per10at_113dee09C_113dee09f_113dee0Ev
// family 0x113df10 _ZN3per10at_113df109f_113df10EPN2nn4util16BinaryFileHeaderE
// family 0x113e030 _ZN3per10at_113e0309C_113e0309f_113e030Ev
// family 0x113e090 _ZN3per10at_113e0909C_113e0909f_113e090Ev
// family 0x113e0a0 _ZN3per10at_113e0a09C_113e0a09f_113e0a0Ev
// family 0x113e0e0 _ZN3per10at_113e0e09C_113e0e09f_113e0e0Ev
// family 0x113e110 _ZN3per10at_113e1109C_113e1109f_113e110Ev
// family 0x113e120 _ZN3per10at_113e1209C_113e1209f_113e120Ev
// family 0x113e130 _ZN3per10at_113e1309C_113e1309f_113e130Ev
// family 0x113e140 _ZN3per10at_113e1409C_113e1409f_113e140Ev
// family 0x113e160 _ZN3per10at_113e1609C_113e1609f_113e160Ev
// family 0x113e1b0 _ZN3per10at_113e1b09C_113e1b09f_113e1b0Ev
// family 0x113e1e0 _ZN3per10at_113e1e09C_113e1e09f_113e1e0Ev
// family 0x113e210 _ZN3per10at_113e2109C_113e2109f_113e210Ev
// family 0x113e230 _ZN3per10at_113e2309C_113e2309f_113e230Ev
// family 0x113e250 _ZN3per10at_113e2509C_113e2509f_113e250Ev
// family 0x113e260 _ZN3per10at_113e2609C_113e2609f_113e260Ev
// family 0x113e280 _ZN3per10at_113e2809C_113e2809f_113e280Ev
// family 0x113e2b0 _ZN3per10at_113e2b09C_113e2b09f_113e2b0EPNS0_11C_113e2b0_1E
// family 0x113e3e0 _ZN3per10at_113e3e09C_113e3e09f_113e3e0Ev
// family 0x113e410 _ZN3per10at_113e4109C_113e4109f_113e410EPNS0_11C_113e410_2EPNS0_11C_113e410_3EPNS0_11C_113e410_4EPv
// family 0x113e500 _ZN3per10at_113e5009C_113e5009f_113e500Ev
// family 0x113e540 _ZN3per10at_113e5409C_113e5409f_113e540Ev
// family 0x113e570 _ZN3per10at_113e5709C_113e5709f_113e570EPvS2_
// family 0x113e590 _ZN3per10at_113e5909C_113e5909f_113e590EPvS2_
// family 0x113e5b0 _ZN3per10at_113e5b09C_113e5b09f_113e5b0EPNS0_11C_113e5b0_1E
// family 0x113e600 _ZN3per10at_113e6009f_113e600Emm
// family 0x113e690 _ZN3per10at_113e6909C_113e6909f_113e690Ev
// family 0x113e6e0 _ZN3per10at_113e6e09C_113e6e09f_113e6e0EPNS0_11C_113e6e0_1E
// family 0x113e7f0 _ZN3per10at_113e7f09C_113e7f09f_113e7f0Ev
// family 0x113e850 _ZN3per10at_113e8509C_113e8509f_113e850EPNS0_11C_113e850_1EPvS4_
// family 0x113e870 _ZN3per10at_113e8709C_113e8709f_113e870EPvS2_
// family 0x113e8a0 _ZN3per10at_113e8a09C_113e8a09f_113e8a0Ev
// family 0x113e900 _ZN3per10at_113e9009C_113e9009f_113e900Ev
// family 0x113e940 _ZN3per10at_113e9409C_113e9409f_113e940EPvS2_S2_
// family 0x113e960 _ZN3per10at_113e9609C_113e9609f_113e960Ejjj
// family 0x113e9b0 _ZN3per10at_113e9b09C_113e9b09f_113e9b0Ejjjjj
// family 0x113ea20 _ZN3per10at_113ea209C_113ea209f_113ea20EjjPNS0_11C_113ea20_1Ejj
// family 0x113eaa0 _ZN3per10at_113eaa09C_113eaa09f_113eaa0EjjPNS0_11C_113eaa0_1Ejjjj
// family 0x113ecf0 _ZN3per10at_113ecf09C_113ecf09f_113ecf0EPNS0_11C_113ecf0_1E
// family 0x113edd0 _ZN3per10at_113edd09C_113edd09f_113edd0EPNS0_11C_113edd0_1E
// family 0x113ee30 _ZN3per10at_113ee309C_113ee309f_113ee30EPNS0_11C_113ee30_1Ej
// family 0x113ef40 _ZN3per10at_113ef409C_113ef409f_113ef40EjPNS0_11C_113ef40_1EPvS4_
// family 0x113f7a0 _ZN3per10at_113f7a09C_113f7a09f_113f7a0EPvS2_ffff
// family 0x113fb00 _ZN3per10at_113fb009C_113fb009f_113fb00EPNS0_11C_113fb00_1EPvS4_PNS0_11C_113fb00_2E
// family 0x113fb20 _ZN3per10at_113fb209C_113fb209f_113fb20Ej
// family 0x113fba0 _ZN3per10at_113fba09C_113fba09f_113fba0EPNS0_11C_113fba0_2E
// family 0x113fbe0 _ZN3per10at_113fbe09C_113fbe09f_113fbe0EPNS0_11C_113fbe0_1E
// family 0x113fc30 _ZN3per10at_113fc309C_113fc309f_113fc30EPNS0_11C_113fc30_1E
// family 0x113fdc0 _ZN3per10at_113fdc09C_113fdc09f_113fdc0EjjPNS0_11C_113fdc0_1EPNS0_11C_113fdc0_2E
// family 0x113fe40 _ZN3per10at_113fe409C_113fe409f_113fe40EjjPNS0_11C_113fe40_1EPv
// family 0x113feb0 _ZN3per10at_113feb09C_113feb09f_113feb0EjjPNS0_11C_113feb0_1EPv
// family 0x113ff20 _ZN3per10at_113ff209f_113ff20Ev
