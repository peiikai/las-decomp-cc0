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
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Free(void*) noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_10b00d0 {
struct C_10b00d0_0 {
    C_10b00d0_0() {}
    C_10b00d0_0(const C_10b00d0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16d6240;
C_10b00d0_0 f_10b00d0() {
    C_10b00d0_0 result;
    result.m0 = &data_16d6240;
    result.m8 = 5;
    return result;
}
}

namespace at_10b04a0 {
struct C_10b04a0;
struct C_10b04a0_1;
struct C_10b04a0 {
    void f_10b04a0();
    char _0[0x18];
    C_10b04a0_1* m18;
};
struct C_10b04a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern nn::mem::StandardAllocator data_1ccf668;
LOCAL void C_10b04a0::f_10b04a0() {
    C_10b04a0_1* x19_1 = m18;
    x19_1->v2();
    data_1ccf668.Free(x19_1);
}
}

namespace at_10b0520 {
struct C_10b0520;
struct C_10b0520_1;
struct C_10b0520 {
    void f_10b0520();
    char _0[0x18];
    C_10b0520_1* m18;
};
struct C_10b0520_1 {
    void sub_10c4a40();
};
extern nn::mem::StandardAllocator data_1ccf668;
LOCAL void C_10b0520::f_10b0520() {
    C_10b0520_1* x19_1 = m18;
    x19_1->sub_10c4a40();
    data_1ccf668.Free(x19_1);
}
}

namespace at_10b0570 {
struct C_10b0570 {
    unsigned f_10b0570();
    char _0[0x2c];
    float m2c;
    char _30[0x8];
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    char _4c[0x1c];
    void* m68;
    char _70[0x10];
    unsigned m80;
    float m84;
    float m88;
    float m8c;
};
unsigned C_10b0570::f_10b0570() {
    if (m80 <= 1) {
        if (!(m44 < 0.0f)) {
            if (!(m48 < 1.0f)) {
                if (!(m40 < 0.0f)) {
                    if (!(m2c < 0.0f)) {
                        float s0_5 = m3c;
                        if (!(s0_5 < 0.0f)) {
                            if (!(m38 <= 0.0f)) {
                                if (m68) {
                                    float s1_3 = m84;
                                    if (!(s1_3 <= 0.0f)) {
                                        if (!(m88 <= 0.0f)) {
                                            if (!(m8c <= 0.0f)) {
                                                return !(s0_5 > s1_3 + s1_3);
                                            }
                                            return 0;
                                        }
                                        return 0;
                                    }
                                    return 0;
                                }
                                return 0;
                            }
                            return 0;
                        }
                        return 0;
                    }
                    return 0;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}

namespace at_10b0680 {
struct C_10b0680 {
    void f_10b0680();
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
    unsigned long m20;
    unsigned long m28;
    void* m30;
    unsigned long m38;
    unsigned long m40;
    float m48;
    char _4c[0x4];
    void* m50;
    void* m58;
    unsigned m60;
    char _64[0x4];
    void* m68;
    unsigned char m70;
    char _71[0x7];
    void* m78;
    char _80[0x4];
    float m84;
    float m88;
    float m8c;
};
void C_10b0680::f_10b0680() {
    m18 = nullptr;
    m20 = 0x3f80000000000000ul;
    m38 = 0x3f0000003dcccccdul;
    m40 = 0x3f4ccccd41200000ul;
    m48 = 1.5f;
    m8 = nullptr;
    m10 = nullptr;
    m78 = nullptr;
    m68 = nullptr;
    m60 = 0;
    m28 = 0x3f34fdf400000000ul;
    m30 = nullptr;
    m70 = 1;
    m84 = 1.0f;
    m88 = 0.5f;
    m8c = 0.5f;
    m50 = nullptr;
    m58 = nullptr;
}
}

namespace at_10b06f0 {
struct C_10b06f0 {
    unsigned f_10b06f0();
    char _0[0x2c];
    float m2c;
    char _30[0x8];
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    char _4c[0x1c];
    void* m68;
    char _70[0x10];
    unsigned m80;
    float m84;
    float m88;
};
unsigned C_10b06f0::f_10b06f0() {
    if (m80 <= 1) {
        if (!(m44 < 0.0f)) {
            if (!(m48 < 1.0f)) {
                if (!(m40 < 0.0f)) {
                    if (!(m2c < 0.0f)) {
                        float s0_5 = m3c;
                        if (!(s0_5 < 0.0f)) {
                            if (!(m38 <= 0.0f)) {
                                if (m68) {
                                    float s1_3 = m84;
                                    if (!(s1_3 <= 0.0f)) {
                                        float s2_1 = m88;
                                        if (!(s2_1 <= 0.0f)) {
                                            return !(s0_5 > s1_3 + s1_3 + s2_1);
                                        }
                                        return 0;
                                    }
                                    return 0;
                                }
                                return 0;
                            }
                            return 0;
                        }
                        return 0;
                    }
                    return 0;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}

namespace at_10b07e0 {
struct C_10b07e0 {
    void f_10b07e0();
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
    unsigned long m20;
    unsigned long m28;
    void* m30;
    unsigned long m38;
    unsigned long m40;
    float m48;
    char _4c[0x4];
    void* m50;
    void* m58;
    unsigned m60;
    char _64[0x4];
    void* m68;
    unsigned char m70;
    char _71[0x7];
    void* m78;
    char _80[0x4];
    unsigned m84;
    unsigned m88;
    unsigned m8c;
};
void C_10b07e0::f_10b07e0() {
    m18 = nullptr;
    m20 = 0x3f80000000000000ul;
    m38 = 0x3f0000003dcccccdul;
    m40 = 0x3f4ccccd41200000ul;
    m48 = 1.5f;
    m8 = nullptr;
    m10 = nullptr;
    m78 = nullptr;
    m68 = nullptr;
    m60 = 0;
    m84 = 0;
    m88 = 0;
    m8c = 0;
    m28 = 0x3f34fdf400000000ul;
    m30 = nullptr;
    m70 = 1;
    m50 = nullptr;
    m58 = nullptr;
}
}

namespace at_10b09b0 {
struct C_10b09b0;
struct C_10b09b0_1;
struct C_10b09b0_2;
struct C_10b09b0_3;
struct C_10b09b0 {
    C_10b09b0_1 f_10b09b0(C_10b09b0_3* x1);
    char _0[0x8];
    void* m8;
};
struct C_10b09b0_1 {
    C_10b09b0_1() {}
    C_10b09b0_1(const C_10b09b0_1&);
    unsigned char m0;
};
struct C_10b09b0_2 {
    unsigned char m0;
    char _1[0x7];
};
struct C_10b09b0_3 {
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
    virtual void* v20(void*);
};
void lib_placedv_3(void*, void*, void*) __asm__("placedv:3");
C_10b09b0_1 C_10b09b0::f_10b09b0(C_10b09b0_3* x1) {
    C_10b09b0_1 result;
    C_10b09b0_2 fr8;
    put<3, unsigned long>(&fr8, m8, (unsigned long)x1->v20(x1));
    result.m0 = fr8.m0;
    return result;
}
}

namespace at_10b0a10 {
struct C_10b0a10_0 {
    C_10b0a10_0() {}
    C_10b0a10_0(const C_10b0a10_0&);
    unsigned char m0;
};
C_10b0a10_0 f_10b0a10() {
    C_10b0a10_0 result;
    result.m0 = 0;
    return result;
}
}

namespace at_10b10d0 {
struct C_10b10d0;
struct C_10b10d0_1;
struct C_10b10d0 {
    void f_10b10d0();
    void* m0;
    char _8[0x18];
    C_10b10d0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_10b10d0_1 {
    void sub_10b0160();
};
extern char data_1c4fa08;
void C_10b10d0::f_10b10d0() {
    m0 = &data_1c4fa08;
    m38.~recursive_mutex();
    m20->sub_10b0160();
    ::operator delete(this);
}
}

namespace at_10b1d20 {
struct C_10b1d20;
struct C_10b1d20_1;
struct C_10b1d20 {
    void f_10b1d20();
    void* m0;
    char _8[0x18];
    C_10b1d20_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_10b1d20_1 {
    void sub_10b00f0();
};
extern char data_1c4f960;
void C_10b1d20::f_10b1d20() {
    m0 = &data_1c4f960;
    m38.~recursive_mutex();
    m20->sub_10b00f0();
    ::operator delete(this);
}
}

namespace at_10b2da0 {
struct C_10b2da0;
struct C_10b2da0_1;
struct C_10b2da0_2;
struct C_10b2da0_3;
struct C_10b2da0 {
    unsigned f_10b2da0(C_10b2da0_1* x1, C_10b2da0_2* x2);
    char _0[0x8];
    C_10b2da0_3* m8;
};
struct C_10b2da0_1 {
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
    virtual void* v20(void*, void*);
};
struct C_10b2da0_2 {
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
    virtual void* v20();
};
struct C_10b2da0_3 {
    virtual void v0();
    virtual void v1();
    virtual unsigned v2(void*, void*);
};
unsigned C_10b2da0::f_10b2da0(C_10b2da0_1* x1, C_10b2da0_2* x2) {
    void* x20_1 = x1->v20(x1, x2);
    void* x0_4 = x2->v20();
    if (x20_1 && x0_4) {
        return m8->v2(x20_1, x0_4);
    }
    return 0;
}
}

namespace at_10b2ff0 {
struct C_10b2ff0_1;
struct C_10b2ff0_2;
struct C_10b2ff0;
struct C_10b2ff0_1 {
};
struct C_10b2ff0_2 {
};
struct C_10b2ff0 {
    void sub_10badc0();
    void sub_10bdc60(unsigned, void*, void*);
    void f_10b2ff0();
    char _0[0x270];
    C_10b2ff0_1 m270;
    char _271[0xf];
    C_10b2ff0_2 m280;
    char _281[0x1f];
    unsigned char m2a0;
};
void C_10b2ff0::f_10b2ff0() {
    sub_10bdc60(m2a0, &m270, &m280);
    sub_10badc0();
}
}

namespace at_10b3480 {
struct C_10b3480;
struct C_10b3480_2;
struct C_10b3480_1;
struct C_10b3480 {
    void sub_10babe0();
    void f_10b3480();
    C_10b3480_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x1c8];
    Owner* m318;
};
struct C_10b3480_2 {
};
struct C_10b3480_1 {
    char _0[0xf8];
    C_10b3480_2 mf8;
};
extern C_10b3480_1 data_1c4fd68;
void C_10b3480::f_10b3480() {
    Owner* x20_1 = m318;
    m0 = &data_1c4fd68;
    m148 = &data_1c4fd68.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
}
}

namespace at_10b37b0 {
struct C_10b37b0;
struct C_10b37b0_1;
struct C_10b37b0 {
    void sub_10bb140();
    void f_10b37b0();
    char _0[0x310];
    void* m310;
    C_10b37b0_1* m318;
};
struct C_10b37b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_10b37b0::f_10b37b0() {
    sub_10bb140();
    C_10b37b0_1* x19_1 = m318;
    m310 = nullptr;
    m318 = nullptr;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_10b40c0 {
struct C_10b40c0;
struct C_10b40c0_1;
struct C_10b40c0_2;
struct C_10b40c0 {
    void* sub_10b9b20(void*, void*);
    void* f_10b40c0(void* x1, void* x2, C_10b40c0_1* x3);
    void* m0;
    char _8[0x140];
    void* m148;
    char _150[0x120];
    void* m270;
    unsigned char m278;
    char _279[0x7];
    void* m280;
    unsigned long m288;
    unsigned m290;
    char _294[0x4];
    unsigned char m298;
    unsigned char m299;
    char _29a[0x6];
    void* m2a0;
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    void* m2c8;
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    void* m308;
    void* m310;
    void* m318;
};
struct C_10b40c0_1 {
    char _0[0x10];
    C_10b40c0_2* m10;
    char _18[0x10];
    unsigned char m28;
    unsigned char m29;
    char _2a[0x6];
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
};
struct C_10b40c0_2 {
    char _0[0x4];
    unsigned m4;
    unsigned m8;
};
extern char data_1c4fed0;
extern char data_1c50b20;
void* C_10b40c0::f_10b40c0(void* x1, void* x2, C_10b40c0_1* x3) {
    void* x0_1 = sub_10b9b20(x1, x2);
    m278 = 2;
    m288 = 2;
    m280 = &m288;
    m0 = &data_1c4fed0;
    m290 = 0;
    m270 = &data_1c50b20;
    m148 = ((char*)&data_1c4fed0 + 248);
    *(unsigned*)((char*)this + 652) = x3->m10->m4;
    m290 = x3->m10->m8;
    m298 = x3->m28;
    m299 = x3->m29;
    m2a8 = x3->m38;
    void* x8_11 = x3->m48;
    m2c8 = x3->m58;
    m2b8 = x8_11;
    void* x8_12 = x3->m68;
    m2e8 = x3->m78;
    m2d8 = x8_12;
    void* x8_13 = x3->m88;
    m308 = x3->m98;
    m2f8 = x8_13;
    m2a0 = x3->m30;
    void* x8_15 = x3->m40;
    m2c0 = x3->m50;
    m2b0 = x8_15;
    void* x8_16 = x3->m60;
    m2e0 = x3->m70;
    m2d0 = x8_16;
    void* x8_17 = x3->m80;
    m300 = x3->m90;
    m2f0 = x8_17;
    m318 = nullptr;
    m310 = nullptr;
    return x0_1;
}
}

namespace at_10b41c0 {
struct C_10b41c0;
struct C_10b41c0_2;
struct C_10b41c0_1;
struct C_10b41c0 {
    void sub_10babe0();
    void f_10b41c0();
    C_10b41c0_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x1c8];
    Owner* m318;
};
struct C_10b41c0_2 {
};
struct C_10b41c0_1 {
    char _0[0xf8];
    C_10b41c0_2 mf8;
};
extern C_10b41c0_1 data_1c4fed0;
void C_10b41c0::f_10b41c0() {
    Owner* x20_1 = m318;
    m0 = &data_1c4fed0;
    m148 = &data_1c4fed0.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
}
}

namespace at_10b4230 {
struct C_10b4230;
struct C_10b4230_2;
struct C_10b4230_1;
struct C_10b4230 {
    void sub_10babe0();
    void f_10b4230();
    C_10b4230_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x1c8];
    Owner* m318;
};
struct C_10b4230_2 {
};
struct C_10b4230_1 {
    char _0[0xf8];
    C_10b4230_2 mf8;
};
extern C_10b4230_1 data_1c4fed0;
void C_10b4230::f_10b4230() {
    Owner* x20_1 = m318;
    m0 = &data_1c4fed0;
    m148 = &data_1c4fed0.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
    ::operator delete(this);
}
}

namespace at_10b4a10 {
struct C_10b4a10;
struct C_10b4a10_1;
struct C_10b4a10 {
    void f_10b4a10();
    void* m0;
    char _8[0x1c8];
    Owner* m1d0;
};
struct C_10b4a10_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c4fed0;
void C_10b4a10::f_10b4a10() {
    C_10b4a10_1* x19_1 = (C_10b4a10_1*)((char*)this - 328);
    x19_1->m0 = &data_1c4fed0;
    Owner* x20_1 = m1d0;
    m0 = ((char*)&data_1c4fed0 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
}
}

namespace at_10b4a80 {
struct C_10b4a80;
struct C_10b4a80_1;
struct C_10b4a80 {
    void f_10b4a80();
    void* m0;
    char _8[0x1c8];
    Owner* m1d0;
};
struct C_10b4a80_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c4fed0;
void C_10b4a80::f_10b4a80() {
    C_10b4a80_1* x19_1 = (C_10b4a80_1*)((char*)this - 328);
    x19_1->m0 = &data_1c4fed0;
    Owner* x20_1 = m1d0;
    m0 = ((char*)&data_1c4fed0 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
    ::operator delete(x19_1);
}
}

namespace at_10b5350 {
struct C_10b5350;
struct C_10b5350_1;
struct C_10b5350_2;
struct C_10b5350 {
    void f_10b5350();
    char _0[0xf8];
    C_10b5350_1* mf8;
    char _100[0x50];
    void* m150;
    C_10b5350_2* m158;
    char _160[0x10];
    void* m170;
    char _178[0x58];
    unsigned m1d0;
};
struct C_10b5350_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_10b5350_2 {
    virtual void v0();
};
extern nn::mem::StandardAllocator data_1ccf668;
void C_10b5350::f_10b5350() {
    unsigned x1_1 = m1d0;
    C_10b5350_1* x0_1 = mf8;
    [&]() INLINE noexcept { x0_1->v5(x1_1); }();
    C_10b5350_2* x20_1 = m158;
    m158 = nullptr;
    if (x20_1) {
        x20_1->v0();
        data_1ccf668.Free(x20_1);
    }
    void* x1_3 = m150;
    m150 = nullptr;
    if (x1_3) {
        data_1ccf668.Free(x1_3);
    }
    m170 = nullptr;
}
}

namespace at_10b5bd0 {
struct C_10b5bd0 {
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
    virtual void v19(unsigned, void*);
    void f_10b5bd0(void* x1);
};
void C_10b5bd0::f_10b5bd0(void* x1) {
    v19(0, x1);
}
}

namespace at_10b5e30 {
struct C_10b5e30;
struct C_10b5e30_1;
struct C_10b5e30_2;
struct C_10b5e30 {
    unsigned long f_10b5e30();
    char _0[0x158];
    C_10b5e30_1* m158;
};
struct C_10b5e30_1 {
    char _0[0x38];
    C_10b5e30_2* m38;
};
struct C_10b5e30_2 {
    char _0[0x20];
    unsigned char m20;
};
unsigned long C_10b5e30::f_10b5e30() {
    return (unsigned long)m158->m38->m20;
}
}

namespace at_10b6480 {
struct C_10b6480;
struct C_10b6480_1;
struct C_10b6480_2;
struct C_10b6480 {
    void f_10b6480();
    char _0[0x150];
    C_10b6480_1* m150;
};
struct C_10b6480_1 {
    char _0[0x10];
    C_10b6480_2* m10;
};
struct C_10b6480_2 {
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
};
void C_10b6480::f_10b6480() {
    m150->m10->v16();
}
}

namespace at_10b64a0 {
struct C_10b64a0;
struct C_10b64a0_1;
struct C_10b64a0_2;
struct C_10b64a0 {
    void f_10b64a0();
    char _0[0x150];
    C_10b64a0_1* m150;
};
struct C_10b64a0_1 {
    char _0[0x10];
    C_10b64a0_2* m10;
};
struct C_10b64a0_2 {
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
};
void C_10b64a0::f_10b64a0() {
    m150->m10->v17();
}
}

namespace at_10b6620 {
struct C_10b6620;
struct C_10b6620_1;
struct C_10b6620_2;
struct C_10b6620_3;
struct C_10b6620_4;
struct C_10b6620 {
    void f_10b6620(unsigned p1) noexcept;
    char _0[0x10];
    C_10b6620_4* m10;
};
struct C_10b6620_1 {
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
};
struct C_10b6620_2 {
    void* m0;
};
struct C_10b6620_3 {
    char _0[0x18];
    C_10b6620_1* m18;
};
struct C_10b6620_4 {
    char _0[0x38];
    unsigned long m38;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_10b6620_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void C_10b6620::f_10b6620(unsigned p1) noexcept {
    C_10b6620_1* x0_1;
    C_10b6620_2* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (p1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x0_1 = (*(C_10b6620_3**)((char*)((char*)m10->m38 + ((unsigned long)p1 << 4)) + 40))->m18;
    [&]() INLINE noexcept { x0_1->v23(); }();
}
}

namespace at_10b66f0 {
struct C_10b66f0;
struct C_10b66f0_1;
struct C_10b66f0_2;
struct C_10b66f0 {
    unsigned long f_10b66f0();
    char _0[0x10];
    C_10b66f0_1* m10;
};
struct C_10b66f0_1 {
    char _0[0x38];
    C_10b66f0_2* m38;
};
struct C_10b66f0_2 {
    char _0[0x20];
    unsigned char m20;
};
unsigned long C_10b66f0::f_10b66f0() {
    return (unsigned long)m10->m38->m20;
}
}

namespace at_10b6700 {
struct C_10b6700;
struct C_10b6700_1;
struct C_10b6700_2;
struct C_10b6700 {
    unsigned long f_10b6700(unsigned p1) noexcept;
    char _0[0x10];
    C_10b6700_2* m10;
};
struct C_10b6700_1 {
    void* m0;
};
struct C_10b6700_2 {
    char _0[0x38];
    unsigned long m38;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_10b6700_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long C_10b6700::f_10b6700(unsigned p1) noexcept {
    C_10b6700_1* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (p1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)m10->m38 + ((unsigned long)p1 << 4)) + 40);
}
}

namespace at_10b7750 {
struct C_10b7750;
struct C_10b7750_1;
struct C_10b7750_2;
struct C_10b7750_3;
struct C_10b7750_4;
struct C_10b7750_5;
struct C_10b7750_6;
struct C_10b7750_7;
struct C_10b7750_8;
struct C_10b7750_9;
struct C_10b7750 {
    C_10b7750_1 f_10b7750(C_10b7750_6* x1, C_10b7750_7* x2);
    char _0[0x8];
    C_10b7750_3* m8;
};
struct C_10b7750_1 {
    C_10b7750_1() {}
    C_10b7750_1(const C_10b7750_1&);
    unsigned char m0;
};
struct C_10b7750_2 {
    char _0[0x18];
    void* m18;
    char _20[0x10];
    unsigned char m30;
    unsigned char m31;
};
struct C_10b7750_3 {
    char _0[0x1d8];
    void* m1d8;
    void* m1e0;
    char _1e8[0xa2];
    unsigned char m28a;
};
struct C_10b7750_4 {
    char _0[0x18];
    C_10b7750_8* m18;
};
struct C_10b7750_5 {
    char _0[0x18];
    void* m18;
};
struct C_10b7750_6 {
    C_10b7750_2* m0;
};
struct C_10b7750_7 {
    char _0[0x18];
    C_10b7750_9* m18;
};
struct C_10b7750_8 {
    void* m0;
};
struct C_10b7750_9 {
    void* m0;
};
C_10b7750_1 C_10b7750::f_10b7750(C_10b7750_6* x1, C_10b7750_7* x2) {
    C_10b7750_1 result;
    C_10b7750_2* x10_1 = x1->m0;
    if (x10_1->m30 != 0) {
        C_10b7750_3* x11_1 = m8;
        void* x12_1 = x11_1->m1e0;
        unsigned x9_2 = x10_1->m31;
        if (x11_1->m1d8 == x12_1 || (*(C_10b7750_4**)((char*)x12_1 - 24))->m18->m0 != x2->m18->m0 || (*(C_10b7750_5**)((char*)x12_1 - 40))->m18 != x10_1->m18 || x11_1->m28a != 0) {
            result.m0 = x9_2;
            return result;
        }
        result.m0 = 2;
        return result;
    }
    result.m0 = 2;
    return result;
}
}

namespace at_10b77c0 {
struct C_10b77c0_0 {
    C_10b77c0_0() {}
    C_10b77c0_0(const C_10b77c0_0&);
    unsigned char m0;
};
C_10b77c0_0 f_10b77c0() {
    C_10b77c0_0 result;
    result.m0 = 2;
    return result;
}
}

namespace at_10b77d0 {
struct C_10b77d0;
struct C_10b77d0_1;
struct C_10b77d0_2;
struct C_10b77d0_3;
struct C_10b77d0_4;
struct C_10b77d0 {
    void sub_00a9270();
    void f_10b77d0();
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    C_10b77d0_4* m158;
    char _160[0x8];
    Owner* m168;
    char _170[0x68];
    C_10b77d0_3* m1d8;
    C_10b77d0_3* m1e0;
    char _1e8[0x8];
    C_10b77d0_1* m1f0;
    C_10b77d0_1* m1f8;
    char _200[0x8];
    void* m208;
    void* m210;
};
struct C_10b77d0_1 {
    char _0[0x8];
    C_10b77d0_2* m8;
    char _10[0x40];
    Owner* m50;
    char _58[0x8];
};
struct C_10b77d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_10b77d0_3 {
    char _0[0x8];
    Owner* m8;
    char _10[0x40];
    Owner* m50;
    char _58[0x8];
    Owner* m60;
    char _68[0x8];
};
struct C_10b77d0_4 {
    virtual void v0();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1c50038;
extern char data_1c501f0;
extern nn::mem::StandardAllocator data_1ccf668;
void C_10b77d0::f_10b77d0() {
    C_10b77d0_1* x8_10;
    m0 = &data_1c501f0;
    m148 = ((char*)&data_1c501f0 + 256);
    void* x0_1 = m208;
    if (x0_1) {
        m210 = x0_1;
        ::operator delete(x0_1);
    }
    C_10b77d0_1* x21_1 = m1f0;
    if (x21_1) {
        C_10b77d0_1* x22_1 = m1f8;
        if (x22_1 != x21_1) {
            do {
                Owner* x20_2 = x22_1[-1].m50;
                if (x20_2) {
                    x20_2->__release_shared();
                }
                C_10b77d0_2* x20_3 = x22_1[-1].m8;
                x8_10 = x22_1 - 1;
                if (x20_3 && !__atomic_fetch_sub((unsigned long*)((char*)x20_3 + 8), 1, __ATOMIC_ACQ_REL)) {
                    x20_3->v2();
                    ((Owner*)x20_3)->__release_weak();
                    x8_10 = x8_10;
                }
                x22_1 = x8_10;
            } while (x8_10 != x21_1);
        }
        C_10b77d0_1* x0_9 = m1f0;
        m1f8 = x21_1;
        ::operator delete(x0_9);
    }
    C_10b77d0_3* x21_2 = m1d8;
    if (x21_2) {
        C_10b77d0_3* x22_2 = m1e0;
        while (x22_2 != x21_2) {
            x22_2 = x22_2 - 1;
            Owner* x20_4 = x22_2->m60;
            if (x20_4) {
                x20_4->__release_shared();
            }
            Owner* x20_5 = x22_2->m50;
            if (x20_5) {
                x20_5->__release_shared();
            }
            Owner* x20_6 = x22_2->m8;
            if (x20_6) {
                x20_6->__release_shared();
            }
        }
        C_10b77d0_3* x0_10 = m1d8;
        m1e0 = x21_2;
        ::operator delete(x0_10);
    }
    Owner* x0_2 = m168;
    m0 = &data_1c50038;
    m148 = ((char*)&data_1c50038 + 256);
    if (x0_2) {
        x0_2->__release_weak();
    }
    C_10b77d0_4* x20_1 = m158;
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

namespace at_10b7a80 {
struct C_10b7a80;
struct C_10b7a80_1;
struct C_10b7a80_2;
struct C_10b7a80_3;
struct C_10b7a80_4;
struct C_10b7a80_5;
struct C_10b7a80 {
    void sub_10b5190();
    void f_10b7a80();
    char _0[0x158];
    C_10b7a80_5* m158;
    char _160[0xc8];
    C_10b7a80* m228;
};
struct C_10b7a80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*);
};
struct C_10b7a80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_10b7a80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*);
};
struct C_10b7a80_4 {
    void* m0;
    C_10b7a80* m8;
    char _10[0x10];
    C_10b7a80_2* m20;
    char _28[0x8];
};
struct C_10b7a80_5 {
    char _0[0x80];
    C_10b7a80_1* m80;
    char _88[0x50];
    C_10b7a80_3* md8;
};
extern char data_1c50390;
extern char data_1c503d8;
void C_10b7a80::f_10b7a80() {
    C_10b7a80_1* x0_1;
    C_10b7a80_2* x0_2p;
    C_10b7a80_3* x0_3;
    C_10b7a80_2* x0_4p;
    C_10b7a80_4 fr0;
    sub_10b5190();
    fr0.m0 = &data_1c50390;
    fr0.m8 = this;
    fr0.m20 = (C_10b7a80_2*)&fr0;
    x0_1 = m158->m80;
    {
    auto c10_ = [&]() INLINE {
        C_10b7a80_2* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x0_1->v4(&fr0);
    c10.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    fr0.m0 = &data_1c503d8;
    fr0.m8 = this;
    fr0.m20 = (C_10b7a80_2*)&fr0;
    x0_3 = m158->md8;
    {
    auto c11_ = [&]() INLINE {
        C_10b7a80_2* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3->v4(&fr0);
    c11.on = false;
    }
    x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    m228 = this;
}
}

namespace at_10b7b90 {
struct C_10b7b90;
struct C_10b7b90_1;
struct C_10b7b90_2;
struct C_10b7b90 {
    void sub_10b8cd0();
    void f_10b7b90();
    char _0[0xf8];
    C_10b7b90_2* mf8;
    char _100[0x50];
    void* m150;
    C_10b7b90_1* m158;
    char _160[0x10];
    void* m170;
    char _178[0x58];
    unsigned m1d0;
};
struct C_10b7b90_1 {
    virtual void v0();
};
struct C_10b7b90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
extern nn::mem::StandardAllocator data_1ccf668;
void C_10b7b90::f_10b7b90() {
    sub_10b8cd0();
    [&]() INLINE noexcept { mf8->v5(m1d0); }();
    C_10b7b90_1* x20_1 = m158;
    m158 = nullptr;
    if (x20_1) {
        x20_1->v0();
        data_1ccf668.Free(x20_1);
    }
    void* x1_3 = m150;
    m150 = nullptr;
    if (x1_3) {
        data_1ccf668.Free(x1_3);
    }
    m170 = nullptr;
}
}

namespace at_10b8c60 {
struct C_10b8c60;
struct C_10b8c60_1;
struct C_10b8c60 {
    void f_10b8c60(C_10b8c60_1* x1);
    char _0[0x1a0];
    void* m1a0;
    void* m1a8;
    char _1b0[0xc0];
    float m270;
};
struct C_10b8c60_1 {
    void* m0;
    void* m8;
};
void C_10b8c60::f_10b8c60(C_10b8c60_1* x1) {
    m270 = (*(float*)((char*)x1 + 4) <= 0.0f ? -1.0f : 1.0f);
    m1a8 = x1->m8;
    m1a0 = x1->m0;
}
}

namespace at_10b8cd0 {
struct C_10b8cd0;
struct C_10b8cd0_1;
struct C_10b8cd0_2;
struct C_10b8cd0 {
    void f_10b8cd0();
    char _0[0x1d8];
    C_10b8cd0_1* m1d8;
    C_10b8cd0_1* m1e0;
    char _1e8[0x8];
    C_10b8cd0_2* m1f0;
    C_10b8cd0_2* m1f8;
};
struct C_10b8cd0_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x40];
    Owner* m50;
    char _58[0x8];
    Owner* m60;
    char _68[0x8];
};
struct C_10b8cd0_2 {
    char _0[0x8];
    Owner* m8;
    char _10[0x40];
    Owner* m50;
    char _58[0x8];
};
void C_10b8cd0::f_10b8cd0() {
    C_10b8cd0_1* x21_1 = m1d8;
    C_10b8cd0_1* x22_1 = m1e0;
    while (x22_1 != x21_1) {
        x22_1 = x22_1 - 1;
        Owner* x20_1 = x22_1->m60;
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x20_2 = x22_1->m50;
        if (x20_2) {
            x20_2->__release_shared();
        }
        Owner* x20_3 = x22_1->m8;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    m1e0 = x21_1;
    C_10b8cd0_2* x21_2 = m1f0;
    C_10b8cd0_2* x22_2 = m1f8;
    while (x22_2 != x21_2) {
        x22_2 = x22_2 - 1;
        Owner* x20_4 = x22_2->m50;
        if (x20_4) {
            x20_4->__release_shared();
        }
        Owner* x20_5 = x22_2->m8;
        if (x20_5) {
            x20_5->__release_shared();
        }
    }
    m1f8 = x21_2;
}
}

namespace at_10b9e40 {
struct C_10b9e40;
struct C_10b9e40_1;
struct C_10b9e40 {
    void f_10b9e40();
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_10b9e40_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_10b9e40_1 {
    void sub_10b9da0();
};
extern char data_1c50588;
extern char data_1c505a0;
extern char data_1c505e8;
void C_10b9e40::f_10b9e40() {
    m0 = &data_1c505a0;
    m38.~recursive_mutex();
    m20->sub_10b9da0();
    m0 = &data_1c505e8;
    m8 = &data_1c50588;
    m10 = nullptr;
}
}

namespace at_10b9e90 {
struct C_10b9e90;
struct C_10b9e90_1;
struct C_10b9e90 {
    void f_10b9e90();
    void* m0;
    char _8[0x18];
    C_10b9e90_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_10b9e90_1 {
    void sub_10b9da0();
};
extern char data_1c505a0;
void C_10b9e90::f_10b9e90() {
    m0 = &data_1c505a0;
    m38.~recursive_mutex();
    m20->sub_10b9da0();
    ::operator delete(this);
}
}

namespace at_10babe0 {
struct C_10babe0;
struct C_10babe0_1;
struct C_10babe0_2;
struct C_10babe0 {
    void sub_00a9270();
    void f_10babe0();
    void* m0;
    char _8[0x140];
    void* m148;
    char _150[0x8];
    Owner* m158;
    char _160[0x8];
    Owner* m168;
    char _170[0x8];
    Owner* m178;
    char _180[0x8];
    Owner* m188;
    char _190[0x8];
    Owner* m198;
    char _1a0[0x18];
    void* m1b8;
    void* m1c0;
    void* m1c8;
    char _1d0[0x8];
    C_10babe0_1* m1d8;
    char _1e0[0x10];
    std::__1::recursive_mutex m1f0;
    char _1f1[0x1f];
    void* m210;
    void* m218;
    void* m220;
    char _228[0x8];
    C_10babe0_2* m230;
    char _238[0x10];
    std::__1::recursive_mutex m248;
};
struct C_10babe0_1 {
    void sub_10b9da0();
};
struct C_10babe0_2 {
    void sub_10b9da0();
};
extern char data_1c50420;
extern char data_1c50588;
extern char data_1c505a0;
extern char data_1c505e8;
void C_10babe0::f_10babe0() {
    m0 = &data_1c50420;
    m148 = ((char*)&data_1c50420 + 248);
    m210 = &data_1c505a0;
    m248.~recursive_mutex();
    m230->sub_10b9da0();
    m210 = &data_1c505e8;
    m218 = &data_1c50588;
    m220 = nullptr;
    m1b8 = &data_1c505a0;
    m1f0.~recursive_mutex();
    m1d8->sub_10b9da0();
    Owner* x20_3 = m198;
    m1b8 = &data_1c505e8;
    m1c0 = &data_1c50588;
    m1c8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m188;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m178;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m168;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x0_5 = m158;
    if (x0_5) {
        x0_5->__release_weak();
    }
    sub_00a9270();
}
}

namespace at_10bb960 {
struct C_10bb960;
struct C_10bb960_1;
struct C_10bb960 {
    C_10bb960_1 f_10bb960();
    char _0[0x1a0];
    void* m1a0;
    void* m1a8;
};
struct C_10bb960_1 {
    C_10bb960_1() {}
    C_10bb960_1(const C_10bb960_1&);
    void* m0;
    void* m8;
};
C_10bb960_1 C_10bb960::f_10bb960() {
    C_10bb960_1 result;
    result.m0 = m1a0;
    result.m8 = m1a8;
    return result;
}
}

namespace at_10bc1d0 {
struct C_10bc1d0;
struct C_10bc1d0_1;
struct C_10bc1d0 {
    C_10bc1d0_1 f_10bc1d0();
    char _0[0x58];
    void* m58;
    void* m60;
};
struct C_10bc1d0_1 {
    C_10bc1d0_1() {}
    C_10bc1d0_1(const C_10bc1d0_1&);
    void* m0;
    void* m8;
};
C_10bc1d0_1 C_10bc1d0::f_10bc1d0() {
    C_10bc1d0_1 result;
    result.m0 = m58;
    result.m8 = m60;
    return result;
}
}

namespace at_10bd760 {
struct C_10bd760;
struct C_10bd760_1;
struct C_10bd760_2;
struct C_10bd760_3;
struct C_10bd760_4;
struct C_10bd760 {
    bool f_10bd760() noexcept;
    char _0[0x170];
    C_10bd760_2* m170;
    Owner* m178;
};
struct C_10bd760_1 {
    unsigned char m0;
    char _1[0x7];
};
struct C_10bd760_2 {
    virtual unsigned v0(void*);
    char _8[0x668];
    void* m670;
};
struct C_10bd760_3 {
    unsigned char m0;
};
struct C_10bd760_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placedv_13(void*, void*) __asm__("placedv:13");
extern char data_1b53138;
extern C_10bd760_3 data_1cab5b8;
extern __attribute__((aligned(8))) C_10bd760_4 data_1cab5c0;
bool C_10bd760::f_10bd760() noexcept {
    bool x0_11;
    C_10bd760_1 fr8;
    C_10bd760_2* x19_1 = m170;
    if (!((unsigned long)__atomic_load_n(&data_1cab5b8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab5b8) != 0) {
        data_1cab5c0.m0 = &data_1b53138;
        __cxa_guard_release(&data_1cab5b8);
    }
    if (!x19_1 || !(x19_1->v0(&data_1cab5c0) >> 0 & 1)) {
        x0_11 = 0;
    } else {
        Owner* x20_2 = m178;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__release_shared();
        }
        put<13>(&fr8, x19_1->m670);
        x0_11 = (fr8.m0 & 2) == 0;
    }
    return (bool)(x0_11 & 1);
}
}

namespace at_10be380 {
struct C_10be380;
struct C_10be380_1;
struct C_10be380_2;
struct C_10be380_3;
struct C_10be380 {
    void f_10be380();
    char _0[0x150];
    C_10be380_2* m150;
    Owner* m158;
    char _160[0x54];
    unsigned m1b4;
};
struct C_10be380_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_10be380_2 {
    char _0[0x290];
    C_10be380_3* m290;
};
struct C_10be380_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void C_10be380::f_10be380() {
    Owner* x0_1;
    C_10be380_1* x0_2;
    C_10be380_2* x8_2;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m1b4 == 0) {
        return;
    }
    x0_1 = m158;
    if (x0_1) {
        x0_2 = (C_10be380_1*)x0_1->lock();
        if (x0_2) {
            x8_2 = m150;
            if (x8_2) {
                cw.on = true;
                x8_2->m290->v5(m1b4);
                cw.on = false;
                m1b4 = 0;
            }
            if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                x0_2->v2();
                ((Owner*)x0_2)->__release_weak();
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_10be450 {
struct C_10be450;
struct C_10be450_2;
struct C_10be450_1;
struct C_10be450 {
    void sub_10babe0();
    void f_10be450();
    C_10be450_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x128];
    Owner* m278;
};
struct C_10be450_2 {
};
struct C_10be450_1 {
    char _0[0xf8];
    C_10be450_2 mf8;
};
extern C_10be450_1 data_1c506c0;
void C_10be450::f_10be450() {
    Owner* x20_1 = m278;
    m0 = &data_1c506c0;
    m148 = &data_1c506c0.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
}
}

namespace at_10be4c0 {
struct C_10be4c0;
struct C_10be4c0_2;
struct C_10be4c0_1;
struct C_10be4c0 {
    void sub_10babe0();
    void f_10be4c0();
    C_10be4c0_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x128];
    Owner* m278;
};
struct C_10be4c0_2 {
};
struct C_10be4c0_1 {
    char _0[0xf8];
    C_10be4c0_2 mf8;
};
extern C_10be4c0_1 data_1c506c0;
void C_10be4c0::f_10be4c0() {
    Owner* x20_1 = m278;
    m0 = &data_1c506c0;
    m148 = &data_1c506c0.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
    ::operator delete(this);
}
}

namespace at_10be910 {
struct C_10be910;
struct C_10be910_1;
struct C_10be910 {
    void sub_10bb140();
    void f_10be910();
    char _0[0x270];
    void* m270;
    C_10be910_1* m278;
};
struct C_10be910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_10be910::f_10be910() {
    sub_10bb140();
    C_10be910_1* x19_1 = m278;
    m270 = nullptr;
    m278 = nullptr;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_10bee30 {
struct C_10bee30;
struct C_10bee30_1;
struct C_10bee30 {
    void f_10bee30();
    void* m0;
    char _8[0x128];
    Owner* m130;
};
struct C_10bee30_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c506c0;
void C_10bee30::f_10bee30() {
    C_10bee30_1* x19_1 = (C_10bee30_1*)((char*)this - 328);
    x19_1->m0 = &data_1c506c0;
    Owner* x20_1 = m130;
    m0 = ((char*)&data_1c506c0 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
}
}

namespace at_10beea0 {
struct C_10beea0;
struct C_10beea0_1;
struct C_10beea0 {
    void f_10beea0();
    void* m0;
    char _8[0x128];
    Owner* m130;
};
struct C_10beea0_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c506c0;
void C_10beea0::f_10beea0() {
    C_10beea0_1* x19_1 = (C_10beea0_1*)((char*)this - 328);
    x19_1->m0 = &data_1c506c0;
    Owner* x20_1 = m130;
    m0 = ((char*)&data_1c506c0 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
    ::operator delete(x19_1);
}
}

namespace at_10bef20 {
struct C_10bef20;
struct C_10bef20_2;
struct C_10bef20_1;
struct C_10bef20 {
    void sub_10babe0();
    void f_10bef20();
    C_10bef20_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x1c8];
    Owner* m318;
};
struct C_10bef20_2 {
};
struct C_10bef20_1 {
    char _0[0xf8];
    C_10bef20_2 mf8;
};
extern C_10bef20_1 data_1c50828;
void C_10bef20::f_10bef20() {
    Owner* x20_1 = m318;
    m0 = &data_1c50828;
    m148 = &data_1c50828.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
}
}

namespace at_10bef90 {
struct C_10bef90;
struct C_10bef90_2;
struct C_10bef90_1;
struct C_10bef90 {
    void sub_10babe0();
    void f_10bef90();
    C_10bef90_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x1c8];
    Owner* m318;
};
struct C_10bef90_2 {
};
struct C_10bef90_1 {
    char _0[0xf8];
    C_10bef90_2 mf8;
};
extern C_10bef90_1 data_1c50828;
void C_10bef90::f_10bef90() {
    Owner* x20_1 = m318;
    m0 = &data_1c50828;
    m148 = &data_1c50828.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
    ::operator delete(this);
}
}

namespace at_10bf770 {
struct C_10bf770;
struct C_10bf770_1;
struct C_10bf770 {
    void f_10bf770();
    void* m0;
    char _8[0x1c8];
    Owner* m1d0;
};
struct C_10bf770_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c50828;
void C_10bf770::f_10bf770() {
    C_10bf770_1* x19_1 = (C_10bf770_1*)((char*)this - 328);
    x19_1->m0 = &data_1c50828;
    Owner* x20_1 = m1d0;
    m0 = ((char*)&data_1c50828 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
}
}

namespace at_10bf7e0 {
struct C_10bf7e0;
struct C_10bf7e0_1;
struct C_10bf7e0 {
    void f_10bf7e0();
    void* m0;
    char _8[0x1c8];
    Owner* m1d0;
};
struct C_10bf7e0_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c50828;
void C_10bf7e0::f_10bf7e0() {
    C_10bf7e0_1* x19_1 = (C_10bf7e0_1*)((char*)this - 328);
    x19_1->m0 = &data_1c50828;
    Owner* x20_1 = m1d0;
    m0 = ((char*)&data_1c50828 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
    ::operator delete(x19_1);
}
}

namespace at_10bf960 {
struct C_10bf960;
struct C_10bf960_2;
struct C_10bf960_1;
struct C_10bf960 {
    void sub_10babe0();
    void f_10bf960();
    C_10bf960_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x128];
    Owner* m278;
    char _280[0x38];
    Owner* m2b8;
};
struct C_10bf960_2 {
};
struct C_10bf960_1 {
    char _0[0xf8];
    C_10bf960_2 mf8;
};
extern C_10bf960_1 data_1c50990;
void C_10bf960::f_10bf960() {
    Owner* x20_1 = m2b8;
    m0 = &data_1c50990;
    m148 = &data_1c50990.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m278;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_10babe0();
}
}

namespace at_10bfce0 {
struct C_10bfce0;
struct C_10bfce0_1;
struct C_10bfce0 {
    void sub_10bb140();
    void f_10bfce0();
    char _0[0x270];
    void* m270;
    C_10bfce0_1* m278;
    char _280[0x30];
    void* m2b0;
    Owner* m2b8;
};
struct C_10bfce0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_10bfce0::f_10bfce0() {
    sub_10bb140();
    Owner* x20_1 = m2b8;
    m2b0 = nullptr;
    m2b8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_10bfce0_1* x20_2 = m278;
    m270 = nullptr;
    m278 = nullptr;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

}
// family 0x10b00d0 _ZN3per10at_10b00d09f_10b00d0Ev
// family 0x10b04a0 _ZN3per10at_10b04a09C_10b04a09f_10b04a0Ev
// family 0x10b0520 _ZN3per10at_10b05209C_10b05209f_10b0520Ev
// family 0x10b0570 _ZN3per10at_10b05709C_10b05709f_10b0570Ev
// family 0x10b0680 _ZN3per10at_10b06809C_10b06809f_10b0680Ev
// family 0x10b06f0 _ZN3per10at_10b06f09C_10b06f09f_10b06f0Ev
// family 0x10b07e0 _ZN3per10at_10b07e09C_10b07e09f_10b07e0Ev
// family 0x10b09b0 _ZN3per10at_10b09b09C_10b09b09f_10b09b0EPNS0_11C_10b09b0_3E
// family 0x10b0a10 _ZN3per10at_10b0a109f_10b0a10Ev
// family 0x10b10d0 _ZN3per10at_10b10d09C_10b10d09f_10b10d0Ev
// family 0x10b1d20 _ZN3per10at_10b1d209C_10b1d209f_10b1d20Ev
// family 0x10b2da0 _ZN3per10at_10b2da09C_10b2da09f_10b2da0EPNS0_11C_10b2da0_1EPNS0_11C_10b2da0_2E
// family 0x10b2ff0 _ZN3per10at_10b2ff09C_10b2ff09f_10b2ff0Ev
// family 0x10b3480 _ZN3per10at_10b34809C_10b34809f_10b3480Ev
// family 0x10b37b0 _ZN3per10at_10b37b09C_10b37b09f_10b37b0Ev
// family 0x10b40c0 _ZN3per10at_10b40c09C_10b40c09f_10b40c0EPvS2_PNS0_11C_10b40c0_1E
// family 0x10b41c0 _ZN3per10at_10b41c09C_10b41c09f_10b41c0Ev
// family 0x10b4230 _ZN3per10at_10b42309C_10b42309f_10b4230Ev
// family 0x10b4a10 _ZN3per10at_10b4a109C_10b4a109f_10b4a10Ev
// family 0x10b4a80 _ZN3per10at_10b4a809C_10b4a809f_10b4a80Ev
// family 0x10b5350 _ZN3per10at_10b53509C_10b53509f_10b5350Ev
// family 0x10b5bd0 _ZN3per10at_10b5bd09C_10b5bd09f_10b5bd0EPv
// family 0x10b5e30 _ZN3per10at_10b5e309C_10b5e309f_10b5e30Ev
// family 0x10b6480 _ZN3per10at_10b64809C_10b64809f_10b6480Ev
// family 0x10b64a0 _ZN3per10at_10b64a09C_10b64a09f_10b64a0Ev
// family 0x10b6620 _ZN3per10at_10b66209C_10b66209f_10b6620Ej
// family 0x10b66f0 _ZN3per10at_10b66f09C_10b66f09f_10b66f0Ev
// family 0x10b6700 _ZN3per10at_10b67009C_10b67009f_10b6700Ej
// family 0x10b7750 _ZN3per10at_10b77509C_10b77509f_10b7750EPNS0_11C_10b7750_6EPNS0_11C_10b7750_7E
// family 0x10b77c0 _ZN3per10at_10b77c09f_10b77c0Ev
// family 0x10b77d0 _ZN3per10at_10b77d09C_10b77d09f_10b77d0Ev
// family 0x10b7a80 _ZN3per10at_10b7a809C_10b7a809f_10b7a80Ev
// family 0x10b7b90 _ZN3per10at_10b7b909C_10b7b909f_10b7b90Ev
// family 0x10b8c60 _ZN3per10at_10b8c609C_10b8c609f_10b8c60EPNS0_11C_10b8c60_1E
// family 0x10b8cd0 _ZN3per10at_10b8cd09C_10b8cd09f_10b8cd0Ev
// family 0x10b9e40 _ZN3per10at_10b9e409C_10b9e409f_10b9e40Ev
// family 0x10b9e90 _ZN3per10at_10b9e909C_10b9e909f_10b9e90Ev
// family 0x10babe0 _ZN3per10at_10babe09C_10babe09f_10babe0Ev
// family 0x10bb960 _ZN3per10at_10bb9609C_10bb9609f_10bb960Ev
// family 0x10bc1d0 _ZN3per10at_10bc1d09C_10bc1d09f_10bc1d0Ev
// family 0x10bd760 _ZN3per10at_10bd7609C_10bd7609f_10bd760Ev
// family 0x10be380 _ZN3per10at_10be3809C_10be3809f_10be380Ev
// family 0x10be450 _ZN3per10at_10be4509C_10be4509f_10be450Ev
// family 0x10be4c0 _ZN3per10at_10be4c09C_10be4c09f_10be4c0Ev
// family 0x10be910 _ZN3per10at_10be9109C_10be9109f_10be910Ev
// family 0x10bee30 _ZN3per10at_10bee309C_10bee309f_10bee30Ev
// family 0x10beea0 _ZN3per10at_10beea09C_10beea09f_10beea0Ev
// family 0x10bef20 _ZN3per10at_10bef209C_10bef209f_10bef20Ev
// family 0x10bef90 _ZN3per10at_10bef909C_10bef909f_10bef90Ev
// family 0x10bf770 _ZN3per10at_10bf7709C_10bf7709f_10bf770Ev
// family 0x10bf7e0 _ZN3per10at_10bf7e09C_10bf7e09f_10bf7e0Ev
// family 0x10bf960 _ZN3per10at_10bf9609C_10bf9609f_10bf960Ev
// family 0x10bfce0 _ZN3per10at_10bfce09C_10bfce09f_10bfce0Ev
