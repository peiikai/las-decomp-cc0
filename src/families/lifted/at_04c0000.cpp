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
#include "actor/copies.h"
#include "actor/length.h"

namespace per {
namespace at_4c0800 {
struct C_4c0800_6;
struct C_4c0800;
struct C_4c0800_1;
struct C_4c0800_2;
struct C_4c0800_3;
struct C_4c0800_4;
struct C_4c0800_5;
struct C_4c0800_6 {
};
struct C_4c0800 {
    unsigned sub_04b22a0();
    bool sub_04b23a0();
    void f_4c0800(unsigned p1, C_4c0800_5* x2);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_4c0800_6 m130;
};
struct C_4c0800_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_4c0800_4* m20;
    char _28[0x8];
};
struct C_4c0800_2 {
    char _0[0x20];
    C_4c0800_3* m20;
};
struct C_4c0800_3 {
    virtual void v0();
    virtual void v1();
    virtual C_4c0800_4* v2();
    virtual void v3(void*);
};
struct C_4c0800_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_4c0800_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cafd00;
void C_4c0800::f_4c0800(unsigned p1, C_4c0800_5* x2) {
    C_4c0800_1 fr0;
    if (sub_04b22a0() >> 0 & 1) {
        bool x0_3 = sub_04b23a0();
        if (p1 != 0 && x0_3) {
            m120 = p1;
            C_4c0800_2* x8_2 = (C_4c0800_2*)(!x2->m20 ? (char*)&data_1cafd00 : (char*)x2);
            void* x19_2 = &m130;
            C_4c0800_3* x0_4 = x8_2->m20;
            if (x0_4) {
                if ((void*)x8_2 == (void*)x0_4) {
                    fr0.m20 = (C_4c0800_4*)&fr0;
                    x0_4->v3(&fr0);
                } else {
                    fr0.m20 = x0_4->v2();
                }
            } else {
                fr0.m20 = nullptr;
            }
            fr0.sub_0085af0(x19_2);
            C_4c0800_4* x0_6p = fr0.m20;
            if ((void*)&fr0 == (void*)x0_6p) {
                x0_6p->v4();
            } else {
                if (x0_6p) {
                    x0_6p->v5();
                }
            }
        }
    }
}
}

namespace at_4c0c10 {
struct C_4c0c10;
struct C_4c0c10_1;
struct C_4c0c10_2;
struct C_4c0c10_3;
struct C_4c0c10_4;
struct C_4c0c10 {
    void f_4c0c10(C_4c0c10_4* x1) noexcept;
    char _0[0x80];
    C_4c0c10_3* m80;
    char _88[0x1634];
    unsigned m16bc;
    unsigned m16c0;
    unsigned m16c4;
};
struct C_4c0c10_1 {
    V4 m0;
};
struct C_4c0c10_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_4c0c10_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_4c0c10_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_4c0c10_4 {
    V4 m0;
};
extern C_4c0c10_1 data_1cc6e10;
void C_4c0c10::f_4c0c10(C_4c0c10_4* x1) noexcept {
    C_4c0c10_1* x8_4;
    unsigned x8_5;
    C_4c0c10_3* x21_1 = m80;
    m16c4 = 71582792;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_4 = &x21_1->mb0;
    } else {
        x8_4 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x1->m0, x8_4->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_4c0c10_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_5 = frh.m0;
    } else {
        x8_5 = m16bc;
    }
    m16c0 = x8_5;
}
}

namespace at_4c12e0 {
struct C_4c12e0;
struct C_4c12e0_1;
struct C_4c12e0_2;
struct C_4c12e0_3;
struct C_4c12e0_4;
struct C_4c12e0_5;
struct C_4c12e0_6;
struct C_4c12e0_7;
struct C_4c12e0 {
    void f_4c12e0();
    char _0[0x1180];
    C_4c12e0_1* m1180;
    char _1188[0x8];
    C_4c12e0_2* m1190;
    char _1198[0x8];
    C_4c12e0_3* m11a0;
    char _11a8[0x8];
    C_4c12e0_4* m11b0;
    char _11b8[0x8];
    C_4c12e0_5* m11c0;
    char _11c8[0x8];
    C_4c12e0_6* m11d0;
    char _11d8[0x8];
    C_4c12e0_7* m11e0;
    char _11e8[0x478];
    unsigned m1660;
};
struct C_4c12e0_1 {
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
struct C_4c12e0_2 {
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
struct C_4c12e0_3 {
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
struct C_4c12e0_4 {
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
struct C_4c12e0_5 {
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
struct C_4c12e0_6 {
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
struct C_4c12e0_7 {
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
void C_4c12e0::f_4c12e0() {
    m11d0->v21(0);
    m11e0->v21(0);
    m1180->v21(0);
    m11b0->v21(0);
    m1190->v21(0);
    m11a0->v21(0);
    m11c0->v21(0);
    m1660 = m1660 & 0xfffffffe;
}
}

namespace at_4c14f0 {
struct C_4c14f0_0 {
    void* m0;
    Owner* m8;
};
void sub_04aed50(void*);
void sub_04b9be0(void*, unsigned);
LOCAL void f_4c14f0(C_4c14f0_0* x0) {
    Owner* x19_1;
    void* x20_2;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_04b9be0(((char*)x20_2 + 4656), 1);
    }
    sub_04aed50(x19_1);
}
}

namespace at_4c7fc0 {
struct C_4c7fc0;
struct C_4c7fc0_1;
struct C_4c7fc0_2;
struct C_4c7fc0_3;
struct C_4c7fc0_4;
struct C_4c7fc0_5;
struct C_4c7fc0 {
    void sub_04c7b30(void*);
    V4 f_4c7fc0();
    char _0[0x177c];
    unsigned char m177c;
    char _177d[0x3];
    void* m1780;
    void* m1788;
};
struct C_4c7fc0_1 {
    Wide m0;
};
struct C_4c7fc0_2 {
    void* m0;
    void* m8;
};
struct C_4c7fc0_3 {
    char _0[0x4b8];
    C_4c7fc0_4* m4b8;
    Owner* m4c0;
};
struct C_4c7fc0_4 {
    char _0[0x80];
    C_4c7fc0_5* m80;
};
struct C_4c7fc0_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_4c7fc0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_4c7fc0_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
V4 C_4c7fc0::f_4c7fc0() {
    C_4c7fc0_1* x8_9;
    C_4c7fc0_2 fr0;
    if (m177c == 1) {
        fr0.m8 = m1788;
        fr0.m0 = m1780;
    } else {
        C_4c7fc0_3* x20_1 = (C_4c7fc0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_4c7fc0_4* x21_2 = x20_1->m4b8;
        Owner* x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x22_1) {
            C_4c7fc0_5* x21_3 = x21_2->m80;
            if (x21_3) {
                if (x21_3->me0 != 0) {
                    [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
                }
                x8_9 = &x21_3->mb0;
            } else {
                x8_9 = &data_1cc6e10;
            }
            *(Wide*)&fr0 = x8_9->m0;
            sub_04c7b30(&fr0);
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    return *(V4*)&fr0;
}
}

namespace at_4c8490 {
struct C_4c8490;
struct C_4c8490_1;
struct C_4c8490_2;
struct C_4c8490 {
    void f_4c8490(void* x1, void* x2);
    char _0[0x8];
    C_4c8490_1* m8;
    Owner* m10;
};
struct C_4c8490_1 {
    void sub_04b95b0(void*, void*);
};
struct C_4c8490_2 {
    void sub_04aed50() noexcept;
};
LOCAL void C_4c8490::f_4c8490(void* x1, void* x2) {
    void* undef;
    Owner* x0_1;
    C_4c8490_1* x0_3;
    C_4c8490_2* x19_1;
    x0_1 = m10;
    if (x0_1) {
        x19_1 = (C_4c8490_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m8;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_04aed50();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_04b95b0(undef, x2);
        cw.on = false;
    }
    x19_1->sub_04aed50();
}
}

namespace at_4c8d30 {
struct C_4c8d30_0;
struct C_4c8d30_1;
struct C_4c8d30_2;
struct C_4c8d30_0 {
    char _0[0x1200];
    void* m1200;
};
struct C_4c8d30_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_4c8d30_2 {
    C_4c8d30_0* m0;
    Owner* m8;
};
void sub_0131230(void*, void*, void*, void*);
void sub_04aed50(void*) noexcept;
void f_4c8d30(C_4c8d30_2* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    C_4c8d30_0* x22_2;
    unsigned short fre4_; C_4c8d30_1& fre4 = *(C_4c8d30_1*)&fre4_;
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
            sub_04aed50(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0131230(x22_2->m1200, &fre4, x2, x3);
        c3.on = false;
        }
    }
    sub_04aed50(x19_1);
}
}

namespace at_4c9b00 {
struct C_4c9b00;
struct C_4c9b00_2;
struct C_4c9b00_1;
struct C_4c9b00 {
    void f_4c9b00(void* x1);
    char _0[0x8];
    C_4c9b00_1* m8;
};
struct C_4c9b00_2 {
    void sub_0f9ec50(void*);
};
struct C_4c9b00_1 {
    char _0[0x15a0];
    C_4c9b00_2 m15a0;
};
void C_4c9b00::f_4c9b00(void* x1) {
    m8->m15a0.sub_0f9ec50(x1);
}
}

namespace at_4ccdb0 {
struct C_4ccdb0;
struct C_4ccdb0_2;
struct C_4ccdb0_1;
struct C_4ccdb0 {
    void f_4ccdb0();
    C_4ccdb0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_4ccdb0_2 {
};
struct C_4ccdb0_1 {
    char _0[0x48];
    C_4ccdb0_2 m48;
};
extern C_4ccdb0_1 data_1b90150;
void C_4ccdb0::f_4ccdb0() {
    m40 = nullptr;
    m0 = &data_1b90150;
    m8 = &data_1b90150.m48;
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

}
// family 0x04c0800 _ZN3per9at_4c08008C_4c08008f_4c0800EjPNS0_10C_4c0800_5E
// family 0x04c0c10 _ZN3per9at_4c0c108C_4c0c108f_4c0c10EPNS0_10C_4c0c10_4E
// family 0x04c12e0 _ZN3per9at_4c12e08C_4c12e08f_4c12e0Ev
// family 0x04c14f0 _ZN3per9at_4c14f08f_4c14f0EPNS0_10C_4c14f0_0E
// family 0x04c7fc0 _ZN3per9at_4c7fc08C_4c7fc08f_4c7fc0Ev
// family 0x04c8490 _ZN3per9at_4c84908C_4c84908f_4c8490EPvS2_
// family 0x04c8d30 _ZN3per9at_4c8d308f_4c8d30EPNS0_10C_4c8d30_2EjPvS3_
// family 0x04c9b00 _ZN3per9at_4c9b008C_4c9b008f_4c9b00EPv
// family 0x04ccdb0 _ZN3per9at_4ccdb08C_4ccdb08f_4ccdb0Ev
