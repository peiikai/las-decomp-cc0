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
namespace at_2f2be0 {
struct C_2f2be0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f2cb0(void*, void*, unsigned);
LOCAL void f_2f2be0(C_2f2be0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f2cb0(x21_1, x1, 5);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f35d0 {
struct C_2f35d0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f2cb0(void*, void*, unsigned);
LOCAL void f_2f35d0(C_2f35d0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f2cb0(x21_1, x1, 1);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f3a70 {
struct C_2f3a70_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f3880(void*, void*, unsigned);
LOCAL void f_2f3a70(C_2f3a70_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f3880(x21_1, x1, 3);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f46a0 {
struct C_2f46a0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f46a0(C_2f46a0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 5, 5);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f4a30 {
struct C_2f4a30_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f4a30(C_2f4a30_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 5, 4);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f4c10 {
struct C_2f4c10_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f4c10(C_2f4c10_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 5, 3);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f4df0 {
struct C_2f4df0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f4df0(C_2f4df0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 3, 5);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f4fd0 {
struct C_2f4fd0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f4fd0(C_2f4fd0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 3, 4);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f51b0 {
struct C_2f51b0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f51b0(C_2f51b0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 3, 3);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f5390 {
struct C_2f5390_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f5390(C_2f5390_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 1, 5);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f5570 {
struct C_2f5570_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f5570(C_2f5570_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 1, 4);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f5750 {
struct C_2f5750_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f5750(C_2f5750_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 1, 3);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f5930 {
struct C_2f5930_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f5930(C_2f5930_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 0, 5);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f5b10 {
struct C_2f5b10_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f5b10(C_2f5b10_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 0, 4);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f5cf0 {
struct C_2f5cf0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f4770(void*, void*, unsigned, unsigned);
LOCAL void f_2f5cf0(C_2f5cf0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f4770(x21_1, x1, 0, 3);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f6b50 {
struct C_2f6b50_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02f5fa0(void*, void*, unsigned);
LOCAL void f_2f6b50(C_2f6b50_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02f5fa0(x21_1, x1, 0);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2f9a90 {
struct C_2f9a90_1;
struct C_2f9a90;
struct C_2f9a90_1 {
    void sub_02d7140(unsigned);
};
struct C_2f9a90 {
    void sub_02da070();
    void f_2f9a90();
    char _0[0xff0];
    C_2f9a90_1 mff0;
    char _ff1[0x997];
    unsigned char m1988;
};
void C_2f9a90::f_2f9a90() {
    if (m1988 != 0) {
        mff0.sub_02d7140(6);
    } else {
        m1988 = 1;
        mff0.sub_02d7140(4);
    }
    sub_02da070();
}
}

namespace at_2fb8c0 {
struct C_2fb8c0_7;
struct C_2fb8c0_5;
struct C_2fb8c0_3;
struct C_2fb8c0;
struct C_2fb8c0_1;
struct C_2fb8c0_2;
struct C_2fb8c0_4;
struct C_2fb8c0_6;
struct C_2fb8c0_7 {
};
struct C_2fb8c0_5 {
    void sub_02b5000();
};
struct C_2fb8c0_3 {
};
struct C_2fb8c0 {
    void sub_0311ce0();
    void f_2fb8c0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_2fb8c0_3 m1000;
    char _1001[0x1f];
    C_2fb8c0_2* m1020;
    char _1028[0x490];
    C_2fb8c0_4* m14b8;
    char _14c0[0x8];
    Owner* m14c8;
    char _14d0[0x8];
    Owner* m14d8;
    C_2fb8c0_5 m14e0;
    char _14e1[0x87];
    Owner* m1568;
    char _1570[0x8];
    Owner* m1578;
    char _1580[0x8];
    Owner* m1588;
    char _1590[0x8];
    Owner* m1598;
    char _15a0[0x8];
    Owner* m15a8;
    char _15b0[0x8];
    Owner* m15b8;
    char _15c0[0x8];
    Owner* m15c8;
    char _15d0[0x8];
    Owner* m15d8;
    char _15e0[0x8];
    Owner* m15e8;
    char _15f0[0x8];
    Owner* m15f8;
    char _1600[0x8];
    Owner* m1608;
    char _1610[0x8];
    Owner* m1618;
    char _1620[0x8];
    C_2fb8c0_6* m1628;
    char _1630[0x8];
    Owner* m1638;
    C_2fb8c0_7 m1640;
    char _1641[0x1f];
    C_2fb8c0_1* m1660;
};
struct C_2fb8c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2fb8c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2fb8c0_4 {
    void sub_0302cf0();
};
struct C_2fb8c0_6 {
    void sub_0306900();
};
extern char data_1b52ef0;
extern char data_1b76a90;
void C_2fb8c0::f_2fb8c0() {
    m0 = &data_1b76a90;
    void* x8_4 = &m1640;
    C_2fb8c0_1* x0_1 = m1660;
    if ((void*)x8_4 == (void*)x0_1) {
        x0_1->v4();
    } else {
        if (x0_1) {
            x0_1->v5();
        }
    }
    Owner* x0_2 = m1638;
    if (x0_2) {
        x0_2->__release_weak();
    }
    m1628->sub_0306900();
    Owner* x20_1 = m1618;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1608;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m15f8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m15e8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m15d8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m15c8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m15b8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m15a8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1598;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1588;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1578;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1568;
    if (x20_12) {
        x20_12->__release_shared();
    }
    m14e0.sub_02b5000();
    Owner* x20_13 = m14d8;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m14c8;
    if (x20_14) {
        x20_14->__release_shared();
    }
    m14b8->sub_0302cf0();
    C_2fb8c0_2* x0_6p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_6p) {
        if (x0_6p) {
            x0_6p->v5();
        }
    } else {
        x0_6p->v4();
    }
    sub_0311ce0();
}
}

namespace at_2fee60 {
struct C_2fee60;
struct C_2fee60_1;
struct C_2fee60 {
    void sub_001de40() noexcept;
    void f_2fee60() noexcept;
    char _0[0x1620];
    C_2fee60_1* m1620;
};
struct C_2fee60_1 {
    void sub_03022e0();
};
void C_2fee60::f_2fee60() noexcept {
    C_2fee60_1* x0_1 = m1620;
    if (x0_1) {
        x0_1->sub_03022e0();
    }
    sub_001de40();
}
}

namespace at_2ff390 {
struct C_2ff390_5;
struct C_2ff390_4;
struct C_2ff390;
struct C_2ff390_1;
struct C_2ff390_2;
struct C_2ff390_3;
struct C_2ff390_5 {
    void sub_0300e40(unsigned);
};
struct C_2ff390_4 {
};
struct C_2ff390 {
    void f_2ff390();
    char _0[0x80];
    C_2ff390_2* m80;
    C_2ff390_3* m88;
    char _90[0x1d0];
    C_2ff390_4 m260;
    char _261[0xd8f];
    C_2ff390_5 mff0;
    char _ff1[0x60f];
    C_2ff390_1* m1600;
};
struct C_2ff390_1 {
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
struct C_2ff390_2 {
    void sub_0fb68e0(void*);
};
struct C_2ff390_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_2ff390::f_2ff390() {
    C_2ff390_1* x0_1;
    C_2ff390_2* x0_2;
    C_2ff390_3* x20_1;
    C_2ff390_2* x21_1;
    x0_1 = m1600;
    x0_1->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L2ff3e4;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L2ff410;
    }
L2ff3e4:;
    if (!x21_1) {
        goto L2ff3f8;
    }
L2ff3e8:;
    x0_2 = m80;
    if (!x0_2) {
        goto L2ff3f8;
    }
n4:;
    x0_2->sub_0fb68e0(&m260);
L2ff3f8:;
    mff0.sub_0300e40(0);
    return;
L2ff410:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L2ff3e8;
    }
    goto L2ff3f8;
}
}

}
// family 0x02f2be0 _ZN3per9at_2f2be08f_2f2be0EPNS0_10C_2f2be0_0EPv
// family 0x02f35d0 _ZN3per9at_2f35d08f_2f35d0EPNS0_10C_2f35d0_0EPv
// family 0x02f3a70 _ZN3per9at_2f3a708f_2f3a70EPNS0_10C_2f3a70_0EPv
// family 0x02f46a0 _ZN3per9at_2f46a08f_2f46a0EPNS0_10C_2f46a0_0EPv
// family 0x02f4a30 _ZN3per9at_2f4a308f_2f4a30EPNS0_10C_2f4a30_0EPv
// family 0x02f4c10 _ZN3per9at_2f4c108f_2f4c10EPNS0_10C_2f4c10_0EPv
// family 0x02f4df0 _ZN3per9at_2f4df08f_2f4df0EPNS0_10C_2f4df0_0EPv
// family 0x02f4fd0 _ZN3per9at_2f4fd08f_2f4fd0EPNS0_10C_2f4fd0_0EPv
// family 0x02f51b0 _ZN3per9at_2f51b08f_2f51b0EPNS0_10C_2f51b0_0EPv
// family 0x02f5390 _ZN3per9at_2f53908f_2f5390EPNS0_10C_2f5390_0EPv
// family 0x02f5570 _ZN3per9at_2f55708f_2f5570EPNS0_10C_2f5570_0EPv
// family 0x02f5750 _ZN3per9at_2f57508f_2f5750EPNS0_10C_2f5750_0EPv
// family 0x02f5930 _ZN3per9at_2f59308f_2f5930EPNS0_10C_2f5930_0EPv
// family 0x02f5b10 _ZN3per9at_2f5b108f_2f5b10EPNS0_10C_2f5b10_0EPv
// family 0x02f5cf0 _ZN3per9at_2f5cf08f_2f5cf0EPNS0_10C_2f5cf0_0EPv
// family 0x02f6b50 _ZN3per9at_2f6b508f_2f6b50EPNS0_10C_2f6b50_0EPv
// family 0x02f9a90 _ZN3per9at_2f9a908C_2f9a908f_2f9a90Ev
// family 0x02fb8c0 _ZN3per9at_2fb8c08C_2fb8c08f_2fb8c0Ev
// family 0x02fee60 _ZN3per9at_2fee608C_2fee608f_2fee60Ev
// family 0x02ff390 _ZN3per9at_2ff3908C_2ff3908f_2ff390Ev
