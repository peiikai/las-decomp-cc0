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

namespace per {
namespace at_1b5600 {
struct C_1b5600;
struct C_1b5600_1;
struct C_1b5600_2;
struct C_1b5600 {
    void f_1b5600();
    char _0[0x1300];
    C_1b5600_1* m1300;
    char _1308[0x78];
    void* m1380;
    char _1388[0x8];
    void* m1390;
    Owner* m1398;
    char _13a0[0x10];
    float m13b0;
};
struct C_1b5600_1 {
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
    virtual void v18();
    virtual unsigned v19(void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_1b5600_2 {
    void* m0;
    Owner* m8;
};
void C_1b5600::f_1b5600() {
    C_1b5600_1* x0_1;
    C_1b5600_1* x0_3;
    C_1b5600_1* x0_5;
    Owner* x19_2;
    void* x1_1;
    Owner* x8_7;
    C_1b5600_2 fr0;
    m13b0 = m13b0 + 0.04712389037013054f;
    x0_1 = m1300;
    x1_1 = m1380;
    if (x0_1->v19(x1_1) >> 0 & 1) {
        x0_3 = m1300;
        if (x0_3->v23(0) >> 0 & 1) {
            x0_5 = m1300;
            fr0.m0 = m1390;
            x8_7 = m1398;
            fr0.m8 = x8_7;
            if (x8_7) {
                x8_7->__add_shared();
            }
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_1e = fr0.m8;
                if (x20_1e) {
                    x20_1e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
            c4.on = false;
            }
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
    }
}
}

namespace at_1b66b0 {
struct C_1b66b0;
struct C_1b66b0_1;
struct C_1b66b0_3;
struct C_1b66b0_2;
struct C_1b66b0 {
    void f_1b66b0(unsigned p1);
    C_1b66b0_2* m0;
    Owner* m8;
};
struct C_1b66b0_1 {
    void sub_01b0b90();
};
struct C_1b66b0_3 {
    void sub_01b4270(unsigned);
};
struct C_1b66b0_2 {
    char _0[0xff0];
    C_1b66b0_3 mff0;
};
LOCAL void C_1b66b0::f_1b66b0(unsigned p1) {
    C_1b66b0_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_1b66b0_1* x0_2 = (C_1b66b0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_1b66b0_2* x8_1 = m0;
            if (x8_1) {
                x8_1->mff0.sub_01b4270(p1);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_01b0b90();
}
}

namespace at_1b6860 {
struct C_1b6860;
struct C_1b6860_1;
struct C_1b6860_2;
struct C_1b6860 {
    void f_1b6860(void* x1, void* x2);
    C_1b6860_1* m0;
    Owner* m8;
};
struct C_1b6860_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41(void*, void*, unsigned);
};
struct C_1b6860_2 {
    void sub_01b0b90() noexcept;
};
LOCAL void C_1b6860::f_1b6860(void* x1, void* x2) {
    Owner* x0_1;
    C_1b6860_1* x0_3;
    C_1b6860_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_1b6860_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_01b0b90();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->v41(x1, x2, 0);
        cw.on = false;
    }
    x19_1->sub_01b0b90();
}
}

namespace at_1b6a40 {
struct C_1b6a40;
struct C_1b6a40_1;
struct C_1b6a40_2;
struct C_1b6a40 {
    void f_1b6a40(void* x1, void* x2);
    C_1b6a40_1* m0;
    Owner* m8;
};
struct C_1b6a40_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40(void*, void*);
};
struct C_1b6a40_2 {
    void sub_01b0b90() noexcept;
};
LOCAL void C_1b6a40::f_1b6a40(void* x1, void* x2) {
    Owner* x0_1;
    C_1b6a40_1* x0_3;
    C_1b6a40_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_1b6a40_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_01b0b90();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->v40(x1, x2);
        cw.on = false;
    }
    x19_1->sub_01b0b90();
}
}

namespace at_1b6be0 {
struct C_1b6be0;
struct C_1b6be0_1;
struct C_1b6be0_2;
struct C_1b6be0 {
    unsigned long f_1b6be0(void* x1, void* x2);
    C_1b6be0_1* m0;
    Owner* m8;
};
struct C_1b6be0_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual unsigned long v39(void*, void*);
};
struct C_1b6be0_2 {
    void sub_01b0b90() noexcept;
};
unsigned long C_1b6be0::f_1b6be0(void* x1, void* x2) {
    Owner* x0_1;
    C_1b6be0_1* x0_3;
    unsigned long x0_4;
    C_1b6be0_2* x19_1;
    unsigned long x21_2;
    unsigned long x20_2;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_1b6be0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x19_1->sub_01b0b90();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->v39(x1, x2);
        cw.on = false;
        x20_2 = x0_4 & 65280;
        x21_2 = x0_4 & 255;
    } else {
        x20_2 = 0;
        x21_2 = 3;
    }
    x19_1->sub_01b0b90();
    return x20_2 | x21_2;
}
}

namespace at_1b7210 {
struct C_1b7210_2;
struct C_1b7210;
struct C_1b7210_1;
struct C_1b7210_2 {
    void sub_01b7230(void*, unsigned);
};
struct C_1b7210 {
    void f_1b7210(void* x1, C_1b7210_1* x2);
    char _0[0x8];
    C_1b7210_2 m8;
};
struct C_1b7210_1 {
    unsigned char m0;
};
void C_1b7210::f_1b7210(void* x1, C_1b7210_1* x2) {
    m8.sub_01b7230(x1, x2->m0 != 0);
}
}

namespace at_1b7230 {
struct C_1b7230_0;
struct C_1b7230_1;
struct C_1b7230_0 {
    void* m0;
    Owner* m8;
};
struct C_1b7230_1 {
    char _0[0x20];
    V4 m20;
};
void sub_01b0b90(void*) noexcept;
void sub_01b7320(void*, bool, V4);
LOCAL void f_1b7230(C_1b7230_0* x0, C_1b7230_1* x1, bool p2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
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
    auto cw_ = [&]() INLINE {
        sub_01b0b90(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_01b7320(x22_2, p2, x1->m20);
        cw.on = false;
    }
    sub_01b0b90(x19_1);
}
}

namespace at_1be6d0 {
struct C_1be6d0_7;
struct C_1be6d0_6;
struct C_1be6d0;
struct C_1be6d0_1;
struct C_1be6d0_2;
struct C_1be6d0_3;
struct C_1be6d0_4;
struct C_1be6d0_5;
struct C_1be6d0_8;
struct C_1be6d0_9;
struct C_1be6d0_10;
struct C_1be6d0_11;
struct C_1be6d0_7 {
    void sub_01bf890(unsigned);
};
struct C_1be6d0_6 {
};
struct C_1be6d0 {
    void sub_01bfbf0(unsigned, unsigned);
    void f_1be6d0();
    char _0[0x80];
    C_1be6d0_5* m80;
    char _88[0x1d8];
    C_1be6d0_6 m260;
    char _261[0xd8f];
    C_1be6d0_7 mff0;
    char _ff1[0x417];
    C_1be6d0_8* m1408;
    char _1410[0x8];
    C_1be6d0_9* m1418;
    char _1420[0x8];
    C_1be6d0_10* m1428;
    char _1430[0x8];
    C_1be6d0_3* m1438;
    char _1440[0xd8];
    unsigned char m1518;
    char _1519[0xc];
    unsigned char m1525;
    unsigned char m1526;
    char _1527[0x11];
    C_1be6d0_11* m1538;
};
struct C_1be6d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_1be6d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_1be6d0_3 {
    char _0[0x58];
    C_1be6d0_4* m58;
};
struct C_1be6d0_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_1be6d0_5 {
    void sub_0fb68e0(void*);
};
struct C_1be6d0_8 {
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
struct C_1be6d0_9 {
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
struct C_1be6d0_10 {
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
struct C_1be6d0_11 {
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
extern char data_16dc7b9;
extern char data_16e5034;
void C_1be6d0::f_1be6d0() {
    C_1be6d0_1 fr10;
    C_1be6d0_2 fr0;
    m1525 = 0;
    m1518 = 4;
    sub_01bfbf0(0, 1);
    C_1be6d0_3* x8_3 = m1438;
    fr0.m0 = &data_16e5034;
    fr0.m8 = 9;
    C_1be6d0_4* x0_1 = x8_3->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    m1538->v21(0);
    m1408->v21(1);
    m1418->v21(1);
    m1526 = 0;
    C_1be6d0_5* x0_5 = m80;
    if (x0_5) {
        x0_5->sub_0fb68e0(&m260);
    }
    m1428->v24();
    mff0.sub_01bf890(1);
}
}

}
// family 0x01b5600 _ZN3per9at_1b56008C_1b56008f_1b5600Ev
// family 0x01b66b0 _ZN3per9at_1b66b08C_1b66b08f_1b66b0Ej
// family 0x01b6860 _ZN3per9at_1b68608C_1b68608f_1b6860EPvS2_
// family 0x01b6a40 _ZN3per9at_1b6a408C_1b6a408f_1b6a40EPvS2_
// family 0x01b6be0 _ZN3per9at_1b6be08C_1b6be08f_1b6be0EPvS2_
// family 0x01b7210 _ZN3per9at_1b72108C_1b72108f_1b7210EPvPNS0_10C_1b7210_1E
// family 0x01b7230 _ZN3per9at_1b72308f_1b7230EPNS0_10C_1b7230_0EPNS0_10C_1b7230_1Eb
// family 0x01be6d0 _ZN3per9at_1be6d08C_1be6d08f_1be6d0Ev
