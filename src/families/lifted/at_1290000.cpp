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
namespace at_1291c00 {
struct C_1291c00_0;
struct C_1291c00_1;
struct C_1291c00_0 {
    C_1291c00_1* m0;
};
struct C_1291c00_1 {
    void* m0;
};
extern C_1291c00_0 data_1c961f8;
void* f_1291c00() {
    return data_1c961f8.m0->m0;
}
}

namespace at_1291e80 {
struct C_1291e80 {
    void sub_1291c10(void*, void*, void*, unsigned, void*, unsigned, float);
    void f_1291e80(void* x1, void* x2, void* x3, unsigned p4, float s0);
};
extern char data_16d67c2;
void C_1291e80::f_1291e80(void* x1, void* x2, void* x3, unsigned p4, float s0) {
    sub_1291c10(x1, x2, x3, p4 & 1, &data_16d67c2, 3, s0);
}
}

namespace at_1291f80 {
struct C_1291f80 {
    void sub_1291c10(void*, void*, void*, unsigned, void*, unsigned, float);
    void f_1291f80(void* x1, void* x2, void* x3, unsigned p4, float s0);
};
extern char data_16e916e;
void C_1291f80::f_1291f80(void* x1, void* x2, void* x3, unsigned p4, float s0) {
    sub_1291c10(x1, x2, x3, p4 & 1, &data_16e916e, 1, s0);
}
}

namespace at_1291fa0 {
struct C_1291fa0;
struct C_1291fa0_1;
struct C_1291fa0 {
    void f_1291fa0(unsigned p1);
    char _0[0x26b8];
    C_1291fa0_1* m26b8;
};
struct C_1291fa0_1 {
    void sub_142ec00(unsigned);
};
void C_1291fa0::f_1291fa0(unsigned p1) {
    m26b8->sub_142ec00((unsigned)((int)(p1 << 31) >> 31));
}
}

namespace at_1291fb0 {
struct C_1291fb0;
struct C_1291fb0_1;
struct C_1291fb0 {
    void f_1291fb0(unsigned p1);
    char _0[0x26c0];
    C_1291fb0_1* m26c0;
};
struct C_1291fb0_1 {
    void sub_142ec00(unsigned);
};
void C_1291fb0::f_1291fb0(unsigned p1) {
    m26c0->sub_142ec00((unsigned)((int)(p1 << 31) >> 31));
}
}

namespace at_1292c20 {
struct C_1292c20_2;
struct C_1292c20;
struct C_1292c20_3;
struct C_1292c20_1;
struct C_1292c20_2 {
    void sub_1269a30(void*);
};
struct C_1292c20 {
    void f_1292c20(C_1292c20_1* x1);
    char _0[0x10];
    C_1292c20_2 m10;
};
struct C_1292c20_3 {
};
struct C_1292c20_1 {
    char _0[0x30];
    C_1292c20_3 m30;
};
void C_1292c20::f_1292c20(C_1292c20_1* x1) {
    m10.sub_1269a30(&x1->m30);
}
}

namespace at_1292eb0 {
struct C_1292eb0_1;
struct C_1292eb0;
struct C_1292eb0_1 {
    void sub_13cc520(void*);
};
struct C_1292eb0 {
    void f_1292eb0(void* x1);
    char _0[0x2430];
    C_1292eb0_1 m2430;
};
void C_1292eb0::f_1292eb0(void* x1) {
    m2430.sub_13cc520(x1);
}
}

namespace at_1292ed0 {
struct C_1292ed0_1;
struct C_1292ed0;
struct C_1292ed0_1 {
    void sub_13ccce0(unsigned, unsigned);
};
struct C_1292ed0 {
    void f_1292ed0(unsigned p1, unsigned p2);
    char _0[0x2430];
    C_1292ed0_1 m2430;
};
void C_1292ed0::f_1292ed0(unsigned p1, unsigned p2) {
    m2430.sub_13ccce0(p1 & 1, p2 & 1);
}
}

namespace at_1293dd0 {
struct C_1293dd0 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66(unsigned);
    void f_1293dd0(unsigned p1);
};
void C_1293dd0::f_1293dd0(unsigned p1) {
    v66(p1 & 1);
}
}

namespace at_1295950 {
struct C_1295950;
struct C_1295950_2;
struct C_1295950_1;
struct C_1295950 {
    void f_1295950();
    char _0[0x18];
    void* m18;
    char _20[0x8];
    C_1295950_1* m28;
};
struct C_1295950_2 {
    void sub_140db80(void*, float);
};
struct C_1295950_1 {
    char _0[0x20];
    C_1295950_2 m20;
    char _21[0x26a7];
    float m26c8;
};
void C_1295950::f_1295950() {
    C_1295950_1* x8_1 = m28;
    float s0_1 = x8_1->m26c8;
    auto v_3_ = m18;
    x8_1->m20.sub_140db80(v_3_, s0_1);
}
}

namespace at_129ba70 {
struct C_129ba70;
struct C_129ba70_1;
struct C_129ba70 {
    void f_129ba70(C_129ba70_1* x1);
    char _0[0x50];
    void* m50;
    void* m58;
};
struct C_129ba70_1 {
    void* m0;
    void* m8;
};
void C_129ba70::f_129ba70(C_129ba70_1* x1) {
    m58 = x1->m8;
    m50 = x1->m0;
}
}

namespace at_129c6d0 {
struct C_129c6d0 {
    unsigned f_129c6d0();
    char _0[0x108];
    unsigned m108;
};
unsigned C_129c6d0::f_129c6d0() {
    return m108 >> 31;
}
}

namespace at_129c7b0 {
unsigned long f_129c7b0(void* x0) {
    void* x8_1 = *(void**)((char*)x0 - 8);
    return (unsigned long)(!x8_1 ? 0 : ((char*)x8_1 + 128));
}
}

}
// family 0x1291c00 _ZN3per10at_1291c009f_1291c00Ev
// family 0x1291e80 _ZN3per10at_1291e809C_1291e809f_1291e80EPvS2_S2_jf
// family 0x1291f80 _ZN3per10at_1291f809C_1291f809f_1291f80EPvS2_S2_jf
// family 0x1291fa0 _ZN3per10at_1291fa09C_1291fa09f_1291fa0Ej
// family 0x1291fb0 _ZN3per10at_1291fb09C_1291fb09f_1291fb0Ej
// family 0x1292c20 _ZN3per10at_1292c209C_1292c209f_1292c20EPNS0_11C_1292c20_1E
// family 0x1292eb0 _ZN3per10at_1292eb09C_1292eb09f_1292eb0EPv
// family 0x1292ed0 _ZN3per10at_1292ed09C_1292ed09f_1292ed0Ejj
// family 0x1293dd0 _ZN3per10at_1293dd09C_1293dd09f_1293dd0Ej
// family 0x1295950 _ZN3per10at_12959509C_12959509f_1295950Ev
// family 0x129ba70 _ZN3per10at_129ba709C_129ba709f_129ba70EPNS0_11C_129ba70_1E
// family 0x129c6d0 _ZN3per10at_129c6d09C_129c6d09f_129c6d0Ev
// family 0x129c7b0 _ZN3per10at_129c7b09f_129c7b0EPv
