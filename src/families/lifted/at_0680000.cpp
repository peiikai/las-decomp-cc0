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
#include "actor/steps.h"

namespace per {
namespace at_680320 {
struct C_680320_8;
struct C_680320_7;
struct C_680320;
struct C_680320_1;
struct C_680320_2;
struct C_680320_3;
struct C_680320_4;
struct C_680320_5;
struct C_680320_6;
struct C_680320_8 {
    void sub_06810e0(unsigned);
};
struct C_680320_7 {
};
struct C_680320 {
    void f_680320();
    char _0[0x80];
    C_680320_2* m80;
    C_680320_5* m88;
    char _90[0x1d0];
    C_680320_7 m260;
    char _261[0xd8f];
    C_680320_8 mff0;
    char _ff1[0x35f];
    C_680320_1* m1350;
    char _1358[0x74];
    unsigned char m13cc;
    char _13cd[0x1b];
    C_680320_6* m13e8;
    char _13f0[0x10];
    unsigned char m1400;
    char _1401[0x3];
    unsigned m1404;
    unsigned m1408;
};
struct C_680320_1 {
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
struct C_680320_2 {
    void sub_0fb68e0(void*);
};
struct C_680320_3 {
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
struct C_680320_4 {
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
struct C_680320_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_680320_6 {
    char _0[0x170];
    C_680320_3* m170;
    char _178[0x8];
    C_680320_4* m180;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_680320::f_680320() {
    C_680320_1* x0_1;
    C_680320_2* x0_2;
    C_680320_3* x0_3;
    C_680320_4* x0_4;
    C_680320_5* x20_1;
    C_680320_6* x20_2;
    C_680320_2* x21_1;
    x0_1 = m1350;
    x0_1->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L680374;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L6803e8;
    }
L680374:;
    if (!x21_1) {
        goto L680388;
    }
L680378:;
    x0_2 = m80;
    if (!x0_2) {
        goto L680388;
    }
n4:;
    x0_2->sub_0fb68e0(&m260);
L680388:;
    x20_2 = m13e8;
    x0_3 = x20_2->m170;
    x0_3->v21(0);
    x0_4 = x20_2->m180;
    x0_4->v21(0);
    m1400 = 0;
    m1404 = 0;
    m1408 = 0;
    m13cc = 1;
    mff0.sub_06810e0(0);
    return;
L6803e8:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L680378;
    }
    goto L680388;
}
}

namespace at_681060 {
struct C_681060;
struct C_681060_1;
struct C_681060_2;
struct C_681060_3;
struct C_681060_4;
struct C_681060_5;
struct C_681060 {
    void f_681060();
    char _0[0x1340];
    C_681060_3* m1340;
    char _1348[0xbc];
    float m1404;
    unsigned m1408;
};
struct C_681060_1 {
    void* m0;
    unsigned long m8;
};
struct C_681060_2 {
    void* m0;
    unsigned long m8;
};
struct C_681060_3 {
    char _0[0x58];
    C_681060_4* m58;
    C_681060_4* m60;
    char _68[0x8];
    void* m70;
};
struct C_681060_4 {
    C_681060_5* m0;
};
struct C_681060_5 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c9fab;
extern char data_16dc7b9;
void C_681060::f_681060() {
    C_681060_1 fr10;
    C_681060_2 fr0;
    m1404 = 0.022222223f;
    m1408 = 2949120;
    C_681060_3* x8_2 = m1340;
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    if (x8_2->m70) {
        auto v_10_ = x8_2->m60;
        C_681060_4* x9_8 = x8_2->m58;
        if (v_10_ != x9_8 && x9_8) {
            C_681060_5* x0_1 = x9_8->m0;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
        }
    }
}
}

namespace at_6817f0 {
struct C_6817f0_2;
struct C_6817f0;
struct C_6817f0_1;
struct C_6817f0_2 {
    void sub_06810e0(unsigned);
    void sub_06818f0();
};
struct C_6817f0 {
    void sub_0681940();
    void sub_0681f20();
    void sub_0682010();
    void f_6817f0();
    char _0[0xff0];
    C_6817f0_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x352];
    C_6817f0_1* m1350;
    char _1358[0xa8];
    unsigned char m1400;
};
struct C_6817f0_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
void C_6817f0::f_6817f0() {
    C_6817f0_1* x0_1 = m1350;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_06810e0(x0_2);
        }
    }
    mff0.sub_06818f0();
    sub_0681940();
    sub_0681f20();
    if (m1400 != 0) {
        sub_0682010();
        return;
    }
}
}

namespace at_681f20 {
struct C_681f20;
struct C_681f20_1;
struct C_681f20_2;
struct C_681f20_3;
struct C_681f20_4;
struct C_681f20_5;
struct C_681f20 {
    void f_681f20();
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x342];
    C_681f20_3* m1340;
    char _1348[0xc0];
    short m1408;
    short m140a;
};
struct C_681f20_1 {
    void* m0;
    unsigned long m8;
};
struct C_681f20_2 {
    void* m0;
    unsigned long m8;
};
struct C_681f20_3 {
    bool sub_0e3b220(void*, unsigned);
    char _0[0x58];
    C_681f20_4* m58;
    C_681f20_4* m60;
    char _68[0x8];
    void* m70;
};
struct C_681f20_4 {
    C_681f20_5* m0;
};
struct C_681f20_5 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c9fab;
extern char data_16dc7b9;
void C_681f20::f_681f20() {
    C_681f20_1 fr10;
    C_681f20_2 fr0;
    unsigned x8_1 = (unsigned)m1408;
    if ((int)x8_1 < (int)m140a) {
        m1408 = x8_1 + 1;
    }
    C_681f20_3* x0_1 = m1340;
    fr10.m0 = &data_16c9fab;
    fr10.m8 = 11;
    if (!x0_1->sub_0e3b220(&fr10, 0) && (int)m1408 >= (int)m140a && mffd != 8) {
        C_681f20_3* x19_2 = m1340;
        fr0.m0 = &data_16c9fab;
        fr0.m8 = 11;
        if (x19_2->m70) {
            auto v_16_ = x19_2->m60;
            C_681f20_4* x8_7 = x19_2->m58;
            if (v_16_ != x8_7 && x8_7) {
                C_681f20_5* x0_3 = x8_7->m0;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4ee0(&fr10, &fr0);
                auto v_22_ = x19_2->m60;
                C_681f20_4* x8_9 = x19_2->m58;
                if (v_22_ != x8_9 && x8_9) {
                    C_681f20_5* x0_4 = x8_9->m0;
                    fr10.m0 = &data_16dc7b9;
                    fr10.m8 = 5;
                    x0_4->sub_10d4410(&fr10, &fr0);
                }
            }
        }
    }
}
}

namespace at_683c70 {
struct C_683c70_3;
struct C_683c70;
struct C_683c70_1;
struct C_683c70_2;
struct C_683c70_3 {
};
struct C_683c70 {
    void f_683c70();
    char _0[0x1240];
    C_683c70_3 m1240;
    char _1241[0xdf];
    void* m1320;
    Owner* m1328;
};
struct C_683c70_1 {
    void sub_01769b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_683c70_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c81f8;
void C_683c70::f_683c70() {
    C_683c70_1 fr10;
    C_683c70_2 fr0;
    fr0.m0 = &data_16c81f8;
    fr0.m8 = 17;
    fr10.sub_01769b0(this, &fr0, &m1240);
    void* x8_4 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m1328;
    m1320 = x8_4;
    m1328 = x9_2;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_6848b0 {
struct C_6848b0 {
    void f_6848b0();
    char _0[0x1030];
    C_6848b0* m1030;
    Method m1038;
    Method m1048;
    Method m1058;
    Method m1068;
    Method m1078;
    Method m1088;
    Method m1098;
    Method m10a8;
    Method m10b8;
    Method m10c8;
    Method m10d8;
    Method m10e8;
    Method m10f8;
    Method m1108;
    Method m1118;
    Method m1128;
    Method m1138;
    Method m1148;
    Method m1158;
    Method m1168;
    Method m1178;
    Method m1188;
    Method m1198;
    Method m11a8;
    Method m11b8;
    Method m11c8;
    Method m11d8;
    char _11e8[0x8];
    unsigned short m11f0;
    char _11f2[0x6];
    void* m11f8;
    void* m1200;
    void* m1208;
    void* m1210;
    void* m1218;
    void* m1220;
    void* m1228;
    void* m1230;
    void* m1238;
};
struct At { void sub_0688380(); void sub_0688390(); void sub_06883a0(); void sub_06885b0(); void sub_0688740(); void sub_06887a0(); void sub_06888e0(); void sub_0689320(); void sub_0689340(); void sub_0689390(); void sub_0689480(); void sub_06896f0(); void sub_0689840(); void sub_0689fa0(); void sub_068a0c0(); void sub_068a110(); void sub_068a200(); };
extern char data_16ba418;
extern char data_16bbaf2;
extern char data_16c083a;
extern char data_16ca025;
extern char data_16d1ff7;
extern char data_16d45e3;
extern char data_16d7904;
extern char data_16da723;
extern char data_16e1337;
void C_6848b0::f_6848b0() {
    m1030 = this;
    m11f0 = 0;
    m1038 = (Method)nullptr;
    m1048 = (Method)&At::sub_0688380;
    m1058 = (Method)nullptr;
    m11f8 = &data_16d7904;
    m1068 = (Method)&At::sub_0688390;
    m1078 = (Method)&At::sub_06883a0;
    m1088 = (Method)nullptr;
    m1200 = &data_16d45e3;
    m1098 = (Method)&At::sub_06885b0;
    m10a8 = (Method)&At::sub_0688740;
    m10b8 = (Method)nullptr;
    m1208 = &data_16ba418;
    m10c8 = (Method)&At::sub_06887a0;
    m10d8 = (Method)&At::sub_06888e0;
    m10e8 = (Method)nullptr;
    m1210 = &data_16da723;
    m10f8 = (Method)&At::sub_0689320;
    m1108 = (Method)&At::sub_0689340;
    m1118 = (Method)nullptr;
    m1218 = &data_16d1ff7;
    m1128 = (Method)&At::sub_0689390;
    m1138 = (Method)&At::sub_0689480;
    m1148 = (Method)nullptr;
    m1220 = &data_16ca025;
    m1158 = (Method)&At::sub_06896f0;
    m1168 = (Method)&At::sub_0689840;
    m1178 = (Method)nullptr;
    m1228 = &data_16e1337;
    m1188 = (Method)&At::sub_0689fa0;
    m1198 = (Method)&At::sub_068a0c0;
    m11a8 = (Method)nullptr;
    m1230 = &data_16c083a;
    m11b8 = (Method)&At::sub_068a110;
    m11c8 = (Method)&At::sub_068a200;
    m11d8 = (Method)nullptr;
    m1238 = &data_16bbaf2;
}
}

namespace at_684a90 {
struct C_684a90;
struct C_684a90_1;
struct C_684a90_2;
struct C_684a90_3;
struct C_684a90_7;
struct C_684a90_4;
struct C_684a90_5;
struct C_684a90_6;
struct C_684a90 {
    void f_684a90();
    char _0[0x1330];
    void* m1330;
    Owner* m1338;
    char _1340[0x10];
    C_684a90_4* m1350;
    C_684a90* m1358;
};
struct C_684a90_1 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_684a90_4* m0;
    C_684a90* m8;
    char _10[0x10];
    C_684a90_6* m20;
    char _28[0x8];
};
struct C_684a90_2 {
    void* m0;
    unsigned long m8;
};
struct C_684a90_3 {
    C_684a90_4* m0;
    C_684a90* m8;
    char _10[0x10];
    C_684a90_5* m20;
    char _28[0x8];
};
struct C_684a90_7 {
};
struct C_684a90_4 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_684a90_7 m80;
    char _81[0x49];
    unsigned short mca;
};
struct C_684a90_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_684a90_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_16e341d;
extern char data_16f5fe4;
extern C_684a90_4 data_1ba91a8;
void C_684a90::f_684a90() {
    C_684a90_1 fr40;
    C_684a90_2 fr30;
    C_684a90_3 fr0;
    fr30.m0 = &data_16e341d;
    fr30.m8 = 22;
    fr40.sub_0169080(this, &fr30, &data_16f5fe4);
    C_684a90_4* x8_4 = fr40.m0;
    C_684a90* x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_684a90* x20_1 = m1358;
    m1350 = x8_4;
    m1358 = x9_1;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    C_684a90* x20_2 = fr40.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    C_684a90_4* x8_5 = m1350;
    x8_5->mca = 65535;
    C_684a90_4* x8_6 = m1350;
    fr0.m0 = &data_1ba91a8;
    fr0.m8 = this;
    fr0.m20 = (C_684a90_5*)&fr0;
    fr40.m20 = (C_684a90_6*)&fr40;
    fr40.m0 = &data_1ba91a8;
    fr40.m8 = this;
    fr40.sub_0169730(&x8_6->m80);
    C_684a90_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_684a90_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_684a90_4* x8_12 = m1350;
    void* x10_2 = m1330;
    Owner* x9_5 = m1338;
    if (x9_5) {
        x9_5->__add_shared();
    }
    Owner* x19_2 = x8_12->m60;
    x8_12->m58 = x10_2;
    x8_12->m60 = x9_5;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_6873a0 {
struct C_6873a0 {
    void f_6873a0();
    char _0[0x1b8];
    float m1b8;
    unsigned char m1bc;
};
void C_6873a0::f_6873a0() {
    m1b8 = 0.5f;
    m1bc = 1;
}
}

namespace at_6873c0 {
struct C_6873c0_2;
struct C_6873c0;
struct C_6873c0_1;
struct C_6873c0_2 {
    void sub_0682fa0(unsigned);
};
struct C_6873c0 {
    void f_6873c0();
    char _0[0x10];
    C_6873c0_2 m10;
    char _11[0x1a3];
    unsigned m1b4;
    float m1b8;
    unsigned char m1bc;
};
struct C_6873c0_1 {
    float m0;
};
extern C_6873c0_1 data_1cc6e88;
void C_6873c0::f_6873c0() {
    unsigned x8_1 = m1b4;
    unsigned x8_2 = x8_1 + 0xf49f49f0;
    float s0_1 = m1b8;
    m1b4 = x8_2;
    if (m1bc == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        m10.sub_0682fa0(3);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1b8 = s0_3;
    if (s0_3 <= 0.0f) {
        m10.sub_0682fa0(3);
        return;
    }
}
}

namespace at_688740 {
struct C_688740_1;
struct C_688740;
struct C_688740_2;
struct C_688740_1 {
    void sub_06810e0(unsigned);
};
struct C_688740 {
    void f_688740();
    char _0[0xff0];
    C_688740_1 mff0;
    char _ff1[0x7];
    unsigned mff8;
    char _ffc[0x254];
    C_688740_2* m1250;
    char _1258[0x1a8];
    unsigned char m1400;
};
struct C_688740_2 {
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
    virtual unsigned v23(unsigned);
};
void C_688740::f_688740() {
    if (mff8 != 0) {
        m1400 = 1;
    }
    if (m1250->v23(0) >> 0 & 1) {
        mff0.sub_06810e0(3);
        return;
    }
}
}

namespace at_689320 {
struct C_689320 {
    void f_689320();
    char _0[0x13dc];
    float m13dc;
    unsigned char m13e0;
};
void C_689320::f_689320() {
    m13dc = 5.0f;
    m13e0 = 1;
}
}

namespace at_689340 {
struct C_689340_2;
struct C_689340;
struct C_689340_1;
struct C_689340_2 {
    void sub_06810e0(unsigned);
};
struct C_689340 {
    void f_689340();
    char _0[0xff0];
    C_689340_2 mff0;
    char _ff1[0x3eb];
    float m13dc;
    unsigned char m13e0;
};
struct C_689340_1 {
    float m0;
};
extern C_689340_1 data_1cc6e88;
void C_689340::f_689340() {
    auto v_2_ = m13e0;
    float s0_1 = m13dc;
    if (v_2_ == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        mff0.sub_06810e0(5);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m13dc = s0_3;
    if (s0_3 <= 0.0f) {
        mff0.sub_06810e0(5);
        return;
    }
}
}

namespace at_689fa0 {
struct C_689fa0;
struct C_689fa0_1;
struct C_689fa0_2;
struct C_689fa0_3;
struct C_689fa0_4;
struct C_689fa0_5;
struct C_689fa0 {
    void sub_068a250();
    void f_689fa0();
    char _0[0x1250];
    C_689fa0_1* m1250;
    char _1258[0x8];
    void* m1260;
    Owner* m1268;
    char _1270[0x178];
    C_689fa0_2* m13e8;
};
struct C_689fa0_1 {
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
    virtual void v17(void*, float, float);
};
struct C_689fa0_2 {
    char _0[0x170];
    C_689fa0_4* m170;
    char _178[0x8];
    C_689fa0_5* m180;
};
struct C_689fa0_3 {
    void* m0;
    Owner* m8;
};
struct C_689fa0_4 {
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
struct C_689fa0_5 {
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
void C_689fa0::f_689fa0() {
    C_689fa0_1* x0_1;
    Owner* x20_1;
    C_689fa0_2* x20_2;
    Owner* x8_2;
    C_689fa0_3 fr0;
    x0_1 = m1250;
    fr0.m0 = m1260;
    x8_2 = m1268;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = m13e8;
    x20_2->m170->v21(0);
    x20_2->m180->v21(0);
    sub_068a250();
}
}

namespace at_68a0c0 {
struct C_68a0c0_1;
struct C_68a0c0;
struct C_68a0c0_2;
struct C_68a0c0_1 {
    void sub_06810e0(unsigned);
};
struct C_68a0c0 {
    void f_68a0c0();
    char _0[0xff0];
    C_68a0c0_1 mff0;
    char _ff1[0x25f];
    C_68a0c0_2* m1250;
};
struct C_68a0c0_2 {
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
    virtual unsigned v23(unsigned);
};
void C_68a0c0::f_68a0c0() {
    if (m1250->v23(0) >> 0 & 1) {
        mff0.sub_06810e0(3);
        return;
    }
}
}

namespace at_68a110 {
struct C_68a110;
struct C_68a110_1;
struct C_68a110_2;
struct C_68a110 {
    void sub_068a250();
    void f_68a110();
    char _0[0x1250];
    C_68a110_1* m1250;
    char _1258[0x48];
    void* m12a0;
    Owner* m12a8;
};
struct C_68a110_1 {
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
    virtual void v17(void*, float, float);
};
struct C_68a110_2 {
    void* m0;
    Owner* m8;
};
void C_68a110::f_68a110() {
    C_68a110_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_68a110_2 fr0;
    x0_1 = m1250;
    fr0.m0 = m12a0;
    x8_2 = m12a8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_068a250();
}
}

namespace at_68a200 {
struct C_68a200;
struct C_68a200_1;
struct C_68a200_2;
struct C_68a200 {
    void f_68a200();
    char _0[0x1250];
    C_68a200_1* m1250;
    char _1258[0x128];
    C_68a200_2* m1380;
};
struct C_68a200_1 {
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
    virtual unsigned v23(unsigned);
};
struct C_68a200_2 {
    void sub_00f0980();
};
void C_68a200::f_68a200() {
    if (m1250->v23(0) >> 0 & 1) {
        m1380->sub_00f0980();
        return;
    }
}
}

namespace at_68a360 {
struct C_68a360_3;
struct C_68a360;
struct C_68a360_1;
struct C_68a360_2;
struct C_68a360_4;
struct C_68a360_3 {
    void sub_0682fa0(unsigned);
};
struct C_68a360 {
    void f_68a360(C_68a360_2* x1);
    char _0[0x10];
    C_68a360_3 m10;
    char _11[0xc];
    unsigned char m1d;
    char _1e[0x172];
    void* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
    char _1b0[0x10];
    C_68a360_4* m1c0;
};
struct C_68a360_1 {
    void* m0;
    void* m8;
};
struct C_68a360_2 {
    void* m0;
    void* m8;
};
struct C_68a360_4 {
    virtual void v0();
    virtual void v1();
    virtual C_68a360_1* v2(unsigned);
};
void C_68a360::f_68a360(C_68a360_2* x1) {
    m1a8 = x1->m8;
    m1a0 = x1->m0;
    C_68a360_1* x0_2 = m1c0->v2((unsigned)(unsigned long)x1);
    void* x9_1 = x0_2->m8;
    m190 = x0_2->m0;
    m198 = x9_1;
    if (m1d == 1) {
        return;
    }
    m10.sub_0682fa0(1);
}
}

namespace at_68aba0 {
struct C_68aba0_0;
struct C_68aba0_1;
struct C_68aba0_2;
struct C_68aba0_0 {
    char _0[0x1350];
    void* m1350;
};
struct C_68aba0_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_68aba0_2 {
    C_68aba0_0* m0;
    Owner* m8;
};
void sub_0131230(void*, void*, void*, void*);
void sub_067ef50(void*) noexcept;
void f_68aba0(C_68aba0_2* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    C_68aba0_0* x22_2;
    unsigned short fre4_; C_68aba0_1& fre4 = *(C_68aba0_1*)&fre4_;
    fre4.m0 = p1;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        {
        auto c3_ = [&]() INLINE {
            sub_067ef50(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0131230(x22_2->m1350, &fre4, x2, x3);
        c3.on = false;
        }
    }
    sub_067ef50(x19_1);
}
}

namespace at_68ada0 {
struct C_68ada0_0;
struct C_68ada0_1;
struct C_68ada0_2;
struct C_68ada0_0 {
    char _0[0x1350];
    C_68ada0_2* m1350;
};
struct C_68ada0_1 {
    C_68ada0_0* m0;
    Owner* m8;
};
struct C_68ada0_2 {
    char _0[0xdb];
    unsigned char mdb;
};
void sub_067ef50(void*);
unsigned f_68ada0(C_68ada0_1* x0) {
    Owner* x19_1;
    C_68ada0_0* x20_2;
    unsigned x20_3;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        x20_3 = x20_2->m1350->mdb == 0;
    }
    sub_067ef50(x19_1);
    return x20_3;
}
}

namespace at_68e540 {
struct C_68e540_5;
struct C_68e540_4;
struct C_68e540;
struct C_68e540_1;
struct C_68e540_2;
struct C_68e540_3;
struct C_68e540_5 {
    void sub_068f430(unsigned);
};
struct C_68e540_4 {
};
struct C_68e540 {
    void sub_068ef30();
    void f_68e540();
    char _0[0x80];
    C_68e540_2* m80;
    C_68e540_3* m88;
    char _90[0x1d0];
    C_68e540_4 m260;
    char _261[0xd8f];
    C_68e540_5 mff0;
    char _ff1[0x60f];
    C_68e540_1* m1600;
};
struct C_68e540_1 {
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
struct C_68e540_2 {
    void sub_0fb68e0(void*);
};
struct C_68e540_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_68e540::f_68e540() {
    C_68e540_1* x0_1;
    C_68e540_2* x0_2;
    C_68e540_3* x20_1;
    C_68e540_2* x21_1;
    x0_1 = m1600;
    x0_1->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L68e594;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L68e5c8;
    }
L68e594:;
    if (!x21_1) {
        goto L68e5a8;
    }
L68e598:;
    x0_2 = m80;
    if (!x0_2) {
        goto L68e5a8;
    }
n4:;
    x0_2->sub_0fb68e0(&m260);
L68e5a8:;
    sub_068ef30();
    mff0.sub_068f430(0);
    return;
L68e5c8:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L68e598;
    }
    goto L68e5a8;
}
}

namespace at_68ef30 {
struct C_68ef30;
struct C_68ef30_1;
struct C_68ef30 {
    void f_68ef30() noexcept;
    char _0[0x1610];
    C_68ef30_1* m1610;
    char _1618[0x48];
    void* m1660;
    void* m1668;
    void* m1670;
    void* m1678;
    void* m1680;
    void* m1688;
    void* m1690;
    void* m1698;
    void* m16a0;
    void* m16a8;
    void* m16b0;
    void* m16b8;
    void* m16c0;
    void* m16c8;
    void* m16d0;
    void* m16d8;
    void* m16e0;
    void* m16e8;
    void* m16f0;
    void* m16f8;
    void* m1700;
    void* m1708;
    void* m1710;
    void* m1718;
    void* m1720;
    void* m1728;
    void* m1730;
    void* m1738;
    void* m1740;
    void* m1748;
    void* m1750;
    void* m1758;
    void* m1760;
    void* m1768;
    void* m1770;
    void* m1778;
    void* m1780;
    void* m1788;
    void* m1790;
    void* m1798;
    void* m17a0;
    void* m17a8;
    void* m17b0;
    void* m17b8;
    void* m17c0;
    void* m17c8;
    void* m17d0;
    void* m17d8;
    void* m17e0;
    void* m17e8;
    void* m17f0;
    void* m17f8;
    void* m1800;
    void* m1808;
    void* m1810;
    void* m1818;
    void* m1820;
    void* m1828;
    void* m1830;
    void* m1838;
    void* m1840;
    void* m1848;
    void* m1850;
    void* m1858;
    void* m1860;
    void* m1868;
    void* m1870;
    void* m1878;
    void* m1880;
    void* m1888;
    void* m1890;
    void* m1898;
    void* m18a0;
    void* m18a8;
    void* m18b0;
    void* m18b8;
    void* m18c0;
    void* m18c8;
    void* m18d0;
    void* m18d8;
    void* m18e0;
    void* m18e8;
    void* m18f0;
    void* m18f8;
    void* m1900;
    void* m1908;
    void* m1910;
    void* m1918;
    void* m1920;
    void* m1928;
    void* m1930;
    void* m1938;
    void* m1940;
    void* m1948;
    void* m1950;
    void* m1958;
    void* m1960;
    void* m1968;
    void* m1970;
    void* m1978;
    void* m1980;
    void* m1988;
    void* m1990;
    void* m1998;
    void* m19a0;
    void* m19a8;
    void* m19b0;
    void* m19b8;
    void* m19c0;
    void* m19c8;
    void* m19d0;
    void* m19d8;
    void* m19e0;
    void* m19e8;
    void* m19f0;
    void* m19f8;
    void* m1a00;
    void* m1a08;
    void* m1a10;
    void* m1a18;
    void* m1a20;
    void* m1a28;
    void* m1a30;
    void* m1a38;
    void* m1a40;
    void* m1a48;
    void* m1a50;
    void* m1a58;
    void* m1a60;
    void* m1a68;
    void* m1a70;
    void* m1a78;
    void* m1a80;
    void* m1a88;
    void* m1a90;
    void* m1a98;
    void* m1aa0;
    void* m1aa8;
    void* m1ab0;
    void* m1ab8;
    void* m1ac0;
    void* m1ac8;
    void* m1ad0;
    void* m1ad8;
    void* m1ae0;
    void* m1ae8;
    void* m1af0;
    void* m1af8;
    void* m1b00;
    void* m1b08;
    void* m1b10;
    void* m1b18;
    void* m1b20;
    void* m1b28;
    void* m1b30;
    void* m1b38;
    void* m1b40;
    void* m1b48;
    void* m1b50;
    void* m1b58;
    void* m1b60;
    void* m1b68;
    void* m1b70;
    void* m1b78;
    void* m1b80;
    void* m1b88;
    void* m1b90;
    void* m1b98;
    void* m1ba0;
    void* m1ba8;
    void* m1bb0;
    void* m1bb8;
    void* m1bc0;
    void* m1bc8;
    void* m1bd0;
    void* m1bd8;
    void* m1be0;
    void* m1be8;
    void* m1bf0;
    void* m1bf8;
    void* m1c00;
    void* m1c08;
    void* m1c10;
    void* m1c18;
    void* m1c20;
    void* m1c28;
    void* m1c30;
    void* m1c38;
    void* m1c40;
    void* m1c48;
    void* m1c50;
    void* m1c58;
    void* m1c60;
    void* m1c68;
    void* m1c70;
    void* m1c78;
    void* m1c80;
    void* m1c88;
    void* m1c90;
    void* m1c98;
};
struct C_68ef30_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
void C_68ef30::f_68ef30() noexcept {
    C_68ef30_1* x20_1 = m1610;
    if (x20_1->me0 != 0) {
        x20_1->sub_0fb63e0();
    }
    m1668 = x20_1->mb8;
    m1660 = x20_1->mb0;
    m1678 = x20_1->mb8;
    m1670 = x20_1->mb0;
    m1688 = x20_1->mb8;
    m1680 = x20_1->mb0;
    m1698 = x20_1->mb8;
    m1690 = x20_1->mb0;
    m16a8 = x20_1->mb8;
    m16a0 = x20_1->mb0;
    m16b8 = x20_1->mb8;
    m16b0 = x20_1->mb0;
    void* x9_1 = x20_1->mb8;
    m16c0 = x20_1->mb0;
    m16c8 = x9_1;
    void* x8_15 = x20_1->mb0;
    m16d8 = x20_1->mb8;
    m16d0 = x8_15;
    void* x8_16 = x20_1->mb0;
    m16e8 = x20_1->mb8;
    m16e0 = x8_16;
    void* x8_17 = x20_1->mb0;
    m16f8 = x20_1->mb8;
    m16f0 = x8_17;
    void* x8_18 = x20_1->mb0;
    m1708 = x20_1->mb8;
    m1700 = x8_18;
    void* x8_19 = x20_1->mb0;
    m1718 = x20_1->mb8;
    m1710 = x8_19;
    void* x8_20 = x20_1->mb0;
    m1728 = x20_1->mb8;
    m1720 = x8_20;
    void* x8_21 = x20_1->mb0;
    m1738 = x20_1->mb8;
    m1730 = x8_21;
    void* x8_22 = x20_1->mb0;
    m1748 = x20_1->mb8;
    m1740 = x8_22;
    void* x8_23 = x20_1->mb0;
    m1758 = x20_1->mb8;
    m1750 = x8_23;
    void* x8_24 = x20_1->mb0;
    m1768 = x20_1->mb8;
    m1760 = x8_24;
    void* x8_25 = x20_1->mb0;
    m1778 = x20_1->mb8;
    m1770 = x8_25;
    void* x8_26 = x20_1->mb0;
    m1788 = x20_1->mb8;
    m1780 = x8_26;
    void* x8_27 = x20_1->mb0;
    m1798 = x20_1->mb8;
    m1790 = x8_27;
    void* x8_28 = x20_1->mb0;
    m17a8 = x20_1->mb8;
    m17a0 = x8_28;
    void* x8_29 = x20_1->mb0;
    m17b8 = x20_1->mb8;
    m17b0 = x8_29;
    void* x8_30 = x20_1->mb0;
    m17c8 = x20_1->mb8;
    m17c0 = x8_30;
    void* x8_31 = x20_1->mb0;
    m17d8 = x20_1->mb8;
    m17d0 = x8_31;
    void* x8_32 = x20_1->mb0;
    m17e8 = x20_1->mb8;
    m17e0 = x8_32;
    void* x8_33 = x20_1->mb0;
    m17f8 = x20_1->mb8;
    m17f0 = x8_33;
    void* x8_34 = x20_1->mb0;
    m1808 = x20_1->mb8;
    m1800 = x8_34;
    void* x8_35 = x20_1->mb0;
    m1818 = x20_1->mb8;
    m1810 = x8_35;
    void* x8_36 = x20_1->mb0;
    m1828 = x20_1->mb8;
    m1820 = x8_36;
    void* x8_37 = x20_1->mb0;
    m1838 = x20_1->mb8;
    m1830 = x8_37;
    void* x8_38 = x20_1->mb0;
    m1848 = x20_1->mb8;
    m1840 = x8_38;
    void* x8_39 = x20_1->mb0;
    m1858 = x20_1->mb8;
    m1850 = x8_39;
    void* x8_40 = x20_1->mb0;
    m1868 = x20_1->mb8;
    m1860 = x8_40;
    void* x8_41 = x20_1->mb0;
    m1878 = x20_1->mb8;
    m1870 = x8_41;
    void* x8_42 = x20_1->mb0;
    m1888 = x20_1->mb8;
    m1880 = x8_42;
    void* x8_43 = x20_1->mb0;
    m1898 = x20_1->mb8;
    m1890 = x8_43;
    void* x8_44 = x20_1->mb0;
    m18a8 = x20_1->mb8;
    m18a0 = x8_44;
    void* x8_45 = x20_1->mb0;
    m18b8 = x20_1->mb8;
    m18b0 = x8_45;
    void* x8_46 = x20_1->mb0;
    m18c8 = x20_1->mb8;
    m18c0 = x8_46;
    void* x8_47 = x20_1->mb0;
    m18d8 = x20_1->mb8;
    m18d0 = x8_47;
    void* x8_48 = x20_1->mb0;
    m18e8 = x20_1->mb8;
    m18e0 = x8_48;
    void* x8_49 = x20_1->mb0;
    m18f8 = x20_1->mb8;
    m18f0 = x8_49;
    void* x8_50 = x20_1->mb0;
    m1908 = x20_1->mb8;
    m1900 = x8_50;
    void* x8_51 = x20_1->mb0;
    m1918 = x20_1->mb8;
    m1910 = x8_51;
    void* x8_52 = x20_1->mb0;
    m1928 = x20_1->mb8;
    m1920 = x8_52;
    void* x8_53 = x20_1->mb0;
    m1938 = x20_1->mb8;
    m1930 = x8_53;
    void* x8_54 = x20_1->mb0;
    m1948 = x20_1->mb8;
    m1940 = x8_54;
    void* x8_55 = x20_1->mb0;
    m1958 = x20_1->mb8;
    m1950 = x8_55;
    void* x8_56 = x20_1->mb0;
    m1968 = x20_1->mb8;
    m1960 = x8_56;
    void* x8_57 = x20_1->mb0;
    m1978 = x20_1->mb8;
    m1970 = x8_57;
    void* x8_58 = x20_1->mb0;
    m1988 = x20_1->mb8;
    m1980 = x8_58;
    void* x8_59 = x20_1->mb0;
    m1998 = x20_1->mb8;
    m1990 = x8_59;
    void* x8_60 = x20_1->mb0;
    m19a8 = x20_1->mb8;
    m19a0 = x8_60;
    void* x8_61 = x20_1->mb0;
    m19b8 = x20_1->mb8;
    m19b0 = x8_61;
    void* x8_62 = x20_1->mb0;
    m19c8 = x20_1->mb8;
    m19c0 = x8_62;
    void* x8_63 = x20_1->mb0;
    m19d8 = x20_1->mb8;
    m19d0 = x8_63;
    void* x8_64 = x20_1->mb0;
    m19e8 = x20_1->mb8;
    m19e0 = x8_64;
    void* x8_65 = x20_1->mb0;
    m19f8 = x20_1->mb8;
    m19f0 = x8_65;
    void* x8_66 = x20_1->mb0;
    m1a08 = x20_1->mb8;
    m1a00 = x8_66;
    void* x8_67 = x20_1->mb0;
    m1a18 = x20_1->mb8;
    m1a10 = x8_67;
    void* x8_68 = x20_1->mb0;
    m1a28 = x20_1->mb8;
    m1a20 = x8_68;
    void* x8_69 = x20_1->mb0;
    m1a38 = x20_1->mb8;
    m1a30 = x8_69;
    void* x8_70 = x20_1->mb0;
    m1a48 = x20_1->mb8;
    m1a40 = x8_70;
    void* x8_71 = x20_1->mb0;
    m1a58 = x20_1->mb8;
    m1a50 = x8_71;
    void* x8_72 = x20_1->mb0;
    m1a68 = x20_1->mb8;
    m1a60 = x8_72;
    void* x8_73 = x20_1->mb0;
    m1a78 = x20_1->mb8;
    m1a70 = x8_73;
    void* x8_74 = x20_1->mb0;
    m1a88 = x20_1->mb8;
    m1a80 = x8_74;
    void* x8_75 = x20_1->mb0;
    m1a98 = x20_1->mb8;
    m1a90 = x8_75;
    void* x8_76 = x20_1->mb0;
    m1aa8 = x20_1->mb8;
    m1aa0 = x8_76;
    void* x8_77 = x20_1->mb0;
    m1ab8 = x20_1->mb8;
    m1ab0 = x8_77;
    void* x8_78 = x20_1->mb0;
    m1ac8 = x20_1->mb8;
    m1ac0 = x8_78;
    void* x8_79 = x20_1->mb0;
    m1ad8 = x20_1->mb8;
    m1ad0 = x8_79;
    void* x8_80 = x20_1->mb0;
    m1ae8 = x20_1->mb8;
    m1ae0 = x8_80;
    void* x8_81 = x20_1->mb0;
    m1af8 = x20_1->mb8;
    m1af0 = x8_81;
    void* x8_82 = x20_1->mb0;
    m1b08 = x20_1->mb8;
    m1b00 = x8_82;
    void* x8_83 = x20_1->mb0;
    m1b18 = x20_1->mb8;
    m1b10 = x8_83;
    void* x8_84 = x20_1->mb0;
    m1b28 = x20_1->mb8;
    m1b20 = x8_84;
    void* x8_85 = x20_1->mb0;
    m1b38 = x20_1->mb8;
    m1b30 = x8_85;
    void* x8_86 = x20_1->mb0;
    m1b48 = x20_1->mb8;
    m1b40 = x8_86;
    void* x8_87 = x20_1->mb0;
    m1b58 = x20_1->mb8;
    m1b50 = x8_87;
    void* x8_88 = x20_1->mb0;
    m1b68 = x20_1->mb8;
    m1b60 = x8_88;
    void* x8_89 = x20_1->mb0;
    m1b78 = x20_1->mb8;
    m1b70 = x8_89;
    void* x8_90 = x20_1->mb0;
    m1b88 = x20_1->mb8;
    m1b80 = x8_90;
    void* x8_91 = x20_1->mb0;
    m1b98 = x20_1->mb8;
    m1b90 = x8_91;
    void* x8_92 = x20_1->mb0;
    m1ba8 = x20_1->mb8;
    m1ba0 = x8_92;
    void* x8_93 = x20_1->mb0;
    m1bb8 = x20_1->mb8;
    m1bb0 = x8_93;
    void* x8_94 = x20_1->mb0;
    m1bc8 = x20_1->mb8;
    m1bc0 = x8_94;
    void* x8_95 = x20_1->mb0;
    m1bd8 = x20_1->mb8;
    m1bd0 = x8_95;
    void* x8_96 = x20_1->mb0;
    m1be8 = x20_1->mb8;
    m1be0 = x8_96;
    void* x8_97 = x20_1->mb0;
    m1bf8 = x20_1->mb8;
    m1bf0 = x8_97;
    void* x8_98 = x20_1->mb0;
    m1c08 = x20_1->mb8;
    m1c00 = x8_98;
    void* x8_99 = x20_1->mb0;
    m1c18 = x20_1->mb8;
    m1c10 = x8_99;
    void* x8_100 = x20_1->mb0;
    m1c28 = x20_1->mb8;
    m1c20 = x8_100;
    void* x8_101 = x20_1->mb0;
    m1c38 = x20_1->mb8;
    m1c30 = x8_101;
    void* x8_102 = x20_1->mb0;
    m1c48 = x20_1->mb8;
    m1c40 = x8_102;
    void* x8_103 = x20_1->mb0;
    m1c58 = x20_1->mb8;
    m1c50 = x8_103;
    void* x8_104 = x20_1->mb0;
    m1c68 = x20_1->mb8;
    m1c60 = x8_104;
    void* x8_105 = x20_1->mb0;
    m1c78 = x20_1->mb8;
    m1c70 = x8_105;
    void* x8_106 = x20_1->mb0;
    m1c88 = x20_1->mb8;
    m1c80 = x8_106;
    void* x8_107 = x20_1->mb0;
    m1c98 = x20_1->mb8;
    m1c90 = x8_107;
}
}

namespace at_68f9b0 {
struct C_68f9b0_2;
struct C_68f9b0_7;
struct C_68f9b0_8;
struct C_68f9b0_9;
struct C_68f9b0_10;
struct C_68f9b0;
struct C_68f9b0_1;
struct C_68f9b0_3;
struct C_68f9b0_4;
struct C_68f9b0_5;
struct C_68f9b0_6;
struct C_68f9b0_2 {
    void sub_068f430(unsigned);
    void sub_068fde0();
};
struct C_68f9b0_7 {
};
struct C_68f9b0_8 {
};
struct C_68f9b0_9 {
};
struct C_68f9b0_10 {
};
struct C_68f9b0 {
    void sub_068fb10(unsigned);
    void sub_068fe30();
    void f_68f9b0();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_68f9b0_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x396];
    short m1394;
    short m1396;
    char _1398[0x38];
    C_68f9b0_3* m13d0;
    char _13d8[0x8];
    C_68f9b0_4* m13e0;
    char _13e8[0x8];
    C_68f9b0_5* m13f0;
    char _13f8[0x8];
    C_68f9b0_6* m1400;
    char _1408[0x1f8];
    C_68f9b0_1* m1600;
    char _1608[0x178];
    C_68f9b0_7 m1780;
    char _1781[0xdf];
    C_68f9b0_8 m1860;
    char _1861[0xaf];
    C_68f9b0_9 m1910;
    char _1911[0xcf];
    C_68f9b0_10 m19e0;
};
struct C_68f9b0_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_68f9b0_3 {
    void sub_0fb6e00(void*);
};
struct C_68f9b0_4 {
    void sub_0fb6e00(void*);
};
struct C_68f9b0_5 {
    void sub_0fb6e00(void*);
};
struct C_68f9b0_6 {
    void sub_0fb6e00(void*);
};
void C_68f9b0::f_68f9b0() {
    C_68f9b0_1* x0_1;
    unsigned x0_2;
    unsigned char x8_2;
    unsigned x8_4;
    x0_1 = m1600;
    x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb >= x8_2) {
        goto L68fa30;
    }
n11:;
    x0_2 = x0_1->sub_01310e0(mffd);
    if (mffd == (unsigned char)x0_2) {
        goto L68fa30;
    }
n12:;
    mff0.sub_068f430(x0_2);
    sub_068fb10(x0_2);
L68fa30:;
    mff0.sub_068fde0();
    x8_4 = (unsigned)m1394;
    if ((int)x8_4 < (int)m1396) {
        goto L68faa0;
    }
n13:;
    if (m40 >> 31 & 1) {
        goto L68fab0;
    }
L68fa50:;
    sub_068fe30();
    m13d0->sub_0fb6e00(&m1780);
    m13e0->sub_0fb6e00(&m1860);
    m13f0->sub_0fb6e00(&m1910);
    m1400->sub_0fb6e00(&m19e0);
    return;
L68faa0:;
    m1394 = x8_4 + 1;
    if (!(m40 >> 31 & 1)) {
        goto L68fa50;
    }
L68fab0:;
}
}

}
// family 0x0680320 _ZN3per9at_6803208C_6803208f_680320Ev
// family 0x0681060 _ZN3per9at_6810608C_6810608f_681060Ev
// family 0x06817f0 _ZN3per9at_6817f08C_6817f08f_6817f0Ev
// family 0x0681f20 _ZN3per9at_681f208C_681f208f_681f20Ev
// family 0x0683c70 _ZN3per9at_683c708C_683c708f_683c70Ev
// family 0x06848b0 _ZN3per9at_6848b08C_6848b08f_6848b0Ev
// family 0x0684a90 _ZN3per9at_684a908C_684a908f_684a90Ev
// family 0x06873a0 _ZN3per9at_6873a08C_6873a08f_6873a0Ev
// family 0x06873c0 _ZN3per9at_6873c08C_6873c08f_6873c0Ev
// family 0x0688740 _ZN3per9at_6887408C_6887408f_688740Ev
// family 0x0689320 _ZN3per9at_6893208C_6893208f_689320Ev
// family 0x0689340 _ZN3per9at_6893408C_6893408f_689340Ev
// family 0x0689fa0 _ZN3per9at_689fa08C_689fa08f_689fa0Ev
// family 0x068a0c0 _ZN3per9at_68a0c08C_68a0c08f_68a0c0Ev
// family 0x068a110 _ZN3per9at_68a1108C_68a1108f_68a110Ev
// family 0x068a200 _ZN3per9at_68a2008C_68a2008f_68a200Ev
// family 0x068a360 _ZN3per9at_68a3608C_68a3608f_68a360EPNS0_10C_68a360_2E
// family 0x068aba0 _ZN3per9at_68aba08f_68aba0EPNS0_10C_68aba0_2EjPvS3_
// family 0x068ada0 _ZN3per9at_68ada08f_68ada0EPNS0_10C_68ada0_1E
// family 0x068e540 _ZN3per9at_68e5408C_68e5408f_68e540Ev
// family 0x068ef30 _ZN3per9at_68ef308C_68ef308f_68ef30Ev
// family 0x068f9b0 _ZN3per9at_68f9b08C_68f9b08f_68f9b0Ev
