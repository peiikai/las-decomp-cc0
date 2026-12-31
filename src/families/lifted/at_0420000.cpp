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
#include "actor/steps.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_420fb0 {
struct C_420fb0_2;
struct C_420fb0;
struct C_420fb0_1;
struct C_420fb0_3;
struct C_420fb0_2 {
};
struct C_420fb0 {
    void sub_041fd60();
    void f_420fb0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_420fb0_2 m1000;
    char _1001[0x1f];
    C_420fb0_1* m1020;
    char _1028[0x300];
    Owner* m1328;
    char _1330[0x8];
    Owner* m1338;
    char _1340[0x8];
    Owner* m1348;
    char _1350[0x8];
    Owner* m1358;
    char _1360[0x8];
    C_420fb0_3* m1368;
    char _1370[0x8];
    Owner* m1378;
    char _1380[0x8];
    Owner* m1388;
    char _1390[0x8];
    Owner* m1398;
    char _13a0[0x8];
    Owner* m13a8;
    char _13b0[0x8];
    Owner* m13b8;
    char _13c0[0x8];
    Owner* m13c8;
};
struct C_420fb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_420fb0_3 {
    void sub_041fd00();
};
extern char data_1b52ef0;
extern char data_1b862f0;
void C_420fb0::f_420fb0() {
    Owner* x20_1 = m13c8;
    m0 = &data_1b862f0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m13b8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m13a8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1398;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1388;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1378;
    if (x20_6) {
        x20_6->__release_shared();
    }
    m1368->sub_041fd00();
    Owner* x20_7 = m1358;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1348;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1338;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1328;
    if (x20_10) {
        x20_10->__release_shared();
    }
    C_420fb0_1* x0_2p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_041fd60();
}
}

namespace at_4227b0 {
struct C_4227b0;
struct C_4227b0_1;
struct C_4227b0_2;
struct C_4227b0_3;
struct C_4227b0_4;
struct C_4227b0 {
    void f_4227b0();
    char _0[0x13a0];
    C_4227b0_3* m13a0;
};
struct C_4227b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_4227b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_4227b0_3 {
    char _0[0x58];
    C_4227b0_4* m58;
};
struct C_4227b0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e48bd;
void C_4227b0::f_4227b0() {
    C_4227b0_1 fr10;
    C_4227b0_2 fr0;
    C_4227b0_3* x8_1 = m13a0;
    fr0.m0 = &data_16e48bd;
    fr0.m8 = 9;
    C_4227b0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_422810 {
struct C_422810_8;
struct C_422810_7;
struct C_422810;
struct C_422810_1;
struct C_422810_2;
struct C_422810_3;
struct C_422810_4;
struct C_422810_5;
struct C_422810_6;
struct C_422810_8 {
    void sub_0422a20(unsigned);
};
struct C_422810_7 {
};
struct C_422810 {
    void f_422810();
    char _0[0x80];
    C_422810_3* m80;
    char _88[0x1d8];
    C_422810_7 m260;
    char _261[0xf];
    V4 m270;
    char _280[0xd70];
    C_422810_8 mff0;
    char _ff1[0x39f];
    C_422810_4* m1390;
    char _1398[0x8];
    C_422810_5* m13a0;
    char _13a8[0x48];
    void* m13f0;
    char _13f8[0x4];
    unsigned m13fc;
    unsigned m1400;
    char _1404[0x14];
    unsigned m1418;
    unsigned char m141c;
};
struct C_422810_1 {
    void* m0;
    unsigned long m8;
};
struct C_422810_2 {
    void* m0;
    unsigned long m8;
};
struct C_422810_3 {
    void sub_0fb68e0(void*);
};
struct C_422810_4 {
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
};
struct C_422810_5 {
    char _0[0x58];
    C_422810_6* m58;
};
struct C_422810_6 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
float lib_atan2f(float, float) __asm__("atan2f");
extern char data_16dc7b9;
extern char data_16e48bd;
void C_422810::f_422810() {
    C_422810_1 fr10;
    C_422810_2 fr0;
    C_422810_3* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m13f0 = nullptr;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, m270);
    unsigned long x8_14 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    m13fc = (unsigned)x8_14;
    m1400 = (unsigned)x8_14;
    m1418 = 0;
    m141c = 0;
    C_422810_4* x0_2 = m1390;
    x0_2->v24();
    mff0.sub_0422a20(0);
    C_422810_5* x19_2 = m13a0;
    fr0.m0 = &data_16e48bd;
    fr0.m8 = 9;
    C_422810_6* x0_4 = x19_2->m58;
    if (x0_4) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4ee0(&fr10, &fr0);
        C_422810_6* x0_5 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_5->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_422fa0 {
struct C_422fa0_6;
struct C_422fa0_7;
struct C_422fa0;
struct C_422fa0_1;
struct C_422fa0_2;
struct C_422fa0_3;
struct C_422fa0_4;
struct C_422fa0_5;
struct C_422fa0_6 {
    void sub_0422a20(unsigned);
    void sub_0423120();
};
struct C_422fa0_7 {
    void sub_07c5b80(void*);
};
struct C_422fa0 {
    void f_422fa0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_422fa0_4* m80;
    char _88[0xf68];
    C_422fa0_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x362];
    void* m1360;
    char _1368[0x28];
    C_422fa0_3* m1390;
    char _1398[0x38];
    C_422fa0_7 m13d0;
    char _13d1[0xf];
    void* m13e0;
    void* m13e8;
    char _13f0[0xc];
    unsigned m13fc;
    char _1400[0x18];
    float m1418;
    unsigned char m141c;
};
struct C_422fa0_1 {
    void* m0;
    void* m8;
};
struct C_422fa0_2 {
    V4 m0;
};
struct C_422fa0_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_422fa0_4 {
    void sub_0fb73c0(void*);
};
struct C_422fa0_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_422fa0_5 data_1cc6e88;
void C_422fa0::f_422fa0() {
    C_422fa0_1 fr10;
    C_422fa0_2 fr0;
    C_422fa0_3* x0_1 = m1390;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_0422a20(x0_2);
        }
    }
    mff0.sub_0423120();
    if (!(m40 >> 31 & 1)) {
        m13d0.sub_07c5b80(&m1390);
        fr10.m8 = m13e8;
        fr10.m0 = m13e0;
        void* x0_6 = m1360;
        float s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&fr0, x0_6, (unsigned long)&fr10, 0.0f, s1_1);
        fr0.m0 = sub_07c58a0(m13fc);
        C_422fa0_4* x0_8 = m80;
        if (x0_8) {
            x0_8->sub_0fb73c0(&fr0);
        }
    }
    if (m141c != 0) {
        float s0_4 = m1418 - data_1cc6e88.m0;
        m1418 = (s0_4 < 0.0f ? 0.0f : s0_4);
    }
}
}

namespace at_4234c0 {
struct C_4234c0 {
    void sub_0426d00(unsigned, float);
    void f_4234c0();
    char _0[0x13f4];
    unsigned m13f4;
    float m13f8;
    char _13fc[0x1c];
    float m1418;
    unsigned char m141c;
};
float sub_0426e90();
void C_4234c0::f_4234c0() {
    sub_0426d00(0, 0.05000000074505806f);
    m13f4 = 0;
    m13f8 = 0.5f;
    m1418 = sub_0426e90();
    m141c = 1;
}
}

namespace at_423510 {
struct C_423510_1;
struct C_423510;
struct C_423510_1 {
    void sub_0422a20(unsigned);
};
struct C_423510 {
    void f_423510();
    char _0[0xff0];
    C_423510_1 mff0;
    char _ff1[0x427];
    float m1418;
};
void C_423510::f_423510() {
    if (!(m1418 <= 0.0f)) {
        return;
    }
    mff0.sub_0422a20(1);
}
}

namespace at_423530 {
struct C_423530 {
    void sub_0426d00(unsigned, float);
    void f_423530();
    char _0[0x1400];
    unsigned m1400;
    unsigned m1404;
    float m1408;
    char _140c[0x8];
    float m1414;
};
void C_423530::f_423530() {
    sub_0426d00(1, 0.08333300054073334f);
    m1400 = (unsigned)(long)((float)(int)(randomNext() & 7) * 45.0f * 2147483648.0f / 180.0f);
    m1404 = 268435440;
    m1408 = 0.5f;
    m1414 = 18.0f;
}
}

namespace at_426e90 {
struct C_426e90_0 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_426e90_0 data_1c341f8;
float f_426e90() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    return (float)x9_5 * 2.3283064365386963e-10f * 0.033333003520965576f + 0.016666999086737633f;
}
}

namespace at_42a410 {
struct C_42a410;
struct C_42a410_2;
struct C_42a410_1;
struct C_42a410 {
    void f_42a410();
    C_42a410_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_42a410_2 {
};
struct C_42a410_1 {
    char _0[0x48];
    C_42a410_2 m48;
};
extern C_42a410_1 data_1b87008;
void C_42a410::f_42a410() {
    m40 = nullptr;
    m0 = &data_1b87008;
    m8 = &data_1b87008.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_42f3d0 {
struct C_42f3d0;
struct C_42f3d0_1;
struct C_42f3d0_2;
struct C_42f3d0_3;
struct C_42f3d0 {
    void sub_001de40();
    void f_42f3d0();
    char _0[0x13a8];
    void* m13a8;
    C_42f3d0_3* m13b0;
    char _13b8[0x80];
    C_42f3d0_1* m1438;
    C_42f3d0_2* m1440;
};
struct C_42f3d0_1 {
    void sub_0431970();
};
struct C_42f3d0_2 {
    void sub_042a9a0();
};
struct C_42f3d0_3 {
    void sub_0429200();
};
void sub_0429200(void*);
void sub_042a9a0(void*);
LOCAL void C_42f3d0::f_42f3d0() {
    C_42f3d0_1* x0_1 = m1438;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0431970(); }();
        m1438 = nullptr;
        C_42f3d0_2* x0_2 = m1440;
        m1440 = nullptr;
        x0_2->sub_042a9a0();
        sub_042a9a0(nullptr);
    }
    m13a8 = nullptr;
    C_42f3d0_3* x0_4 = m13b0;
    m13b0 = nullptr;
    x0_4->sub_0429200();
    sub_0429200(nullptr);
    sub_001de40();
}
}

namespace at_42ff00 {
struct C_42ff00;
struct C_42ff00_1;
struct C_42ff00 {
    void sub_0429ae0(void*, void*, void*);
    void f_42ff00(C_42ff00_1* x1, void* x2, void* x3);
    char _0[0x1499];
    unsigned char m1499;
};
struct C_42ff00_1 {
    unsigned char m0;
};
void C_42ff00::f_42ff00(C_42ff00_1* x1, void* x2, void* x3) {
    sub_0429ae0(x1, x2, x3);
    if (x1->m0 != 3) {
        m1499 = 1;
    }
}
}

}
// family 0x0420fb0 _ZN3per9at_420fb08C_420fb08f_420fb0Ev
// family 0x04227b0 _ZN3per9at_4227b08C_4227b08f_4227b0Ev
// family 0x0422810 _ZN3per9at_4228108C_4228108f_422810Ev
// family 0x0422fa0 _ZN3per9at_422fa08C_422fa08f_422fa0Ev
// family 0x04234c0 _ZN3per9at_4234c08C_4234c08f_4234c0Ev
// family 0x0423510 _ZN3per9at_4235108C_4235108f_423510Ev
// family 0x0423530 _ZN3per9at_4235308C_4235308f_423530Ev
// family 0x0426e90 _ZN3per9at_426e908f_426e90Ev
// family 0x042a410 _ZN3per9at_42a4108C_42a4108f_42a410Ev
// family 0x042f3d0 _ZN3per9at_42f3d08C_42f3d08f_42f3d0Ev
// family 0x042ff00 _ZN3per9at_42ff008C_42ff008f_42ff00EPNS0_10C_42ff00_1EPvS4_
