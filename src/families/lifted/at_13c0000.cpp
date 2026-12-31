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
namespace at_13c08ac {
struct C_13c08ac_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void f_13c08ac(C_13c08ac_0* x0) {
    if (x0) {
        x0->v5();
        return;
    }
}
}

namespace at_13c1e90 {
struct C_13c1e90_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void f_13c1e90(C_13c1e90_0* x0) {
    if (x0) {
        x0->v3();
        return;
    }
}
}

namespace at_13c1ee8 {
struct C_13c1ee8 {
    void f_13c1ee8(unsigned p1);
    char _0[0x3d];
    unsigned char m3d;
};
void C_13c1ee8::f_13c1ee8(unsigned p1) {
    m3d = p1 & 1;
}
}

namespace at_13c2568 {
struct C_13c2568 {
    void f_13c2568(unsigned p1);
    char _0[0x8];
    unsigned m8;
    char _c[0xc];
    unsigned m18;
};
void C_13c2568::f_13c2568(unsigned p1) {
    unsigned long x1 = p1;
    unsigned x8_1 = m8;
    m18 = (x8_1 < (unsigned)x1 ? x8_1 : (unsigned)x1);
}
}

namespace at_13c27c4 {
struct C_13c27c4;
struct C_13c27c4_1;
struct C_13c27c4 {
    float f_13c27c4();
    char _0[0x68];
    C_13c27c4_1* m68;
};
struct C_13c27c4_1 {
    char _0[0x68];
    float m68;
};
float C_13c27c4::f_13c27c4() {
    return m68->m68;
}
}

namespace at_13c27e8 {
struct C_13c27e8;
struct C_13c27e8_1;
struct C_13c27e8 {
    float f_13c27e8();
    char _0[0x68];
    C_13c27e8_1* m68;
};
struct C_13c27e8_1 {
    char _0[0x64];
    float m64;
};
float C_13c27e8::f_13c27e8() {
    return m68->m64;
}
}

namespace at_13c27f4 {
struct C_13c27f4;
struct C_13c27f4_1;
struct C_13c27f4_2;
struct C_13c27f4 {
    C_13c27f4_1 f_13c27f4();
    char _0[0x68];
    C_13c27f4_2* m68;
};
struct C_13c27f4_1 {
    C_13c27f4_1() {}
    C_13c27f4_1(const C_13c27f4_1&);
    unsigned short m0;
};
struct C_13c27f4_2 {
    char _0[0x6c];
    unsigned short m6c;
};
C_13c27f4_1 C_13c27f4::f_13c27f4() {
    C_13c27f4_1 result;
    result.m0 = m68->m6c;
    return result;
}
}

namespace at_13c4668 {
struct C_13c4668;
struct C_13c4668_1;
struct C_13c4668 {
    void f_13c4668(void* x1, void* x2);
    char _0[0x60];
    C_13c4668_1* m60;
};
struct C_13c4668_1 {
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
    virtual void v16(void*, void*);
};
void C_13c4668::f_13c4668(void* x1, void* x2) {
    m60->v16(x1, x2);
}
}

namespace at_13c46ac {
struct C_13c46ac;
struct C_13c46ac_1;
struct C_13c46ac {
    void f_13c46ac(void* x1, unsigned p2);
    char _0[0x60];
    C_13c46ac_1* m60;
};
struct C_13c46ac_1 {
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
    virtual void v12(void*, unsigned);
};
void C_13c46ac::f_13c46ac(void* x1, unsigned p2) {
    m60->v12(x1, p2 & 1);
}
}

namespace at_13c46c0 {
struct C_13c46c0;
struct C_13c46c0_1;
struct C_13c46c0 {
    Ret f_13c46c0();
    char _0[0x60];
    C_13c46c0_1* m60;
};
struct C_13c46c0_1 {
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
    virtual Ret v11();
};
Ret C_13c46c0::f_13c46c0() {
    return m60->v11();
}
}

namespace at_13c46e8 {
struct C_13c46e8;
struct C_13c46e8_1;
struct C_13c46e8 {
    float f_13c46e8();
    char _0[0x68];
    C_13c46e8_1* m68;
};
struct C_13c46e8_1 {
    float m0;
};
float C_13c46e8::f_13c46e8() {
    return m68->m0;
}
}

namespace at_13c470c {
struct C_13c470c;
struct C_13c470c_1;
struct C_13c470c {
    float f_13c470c();
    char _0[0x68];
    C_13c470c_1* m68;
};
struct C_13c470c_1 {
    char _0[0x4];
    float m4;
};
float C_13c470c::f_13c470c() {
    return m68->m4;
}
}

namespace at_13c4730 {
struct C_13c4730;
struct C_13c4730_1;
struct C_13c4730 {
    float f_13c4730();
    char _0[0x68];
    C_13c4730_1* m68;
};
struct C_13c4730_1 {
    char _0[0x8];
    float m8;
};
float C_13c4730::f_13c4730() {
    return m68->m8;
}
}

namespace at_13c4754 {
struct C_13c4754;
struct C_13c4754_1;
struct C_13c4754 {
    float f_13c4754();
    char _0[0x68];
    C_13c4754_1* m68;
};
struct C_13c4754_1 {
    char _0[0xc];
    float mc;
};
float C_13c4754::f_13c4754() {
    return m68->mc;
}
}

namespace at_13c4b5c {
struct C_13c4b5c_0 {
    unsigned m0;
};
void f_13c4b5c(void* x0, C_13c4b5c_0* x1) {
    x1->m0 = 0;
}
}

namespace at_13c4bb8 {
struct C_13c4bb8_0;
struct C_13c4bb8_1;
struct C_13c4bb8_0 {
    C_13c4bb8_1* m0;
};
struct C_13c4bb8_1 {
    void* m0;
};
extern C_13c4bb8_0 data_1c96728;
void* f_13c4bb8() {
    return data_1c96728.m0->m0;
}
}

namespace at_13c4c30 {
struct C_13c4c30_0 {
    unsigned m0;
};
void* f_13c4c30(void* x0, C_13c4c30_0* x1) {
    x1->m0 = 0;
    return ((char*)x0 - 24);
}
}

namespace at_13c5e94 {
struct C_13c5e94;
struct C_13c5e94_1;
struct C_13c5e94 {
    float f_13c5e94();
    char _0[0x68];
    C_13c5e94_1* m68;
};
struct C_13c5e94_1 {
    char _0[0x48];
    float m48;
};
float C_13c5e94::f_13c5e94() {
    return m68->m48;
}
}

namespace at_13c5eb8 {
struct C_13c5eb8;
struct C_13c5eb8_1;
struct C_13c5eb8 {
    float f_13c5eb8();
    char _0[0x68];
    C_13c5eb8_1* m68;
};
struct C_13c5eb8_1 {
    char _0[0x4c];
    float m4c;
};
float C_13c5eb8::f_13c5eb8() {
    return m68->m4c;
}
}

namespace at_13c5edc {
struct C_13c5edc;
struct C_13c5edc_1;
struct C_13c5edc {
    float f_13c5edc();
    char _0[0x68];
    C_13c5edc_1* m68;
};
struct C_13c5edc_1 {
    char _0[0x50];
    float m50;
};
float C_13c5edc::f_13c5edc() {
    return m68->m50;
}
}

namespace at_13c5f18 {
struct C_13c5f18;
struct C_13c5f18_1;
struct C_13c5f18 {
    float f_13c5f18();
    char _0[0x68];
    C_13c5f18_1* m68;
};
struct C_13c5f18_1 {
    char _0[0x80];
    float m80;
};
float C_13c5f18::f_13c5f18() {
    return m68->m80;
}
}

namespace at_13c5f3c {
struct C_13c5f3c;
struct C_13c5f3c_1;
struct C_13c5f3c {
    float f_13c5f3c();
    char _0[0x68];
    C_13c5f3c_1* m68;
};
struct C_13c5f3c_1 {
    char _0[0x7c];
    float m7c;
};
float C_13c5f3c::f_13c5f3c() {
    return m68->m7c;
}
}

namespace at_13c5f48 {
struct C_13c5f48;
struct C_13c5f48_1;
struct C_13c5f48_2;
struct C_13c5f48 {
    C_13c5f48_1 f_13c5f48();
    char _0[0x68];
    C_13c5f48_2* m68;
};
struct C_13c5f48_1 {
    C_13c5f48_1() {}
    C_13c5f48_1(const C_13c5f48_1&);
    unsigned short m0;
};
struct C_13c5f48_2 {
    char _0[0x84];
    unsigned short m84;
};
C_13c5f48_1 C_13c5f48::f_13c5f48() {
    C_13c5f48_1 result;
    result.m0 = m68->m84;
    return result;
}
}

namespace at_13c5f58 {
struct C_13c5f58;
struct C_13c5f58_1;
struct C_13c5f58_2;
struct C_13c5f58 {
    void f_13c5f58(C_13c5f58_2* x1);
    char _0[0x68];
    C_13c5f58_1* m68;
};
struct C_13c5f58_1 {
    char _0[0x84];
    unsigned short m84;
};
struct C_13c5f58_2 {
    unsigned short m0;
};
void C_13c5f58::f_13c5f58(C_13c5f58_2* x1) {
    C_13c5f58_1* x8_1 = m68;
    x8_1->m84 = x1->m0;
}
}

namespace at_13c82a4 {
struct C_13c82a4_0;
struct C_13c82a4_1;
struct C_13c82a4_0 {
    C_13c82a4_1* m0;
};
struct C_13c82a4_1 {
    void* m0;
};
extern C_13c82a4_0 data_1c96738;
void* f_13c82a4() {
    return data_1c96738.m0->m0;
}
}

namespace at_13cbddc {
struct C_13cbddc_1;
struct C_13cbddc;
struct C_13cbddc_1 {
};
struct C_13cbddc {
    void f_13cbddc();
    void* m0;
    C_13cbddc_1 m8;
    char _9[0x3ff];
    unsigned long m408;
};
void C_13cbddc::f_13cbddc() {
    m0 = &m8;
    m408 = 0x10000000000ul;
}
}

namespace at_13cfa00 {
struct C_13cfa00 {
    void f_13cfa00(unsigned p1);
    char _0[0x1f84];
    unsigned m1f84;
    char _1f88[0x4];
    unsigned m1f8c;
};
void C_13cfa00::f_13cfa00(unsigned p1) {
    m1f84 = p1 - 3;
    m1f8c = 0;
}
}

}
// family 0x13c08ac _ZN3per10at_13c08ac9f_13c08acEPNS0_11C_13c08ac_0E
// family 0x13c1e90 _ZN3per10at_13c1e909f_13c1e90EPNS0_11C_13c1e90_0E
// family 0x13c1ee8 _ZN3per10at_13c1ee89C_13c1ee89f_13c1ee8Ej
// family 0x13c2568 _ZN3per10at_13c25689C_13c25689f_13c2568Ej
// family 0x13c27c4 _ZN3per10at_13c27c49C_13c27c49f_13c27c4Ev
// family 0x13c27e8 _ZN3per10at_13c27e89C_13c27e89f_13c27e8Ev
// family 0x13c27f4 _ZN3per10at_13c27f49C_13c27f49f_13c27f4Ev
// family 0x13c4668 _ZN3per10at_13c46689C_13c46689f_13c4668EPvS2_
// family 0x13c46ac _ZN3per10at_13c46ac9C_13c46ac9f_13c46acEPvj
// family 0x13c46c0 _ZN3per10at_13c46c09C_13c46c09f_13c46c0Ev
// family 0x13c46e8 _ZN3per10at_13c46e89C_13c46e89f_13c46e8Ev
// family 0x13c470c _ZN3per10at_13c470c9C_13c470c9f_13c470cEv
// family 0x13c4730 _ZN3per10at_13c47309C_13c47309f_13c4730Ev
// family 0x13c4754 _ZN3per10at_13c47549C_13c47549f_13c4754Ev
// family 0x13c4b5c _ZN3per10at_13c4b5c9f_13c4b5cEPvPNS0_11C_13c4b5c_0E
// family 0x13c4bb8 _ZN3per10at_13c4bb89f_13c4bb8Ev
// family 0x13c4c30 _ZN3per10at_13c4c309f_13c4c30EPvPNS0_11C_13c4c30_0E
// family 0x13c5e94 _ZN3per10at_13c5e949C_13c5e949f_13c5e94Ev
// family 0x13c5eb8 _ZN3per10at_13c5eb89C_13c5eb89f_13c5eb8Ev
// family 0x13c5edc _ZN3per10at_13c5edc9C_13c5edc9f_13c5edcEv
// family 0x13c5f18 _ZN3per10at_13c5f189C_13c5f189f_13c5f18Ev
// family 0x13c5f3c _ZN3per10at_13c5f3c9C_13c5f3c9f_13c5f3cEv
// family 0x13c5f48 _ZN3per10at_13c5f489C_13c5f489f_13c5f48Ev
// family 0x13c5f58 _ZN3per10at_13c5f589C_13c5f589f_13c5f58EPNS0_11C_13c5f58_2E
// family 0x13c82a4 _ZN3per10at_13c82a49f_13c82a4Ev
// family 0x13cbddc _ZN3per10at_13cbddc9C_13cbddc9f_13cbddcEv
// family 0x13cfa00 _ZN3per10at_13cfa009C_13cfa009f_13cfa00Ej
