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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_b201e0 {
struct C_b201e0_0;
struct C_b201e0_1;
struct C_b201e0_0 {
    char _0[0xc];
    unsigned char mc;
    unsigned char md;
};
struct C_b201e0_1 {
    char _0[0x40];
    C_b201e0_0* m40;
};
unsigned long f_b201e0(void* x0, C_b201e0_1* x1) {
    C_b201e0_0* x8_1 = x1->m40;
    return (unsigned long)(x8_1->mc != 5 & x8_1->md != 2);
}
}

namespace at_b21b90 {
struct C_b21b90;
struct C_b21b90_1;
struct C_b21b90_2;
struct C_b21b90_3;
struct C_b21b90 {
    void f_b21b90();
    char _0[0x250];
    C_b21b90_3* m250;
    char _258[0x50];
    C_b21b90_2* m2a8;
    char _2b0[0x8];
    unsigned m2b8;
    char _2bc[0x14];
    unsigned char m2d0;
};
struct C_b21b90_1 {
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
    virtual void v20(unsigned, unsigned);
};
struct C_b21b90_2 {
    char _0[0xd8];
    C_b21b90_1* md8;
    Owner* me0;
};
struct C_b21b90_3 {
    unsigned sub_0023490(void*);
};
void C_b21b90::f_b21b90() {
    C_b21b90_1* x0_3;
    Owner* x20_1;
    unsigned x21_1;
    C_b21b90_2* x8_3;
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m2b8 != 0xffffffff) {
        x21_1 = m250->sub_0023490(nullptr) & 1;
        if (x21_1 != m2d0) {
            x8_3 = m2a8;
            x0_3 = x8_3->md8;
            x20_1 = x8_3->me0;
            if (x20_1) {
                x20_1->__add_shared();
            }
            cw.on = true;
            x0_3->v20(m2b8, x21_1);
            cw.on = false;
            if (x20_1) {
                x20_1->__release_shared();
            }
            m2d0 = x21_1;
        }
    }
}
}

namespace at_b225d0 {
struct C_b225d0;
struct C_b225d0_1;
struct C_b225d0_2;
struct C_b225d0 {
    void sub_0943e90(void*, void*, void*);
    void f_b225d0(void* x1);
    void* m0;
};
struct C_b225d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b225d0_2 {
    void* m0;
    void* m8;
};
extern char data_16c4aea;
extern char data_1bfca78;
void C_b225d0::f_b225d0(void* x1) {
    C_b225d0_1 fr10;
    C_b225d0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c4aea;
    fr10.m8 = 19;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bfca78;
}
}

namespace at_b229f0 {
struct C_b229f0_0;
struct C_b229f0_1;
struct C_b229f0_6;
struct C_b229f0_2;
struct C_b229f0_3;
struct C_b229f0_4;
struct C_b229f0_5;
struct C_b229f0_0 {
    void* m0;
    Owner* m8;
};
struct C_b229f0_1 {
    void sub_0b22b90(void*);
    C_b229f0_2* m0;
    unsigned long m8;
};
struct C_b229f0_6 {
};
struct C_b229f0_2 {
    char _0[0x2c0];
    C_b229f0_6 m2c0;
};
struct C_b229f0_3 {
    char _0[0x1];
    unsigned char m1;
};
struct C_b229f0_4 {
    unsigned long m0;
};
struct C_b229f0_5 {
    unsigned char m0;
};
void sub_0b20a90(unsigned long) noexcept;
void lib_placedv_46(void*, void*, void*) __asm__("placedv:46");
extern C_b229f0_2 data_16d7450;
extern __attribute__((aligned(8))) C_b229f0_4 data_1cc11b0;
extern C_b229f0_5 data_1cc13c8;
unsigned f_b229f0(void* x0) {
    Owner* x19_2;
    Owner* x19_3;
    void* x1_3;
    void* x20_1;
    unsigned long x8_2;
    C_b229f0_0 fr10;
    C_b229f0_1 fr0;
    x8_2 = data_1cc13c8.m0;
    if (x8_2 == 255 || !((unsigned long)(*(C_b229f0_3**)((char*)data_1cc11b0.m0 + (x8_2 << 3)))->m1 >> 2 & 1)) {
        fr0.m0 = &data_16d7450;
        fr0.m8 = 14;
        put<46, unsigned long>(&fr10, x0, (unsigned long)&fr0);
        x20_1 = fr10.m0;
        x19_2 = fr10.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        fr0.sub_0b22b90(x0);
        x1_3 = &fr0.m0->m2c0;
        {
        auto c4_ = [&]() INLINE {
            sub_0b20a90(fr0.m8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        put<46, unsigned long>(&fr10, x0, (unsigned long)x1_3);
        c4.on = false;
        }
        x20_1 = fr10.m0;
        x19_3 = fr10.m8;
        if (x19_3) {
            x19_3->__release_shared();
        }
        sub_0b20a90(fr0.m8);
    }
    return (unsigned long)(x20_1 != nullptr);
}
}

namespace at_b269f0 {
struct C_b269f0_1;
struct C_b269f0;
struct C_b269f0_1 {
    void sub_002c060(unsigned);
};
struct C_b269f0 {
    void sub_001de40() noexcept;
    void f_b269f0() noexcept;
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x1be];
    C_b269f0_1 m260;
    char _261[0x47];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    char _2c8[0x10];
    void* m2d8;
    Owner* m2e0;
    void* m2e8;
    Owner* m2f0;
    void* m2f8;
    Owner* m300;
    void* m308;
    Owner* m310;
    void* m318;
    Owner* m320;
    char _328[0x210];
    void* m538;
    Owner* m540;
    void* m548;
    Owner* m550;
    void* m558;
    void* m560;
    Owner* m568;
    char _570[0x40];
    unsigned char m5b0;
};
void C_b269f0::f_b269f0() noexcept {
    if (ma0 != 491) {
        m260.sub_002c060(m5b0);
    }
    Owner* x20_1 = m568;
    m560 = nullptr;
    m568 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m550;
    m548 = nullptr;
    m550 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m540;
    m558 = nullptr;
    m538 = nullptr;
    m540 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m320;
    m318 = nullptr;
    m320 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m310;
    m308 = nullptr;
    m310 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m300;
    m2f8 = nullptr;
    m300 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m2f0;
    m2e8 = nullptr;
    m2f0 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    sub_001de40();
}
}

namespace at_b27000 {
struct C_b27000 {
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
    void f_b27000();
    char _8[0x355];
    unsigned char m35d;
    char _35e[0x253];
    unsigned char m5b1;
};
void C_b27000::f_b27000() {
    unsigned x8_1 = m35d;
    if (!(x8_1 > 6 || (1 << x8_1 & 97) == 0)) {
        v24();
        m5b1 = 1;
    }
}
}

namespace at_b27050 {
struct C_b27050 {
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
    void f_b27050();
    char _8[0x5a9];
    unsigned char m5b1;
};
void C_b27050::f_b27050() {
    if (m5b1 != 0) {
        v25();
        m5b1 = 0;
    }
}
}

namespace at_b27090 {
struct C_b27090_3;
struct C_b27090_2;
struct C_b27090;
struct C_b27090_1;
struct C_b27090_3 {
    void sub_0b270e0(unsigned);
};
struct C_b27090_2 {
};
struct C_b27090 {
    void f_b27090();
    char _0[0x80];
    C_b27090_1* m80;
    char _88[0x1d8];
    C_b27090_2 m260;
    char _261[0xef];
    C_b27090_3 m350;
    char _351[0x24f];
    void* m5a0;
    void* m5a8;
    char _5b0[0x24];
    unsigned char m5d4;
};
struct C_b27090_1 {
    void sub_0fb68e0(void*);
};
void C_b27090::f_b27090() {
    C_b27090_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m5a8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    void* x8_3 = *(void**)&nn::util::Vector3f::ConstantZero;
    m5d4 = 255;
    m5a0 = x8_3;
    m350.sub_0b270e0(0);
}
}

namespace at_b27bd0 {
struct C_b27bd0;
struct C_b27bd0_1;
struct C_b27bd0_2;
struct C_b27bd0 {
    void f_b27bd0(C_b27bd0_2* x1);
    char _0[0x20];
    C_b27bd0_1* m20;
};
struct C_b27bd0_1 {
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
struct C_b27bd0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1bfd510;
void C_b27bd0::f_b27bd0(C_b27bd0_2* x1) {
    m20 = nullptr;
    C_b27bd0_1* x0_2 = (C_b27bd0_1*)::operator new(72);
    x0_2->m0 = &data_1bfd510;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    x0_2->m38 = x1->m30;
    x0_2->m40 = x1->m38;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m20 = x0_2;
}
}

namespace at_b27cc0 {
struct C_b27cc0 {
    void sub_0b2d640();
    void f_b27cc0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x516];
    short m5b8;
    short m5ba;
};
void C_b27cc0::f_b27cc0() {
    if (ma0 != 491) {
        return;
    }
    unsigned x8_2 = (unsigned)m5b8;
    unsigned x9_1 = (unsigned)m5ba;
    if ((int)x8_2 < (int)x9_1) {
        x8_2 = x8_2 + 1;
        m5b8 = x8_2;
    }
    if (x9_1 >> 31 & 1 || (int)(short)x8_2 < (int)x9_1) {
        return;
    }
    sub_0b2d640();
}
}

namespace at_b28420 {
struct C_b28420_4;
struct C_b28420;
struct C_b28420_1;
struct C_b28420_2;
struct C_b28420_3;
struct C_b28420_4 {
};
struct C_b28420 {
    void f_b28420();
    char _0[0x538];
    C_b28420_1* m538;
    Owner* m540;
    C_b28420_4 m548;
    char _549[0x17];
    C_b28420_1* m560;
    Owner* m568;
};
struct C_b28420_1 {
    void sub_080db00();
};
struct C_b28420_2 {
    void sub_080d580(void*, void*);
    void sub_081f2e0(void*, void*);
    C_b28420_1* m0;
    Owner* m8;
};
struct C_b28420_3 {
    void* m0;
    unsigned long m8;
};
void sub_081c100();
void sub_081c430();
extern char data_16bf5ed;
extern std::unique_ptr<Single<480>, void (*)(Single<480>*)> data_1cb24d8;
void C_b28420::f_b28420() {
    Owner* x19_2;
    void* x1_1;
    void* x20_1;
    Owner* x20_2;
    Owner* x21_2;
    Owner* x22_1;
    C_b28420_1* x8_4;
    C_b28420_1* x8_5;
    Owner* x9_1;
    Owner* x9_2;
    C_b28420_2 fr10;
    C_b28420_3 fr0;
    x20_1 = (void*)single<480>(&data_1cb24d8, (void*)sub_081c100, (void*)sub_081c430);
    x1_1 = &m548;
    fr0.m0 = &data_16bf5ed;
    fr0.m8 = 10;
    fr10.sub_080d580(x1_1, &fr0);
    x8_4 = fr10.m0;
    x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x21_2 = m568;
    m560 = x8_4;
    m568 = x9_1;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x22_1 = fr10.m8;
    if (x22_1) {
        x22_1->__release_shared();
    }
    {
    auto c16_ = [&]() INLINE {
    };
    Guard<decltype(c16_)> c16{c16_, true};
    m560->sub_080db00();
    c16.on = false;
    }
    {
    auto c17_ = [&]() INLINE {
    };
    Guard<decltype(c17_)> c17{c17_, true};
    fr10.sub_081f2e0(x20_1, &m560);
    c17.on = false;
    }
    x8_5 = fr10.m0;
    x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_2 = m540;
    m538 = x8_5;
    m540 = x9_2;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b29dd0 {
struct C_b29dd0;
struct C_b29dd0_1;
struct C_b29dd0_2;
struct C_b29dd0 {
    unsigned long f_b29dd0(C_b29dd0_1* x1);
    C_b29dd0_2* m0;
};
struct C_b29dd0_1 {
    void* m0;
    Owner* m8;
};
struct C_b29dd0_2 {
    char _0[0xa0];
    unsigned short ma0;
};
unsigned sub_08d1a30(unsigned, unsigned, unsigned);
unsigned long C_b29dd0::f_b29dd0(C_b29dd0_1* x1) {
    unsigned x0_2;
    Owner* x19_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    cw.on = true;
    x0_2 = sub_08d1a30((m0->ma0 == 265 ? 14 : 13), 1, 0xffffffff);
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return (unsigned long)(x0_2 & 1);
}
}

namespace at_b2a9a0 {
struct C_b2a9a0_3;
struct C_b2a9a0;
struct C_b2a9a0_1;
struct C_b2a9a0_2;
struct C_b2a9a0_3 {
    void sub_0b270e0(unsigned);
};
struct C_b2a9a0 {
    void f_b2a9a0();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x20c];
    void* m2b8;
    Owner* m2c0;
    char _2c8[0x40];
    C_b2a9a0_2* m308;
    char _310[0x40];
    C_b2a9a0_3 m350;
    char _351[0xc];
    unsigned char m35d;
    char _35e[0x232];
    void* m590;
};
struct C_b2a9a0_1 {
    void sub_0b2aaa0(void*, unsigned);
    void* m0;
    Owner* m8;
};
struct C_b2a9a0_2 {
    char _0[0x294];
    unsigned m294;
};
void C_b2a9a0::f_b2a9a0() {
    Owner* x19_1;
    void* x8_3;
    void* x8_5;
    if (m308->m294 == 0 && m35d == 0) {
        m350.sub_0b270e0(4);
        return;
    }
    x8_3 = m2b8;
    x19_1 = m2c0;
    C_b2a9a0_1 fr0;
    fr0.m0 = x8_3;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    x8_5 = m590;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0b2aaa0(((char*)x8_5 + 32), ma8);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_b2add0 {
struct C_b2add0_1;
struct C_b2add0_3;
struct C_b2add0;
struct C_b2add0_2;
struct C_b2add0_1 {
    void sub_002c060(unsigned);
};
struct C_b2add0_3 {
    void sub_0b270e0(unsigned);
};
struct C_b2add0 {
    void sub_0b2ae50(unsigned);
    void sub_0b2b090();
    void f_b2add0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x1be];
    C_b2add0_1 m260;
    char _261[0x57];
    C_b2add0_2* m2b8;
    char _2c0[0x90];
    C_b2add0_3 m350;
    char _351[0xc];
    unsigned char m35d;
    char _35e[0x252];
    unsigned char m5b0;
};
struct C_b2add0_2 {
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
void C_b2add0::f_b2add0() {
    m2b8->v21(0);
    if (m35d != 0) {
        return;
    }
    sub_0b2ae50(1);
    sub_0b2b090();
    if (ma0 != 491) {
        m260.sub_002c060(m5b0);
    }
    m350.sub_0b270e0(1);
}
}

namespace at_b2b090 {
struct C_b2b090;
struct C_b2b090_1;
struct C_b2b090 {
    void f_b2b090();
    char _0[0x250];
    C_b2b090_1* m250;
};
struct C_b2b090_1 {
    void sub_0022df0(unsigned);
    unsigned sub_0023660(unsigned);
    char _0[0x79];
    unsigned char m79;
};
void C_b2b090::f_b2b090() {
    C_b2b090_1* x0_1 = m250;
    if (x0_1) {
        unsigned x8_1 = x0_1->m79;
        if (x8_1 == 2 || x8_1 == 4 || !(x0_1->sub_0023660(1) >> 0 & 1)) {
            return;
        }
        m250->sub_0022df0(1);
        return;
    }
}
}

namespace at_b2b2d0 {
struct C_b2b2d0;
struct C_b2b2d0_1;
struct C_b2b2d0_2;
struct C_b2b2d0_3;
struct C_b2b2d0_4;
struct C_b2b2d0_5;
struct C_b2b2d0 {
    void f_b2b2d0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x216];
    C_b2b2d0_2* m2b8;
    Owner* m2c0;
    char _2c8[0x95];
    unsigned char m35d;
};
struct C_b2b2d0_1 {
    unsigned long m0;
    void* m8;
};
struct C_b2b2d0_2 {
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_b2b2d0_4* v24(unsigned);
};
struct C_b2b2d0_3 {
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
    virtual Pair v23();
};
struct C_b2b2d0_4 {
    C_b2b2d0_5* m0;
};
struct C_b2b2d0_5 {
    char _0[0x18];
    C_b2b2d0_3* m18;
};
unsigned sub_08d1a30(unsigned, unsigned, unsigned);
void C_b2b2d0::f_b2b2d0() {
    C_b2b2d0_1 fr0;
    if (m35d == 0 && sub_08d1a30((ma0 == 265 ? 14 : 13), 1, 0xffffffff) >> 0 & 1) {
        C_b2b2d0_2* x20_1 = m2b8;
        Owner* x19_2 = m2c0;
        if (x19_2) {
            x19_2->__add_shared();
        }
        if (x20_1 && x20_1->v23() != 0) {
            C_b2b2d0_3* x0_9 = x20_1->v24(0)->m0->m18;
            Pair pr2;
            [&]() INLINE noexcept { pr2 = x0_9->v23(); }();
            unsigned long x0_10 = pairA(pr2);
            fr0.m0 = x0_10;
            fr0.m8 = (void*)pairB(pr2);
            *(unsigned*)&fr0 = (unsigned)x0_10 & 0xfffff7ff;
            x20_1->v19(0, &fr0);
            if (x20_1->v23() >= 2) {
                unsigned x21_1 = 1;
                do {
                    C_b2b2d0_3* x0_16 = x20_1->v24(x21_1)->m0->m18;
                    Pair pr4;
                    [&]() INLINE noexcept { pr4 = x0_16->v23(); }();
                    unsigned long x0_17 = pairA(pr4);
                    fr0.m0 = x0_17;
                    fr0.m8 = (void*)pairB(pr4);
                    *(unsigned*)&fr0 = (unsigned)x0_17 & 0xfffff7ff;
                    x20_1->v19(x21_1, &fr0);
                    x21_1 = x21_1 + 1;
                } while (x21_1 < x20_1->v23());
            }
        }
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_b2b5c0 {
struct C_b2b5c0;
struct C_b2b5c0_1;
struct C_b2b5c0 {
    void f_b2b5c0(unsigned char p1);
    C_b2b5c0_1* m0;
    Owner* m8;
};
struct C_b2b5c0_1 {
    char _0[0x530];
    unsigned char m530;
};
void C_b2b5c0::f_b2b5c0(unsigned char p1) {
    Owner* x0_2;
    C_b2b5c0_1* x21_1;
    if (p1 != 3) {
        Owner* x0_1 = m8;
        if (x0_1) {
            x0_2 = x0_1->lock();
        } else {
            x0_2 = nullptr;
        }
        if (!x0_2) {
            x21_1 = nullptr;
        } else {
            x21_1 = m0;
        }
        if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
            x21_1->m530 = 1;
        }
        if (x0_2) {
            x0_2->__release_shared();
        }
    }
}
}

namespace at_b2ba00 {
struct C_b2ba00;
struct C_b2ba00_1;
struct C_b2ba00_2;
struct C_b2ba00 {
    void f_b2ba00(void* x1, void* x2);
    char _0[0x8];
    C_b2ba00_1* m8;
};
struct C_b2ba00_1 {
    char _0[0x328];
    C_b2ba00_2* m328;
};
struct C_b2ba00_2 {
    void sub_0131560(void*, void*);
};
void C_b2ba00::f_b2ba00(void* x1, void* x2) {
    m8->m328->sub_0131560(x1, x2);
}
}

namespace at_b2baa0 {
struct C_b2baa0;
struct C_b2baa0_2;
struct C_b2baa0_1;
struct C_b2baa0 {
    void f_b2baa0();
    char _0[0x8];
    C_b2baa0_1* m8;
};
struct C_b2baa0_2 {
    void sub_0b270e0(unsigned);
};
struct C_b2baa0_1 {
    char _0[0x350];
    C_b2baa0_2 m350;
};
void C_b2baa0::f_b2baa0() {
    m8->m350.sub_0b270e0(3);
}
}

namespace at_b2bb40 {
struct C_b2bb40;
struct C_b2bb40_1;
struct C_b2bb40 {
    unsigned long f_b2bb40(void* x1);
    char _0[0x8];
    C_b2bb40_1* m8;
};
struct C_b2bb40_1 {
    char _0[0xa0];
    unsigned short ma0;
};
unsigned long sub_0b2bb60(unsigned, void*);
unsigned long C_b2bb40::f_b2bb40(void* x1) {
    return sub_0b2bb60(m8->ma0, x1) & 65535;
}
}

namespace at_b2bdd0 {
struct C_b2bdd0;
struct C_b2bdd0_1;
struct C_b2bdd0_2;
struct C_b2bdd0_3;
struct C_b2bdd0 {
    void f_b2bdd0(C_b2bdd0_3* x1, void* x2);
    char _0[0x8];
    C_b2bdd0_2* m8;
    Owner* m10;
};
struct C_b2bdd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_b2bdd0_2 {
    void sub_0b2bee0(void*);
};
struct C_b2bdd0_3 {
    char _0[0x8];
    Owner* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_b2bdd0::f_b2bdd0(C_b2bdd0_3* x1, void* x2) {
    Owner* x0_1;
    C_b2bdd0_1* x0_2;
    C_b2bdd0_2* x0_3;
    Owner* x19_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
        if (!x19_1) {
            return;
        }
        x19_1->__release_weak();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = x1->m8;
    if (!x19_1) {
        goto Lb2be04;
    }
n1:;
    x19_1->__add_weak();
Lb2be04:;
    x0_1 = m10;
    if (!x0_1) {
        goto Lb2be40;
    }
n2:;
    x0_2 = (C_b2bdd0_1*)x0_1->lock();
    if (!x0_2) {
        goto Lb2be40;
    }
n3:;
    x0_3 = m8;
    if (!x0_3) {
        goto Lb2be28;
    }
n4:;
    cw.on = true;
    x0_3->sub_0b2bee0(x2);
    cw.on = false;
Lb2be28:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lb2be54;
    }
Lb2be40:;
    if (x19_1) {
        goto Lb2be70;
    }
Lb2be44:;
    return;
Lb2be54:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (!x19_1) {
        goto Lb2be44;
    }
Lb2be70:;
    x19_1->__release_weak();
}
}

namespace at_b2c590 {
struct Own;
struct C_b2c590;
struct C_b2c590_1;
struct C_b2c590_2;
struct C_b2c590_3;
struct C_b2c590_4;
struct C_b2c590 {
    void f_b2c590(C_b2c590_4* x1);
    char _0[0x2b8];
    C_b2c590_2* m2b8;
    char _2c0[0x314];
    unsigned char m5d4;
};
struct C_b2c590_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_b2c590_2 {
    char _0[0x170];
    void* m170;
    C_b2c590_1* m178;
};
struct C_b2c590_3 {
    void sub_0146d70(void*);
    void* m0;
    Owner* m8;
};
struct C_b2c590_4 {
    void* m0;
    char _8[0x8];
    void* m10;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_b2c590::f_b2c590(C_b2c590_4* x1) {
    Owner* x20_2;
    C_b2c590_1* x21_1;
    void* x22_1;
    void* x23_1;
    C_b2c590_2* x8_1;
    void* x8_3;
    C_b2c590_3 fr0;
    x8_1 = m2b8;
    x22_1 = x8_1->m170;
    x21_1 = x8_1->m178;
    if (x21_1) {
        ((Owner*)x21_1)->__add_shared();
        x23_1 = x1->m0;
        if (__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            if (x23_1 != x22_1) {
Lb2c5f0:;
                {
                auto c7_ = [&]() INLINE {
                };
                Guard<decltype(c7_)> c7{c7_, true};
                fr0.sub_0146d70(x1->m0);
                c7.on = false;
                }
            } else {
Lb2c6b0:;
                {
                auto c8_ = [&]() INLINE {
                };
                Guard<decltype(c8_)> c8{c8_, true};
                fr0.sub_0146d70(x1->m10);
                c8.on = false;
                }
            }
        } else {
            x21_1->v2();
            ((Owner*)x21_1)->__release_weak();
            if (x23_1 == x22_1) {
                goto Lb2c6b0;
            }
            goto Lb2c5f0;
        }
    } else {
        if (x1->m0 == x22_1) {
            goto Lb2c6b0;
        }
        goto Lb2c5f0;
    }
    x8_3 = fr0.m0;
    x20_2 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_3, (Owner*)x20_2))) {
        m5d4 = 255;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_b2c8d0 {
struct C_b2c8d0;
struct C_b2c8d0_1;
struct C_b2c8d0_2;
struct C_b2c8d0 {
    void f_b2c8d0(void* x1);
    C_b2c8d0_2* m0;
    Owner* m8;
};
struct C_b2c8d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_b2c8d0_2 {
    void sub_0b2c0a0(void*);
    char _0[0x35d];
    unsigned char m35d;
    char _35e[0x1d2];
    unsigned char m530;
};
void C_b2c8d0::f_b2c8d0(void* x1) {
    Owner* x0_1;
    C_b2c8d0_1* x0_2;
    C_b2c8d0_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_b2c8d0_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3 && (x0_3->m35d | 4) != 6 && x0_3->m530 == 0) {
                cw.on = true;
                x0_3->sub_0b2c0a0(x1);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_b2cc30 {
struct C_b2cc30;
struct C_b2cc30_1;
struct C_b2cc30 {
    void f_b2cc30(void* x1);
    char _0[0x2d8];
    C_b2cc30_1* m2d8;
};
struct C_b2cc30_1 {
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
    virtual unsigned v23(void*);
    char _8[0x38];
    unsigned m40;
    char _44[0x274];
    void* m2b8;
};
void C_b2cc30::f_b2cc30(void* x1) {
    C_b2cc30_1* x0_1 = m2d8;
    if (x0_1 && x0_1->v23(x1) != 0) {
        m2d8->m2b8 = x1;
        C_b2cc30_1* x0_3 = m2d8;
        bool x8_4 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 | 1;
        if (x8_4 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
}
}

namespace at_b2d550 {
struct C_b2d550 {
    unsigned f_b2d550();
    void* m0;
    Owner* m8;
};
unsigned C_b2d550::f_b2d550() {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x19_2;
    x0_1 = m8;
    if (!x0_1) {
        goto Lb2d5a8;
    }
n1:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto Lb2d5a8;
    }
n2:;
    x19_2 = (m0 != nullptr);
    x0_2->__release_shared();
Lb2d598:;
    return x19_2;
Lb2d5a8:;
    x19_2 = 0;
    goto Lb2d598;
}
}

namespace at_b2d640 {
struct C_b2d640_4;
struct C_b2d640;
struct C_b2d640_1;
struct C_b2d640_5;
struct C_b2d640_2;
struct C_b2d640_6;
struct C_b2d640_3;
struct C_b2d640_4 {
    void sub_0b270e0(unsigned);
};
struct C_b2d640 {
    void sub_0fa85e0(void*, void*, unsigned);
    void f_b2d640();
    char _0[0x2f8];
    C_b2d640_2* m2f8;
    Owner* m300;
    C_b2d640_3* m308;
    Owner* m310;
    char _318[0x38];
    C_b2d640_4 m350;
};
struct C_b2d640_1 {
    char _0[0x8];
    void* m8;
};
struct C_b2d640_5 {
};
struct C_b2d640_2 {
    char _0[0x18];
    C_b2d640_5 m18;
    char _19[0x1f];
    void* m38;
};
struct C_b2d640_6 {
};
struct C_b2d640_3 {
    char _0[0x18];
    C_b2d640_6 m18;
    char _19[0x1f];
    void* m38;
    char _40[0x20];
    C_b2d640_1* m60;
};
LOCAL void C_b2d640::f_b2d640() {
    Owner* x20_1;
    Owner* x20_1a;
    C_b2d640_1* x8_2;
    C_b2d640_2* x8_4;
    C_b2d640_3* x8_6;
    x8_2 = m308->m60;
    if (!x8_2 || (unsigned long)x8_2->m8 == 0xfffffffffffffffful) {
        x8_4 = m2f8;
        x20_1 = m300;
        if (x20_1) {
            x20_1->__add_shared();
        }
        if (x8_4) {
            {
            auto c11_ = [&]() INLINE {
                if (x20_1) {
                    x20_1->__release_shared();
                }
            };
            Guard<decltype(c11_)> c11{c11_, true};
            sub_0fa85e0(&x8_4->m18, x8_4->m38, 0);
            c11.on = false;
            }
        }
        if (x20_1) {
            x20_1->__release_shared();
        }
        x8_6 = m308;
        x20_1a = m310;
        if (x20_1a) {
            x20_1a->__add_shared();
        }
        if (x8_6) {
            {
            auto c12_ = [&]() INLINE {
                if (x20_1a) {
                    x20_1a->__release_shared();
                }
            };
            Guard<decltype(c12_)> c12{c12_, true};
            sub_0fa85e0(&x8_6->m18, x8_6->m38, 0);
            c12.on = false;
            }
        }
        if (x20_1a) {
            x20_1a->__release_shared();
        }
        m350.sub_0b270e0(5);
    }
}
}

namespace at_b2e720 {
struct C_b2e720_1;
struct C_b2e720;
struct C_b2e720_1 {
    void sub_0b270e0(unsigned);
};
struct C_b2e720 {
    void f_b2e720();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2a];
    unsigned mcc;
    unsigned char md0;
    char _d1[0x27f];
    C_b2e720_1 m350;
    char _351[0xc];
    unsigned char m35d;
    char _35e[0x256];
    float m5b4;
    unsigned m5b8;
};
void C_b2e720::f_b2e720() {
    if (m35d != 0) {
        m350.sub_0b270e0(3);
        return;
    }
    if (ma0 == 491) {
        md0 = 3;
        mcc = 0xffffffff;
        m5b4 = -1.0f;
        m5b8 = 0xffff0000;
    }
}
}

namespace at_b2f9f0 {
struct C_b2f9f0_1;
struct C_b2f9f0_2;
struct C_b2f9f0;
struct C_b2f9f0_1 {
    void sub_0b310e0(void*);
    void sub_0b313e0();
};
struct C_b2f9f0_2 {
    void sub_0b310e0(unsigned);
    void sub_0b311e0();
};
struct C_b2f9f0 {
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
    void f_b2f9f0(void* x1);
    char _8[0x2a0];
    C_b2f9f0_1 m2a8;
    char _2a9[0x3f];
    C_b2f9f0_2 m2e8;
};
void C_b2f9f0::f_b2f9f0(void* x1) {
    if (x1) {
        m2a8.sub_0b313e0();
        m2e8.sub_0b311e0();
    } else {
        m2a8.sub_0b310e0(x1);
        m2e8.sub_0b310e0(1);
    }
    v32();
}
}

namespace at_b2fa40 {
struct C_b2fa40_1;
struct C_b2fa40_2;
struct C_b2fa40;
struct C_b2fa40_1 {
    void sub_0b310e0(unsigned);
    void sub_0b311e0();
};
struct C_b2fa40_2 {
    void sub_0b310e0(unsigned);
    void sub_0b313e0();
};
struct C_b2fa40 {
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
    void f_b2fa40(void* x1);
    char _8[0x2a0];
    C_b2fa40_1 m2a8;
    char _2a9[0x3f];
    C_b2fa40_2 m2e8;
};
void C_b2fa40::f_b2fa40(void* x1) {
    if (x1) {
        m2a8.sub_0b311e0();
        m2e8.sub_0b313e0();
    } else {
        m2a8.sub_0b310e0(1);
        m2e8.sub_0b310e0(0);
    }
    v31();
}
}

namespace at_b2faa0 {
struct C_b2faa0_1;
struct C_b2faa0;
struct C_b2faa0_1 {
    void sub_0b310e0(unsigned);
};
struct C_b2faa0 {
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
    void f_b2faa0();
    char _8[0x9a];
    unsigned char ma2;
    char _a3[0x245];
    C_b2faa0_1 m2e8;
};
void C_b2faa0::f_b2faa0() {
    if (ma2 >> 4 & 1) {
        v19();
    }
    m2e8.sub_0b310e0(0);
}
}

namespace at_b2fae0 {
struct C_b2fae0_1;
struct C_b2fae0;
struct C_b2fae0_1 {
    void sub_0b310e0(unsigned);
};
struct C_b2fae0 {
    void f_b2fae0();
    char _0[0x2a8];
    C_b2fae0_1 m2a8;
};
void C_b2fae0::f_b2fae0() {
    m2a8.sub_0b310e0(0);
}
}

}
// family 0x0b201e0 _ZN3per9at_b201e08f_b201e0EPvPNS0_10C_b201e0_1E
// family 0x0b21b90 _ZN3per9at_b21b908C_b21b908f_b21b90Ev
// family 0x0b225d0 _ZN3per9at_b225d08C_b225d08f_b225d0EPv
// family 0x0b229f0 _ZN3per9at_b229f08f_b229f0EPv
// family 0x0b269f0 _ZN3per9at_b269f08C_b269f08f_b269f0Ev
// family 0x0b27000 _ZN3per9at_b270008C_b270008f_b27000Ev
// family 0x0b27050 _ZN3per9at_b270508C_b270508f_b27050Ev
// family 0x0b27090 _ZN3per9at_b270908C_b270908f_b27090Ev
// family 0x0b27bd0 _ZN3per9at_b27bd08C_b27bd08f_b27bd0EPNS0_10C_b27bd0_2E
// family 0x0b27cc0 _ZN3per9at_b27cc08C_b27cc08f_b27cc0Ev
// family 0x0b28420 _ZN3per9at_b284208C_b284208f_b28420Ev
// family 0x0b29dd0 _ZN3per9at_b29dd08C_b29dd08f_b29dd0EPNS0_10C_b29dd0_1E
// family 0x0b2a9a0 _ZN3per9at_b2a9a08C_b2a9a08f_b2a9a0Ev
// family 0x0b2add0 _ZN3per9at_b2add08C_b2add08f_b2add0Ev
// family 0x0b2b090 _ZN3per9at_b2b0908C_b2b0908f_b2b090Ev
// family 0x0b2b2d0 _ZN3per9at_b2b2d08C_b2b2d08f_b2b2d0Ev
// family 0x0b2b5c0 _ZN3per9at_b2b5c08C_b2b5c08f_b2b5c0Eh
// family 0x0b2ba00 _ZN3per9at_b2ba008C_b2ba008f_b2ba00EPvS2_
// family 0x0b2baa0 _ZN3per9at_b2baa08C_b2baa08f_b2baa0Ev
// family 0x0b2bb40 _ZN3per9at_b2bb408C_b2bb408f_b2bb40EPv
// family 0x0b2bdd0 _ZN3per9at_b2bdd08C_b2bdd08f_b2bdd0EPNS0_10C_b2bdd0_3EPv
// family 0x0b2c590 _ZN3per9at_b2c5908C_b2c5908f_b2c590EPNS0_10C_b2c590_4E
// family 0x0b2c8d0 _ZN3per9at_b2c8d08C_b2c8d08f_b2c8d0EPv
// family 0x0b2cc30 _ZN3per9at_b2cc308C_b2cc308f_b2cc30EPv
// family 0x0b2d550 _ZN3per9at_b2d5508C_b2d5508f_b2d550Ev
// family 0x0b2d640 _ZN3per9at_b2d6408C_b2d6408f_b2d640Ev
// family 0x0b2e720 _ZN3per9at_b2e7208C_b2e7208f_b2e720Ev
// family 0x0b2f9f0 _ZN3per9at_b2f9f08C_b2f9f08f_b2f9f0EPv
// family 0x0b2fa40 _ZN3per9at_b2fa408C_b2fa408f_b2fa40EPv
// family 0x0b2faa0 _ZN3per9at_b2faa08C_b2faa08f_b2faa0Ev
// family 0x0b2fae0 _ZN3per9at_b2fae08C_b2fae08f_b2fae0Ev
