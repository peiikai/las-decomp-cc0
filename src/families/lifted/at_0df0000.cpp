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
namespace nn { namespace account { struct Uid; }}
namespace nn { namespace fs {
IMPORT unsigned IsSaveDataExisting(nn::account::Uid const&) noexcept;
IMPORT void EnsureSaveData(nn::account::Uid const&) noexcept;
}}
namespace nn { namespace prepo {
struct IMPORT PlayReport { void Add(char const*, long) noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_df01e0 {
struct C_df01e0;
struct C_df01e0_1;
struct C_df01e0 {
    void f_df01e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_df01e0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_df01e0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c1f5f8;
void C_df01e0::f_df01e0() {
    m0 = &data_1c1f5f8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_df0360 {
struct C_df0360;
struct C_df0360_1;
struct C_df0360_2;
struct C_df0360 {
    void f_df0360();
    char _0[0x8];
    C_df0360_1* m8;
};
struct C_df0360_1 {
    char _0[0x8];
    unsigned char m8;
    unsigned char m9;
    char _a[0x16];
    C_df0360_2* m20;
};
struct C_df0360_2 {
    void sub_0df0380();
};
void C_df0360::f_df0360() {
    C_df0360_1* x8_1 = m8;
    if (x8_1->m8 == 0 || x8_1->m9 == 0) {
        return;
    }
    x8_1->m20->sub_0df0380();
}
}

namespace at_df1cd0 {
struct C_df1cd0;
struct C_df1cd0_1;
struct C_df1cd0 {
    void f_df1cd0();
    char _0[0x8];
    C_df1cd0_1* m8;
};
struct C_df1cd0_1 {
    void sub_0deeb50(unsigned);
};
void C_df1cd0::f_df1cd0() {
    m8->sub_0deeb50(2);
}
}

namespace at_df2070 {
struct C_df2070_0;
struct C_df2070_1;
struct C_df2070_0 {
    void sub_0dee060();
    void sub_0df20c0();
};
struct C_df2070_1 {
    C_df2070_0* m0;
};
extern C_df2070_1 data_1cbb110;
void f_df2070() {
    C_df2070_0* x0_1 = data_1cbb110.m0;
    if (x0_1) {
        x0_1->sub_0df20c0();
        C_df2070_0* x19_1 = data_1cbb110.m0;
        data_1cbb110.m0 = nullptr;
        if (x19_1) {
            x19_1->sub_0dee060();
            ::operator delete(x19_1);
            return;
        }
        return;
    }
    data_1cbb110.m0 = nullptr;
}
}

namespace at_df2950 {
struct C_df2950_2;
struct C_df2950;
struct C_df2950_1;
struct C_df2950_3;
struct C_df2950_2 {
    unsigned sub_0df2a10(void*);
};
struct C_df2950 {
    void f_df2950(unsigned p1, void* x2, unsigned p3);
    char _0[0x48];
    C_df2950_2 m48;
    char _49[0xf];
    C_df2950_3* m58;
};
struct C_df2950_1 {
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    unsigned m20;
    unsigned char m24;
};
struct C_df2950_3 {
    C_df2950_3* m0;
    char _8[0x10];
    void* m18;
    unsigned m20;
};
void C_df2950::f_df2950(unsigned p1, void* x2, unsigned p3) {
    C_df2950_1* x0_2;
    unsigned x0_4;
    C_df2950_2* x23_1;
    C_df2950_3* x8_1;
    x8_1 = m58;
    if (!x8_1) {
        goto Ldf2998;
    }
Ldf2978:;
    if (x8_1->m18 == x2 && x8_1->m20 == p3) {
        goto Ldf29e8;
    }
Ldf2990:;
    x8_1 = x8_1->m0;
    if (x8_1) {
        goto Ldf2978;
    }
Ldf2998:;
    x23_1 = &m48;
    x0_2 = (C_df2950_1*)::operator new(40);
    x0_2->m10 = p1;
    x0_2->m18 = x2;
    x0_2->m20 = p3;
    x0_2->m0 = nullptr;
    x0_2->m24 = 0;
    x0_2->m8 = (void*)(long)(int)p1;
    {
    auto c3_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_4 = x23_1->sub_0df2a10(x0_2);
    c3.on = false;
    }
    if (x0_4 >> 0 & 1) {
        goto Ldf29e8;
    }
n5:;
    ::operator delete(x0_2);
    return;
Ldf29e8:;
}
}

namespace at_df2cd0 {
struct C_df2cd0_2;
struct C_df2cd0;
struct C_df2cd0_1;
struct C_df2cd0_2 {
    C_df2cd0_1* sub_0df2d20(void*);
};
struct C_df2cd0 {
    void f_df2cd0(void* x1);
    char _0[0x48];
    C_df2cd0_2 m48;
    char _49[0xf];
    C_df2cd0_1* m58;
};
struct C_df2cd0_1 {
    C_df2cd0_1* m0;
    char _8[0x10];
    void* m18;
};
void C_df2cd0::f_df2cd0(void* x1) {
    C_df2cd0_1* x1_1 = m58;
    if (x1_1) {
        do {
            if (x1_1->m18 == x1) {
                C_df2cd0_1* x0_2 = m48.sub_0df2d20(x1_1);
                x1_1 = x0_2;
                if (!x0_2) {
                    break;
                }
                continue;
            }
            x1_1 = x1_1->m0;
            if (!x1_1) {
                break;
            }
        } while (1);
    }
}
}

namespace at_df2d20 {
struct C_df2d20_0;
struct C_df2d20_1;
struct C_df2d20_0 {
    void sub_0df2d70(void*, void*);
    void* m0;
    char _8[0x10];
};
struct C_df2d20_1 {
    void* m0;
};
void* f_df2d20(void* x0, C_df2d20_1* x1) {
    C_df2d20_0 fr8;
    void* x19_1 = x1->m0;
    fr8.sub_0df2d70(x0, x1);
    void* x0_2 = fr8.m0;
    fr8.m0 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    return x19_1;
}
}

namespace at_df3360 {
struct C_df3360_0;
struct C_df3360_1;
struct C_df3360_0 {
    void sub_0df3370();
};
struct C_df3360_1 {
    C_df3360_0* m0;
};
void f_df3360(void* x0, C_df3360_1* x1) {
    C_df3360_0* x0_1 = x1->m0;
    if (x0_1) {
        x0_1->sub_0df3370();
        return;
    }
}
}

namespace at_df39b0 {
struct C_df39b0;
struct C_df39b0_1;
struct C_df39b0_2;
struct C_df39b0_3;
struct C_df39b0_4;
struct C_df39b0_5;
struct C_df39b0 {
    void f_df39b0();
    unsigned m0;
    unsigned m4;
};
struct C_df39b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_df39b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_df39b0_3 {
    char _0[0x708];
    C_df39b0_2* m708;
    char _710[0x50];
    C_df39b0_1* m760;
};
struct C_df39b0_4 {
    void sub_0011b70(void*) noexcept;
    C_df39b0_3* m0;
    Owner* m8;
};
struct C_df39b0_5 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_df39b0::f_df39b0() {
    C_df39b0_1* x0_2;
    C_df39b0_2* x0_3;
    Owner* x19_2;
    unsigned x1_2;
    unsigned x1_3;
    C_df39b0_3* x20_2;
    C_df39b0_4 fr10;
    fr10.sub_0011b70(((C_df39b0_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x20_2 = fr10.m0;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x20_2) {
        x1_2 = m0;
        if (x1_2 != 0) {
            x0_3 = x20_2->m708;
            cw.on = true;
            x0_3->v5(x1_2);
            cw.on = false;
            m0 = 0;
        }
        x1_3 = m4;
        if (x1_3 != 0) {
            x0_2 = x20_2->m760;
            cw.on = true;
            x0_2->v5(x1_3);
            cw.on = false;
            m4 = 0;
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_df4960 {
struct C_df4960 {
    void sub_0df49a0();
    void sub_0df4b90();
    void f_df4960(unsigned p1);
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
extern char data_16d9282;
void C_df4960::f_df4960(unsigned p1) {
    sub_0df49a0();
    m10.Add((char const*)&data_16d9282, (long)(int)p1);
    sub_0df4b90();
}
}

namespace at_df4f30 {
struct C_df4f30;
struct C_df4f30_1;
struct C_df4f30_2;
struct C_df4f30_3;
struct C_df4f30_4;
struct C_df4f30 {
    void sub_0df5050();
    void sub_0df5240();
    void f_df4f30(C_df4f30_4* x1, unsigned p2, void* x3, void* x4);
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
struct C_df4f30_1 {
    unsigned m0;
};
struct C_df4f30_2 {
    void sub_0984dd0(void*, void*);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};
struct C_df4f30_3 {
    void* m0;
    unsigned long m8;
};
struct C_df4f30_4 {
    char _0[0x1];
    unsigned char m1;
};
extern char data_16c2cbc;
extern char data_16cd30a;
extern char data_16ced8b;
extern char data_16d2913;
extern char data_16ec1b8;
void C_df4f30::f_df4f30(C_df4f30_4* x1, unsigned p2, void* x3, void* x4) {
    unsigned fre4_; C_df4f30_1& fre4 = *(C_df4f30_1*)&fre4_;
    C_df4f30_2 fr18;
    C_df4f30_3 fr8;
    sub_0df5050();
    m10.Add((char const*)&data_16ced8b, x1->m1);
    m10.Add((char const*)&data_16cd30a, p2);
    unsigned long x23_2 = 0;
    fr18.m0 = nullptr;
    fr18.m18 = nullptr;
    fr18.m20 = nullptr;
    fr18.m8 = nullptr;
    fr18.m10 = nullptr;
    fre4.m0 = 0;
    do {
        fr8.m0 = &data_16c2cbc;
        fr8.m8 = 12;
        fr18.sub_0984dd0(&fr8, &fre4);
        unsigned x8_1 = *(unsigned short*)((char*)((char*)x1 + 8) + (x23_2 << 1));
        m10.Add((char const*)&fr18, ((65535 & ~x8_1) == 0 ? 0 : x8_1 & 4095));
        x23_2 = x23_2 + 1;
        fre4.m0 = (unsigned)x23_2;
    } while (x23_2 != 64);
    m10.Add((char const*)&data_16d2913, (long)(unsigned long)x3);
    m10.Add((char const*)&data_16ec1b8, (long)(unsigned long)x4);
    sub_0df5240();
}
}

namespace at_df5710 {
struct C_df5710 {
    void sub_0df5770();
    void sub_0df5960();
    void f_df5710(unsigned p1, unsigned p2);
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
extern char data_16cd30a;
extern char data_16ced8b;
void C_df5710::f_df5710(unsigned p1, unsigned p2) {
    sub_0df5770();
    m10.Add((char const*)&data_16ced8b, p1);
    m10.Add((char const*)&data_16cd30a, p2);
    sub_0df5960();
}
}

namespace at_df59f0 {
struct C_df59f0;
struct C_df59f0_1;
struct C_df59f0 {
    void sub_0df5a80();
    void sub_0df5c70();
    void f_df59f0();
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
struct C_df59f0_1 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned short m4;
};
extern char data_16ba508;
extern char data_16bbd66;
extern char data_16d2922;
extern C_df59f0_1 data_1cbaa88;
void C_df59f0::f_df59f0() {
    sub_0df5a80();
    m10.Add((char const*)&data_16bbd66, (unsigned long)data_1cbaa88.m0 << 16 & 0xffffffffffff00fful | ((unsigned long)data_1cbaa88.m1 & 255) << 8 | (unsigned long)data_1cbaa88.m2);
    m10.Add((char const*)&data_16d2922, data_1cbaa88.m4);
    m10.Add((char const*)&data_16ba508, data_1cbaa88.m3);
    sub_0df5c70();
}
}

namespace at_df5fc0 {
struct C_df5fc0;
struct C_df5fc0_1;
struct C_df5fc0_2;
struct C_df5fc0 {
    void sub_0df6050();
    void sub_0df6240();
    void f_df5fc0();
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
struct C_df5fc0_1 {
    C_df5fc0_2* m0;
};
struct C_df5fc0_2 {
    char _0[0x50b0];
    unsigned short m50b0;
    unsigned short m50b2;
};
unsigned long sub_0df8fa0();
extern char data_16b88b5;
extern char data_16daf23;
extern char data_16e3701;
extern C_df5fc0_1 data_1cc11c8;
void C_df5fc0::f_df5fc0() {
    sub_0df6050();
    m10.Add((char const*)&data_16b88b5, sub_0df8fa0() & 255);
    m10.Add((char const*)&data_16daf23, data_1cc11c8.m0->m50b0);
    m10.Add((char const*)&data_16e3701, data_1cc11c8.m0->m50b2);
    sub_0df6240();
}
}

namespace at_df62d0 {
struct C_df62d0;
struct C_df62d0_1;
struct C_df62d0_2;
struct C_df62d0 {
    void sub_0df6320();
    void sub_0df6510();
    void f_df62d0();
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
struct C_df62d0_1 {
    C_df62d0_2* m0;
};
struct C_df62d0_2 {
    char _0[0x50b4];
    unsigned short m50b4;
};
extern char data_16d5e39;
extern C_df62d0_1 data_1cc11c8;
void C_df62d0::f_df62d0() {
    sub_0df6320();
    m10.Add((char const*)&data_16d5e39, data_1cc11c8.m0->m50b4);
    sub_0df6510();
}
}

namespace at_df65a0 {
struct C_df65a0;
struct C_df65a0_1;
struct C_df65a0_2;
struct C_df65a0 {
    void sub_0df65f0();
    void sub_0df67e0();
    void f_df65a0();
    char _0[0x10];
    nn::prepo::PlayReport m10;
};
struct C_df65a0_1 {
    C_df65a0_2* m0;
};
struct C_df65a0_2 {
    char _0[0x50b6];
    unsigned short m50b6;
};
extern char data_16e3716;
extern C_df65a0_1 data_1cc11c8;
void C_df65a0::f_df65a0() {
    sub_0df65f0();
    m10.Add((char const*)&data_16e3716, data_1cc11c8.m0->m50b6);
    sub_0df67e0();
}
}

namespace at_df6870 {
struct C_df6870;
struct C_df6870_1;
struct C_df6870 {
    void f_df6870();
    C_df6870_1* m0;
    C_df6870_1* m8;
    C_df6870_1* m10;
    C_df6870_1* m18;
    C_df6870_1* m20;
    C_df6870_1* m28;
    C_df6870_1* m30;
    C_df6870_1* m38;
    C_df6870_1* m40;
    C_df6870_1* m48;
    C_df6870_1* m50;
    C_df6870_1* m58;
    C_df6870_1* m60;
    C_df6870_1* m68;
    C_df6870_1* m70;
};
struct TC_df6870_1 {
    virtual void v0();
    virtual void v1();
};
struct C_df6870_1 {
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
};
void sub_0df6d40(unsigned);
void sub_0df6db0(unsigned);
void sub_0df6e20(unsigned);
void sub_0df6e90(unsigned);
void sub_0df6f00(unsigned);
void sub_0df6f70(unsigned);
void sub_0df6fe0(unsigned);
void sub_0df7050(unsigned);
void sub_0df70c0(unsigned);
void sub_0df7130(unsigned);
void sub_0df71a0(unsigned);
void sub_0df7210(unsigned);
void sub_0df7280(unsigned);
void sub_0df72f0(unsigned);
void sub_0df7360(unsigned);
extern char data_1c1f750;
extern char data_1c1f770;
extern char data_1c1f790;
extern char data_1c1f7b0;
extern char data_1c1f7d0;
extern char data_1c1f7f0;
extern char data_1c1f810;
extern char data_1c1f830;
extern char data_1c1f850;
extern char data_1c1f870;
extern char data_1c1f890;
extern char data_1c1f8b0;
extern char data_1c1f8d0;
extern char data_1c1f8f0;
extern char data_1c1f910;
void C_df6870::f_df6870() {
    C_df6870_1* x0_2 = (C_df6870_1*)::operator new(88);
    x0_2->m0 = nullptr;
    x0_2->m50 = nullptr;
    x0_2->m8 = nullptr;
    x0_2->m40 = nullptr;
    x0_2->m18 = nullptr;
    x0_2->m28 = nullptr;
    x0_2->m30 = nullptr;
    x0_2->m38 = nullptr;
    x0_2->m20 = nullptr;
    x0_2->m48 = nullptr;
    x0_2->m10 = nullptr;
    sub_0df6d40((unsigned)(unsigned long)x0_2);
    x0_2->m0 = &data_1c1f750;
    C_df6870_1* x0_3 = m0;
    m0 = x0_2;
    if (x0_3) {
        ((TC_df6870_1*)x0_3)->v1();
    }
    C_df6870_1* x0_5 = (C_df6870_1*)::operator new(88);
    x0_5->m0 = nullptr;
    x0_5->m50 = nullptr;
    x0_5->m8 = nullptr;
    x0_5->m40 = nullptr;
    x0_5->m18 = nullptr;
    x0_5->m28 = nullptr;
    x0_5->m30 = nullptr;
    x0_5->m38 = nullptr;
    x0_5->m20 = nullptr;
    x0_5->m48 = nullptr;
    x0_5->m10 = nullptr;
    sub_0df6db0((unsigned)(unsigned long)x0_5);
    x0_5->m0 = &data_1c1f770;
    C_df6870_1* x0_6 = m8;
    m8 = x0_5;
    if (x0_6) {
        ((TC_df6870_1*)x0_6)->v1();
    }
    C_df6870_1* x0_8 = (C_df6870_1*)::operator new(88);
    x0_8->m0 = nullptr;
    x0_8->m50 = nullptr;
    x0_8->m8 = nullptr;
    x0_8->m40 = nullptr;
    x0_8->m18 = nullptr;
    x0_8->m28 = nullptr;
    x0_8->m30 = nullptr;
    x0_8->m38 = nullptr;
    x0_8->m20 = nullptr;
    x0_8->m48 = nullptr;
    x0_8->m10 = nullptr;
    sub_0df6e20((unsigned)(unsigned long)x0_8);
    x0_8->m0 = &data_1c1f790;
    C_df6870_1* x0_9 = m10;
    m10 = x0_8;
    if (x0_9) {
        ((TC_df6870_1*)x0_9)->v1();
    }
    C_df6870_1* x0_11 = (C_df6870_1*)::operator new(88);
    x0_11->m0 = nullptr;
    x0_11->m50 = nullptr;
    x0_11->m8 = nullptr;
    x0_11->m40 = nullptr;
    x0_11->m18 = nullptr;
    x0_11->m28 = nullptr;
    x0_11->m30 = nullptr;
    x0_11->m38 = nullptr;
    x0_11->m20 = nullptr;
    x0_11->m48 = nullptr;
    x0_11->m10 = nullptr;
    sub_0df6e90((unsigned)(unsigned long)x0_11);
    x0_11->m0 = &data_1c1f7b0;
    C_df6870_1* x0_12 = m18;
    m18 = x0_11;
    if (x0_12) {
        ((TC_df6870_1*)x0_12)->v1();
    }
    C_df6870_1* x0_14 = (C_df6870_1*)::operator new(88);
    x0_14->m0 = nullptr;
    x0_14->m50 = nullptr;
    x0_14->m8 = nullptr;
    x0_14->m40 = nullptr;
    x0_14->m18 = nullptr;
    x0_14->m28 = nullptr;
    x0_14->m30 = nullptr;
    x0_14->m38 = nullptr;
    x0_14->m20 = nullptr;
    x0_14->m48 = nullptr;
    x0_14->m10 = nullptr;
    sub_0df6f00((unsigned)(unsigned long)x0_14);
    x0_14->m0 = &data_1c1f7d0;
    C_df6870_1* x0_15 = m20;
    m20 = x0_14;
    if (x0_15) {
        ((TC_df6870_1*)x0_15)->v1();
    }
    C_df6870_1* x0_17 = (C_df6870_1*)::operator new(88);
    x0_17->m0 = nullptr;
    x0_17->m50 = nullptr;
    x0_17->m8 = nullptr;
    x0_17->m40 = nullptr;
    x0_17->m18 = nullptr;
    x0_17->m28 = nullptr;
    x0_17->m30 = nullptr;
    x0_17->m38 = nullptr;
    x0_17->m20 = nullptr;
    x0_17->m48 = nullptr;
    x0_17->m10 = nullptr;
    sub_0df6f70((unsigned)(unsigned long)x0_17);
    x0_17->m0 = &data_1c1f7f0;
    C_df6870_1* x0_18 = m28;
    m28 = x0_17;
    if (x0_18) {
        ((TC_df6870_1*)x0_18)->v1();
    }
    C_df6870_1* x0_20 = (C_df6870_1*)::operator new(88);
    x0_20->m0 = nullptr;
    x0_20->m50 = nullptr;
    x0_20->m8 = nullptr;
    x0_20->m40 = nullptr;
    x0_20->m18 = nullptr;
    x0_20->m28 = nullptr;
    x0_20->m30 = nullptr;
    x0_20->m38 = nullptr;
    x0_20->m20 = nullptr;
    x0_20->m48 = nullptr;
    x0_20->m10 = nullptr;
    sub_0df6fe0((unsigned)(unsigned long)x0_20);
    x0_20->m0 = &data_1c1f810;
    C_df6870_1* x0_21 = m30;
    m30 = x0_20;
    if (x0_21) {
        ((TC_df6870_1*)x0_21)->v1();
    }
    C_df6870_1* x0_23 = (C_df6870_1*)::operator new(88);
    x0_23->m0 = nullptr;
    x0_23->m50 = nullptr;
    x0_23->m8 = nullptr;
    x0_23->m40 = nullptr;
    x0_23->m18 = nullptr;
    x0_23->m28 = nullptr;
    x0_23->m30 = nullptr;
    x0_23->m38 = nullptr;
    x0_23->m20 = nullptr;
    x0_23->m48 = nullptr;
    x0_23->m10 = nullptr;
    sub_0df7050((unsigned)(unsigned long)x0_23);
    x0_23->m0 = &data_1c1f830;
    C_df6870_1* x0_24 = m38;
    m38 = x0_23;
    if (x0_24) {
        ((TC_df6870_1*)x0_24)->v1();
    }
    C_df6870_1* x0_26 = (C_df6870_1*)::operator new(88);
    x0_26->m0 = nullptr;
    x0_26->m50 = nullptr;
    x0_26->m8 = nullptr;
    x0_26->m40 = nullptr;
    x0_26->m18 = nullptr;
    x0_26->m28 = nullptr;
    x0_26->m30 = nullptr;
    x0_26->m38 = nullptr;
    x0_26->m20 = nullptr;
    x0_26->m48 = nullptr;
    x0_26->m10 = nullptr;
    sub_0df70c0((unsigned)(unsigned long)x0_26);
    x0_26->m0 = &data_1c1f850;
    C_df6870_1* x0_27 = m40;
    m40 = x0_26;
    if (x0_27) {
        ((TC_df6870_1*)x0_27)->v1();
    }
    C_df6870_1* x0_29 = (C_df6870_1*)::operator new(88);
    x0_29->m0 = nullptr;
    x0_29->m50 = nullptr;
    x0_29->m8 = nullptr;
    x0_29->m40 = nullptr;
    x0_29->m18 = nullptr;
    x0_29->m28 = nullptr;
    x0_29->m30 = nullptr;
    x0_29->m38 = nullptr;
    x0_29->m20 = nullptr;
    x0_29->m48 = nullptr;
    x0_29->m10 = nullptr;
    sub_0df7130((unsigned)(unsigned long)x0_29);
    x0_29->m0 = &data_1c1f870;
    C_df6870_1* x0_30 = m48;
    m48 = x0_29;
    if (x0_30) {
        ((TC_df6870_1*)x0_30)->v1();
    }
    C_df6870_1* x0_32 = (C_df6870_1*)::operator new(88);
    x0_32->m0 = nullptr;
    x0_32->m50 = nullptr;
    x0_32->m8 = nullptr;
    x0_32->m40 = nullptr;
    x0_32->m18 = nullptr;
    x0_32->m28 = nullptr;
    x0_32->m30 = nullptr;
    x0_32->m38 = nullptr;
    x0_32->m20 = nullptr;
    x0_32->m48 = nullptr;
    x0_32->m10 = nullptr;
    sub_0df71a0((unsigned)(unsigned long)x0_32);
    x0_32->m0 = &data_1c1f890;
    C_df6870_1* x0_33 = m50;
    m50 = x0_32;
    if (x0_33) {
        ((TC_df6870_1*)x0_33)->v1();
    }
    C_df6870_1* x0_35 = (C_df6870_1*)::operator new(88);
    x0_35->m0 = nullptr;
    x0_35->m50 = nullptr;
    x0_35->m8 = nullptr;
    x0_35->m40 = nullptr;
    x0_35->m18 = nullptr;
    x0_35->m28 = nullptr;
    x0_35->m30 = nullptr;
    x0_35->m38 = nullptr;
    x0_35->m20 = nullptr;
    x0_35->m48 = nullptr;
    x0_35->m10 = nullptr;
    sub_0df7210((unsigned)(unsigned long)x0_35);
    x0_35->m0 = &data_1c1f8b0;
    C_df6870_1* x0_36 = m58;
    m58 = x0_35;
    if (x0_36) {
        ((TC_df6870_1*)x0_36)->v1();
    }
    C_df6870_1* x0_38 = (C_df6870_1*)::operator new(88);
    x0_38->m0 = nullptr;
    x0_38->m50 = nullptr;
    x0_38->m8 = nullptr;
    x0_38->m40 = nullptr;
    x0_38->m18 = nullptr;
    x0_38->m28 = nullptr;
    x0_38->m30 = nullptr;
    x0_38->m38 = nullptr;
    x0_38->m20 = nullptr;
    x0_38->m48 = nullptr;
    x0_38->m10 = nullptr;
    sub_0df7280((unsigned)(unsigned long)x0_38);
    x0_38->m0 = &data_1c1f8d0;
    C_df6870_1* x0_39 = m60;
    m60 = x0_38;
    if (x0_39) {
        ((TC_df6870_1*)x0_39)->v1();
    }
    C_df6870_1* x0_41 = (C_df6870_1*)::operator new(88);
    x0_41->m0 = nullptr;
    x0_41->m50 = nullptr;
    x0_41->m8 = nullptr;
    x0_41->m40 = nullptr;
    x0_41->m18 = nullptr;
    x0_41->m28 = nullptr;
    x0_41->m30 = nullptr;
    x0_41->m38 = nullptr;
    x0_41->m20 = nullptr;
    x0_41->m48 = nullptr;
    x0_41->m10 = nullptr;
    sub_0df72f0((unsigned)(unsigned long)x0_41);
    x0_41->m0 = &data_1c1f8f0;
    C_df6870_1* x0_42 = m68;
    m68 = x0_41;
    if (x0_42) {
        ((TC_df6870_1*)x0_42)->v1();
    }
    C_df6870_1* x0_44 = (C_df6870_1*)::operator new(88);
    x0_44->m0 = nullptr;
    x0_44->m50 = nullptr;
    x0_44->m8 = nullptr;
    x0_44->m40 = nullptr;
    x0_44->m18 = nullptr;
    x0_44->m28 = nullptr;
    x0_44->m30 = nullptr;
    x0_44->m38 = nullptr;
    x0_44->m20 = nullptr;
    x0_44->m48 = nullptr;
    x0_44->m10 = nullptr;
    sub_0df7360((unsigned)(unsigned long)x0_44);
    x0_44->m0 = &data_1c1f910;
    C_df6870_1* x0_45 = m70;
    m70 = x0_44;
    if (!x0_45) {
        return;
    }
    ((TC_df6870_1*)x0_45)->v1();
}
}

namespace at_df8000 {
struct C_df8000;
struct C_df8000_1;
struct C_df8000_2;
struct C_df8000_3;
struct C_df8000_4;
struct C_df8000_5;
struct C_df8000_6;
struct C_df8000_7;
struct C_df8000_8;
struct C_df8000_9;
struct C_df8000_10;
struct C_df8000_11;
struct C_df8000_12;
struct C_df8000_13;
struct C_df8000_14;
struct C_df8000_15;
struct C_df8000 {
    void f_df8000();
    C_df8000_1* m0;
    C_df8000_2* m8;
    C_df8000_3* m10;
    C_df8000_4* m18;
    C_df8000_5* m20;
    C_df8000_6* m28;
    C_df8000_7* m30;
    C_df8000_8* m38;
    C_df8000_9* m40;
    C_df8000_10* m48;
    C_df8000_11* m50;
    C_df8000_12* m58;
    C_df8000_13* m60;
    C_df8000_14* m68;
    C_df8000_15* m70;
};
struct C_df8000_1 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_2 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_3 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_4 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_5 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_6 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_7 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_8 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_9 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_10 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_11 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_12 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_13 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_14 {
    virtual void v0();
    virtual void v1();
};
struct C_df8000_15 {
    virtual void v0();
    virtual void v1();
};
void C_df8000::f_df8000() {
    C_df8000_1* x0_1 = m0;
    m0 = nullptr;
    if (x0_1) {
        x0_1->v1();
    }
    C_df8000_2* x0_2 = m8;
    m8 = nullptr;
    if (x0_2) {
        x0_2->v1();
    }
    C_df8000_3* x0_3 = m10;
    m10 = nullptr;
    if (x0_3) {
        x0_3->v1();
    }
    C_df8000_4* x0_4 = m18;
    m18 = nullptr;
    if (x0_4) {
        x0_4->v1();
    }
    C_df8000_5* x0_5 = m20;
    m20 = nullptr;
    if (x0_5) {
        x0_5->v1();
    }
    C_df8000_6* x0_6 = m28;
    m28 = nullptr;
    if (x0_6) {
        x0_6->v1();
    }
    C_df8000_7* x0_7 = m30;
    m30 = nullptr;
    if (x0_7) {
        x0_7->v1();
    }
    C_df8000_8* x0_8 = m38;
    m38 = nullptr;
    if (x0_8) {
        x0_8->v1();
    }
    C_df8000_9* x0_9 = m40;
    m40 = nullptr;
    if (x0_9) {
        x0_9->v1();
    }
    C_df8000_10* x0_10 = m48;
    m48 = nullptr;
    if (x0_10) {
        x0_10->v1();
    }
    C_df8000_11* x0_11 = m50;
    m50 = nullptr;
    if (x0_11) {
        x0_11->v1();
    }
    C_df8000_12* x0_12 = m58;
    m58 = nullptr;
    if (x0_12) {
        x0_12->v1();
    }
    C_df8000_13* x0_13 = m60;
    m60 = nullptr;
    if (x0_13) {
        x0_13->v1();
    }
    C_df8000_14* x0_14 = m68;
    m68 = nullptr;
    if (x0_14) {
        x0_14->v1();
    }
    C_df8000_15* x0_15 = m70;
    m70 = nullptr;
    if (!x0_15) {
        return;
    }
    x0_15->v1();
}
}

namespace at_df84a0 {
struct C_df84a0_0;
struct C_df84a0_1;
struct C_df84a0_0 {
    char _0[0x9b];
    unsigned char m9b;
    char _9c[0x5];
    unsigned char ma1;
};
struct C_df84a0_1 {
    char _0[0x100];
    C_df84a0_0* m100;
};
extern __attribute__((aligned(8))) C_df84a0_1 data_1cc1268;
void f_df84a0(unsigned long x0, unsigned p1) {
    C_df84a0_0* x10_1;
    unsigned long x10_5;
    unsigned x11_1;
    C_df84a0_0* x8_4;
    C_df84a0_0* x8_5;
    unsigned long x9_2;
    C_df84a0_0* x9_4;
    unsigned long x9_5;
    x9_2 = 1ul << (x0 & 255) - 1;
    x10_1 = data_1cc1268.m100;
    x11_1 = x10_1->m9b;
    if (!((unsigned long)p1 >> 0 & 1)) {
        goto Ldf84e8;
    }
n1:;
    x10_1->m9b = x11_1 | (unsigned)x9_2;
    x8_4 = data_1cc1268.m100;
    if (x8_4->ma1 != 0 || (x9_2 & (unsigned long)x8_4->m9b) == 0) {
        goto Ldf853c;
    }
n3:;
    x8_4->ma1 = (unsigned)x0;
    return;
Ldf84e8:;
    x10_1->m9b = x11_1 & ~(unsigned)x9_2;
    x9_4 = data_1cc1268.m100;
    if (x9_4->ma1 != (unsigned char)x0) {
        goto Ldf853c;
    }
n4:;
    x9_4->ma1 = 0;
    x8_5 = data_1cc1268.m100;
    x9_5 = x8_5->m9b;
    if (x9_5 >> 0 & 1) {
        goto Ldf8520;
    }
n5:;
    if (x9_5 >> 1 & 1) {
        goto Ldf8540;
    }
n6:;
    if (!(x9_5 >> 2 & 1)) {
        goto Ldf853c;
    }
n7:;
    x10_5 = 3;
    goto Ldf8524;
Ldf8520:;
    x10_5 = 1;
Ldf8524:;
    if (((unsigned long)(1ul << x10_5 - 1) & x9_5) == 0) {
        goto Ldf853c;
    }
n8:;
    x8_5->ma1 = (unsigned)x10_5;
Ldf853c:;
    return;
Ldf8540:;
    x10_5 = 2;
    goto Ldf8524;
}
}

namespace at_df8670 {
struct C_df8670_0;
struct C_df8670_1;
struct C_df8670_2;
struct C_df8670_3;
struct C_df8670_4;
struct C_df8670_5;
struct C_df8670_0 {
    void sub_08258b0(void*, void*);
    char _0[0x8];
    Owner* m8;
    C_df8670_2* m10;
};
struct C_df8670_1 {
    void* m0;
};
struct C_df8670_2 {
    char _0[0x10];
    unsigned m10;
};
struct C_df8670_3 {
    char _0[0xb8];
    unsigned long mb8;
};
struct C_df8670_4 {
    C_df8670_1* m0;
};
struct C_df8670_5 {
    C_df8670_3* m0;
};
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern __attribute__((aligned(8))) C_df8670_4 data_1cb24f8;
extern __attribute__((aligned(8))) C_df8670_5 data_1cc1368;
void f_df8670(void* x0) {
    C_df8670_0 fr8;
    C_df8670_1* x20_1 = data_1cb24f8.m0;
    if (!x20_1) {
        C_df8670_1* x0_2 = (C_df8670_1*)::operator new(536);
        x20_1 = x0_2;
        (unsigned long)__builtin_memset(x0_2, 0, 536);
        data_1cb24f8.m0 = x20_1;
    }
    fr8.sub_08258b0(x20_1->m0, x0);
    C_df8670_2* x8_1 = fr8.m10;
    if (x8_1) {
        unsigned long x8_3 = 1ul << (unsigned long)x8_1->m10;
        C_df8670_3* x9_3 = data_1cc1368.m0;
        x9_3->mb8 = x9_3->mb8 | x8_3;
    }
    Owner* x19_2 = fr8.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_df8f10 {
struct C_df8f10;
struct C_df8f10_1;
struct C_df8f10_2;
struct C_df8f10_3;
struct C_df8f10 {
    unsigned f_df8f10();
    char _0[0xa];
    unsigned char ma;
};
struct C_df8f10_1 {
    char _0[0xa];
    unsigned char ma;
    char _b[0x15];
};
struct C_df8f10_2 {
    char _0[0x5093];
    unsigned char m5093;
    char _5094[0x2c];
    C_df8f10_1 m50c0;
};
struct C_df8f10_3 {
    C_df8f10_2* m0;
};
void lib___builtin_memcmp(void*, void*, unsigned long) __asm__("__builtin_memcmp");
extern C_df8f10_3 data_1cc11c8;
unsigned C_df8f10::f_df8f10() {
    unsigned x0_3;
    unsigned long x20_1;
    C_df8f10_1* x21_1;
    unsigned long x22_1;
    unsigned long x23_1;
    C_df8f10_2* x8_2;
    x8_2 = data_1cc11c8.m0;
    x22_1 = x8_2->m5093;
    if (x22_1 == 0) {
        goto Ldf8f7c;
    }
n1:;
    x20_1 = ma;
    x23_1 = 0;
    x21_1 = &x8_2->m50c0;
Ldf8f4c:;
    if ((unsigned)x20_1 == x21_1->ma && (unsigned long)__builtin_memcmp(x21_1, this, x20_1) == 0) {
        goto Ldf8f94;
    }
Ldf8f6c:;
    x23_1 = x23_1 + 1;
    x21_1 = x21_1 + 1;
    if (x23_1 < x22_1) {
        goto Ldf8f4c;
    }
Ldf8f7c:;
    x0_3 = 0;
Ldf8f80:;
    return x0_3;
Ldf8f94:;
    x0_3 = 1;
    goto Ldf8f80;
}
}

namespace at_df8fa0 {
struct C_df8fa0_0;
struct C_df8fa0_1;
struct C_df8fa0_2;
struct C_df8fa0_3;
struct C_df8fa0_4;
struct C_df8fa0_0 {
    void* m0;
};
struct C_df8fa0_1 {
    char _0[0x5093];
    unsigned char m5093;
};
struct C_df8fa0_2 {
    C_df8fa0_1* m0;
    char _8[0xd8];
    C_df8fa0_4* me0;
};
struct C_df8fa0_3 {
    unsigned m0;
};
struct C_df8fa0_4 {
    unsigned char m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_df8fa0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_df8fa0_2 data_1cc11c8;
extern C_df8fa0_3 data_1cc12b0;
unsigned f_df8fa0() noexcept {
    C_df8fa0_0* x0_3;
    C_df8fa0_1* x9_1;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc12b0.m0 <= 0) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x9_1 = data_1cc11c8.m0;
    return (unsigned long)((data_1cc11c8.me0->m0 >> 5 & 1) + x9_1->m5093);
}
}

namespace at_dfacb0 {
struct C_dfacb0_1;
struct C_dfacb0_2;
struct C_dfacb0;
struct C_dfacb0_1 {
    bool sub_0df81d0();
};
struct C_dfacb0_2 {
    bool sub_0dfab10();
};
struct C_dfacb0 {
    unsigned f_dfacb0();
    char _0[0x5f00];
    C_dfacb0_1 m5f00;
    char _5f01[0x1f];
    C_dfacb0_2 m5f20;
};
unsigned C_dfacb0::f_dfacb0() {
    if (m5f00.sub_0df81d0()) {
        if (m5f20.sub_0dfab10()) {
            return 1;
        }
    }
    return 0;
}
}

namespace at_dfbbd0 {
struct C_dfbbd0;
struct C_dfbbd0_1;
struct C_dfbbd0_2;
struct C_dfbbd0 {
    void f_dfbbd0(C_dfbbd0_2* x1);
    char _0[0x20];
    C_dfbbd0* m20;
};
struct C_dfbbd0_1 {
    virtual void v0();
    virtual void v1();
    virtual C_dfbbd0* v2(void*);
    virtual void v3(void*);
};
struct C_dfbbd0_2 {
    char _0[0x20];
    C_dfbbd0_1* m20;
};
void C_dfbbd0::f_dfbbd0(C_dfbbd0_2* x1) {
    C_dfbbd0_1* x0_1 = x1->m20;
    if (x0_1) {
        if ((void*)x1 == (void*)x0_1) {
            m20 = this;
            x1->m20->v3(this);
            return;
        }
        m20 = x0_1->v2(x1);
        return;
    }
    m20 = nullptr;
}
}

namespace at_dfc3e0 {
struct C_dfc3e0_1;
struct C_dfc3e0_0;
struct C_dfc3e0_1 {
};
struct C_dfc3e0_0 {
    void* m0;
    void* m8;
    C_dfc3e0_0* m10;
    void* m18;
    void* m20;
    void* m28;
    unsigned long m30;
    C_dfc3e0_1 m38;
};
void sub_0dfb6f0(void*) noexcept;
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1c1fb50;
extern char data_1c1fb98;
extern char data_1c1fbe0;
extern __attribute__((aligned(8))) C_dfc3e0_0 data_1cc1838;
LOCAL void f_dfc3e0() {
    data_1cc1838.m8 = &data_1c1fbe0;
    data_1cc1838.m0 = &data_1c1fb50;
    data_1cc1838.m10 = &data_1cc1838;
    data_1cc1838.m20 = nullptr;
    data_1cc1838.m18 = &data_1cc1838.m20;
    data_1cc1838.m28 = nullptr;
    data_1cc1838.m30 = 1;
    auto cw_ = [&]() INLINE {
        sub_0dfb6f0(data_1cc1838.m20);
        data_1cc1838.m0 = &data_1c1fb98;
        data_1cc1838.m8 = &data_1c1fbe0;
        data_1cc1838.m10 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&data_1cc1838.m38);
    cw.on = false;
}
}

namespace at_dfc460 {
struct C_dfc460;
struct C_dfc460_4;
struct C_dfc460_2;
struct C_dfc460_3;
struct C_dfc460_1;
struct C_dfc460 {
    void f_dfc460();
    void* m0;
    C_dfc460_1* m8;
};
struct C_dfc460_4 {
    void sub_0df9050(void*);
};
struct C_dfc460_2 {
};
struct C_dfc460_3 {
};
struct C_dfc460_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    void* m20;
    char _28[0x18];
    C_dfc460_2 m40;
    char _41[0xdf];
    C_dfc460_3 m120;
    char _121[0x5dff];
    void* m5f20;
    char _5f28[0x18];
    C_dfc460_4 m5f40;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void lib_operator_delete(void*) __asm__("operator delete");
C_dfc460_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1c1fb30;
extern char data_1c1fbf8;
void C_dfc460::f_dfc460() {
    C_dfc460_1* x0_2;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_dfc460_1*)::operator new(25088);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c1fbf8;
    x0_2->m20 = &data_1c1fb30;
    (unsigned long)__builtin_memset(&x0_2->m40, 0, 24288);
    x0_2->m5f20 = &x0_2->m40;
    cw.on = true;
    x0_2->m5f40.sub_0df9050(&x0_2->m120);
    cw.on = false;
    m0 = &x0_2->m20;
    m8 = x0_2;
}
}

namespace at_dfc5d0 {
struct C_dfc5d0;
struct C_dfc5d0_1;
struct C_dfc5d0_2;
struct C_dfc5d0_3;
struct C_dfc5d0 {
    void f_dfc5d0();
    char _0[0x6668];
    C_dfc5d0_3* m6668;
    char _6670[0x44];
    unsigned char m66b4;
};
struct C_dfc5d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_dfc5d0_2 {
    void* m0;
    char _8[0x18];
    C_dfc5d0_1* m20;
    char _28[0x8];
};
struct C_dfc5d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*);
};
void lib__ZN2nn2oe10InitializeEv(void*) __asm__("_ZN2nn2oe10InitializeEv");
extern char data_1c1fc30;
void C_dfc5d0::f_dfc5d0() {
    C_dfc5d0_1* x0_2p;
    C_dfc5d0_2 fr0;
    lib__ZN2nn2oe10InitializeEv(this);
    m66b4 = 1;
    fr0.m0 = &data_1c1fc30;
    fr0.m20 = (C_dfc5d0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_dfc5d0_1* x0_4e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4e) {
            x0_4e->v4();
        } else {
            if (x0_4e) {
                x0_4e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    m6668->v4(&fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_dfcc90 {
struct C_dfcc90;
struct C_dfcc90_1;
struct C_dfcc90_2;
struct C_dfcc90_3;
struct C_dfcc90 {
    void f_dfcc90();
    char _0[0x66b5];
    unsigned char m66b5;
};
struct C_dfcc90_1 {
    void* m0;
    void* m8;
};
struct C_dfcc90_2 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_dfcc90_3 {
    unsigned char m0;
};
extern C_dfcc90_2 data_1ca1d58;
extern C_dfcc90_3 data_1cab278;
void C_dfcc90::f_dfcc90() {
    C_dfcc90_1 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab278.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab278) != 0) {
        data_1ca1d58.m10 = 0;
        data_1ca1d58.m0 = nullptr;
        data_1ca1d58.m8 = nullptr;
        __cxa_guard_release(&data_1cab278);
    }
    void* x8_6 = data_1ca1d58.m8;
    fr0.m0 = data_1ca1d58.m0;
    fr0.m8 = x8_6;
    if (!(nn::fs::IsSaveDataExisting(*(nn::account::Uid const*)&fr0) >> 0 & 1)) {
        nn::fs::EnsureSaveData(*(nn::account::Uid const*)&fr0);
    }
    m66b5 = 1;
}
}

namespace at_dfcd30 {
struct C_dfcd30_3;
struct C_dfcd30_2;
struct C_dfcd30_0;
struct C_dfcd30_4;
struct C_dfcd30_1;
struct C_dfcd30_5;
struct C_dfcd30_3 {
};
struct C_dfcd30_2 {
};
struct C_dfcd30_0 {
    void sub_0dfad00();
    char _0[0x20];
    C_dfcd30_2 m20;
    char _21[0x5edf];
    void* m5f00;
    char _5f08[0x18];
    C_dfcd30_3 m5f20;
};
struct C_dfcd30_4 {
};
struct C_dfcd30_1 {
    char _0[0x40];
    C_dfcd30_4 m40;
    char _41[0x6607];
    C_dfcd30_0* m6648;
    char _6650[0x8];
    C_dfcd30_5* m6658;
};
struct C_dfcd30_5 {
    char _0[0x30];
    void* m30;
};
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
extern C_dfcd30_1 data_1cbb1e0;
void f_dfcd30(unsigned p0) {
    C_dfcd30_0* x8_1 = data_1cbb1e0.m6648;
    (unsigned long)__builtin_memcpy(&x8_1->m20, &data_1cbb1e0.m40, 24288);
    C_dfcd30_0* x8_2 = data_1cbb1e0.m6648;
    void* x1_2 = &x8_2->m5f00;
    void* x2_2 = &x8_2->m5f20;
    void* x8_5 = data_1cbb1e0.m6658->m30;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_5)((unsigned long)&data_1cbb1e0.m6658, (unsigned long)x1_2, (unsigned long)x2_2);
    void* x8_7 = data_1cbb1e0.m6648->m5f00;
    (unsigned long)__builtin_memcpy((void*)((unsigned long)&data_1cbb1e0 + (long)(signed char)p0 * 224 + 25120), ((char*)x8_7 + 32), 192);
    data_1cbb1e0.m6648->sub_0dfad00();
}
}

namespace at_dfd3f0 {
struct C_dfd3f0;
struct C_dfd3f0_1;
struct C_dfd3f0_2;
struct C_dfd3f0 {
    void f_dfd3f0();
    C_dfd3f0_1* m0;
    Owner* m8;
};
struct TC_dfd3f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct C_dfd3f0_1 {
    void* m0;
};
struct C_dfd3f0_2 {
    void sub_0de9c90();
    C_dfd3f0_1* m0;
    Owner* m8;
};
void C_dfd3f0::f_dfd3f0() {
    C_dfd3f0_1* x0_2;
    Owner* x19_1;
    C_dfd3f0_1* x8_1;
    C_dfd3f0_2 fr0;
    x8_1 = m0;
    if (x8_1) {
        x8_1 = (C_dfd3f0_1*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 48));
    }
    x19_1 = m8;
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c01_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr0.sub_0de9c90();
    x0_2 = m0;
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    ((TC_dfd3f0_1*)x0_2)->v4();
    c12.on = false;
    }
    c01.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_dfdd60 {
struct C_dfdd60;
struct C_dfdd60_1;
struct C_dfdd60 {
    unsigned f_dfdd60();
    char _0[0x8];
    C_dfdd60_1* m8;
};
struct C_dfdd60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
unsigned C_dfdd60::f_dfdd60() {
    return ((m8->v4() & 1) == 0 ? 2 : 1);
}
}

namespace at_dfde30 {
struct C_dfde30;
struct C_dfde30_1;
struct C_dfde30_2;
struct C_dfde30 {
    void f_dfde30(void* x1);
    C_dfde30_2* m0;
    void* m8;
};
struct C_dfde30_1 {
    void sub_0dfde80(void*);
    C_dfde30_2* m0;
    void* m8;
};
struct C_dfde30_2 {
    void* m0;
};
void C_dfde30::f_dfde30(void* x1) {
    C_dfde30_1 fr0;
    fr0.sub_0dfde80(x1);
    C_dfde30_2* x8_1 = fr0.m0;
    if (x8_1) {
        x8_1 = (C_dfde30_2*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 48));
    }
    void* x9_3 = fr0.m8;
    m0 = x8_1;
    m8 = x9_3;
}
}

namespace at_dfeb10 {
struct C_dfeb10;
struct C_dfeb10_1;
struct C_dfeb10_2;
struct C_dfeb10 {
    void f_dfeb10(C_dfeb10_2* x1);
    char _0[0x20];
    C_dfeb10_1* m20;
};
struct C_dfeb10_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_dfeb10_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1c1fde0;
void C_dfeb10::f_dfeb10(C_dfeb10_2* x1) {
    m20 = nullptr;
    C_dfeb10_1* x0_2 = (C_dfeb10_1*)::operator new(40);
    x0_2->m0 = &data_1c1fde0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    m20 = x0_2;
}
}

namespace at_dfec50 {
struct C_dfec50;
struct C_dfec50_1;
struct C_dfec50 {
    void f_dfec50(C_dfec50_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_dfec50_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c1fde0;
void C_dfec50::f_dfec50(C_dfec50_1* x1) {
    x1->m0 = &data_1c1fde0;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_dff040 {
struct C_dff040;
struct C_dff040_1;
struct C_dff040 {
    void f_dff040();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_dff040_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x137];
    Owner* m178;
};
struct C_dff040_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c1fe78;
void C_dff040::f_dff040() {
    Owner* x20_1 = m178;
    m0 = &data_1c1fe78;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_dff190 {
struct C_dff190;
struct C_dff190_2;
struct C_dff190_1;
struct C_dff190 {
    void f_dff190(void* x1);
    void* m0;
    C_dff190_1* m8;
};
struct C_dff190_2 {
    void sub_0dff290(void*);
    void* m0;
};
struct C_dff190_1 {
    void* m0;
    void* m8;
    void* m10;
    C_dff190_2 m18;
    char _20[0x20];
    void* m40;
    void* m48;
    void* m50;
};
extern char data_1c1feb0;
extern char data_1c1ff30;
extern char data_1c201e8;
void C_dff190::f_dff190(void* x1) {
    C_dff190_1* x0_2 = (C_dff190_1*)::operator new(88);
    x0_2->m0 = &data_1c1feb0;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m40 = &data_1c1ff30;
    x0_2->m18.m0 = ((char*)&data_1c1ff30 + 80);
    x0_2->m48 = ((char*)&data_1c1ff30 + 168);
    x0_2->m50 = ((char*)&data_1c1ff30 + 240);
    x0_2->m18.sub_0dff290(x1);
    m0 = &x0_2->m18;
    m8 = x0_2;
    x0_2->m18.m0 = &data_1c201e8;
    x0_2->m40 = ((char*)&data_1c201e8 + 144);
    x0_2->m48 = ((char*)&data_1c201e8 + 240);
    x0_2->m50 = ((char*)&data_1c201e8 + 312);
}
}

namespace at_dff2e0 {
struct C_dff2e0 {
    void sub_0dff420(void*);
    void f_dff2e0();
};
extern char data_1c20048;
void C_dff2e0::f_dff2e0() {
    sub_0dff420(&data_1c20048);
}
}

namespace at_dff2f0 {
struct C_dff2f0 {
    void sub_0dff420(void*);
    void f_dff2f0();
};
extern char data_1c20048;
void C_dff2f0::f_dff2f0() {
    sub_0dff420(&data_1c20048);
    ::operator delete(this);
}
}

namespace at_dff380 {
struct C_dff380_0 {
    void* m0;
};
void sub_0dff420(unsigned long, void*);
extern char data_1c20048;
void f_dff380(C_dff380_0* x0) {
    sub_0dff420((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c20048);
}
}

namespace at_dff3a0 {
struct C_dff3a0_0 {
    void* m0;
};
void sub_0dff420(unsigned long, void*);
extern char data_1c20048;
void f_dff3a0(C_dff3a0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0dff420(x19_1, &data_1c20048);
    ::operator delete((void*)x19_1);
}
}

namespace at_dff3e0 {
struct C_dff3e0_0 {
    void* m0;
};
unsigned long f_dff3e0(C_dff3e0_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 56)) + 32);
}
}

namespace at_dff420 {
struct C_dff420_0;
struct C_dff420_1;
struct C_dff420_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_dff420_1 {
    void* m0;
    char _8[0x40];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};
extern char data_1b59650;
extern char data_1b59698;
void f_dff420(C_dff420_0* x0, C_dff420_1* x1) {
    void* x8_1 = x1->m0;
    x0->m0 = x8_1;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_1 - 80)) = x1->m48;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 64)) = x1->m50;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 48)) = x1->m58;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 72)) = x1->m60;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 88)) = x1->m68;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 96)) = x1->m70;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 104)) = x1->m78;
    x0->m8 = &data_1b59650;
    x0->m10 = &data_1b59698;
    x0->m18 = nullptr;
}
}

namespace at_dff5b0 {
struct C_dff5b0 {
    void sub_0dff420(void*);
    void f_dff5b0();
};
extern char data_1c209d0;
void C_dff5b0::f_dff5b0() {
    sub_0dff420(&data_1c209d0);
}
}

namespace at_dff5c0 {
struct C_dff5c0 {
    void sub_0dff420(void*);
    void f_dff5c0();
};
extern char data_1c209d0;
void C_dff5c0::f_dff5c0() {
    sub_0dff420(&data_1c209d0);
    ::operator delete(this);
}
}

namespace at_dff5f0 {
struct C_dff5f0_0 {
    void* m0;
};
void sub_0dff420(unsigned long, void*);
extern char data_1c209d0;
void f_dff5f0(C_dff5f0_0* x0) {
    sub_0dff420((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c209d0);
}
}

namespace at_dff610 {
struct C_dff610_0 {
    void* m0;
};
void sub_0dff420(unsigned long, void*);
extern char data_1c209d0;
void f_dff610(C_dff610_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0dff420(x19_1, &data_1c209d0);
    ::operator delete((void*)x19_1);
}
}

namespace at_dff690 {
struct C_dff690_1;
struct C_dff690;
struct C_dff690_1 {
    void sub_0dff420(void*);
};
struct C_dff690 {
    void f_dff690();
    void* m0;
    char _8[0x10];
    C_dff690_1 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c1feb0;
extern char data_1c20048;
void C_dff690::f_dff690() {
    m0 = &data_1c1feb0;
    m18.sub_0dff420(&data_1c20048);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_dff6d0 {
struct C_dff6d0_1;
struct C_dff6d0;
struct C_dff6d0_1 {
    void sub_0dff420(void*);
};
struct C_dff6d0 {
    void f_dff6d0();
    void* m0;
    char _8[0x10];
    C_dff6d0_1 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c1feb0;
extern char data_1c20048;
void C_dff6d0::f_dff6d0() {
    m0 = &data_1c1feb0;
    m18.sub_0dff420(&data_1c20048);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_dffdb0 {
struct C_dffdb0;
struct C_dffdb0_1;
struct C_dffdb0_2;
struct C_dffdb0 {
    void f_dffdb0(C_dffdb0_2* x1);
    char _0[0x20];
    C_dffdb0_1* m20;
};
struct C_dffdb0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_dffdb0_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1c212c0;
void C_dffdb0::f_dffdb0(C_dffdb0_2* x1) {
    m20 = nullptr;
    C_dffdb0_1* x0_2 = (C_dffdb0_1*)::operator new(40);
    x0_2->m0 = &data_1c212c0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    m20 = x0_2;
}
}

namespace at_dffef0 {
struct C_dffef0;
struct C_dffef0_1;
struct C_dffef0 {
    void f_dffef0(C_dffef0_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_dffef0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c212c0;
void C_dffef0::f_dffef0(C_dffef0_1* x1) {
    x1->m0 = &data_1c212c0;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

}
// family 0x0df01e0 _ZN3per9at_df01e08C_df01e08f_df01e0Ev
// family 0x0df0360 _ZN3per9at_df03608C_df03608f_df0360Ev
// family 0x0df1cd0 _ZN3per9at_df1cd08C_df1cd08f_df1cd0Ev
// family 0x0df2070 _ZN3per9at_df20708f_df2070Ev
// family 0x0df2950 _ZN3per9at_df29508C_df29508f_df2950EjPvj
// family 0x0df2cd0 _ZN3per9at_df2cd08C_df2cd08f_df2cd0EPv
// family 0x0df2d20 _ZN3per9at_df2d208f_df2d20EPvPNS0_10C_df2d20_1E
// family 0x0df3360 _ZN3per9at_df33608f_df3360EPvPNS0_10C_df3360_1E
// family 0x0df39b0 _ZN3per9at_df39b08C_df39b08f_df39b0Ev
// family 0x0df4960 _ZN3per9at_df49608C_df49608f_df4960Ej
// family 0x0df4f30 _ZN3per9at_df4f308C_df4f308f_df4f30EPNS0_10C_df4f30_4EjPvS4_
// family 0x0df5710 _ZN3per9at_df57108C_df57108f_df5710Ejj
// family 0x0df59f0 _ZN3per9at_df59f08C_df59f08f_df59f0Ev
// family 0x0df5fc0 _ZN3per9at_df5fc08C_df5fc08f_df5fc0Ev
// family 0x0df62d0 _ZN3per9at_df62d08C_df62d08f_df62d0Ev
// family 0x0df65a0 _ZN3per9at_df65a08C_df65a08f_df65a0Ev
// family 0x0df6870 _ZN3per9at_df68708C_df68708f_df6870Ev
// family 0x0df8000 _ZN3per9at_df80008C_df80008f_df8000Ev
// family 0x0df84a0 _ZN3per9at_df84a08f_df84a0Emj
// family 0x0df8670 _ZN3per9at_df86708f_df8670EPv
// family 0x0df8f10 _ZN3per9at_df8f108C_df8f108f_df8f10Ev
// family 0x0df8fa0 _ZN3per9at_df8fa08f_df8fa0Ev
// family 0x0dfacb0 _ZN3per9at_dfacb08C_dfacb08f_dfacb0Ev
// family 0x0dfbbd0 _ZN3per9at_dfbbd08C_dfbbd08f_dfbbd0EPNS0_10C_dfbbd0_2E
// family 0x0dfc3e0 _ZN3per9at_dfc3e08f_dfc3e0Ev
// family 0x0dfc460 _ZN3per9at_dfc4608C_dfc4608f_dfc460Ev
// family 0x0dfc5d0 _ZN3per9at_dfc5d08C_dfc5d08f_dfc5d0Ev
// family 0x0dfcc90 _ZN3per9at_dfcc908C_dfcc908f_dfcc90Ev
// family 0x0dfcd30 _ZN3per9at_dfcd308f_dfcd30Ej
// family 0x0dfd3f0 _ZN3per9at_dfd3f08C_dfd3f08f_dfd3f0Ev
// family 0x0dfdd60 _ZN3per9at_dfdd608C_dfdd608f_dfdd60Ev
// family 0x0dfde30 _ZN3per9at_dfde308C_dfde308f_dfde30EPv
// family 0x0dfeb10 _ZN3per9at_dfeb108C_dfeb108f_dfeb10EPNS0_10C_dfeb10_2E
// family 0x0dfec50 _ZN3per9at_dfec508C_dfec508f_dfec50EPNS0_10C_dfec50_1E
// family 0x0dff040 _ZN3per9at_dff0408C_dff0408f_dff040Ev
// family 0x0dff190 _ZN3per9at_dff1908C_dff1908f_dff190EPv
// family 0x0dff2e0 _ZN3per9at_dff2e08C_dff2e08f_dff2e0Ev
// family 0x0dff2f0 _ZN3per9at_dff2f08C_dff2f08f_dff2f0Ev
// family 0x0dff380 _ZN3per9at_dff3808f_dff380EPNS0_10C_dff380_0E
// family 0x0dff3a0 _ZN3per9at_dff3a08f_dff3a0EPNS0_10C_dff3a0_0E
// family 0x0dff3e0 _ZN3per9at_dff3e08f_dff3e0EPNS0_10C_dff3e0_0E
// family 0x0dff420 _ZN3per9at_dff4208f_dff420EPNS0_10C_dff420_0EPNS0_10C_dff420_1E
// family 0x0dff5b0 _ZN3per9at_dff5b08C_dff5b08f_dff5b0Ev
// family 0x0dff5c0 _ZN3per9at_dff5c08C_dff5c08f_dff5c0Ev
// family 0x0dff5f0 _ZN3per9at_dff5f08f_dff5f0EPNS0_10C_dff5f0_0E
// family 0x0dff610 _ZN3per9at_dff6108f_dff610EPNS0_10C_dff610_0E
// family 0x0dff690 _ZN3per9at_dff6908C_dff6908f_dff690Ev
// family 0x0dff6d0 _ZN3per9at_dff6d08C_dff6d08f_dff6d0Ev
// family 0x0dffdb0 _ZN3per9at_dffdb08C_dffdb08f_dffdb0EPNS0_10C_dffdb0_2E
// family 0x0dffef0 _ZN3per9at_dffef08C_dffef08f_dffef0EPNS0_10C_dffef0_1E
