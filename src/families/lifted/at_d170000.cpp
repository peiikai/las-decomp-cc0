// level: O3 no-exceptions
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
namespace at_1170b10 {
struct C_1170b10;
struct C_1170b10_1;
struct C_1170b10_2;
struct C_1170b10_3;
struct C_1170b10_4;
struct C_1170b10_5;
struct C_1170b10 {
    void f_1170b10(C_1170b10_2* x1);
    char _0[0x138];
    C_1170b10_1* m138;
};
struct C_1170b10_1 {
    C_1170b10_1* m0;
    C_1170b10_1* m8;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
};
struct C_1170b10_2 {
    char _0[0x138];
    C_1170b10_3* m138;
};
struct C_1170b10_3 {
    C_1170b10_4* m0;
    C_1170b10_5* m8;
};
struct C_1170b10_4 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
};
struct C_1170b10_5 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
};
C_1170b10_1* sub_1156cd0(unsigned);
void C_1170b10::f_1170b10(C_1170b10_2* x1) {
    if (x1->m138) {
        m138 = sub_1156cd0(16);
        C_1170b10_1* x0_4 = sub_1156cd0(64);
        m138->m8 = x0_4;
        C_1170b10_1* x0_6 = sub_1156cd0(64);
        m138->m0 = x0_6;
        *(unsigned*)m138->m8 = x1->m138->m8->m0;
        *(unsigned*)m138->m0 = x1->m138->m0->m0;
        *(unsigned*)((char*)m138->m8 + 4) = x1->m138->m8->m4;
        *(unsigned*)((char*)m138->m0 + 4) = x1->m138->m0->m4;
        *(unsigned*)((char*)m138->m8 + 8) = x1->m138->m8->m8;
        *(unsigned*)((char*)m138->m0 + 8) = x1->m138->m0->m8;
        *(unsigned*)((char*)m138->m8 + 12) = x1->m138->m8->mc;
        *(unsigned*)((char*)m138->m0 + 12) = x1->m138->m0->mc;
        m138->m8->m10 = x1->m138->m8->m10;
        m138->m0->m10 = x1->m138->m0->m10;
        m138->m8->m14 = x1->m138->m8->m14;
        m138->m0->m14 = x1->m138->m0->m14;
        m138->m8->m18 = x1->m138->m8->m18;
        m138->m0->m18 = x1->m138->m0->m18;
        m138->m8->m1c = x1->m138->m8->m1c;
        m138->m0->m1c = x1->m138->m0->m1c;
        m138->m8->m20 = x1->m138->m8->m20;
        m138->m0->m20 = x1->m138->m0->m20;
        m138->m8->m24 = x1->m138->m8->m24;
        m138->m0->m24 = x1->m138->m0->m24;
        m138->m8->m28 = x1->m138->m8->m28;
        m138->m0->m28 = x1->m138->m0->m28;
        m138->m8->m2c = x1->m138->m8->m2c;
        m138->m0->m2c = x1->m138->m0->m2c;
        m138->m8->m30 = x1->m138->m8->m30;
        m138->m0->m30 = x1->m138->m0->m30;
        m138->m8->m34 = x1->m138->m8->m34;
        m138->m0->m34 = x1->m138->m0->m34;
        m138->m8->m38 = x1->m138->m8->m38;
        m138->m0->m38 = x1->m138->m0->m38;
        m138->m8->m3c = x1->m138->m8->m3c;
        m138->m0->m3c = x1->m138->m0->m3c;
    }
}
}

namespace at_11711b0 {
struct C_11711b0 {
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
    virtual void v10(unsigned);
    void* f_11711b0(unsigned p1);
    char _8[0x138];
    void* m140;
};
void* C_11711b0::f_11711b0(unsigned p1) {
    v10(p1);
    if (p1 != 0) {
        return nullptr;
    }
    return m140;
}
}

namespace at_1174aa0 {
struct C_1174aa0_0;
struct C_1174aa0_1;
struct C_1174aa0_2;
struct C_1174aa0_3;
struct C_1174aa0_4;
struct C_1174aa0_5;
struct C_1174aa0_6;
struct C_1174aa0_0 {
    unsigned char m0;
};
struct C_1174aa0_1 {
    unsigned char m0;
};
struct C_1174aa0_2 {
    void sub_11450d0(void*, void*);
    unsigned char m0;
};
struct C_1174aa0_3 {
    char _0[0x68];
    C_1174aa0_0* m68;
};
struct C_1174aa0_4 {
    char _0[0x68];
    C_1174aa0_1* m68;
};
struct C_1174aa0_5 {
    char _0[0x68];
    C_1174aa0_2* m68;
};
struct C_1174aa0_6 {
    unsigned long m0;
    unsigned long m8;
    unsigned long m10;
};
unsigned sub_11450d0(unsigned, void*, void*);
extern __attribute__((visibility("default"))) C_1174aa0_6 slot_1c944d8;
unsigned f_1174aa0(void* x0, unsigned long x1) {
    C_1174aa0_0* x0_1;
    unsigned x0_3;
    C_1174aa0_1* x0_4;
    C_1174aa0_2* x0_6;
    C_1174aa0_3* x2_1;
    C_1174aa0_4* x2_2;
    C_1174aa0_5* x2_3;
    x2_1 = *(C_1174aa0_3**)((char*)x1 + slot_1c944d8.m0);
    if (!x2_1) {
        goto L1174af8;
    }
n1:;
    x0_1 = x2_1->m68;
    if (x0_1->m0 == 0) {
        goto L1174aec;
    }
n2:;
    return 0;
L1174aec:;
    x0_3 = sub_11450d0((unsigned)(unsigned long)x0_1, x0, x2_1);
    if (x0_3 == 0) {
        goto L1174b14;
    }
L1174af8:;
    x2_2 = *(C_1174aa0_4**)((char*)x1 + slot_1c944d8.m8);
    if (!x2_2) {
        goto L1174b30;
    }
n4:;
    x0_4 = x2_2->m68;
    if (x0_4->m0 == 0) {
        goto L1174b24;
    }
n5:;
    x0_3 = 1;
L1174b14:;
    return x0_3;
L1174b24:;
    if (sub_11450d0((unsigned)(unsigned long)x0_4, x0, x2_2) == 0) {
        goto L1174b70;
    }
L1174b30:;
    x2_3 = *(C_1174aa0_5**)((char*)x1 + slot_1c944d8.m10);
    if (!x2_3) {
        goto L1174b4c;
    }
n7:;
    x0_6 = x2_3->m68;
    if (x0_6->m0 != 0) {
        goto L1174b5c;
    }
    goto L1174b54;
L1174b4c:;
    x0_6 = *(C_1174aa0_2**)104;
L1174b54:;
    x0_6->sub_11450d0(x0, x2_3);
L1174b5c:;
    return 2;
L1174b70:;
    return 1;
}
}

}
// family 0x1170b10 _ZN3per10at_1170b109C_1170b109f_1170b10EPNS0_11C_1170b10_2E
// family 0x11711b0 _ZN3per10at_11711b09C_11711b09f_11711b0Ej
// family 0x1174aa0 _ZN3per10at_1174aa09f_1174aa0EPvm
