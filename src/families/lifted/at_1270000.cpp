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
namespace at_1273190 {
struct C_1273190 {
    unsigned long f_1273190();
    char _0[0x5c];
    unsigned char m5c;
};
unsigned long C_1273190::f_1273190() {
    return (unsigned long)(m5c != 0);
}
}

namespace at_1273e50 {
struct C_1273e50_2;
struct C_1273e50;
struct C_1273e50_3;
struct C_1273e50_1;
struct C_1273e50_2 {
    void sub_13ef7d0(void*, void*, void*, void*, void*, void*);
};
struct C_1273e50 {
    void f_1273e50(C_1273e50_1* x1, void* x2, void* x3, void* x4, void* x5, void* x6);
    char _0[0x30];
    C_1273e50_2 m30;
};
struct C_1273e50_3 {
};
struct C_1273e50_1 {
    char _0[0x80];
    C_1273e50_3 m80;
};
void C_1273e50::f_1273e50(C_1273e50_1* x1, void* x2, void* x3, void* x4, void* x5, void* x6) {
    m30.sub_13ef7d0(&x1->m80, x2, x3, x4, x5, x6);
}
}

namespace at_1275e00 {
struct C_1275e00 {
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
    virtual void v22(void*, unsigned);
    void f_1275e00(void* x1);
};
void C_1275e00::f_1275e00(void* x1) {
    v22(x1, 1);
}
}

namespace at_1277b20 {
struct C_1277b20_1;
struct C_1277b20;
struct C_1277b20_1 {
    void sub_124fd30(unsigned);
};
struct C_1277b20 {
    void f_1277b20();
    char _0[0x18];
    C_1277b20_1 m18;
};
void C_1277b20::f_1277b20() {
    m18.sub_124fd30(0);
}
}

namespace at_1278ff0 {
struct C_1278ff0;
struct C_1278ff0_1;
struct C_1278ff0 {
    void f_1278ff0(void* x1, void* x2);
    char _0[0x8];
    float m8;
    char _c[0x4];
    C_1278ff0_1* m10;
};
struct C_1278ff0_1 {
    void sub_12b7e00(void*, void*, float);
};
void C_1278ff0::f_1278ff0(void* x1, void* x2) {
    m10->sub_12b7e00(x1, x2, m8);
}
}

namespace at_1279540 {
struct C_1279540_2;
struct C_1279540;
struct C_1279540_1;
struct C_1279540_4;
struct C_1279540_3;
struct C_1279540_2 {
    void sub_13ef970();
};
struct C_1279540 {
    void f_1279540();
    void* m0;
    char _8[0x20];
    C_1279540_2 m28;
};
struct C_1279540_1 {
    C_1279540_3* m0;
};
struct C_1279540_4 {
};
struct C_1279540_3 {
    char _0[0x10];
    C_1279540_4 m10;
};
extern C_1279540_1 data_1c96280;
void C_1279540::f_1279540() {
    m0 = &data_1c96280.m0->m10;
    m28.sub_13ef970();
}
}

namespace at_127c3b0 {
struct C_127c3b0 {
    unsigned long f_127c3b0(unsigned p1);
    char _0[0x30];
    unsigned long m30;
};
unsigned long C_127c3b0::f_127c3b0(unsigned p1) {
    return (unsigned long)*(unsigned*)((char*)m30 + ((unsigned long)p1 << 2));
}
}

namespace at_127c660 {
unsigned long f_127c660(void* x0, unsigned p1) {
    return (unsigned long)((p1 == 3 ? (char*)x0 : (char*)0));
}
}

namespace at_127d120 {
struct C_127d120_1;
struct C_127d120;
struct C_127d120_1 {
    void sub_127af40(unsigned, void*);
};
struct C_127d120 {
    void f_127d120(unsigned p1, void* x2);
    char _0[0x28];
    C_127d120_1 m28;
};
void C_127d120::f_127d120(unsigned p1, void* x2) {
    unsigned long x1 = p1;
    if ((unsigned)x1 != 0) {
        m28.sub_127af40((unsigned)x1, x2);
        return;
    }
}
}

namespace at_127e000 {
struct C_127e000;
struct C_127e000_1;
struct C_127e000 {
    C_127e000_1 f_127e000();
    char _0[0x109];
    unsigned char m109;
};
struct C_127e000_1 {
    C_127e000_1() {}
    C_127e000_1(const C_127e000_1&);
    unsigned char m0;
};
C_127e000_1 C_127e000::f_127e000() {
    C_127e000_1 result;
    result.m0 = m109;
    return result;
}
}

namespace at_127e060 {
struct C_127e060;
struct C_127e060_1;
struct C_127e060 {
    void f_127e060(C_127e060_1* x1);
    char _0[0x109];
    unsigned char m109;
};
struct C_127e060_1 {
    unsigned char m0;
};
void C_127e060::f_127e060(C_127e060_1* x1) {
    m109 = x1->m0;
}
}

namespace at_127fd60 {
struct C_127fd60 {
    void* f_127fd60();
    char _0[0x68];
    void* m68;
};
void* C_127fd60::f_127fd60() {
    return ((char*)m68 - 32);
}
}

}
// family 0x1273190 _ZN3per10at_12731909C_12731909f_1273190Ev
// family 0x1273e50 _ZN3per10at_1273e509C_1273e509f_1273e50EPNS0_11C_1273e50_1EPvS4_S4_S4_S4_
// family 0x1275e00 _ZN3per10at_1275e009C_1275e009f_1275e00EPv
// family 0x1277b20 _ZN3per10at_1277b209C_1277b209f_1277b20Ev
// family 0x1278ff0 _ZN3per10at_1278ff09C_1278ff09f_1278ff0EPvS2_
// family 0x1279540 _ZN3per10at_12795409C_12795409f_1279540Ev
// family 0x127c3b0 _ZN3per10at_127c3b09C_127c3b09f_127c3b0Ej
// family 0x127c660 _ZN3per10at_127c6609f_127c660EPvj
// family 0x127d120 _ZN3per10at_127d1209C_127d1209f_127d120EjPv
// family 0x127e000 _ZN3per10at_127e0009C_127e0009f_127e000Ev
// family 0x127e060 _ZN3per10at_127e0609C_127e0609f_127e060EPNS0_11C_127e060_1E
// family 0x127fd60 _ZN3per10at_127fd609C_127fd609f_127fd60Ev
