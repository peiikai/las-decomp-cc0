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
namespace at_1408d00 {
struct C_1408d00;
struct C_1408d00_1;
struct C_1408d00 {
    unsigned long f_1408d00();
    char _0[0x40];
    C_1408d00_1* m40;
};
struct C_1408d00_1 {
    char _0[0x18];
    unsigned short m18;
};
unsigned long C_1408d00::f_1408d00() {
    return (unsigned long)(m40->m18 == 1);
}
}

namespace at_1408dd0 {
struct C_1408dd0 {
    void sub_13eefc0(void*, unsigned, unsigned, unsigned, unsigned);
    void f_1408dd0(void* x1);
};
void C_1408dd0::f_1408dd0(void* x1) {
    sub_13eefc0(x1, 1, 0, 0, 0);
}
}

namespace at_140bc40 {
struct C_140bc40;
struct C_140bc40_1;
struct C_140bc40 {
    void f_140bc40(unsigned p1);
    char _0[0x750];
    C_140bc40_1* m750;
};
struct C_140bc40_1 {
    char _0[0x84];
    unsigned m84;
};
void C_140bc40::f_140bc40(unsigned p1) {
    m750->m84 = p1;
}
}

namespace at_140bc70 {
struct C_140bc70;
struct C_140bc70_1;
struct C_140bc70 {
    void f_140bc70(unsigned p1);
    char _0[0x750];
    C_140bc70_1* m750;
};
struct C_140bc70_1 {
    char _0[0x88];
    unsigned m88;
};
void C_140bc70::f_140bc70(unsigned p1) {
    m750->m88 = p1;
}
}

namespace at_140bc80 {
struct C_140bc80;
struct C_140bc80_1;
struct C_140bc80 {
    void f_140bc80(unsigned p1);
    char _0[0x720];
    C_140bc80_1* m720;
};
struct C_140bc80_1 {
    char _0[0xa40];
    unsigned char ma40;
};
void C_140bc80::f_140bc80(unsigned p1) {
    C_140bc80_1* x8_1 = m720;
    x8_1->ma40 = p1 & 1;
}
}

namespace at_140bc90 {
struct C_140bc90;
struct C_140bc90_1;
struct C_140bc90 {
    void f_140bc90(unsigned p1);
    char _0[0x720];
    C_140bc90_1* m720;
};
struct C_140bc90_1 {
    char _0[0xa41];
    unsigned char ma41;
};
void C_140bc90::f_140bc90(unsigned p1) {
    C_140bc90_1* x8_1 = m720;
    x8_1->ma41 = p1 & 1;
}
}

namespace at_140bd40 {
struct C_140bd40;
struct C_140bd40_1;
struct C_140bd40 {
    void f_140bd40(void* x1);
    char _0[0x738];
    C_140bd40_1* m738;
};
struct C_140bd40_1 {
    char _0[0xa8];
    void* ma8;
};
void C_140bd40::f_140bd40(void* x1) {
    m738->ma8 = x1;
}
}

namespace at_140bd50 {
struct C_140bd50;
struct C_140bd50_1;
struct C_140bd50 {
    void f_140bd50(unsigned p1);
    char _0[0x738];
    C_140bd50_1* m738;
};
struct C_140bd50_1 {
    char _0[0x1b4];
    unsigned m1b4;
};
void C_140bd50::f_140bd50(unsigned p1) {
    m738->m1b4 = p1;
}
}

namespace at_140d6c0 {
struct C_140d6c0;
struct C_140d6c0_1;
struct C_140d6c0_2;
struct C_140d6c0 {
    void f_140d6c0();
    char _0[0x728];
    C_140d6c0_1* m728;
};
struct C_140d6c0_1 {
    char _0[0x108];
    C_140d6c0_2* m108;
};
struct C_140d6c0_2 {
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
};
void C_140d6c0::f_140d6c0() {
    m728->m108->v9();
}
}

namespace at_140d6e0 {
struct C_140d6e0;
struct C_140d6e0_1;
struct C_140d6e0_2;
struct C_140d6e0 {
    void f_140d6e0(void* x1);
    char _0[0x728];
    C_140d6e0_1* m728;
};
struct C_140d6e0_1 {
    char _0[0x108];
    C_140d6e0_2* m108;
};
struct C_140d6e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
void C_140d6e0::f_140d6e0(void* x1) {
    m728->m108->v2(x1);
}
}

namespace at_140d700 {
struct C_140d700;
struct C_140d700_1;
struct C_140d700_2;
struct C_140d700 {
    void f_140d700();
    char _0[0x728];
    C_140d700_1* m728;
};
struct C_140d700_1 {
    char _0[0x108];
    C_140d700_2* m108;
};
struct C_140d700_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_140d700::f_140d700() {
    m728->m108->v3();
}
}

namespace at_140d720 {
struct C_140d720;
struct C_140d720_1;
struct C_140d720_2;
struct C_140d720 {
    void f_140d720(void* x1, void* x2, void* x3);
    char _0[0x728];
    C_140d720_1* m728;
};
struct C_140d720_1 {
    char _0[0x108];
    C_140d720_2* m108;
};
struct C_140d720_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*, void*);
};
void C_140d720::f_140d720(void* x1, void* x2, void* x3) {
    m728->m108->v4(x1, x2, x3);
}
}

namespace at_140d760 {
struct C_140d760;
struct C_140d760_1;
struct C_140d760_2;
struct C_140d760 {
    void f_140d760(void* x1);
    char _0[0x728];
    C_140d760_1* m728;
};
struct C_140d760_1 {
    char _0[0x108];
    C_140d760_2* m108;
};
struct C_140d760_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
void C_140d760::f_140d760(void* x1) {
    m728->m108->v6(x1);
}
}

namespace at_140d780 {
struct C_140d780;
struct C_140d780_1;
struct C_140d780 {
    void* f_140d780();
    char _0[0x728];
    C_140d780_1* m728;
};
struct C_140d780_1 {
    char _0[0x128];
    void* m128;
};
void* C_140d780::f_140d780() {
    return m728->m128;
}
}

namespace at_140d790 {
struct C_140d790;
struct C_140d790_1;
struct C_140d790 {
    unsigned long f_140d790();
    char _0[0x728];
    C_140d790_1* m728;
};
struct C_140d790_1 {
    char _0[0x130];
    unsigned m130;
};
unsigned long C_140d790::f_140d790() {
    return (unsigned long)m728->m130;
}
}

namespace at_140d7a0 {
struct C_140d7a0;
struct C_140d7a0_1;
struct C_140d7a0 {
    void f_140d7a0();
    char _0[0x728];
    C_140d7a0_1* m728;
};
struct C_140d7a0_1 {
    char _0[0x130];
    unsigned m130;
};
void C_140d7a0::f_140d7a0() {
    m728->m130 = 0;
}
}

namespace at_140d8d0 {
struct C_140d8d0;
struct C_140d8d0_2;
struct C_140d8d0_1;
struct C_140d8d0 {
    void* f_140d8d0();
    char _0[0x720];
    C_140d8d0_1* m720;
};
struct C_140d8d0_2 {
};
struct C_140d8d0_1 {
    char _0[0x120];
    C_140d8d0_2 m120;
};
void* C_140d8d0::f_140d8d0() {
    return &m720->m120;
}
}

namespace at_140df30 {
struct C_140df30;
struct C_140df30_1;
struct C_140df30 {
    void f_140df30(float s0);
    char _0[0x750];
    C_140df30_1* m750;
};
struct C_140df30_1 {
    char _0[0x74];
    float m74;
};
void C_140df30::f_140df30(float s0) {
    m750->m74 = -s0;
}
}

namespace at_140df40 {
struct C_140df40;
struct C_140df40_1;
struct C_140df40 {
    float f_140df40();
    char _0[0x750];
    C_140df40_1* m750;
};
struct C_140df40_1 {
    char _0[0x74];
    float m74;
};
float C_140df40::f_140df40() {
    return -m750->m74;
}
}

namespace at_140dfe0 {
struct C_140dfe0;
struct C_140dfe0_1;
struct C_140dfe0 {
    unsigned long f_140dfe0();
    char _0[0x750];
    C_140dfe0_1* m750;
};
struct C_140dfe0_1 {
    char _0[0x88];
    unsigned m88;
};
unsigned long C_140dfe0::f_140dfe0() {
    return (unsigned long)m750->m88;
}
}

namespace at_140f020 {
struct C_140f020;
struct C_140f020_1;
struct C_140f020 {
    void* f_140f020();
    char _0[0x720];
    C_140f020_1* m720;
};
struct C_140f020_1 {
    char _0[0x6e0];
    void* m6e0;
};
void* C_140f020::f_140f020() {
    return m720->m6e0;
}
}

namespace at_140f030 {
struct C_140f030;
struct C_140f030_1;
struct C_140f030 {
    void* f_140f030();
    char _0[0x738];
    C_140f030_1* m738;
};
struct C_140f030_1 {
    char _0[0xa8];
    void* ma8;
};
void* C_140f030::f_140f030() {
    return m738->ma8;
}
}

namespace at_140f040 {
struct C_140f040;
struct C_140f040_1;
struct C_140f040 {
    unsigned long f_140f040();
    char _0[0x738];
    C_140f040_1* m738;
};
struct C_140f040_1 {
    char _0[0x1b4];
    unsigned m1b4;
};
unsigned long C_140f040::f_140f040() {
    return (unsigned long)m738->m1b4;
}
}

}
// family 0x1408d00 _ZN3per10at_1408d009C_1408d009f_1408d00Ev
// family 0x1408dd0 _ZN3per10at_1408dd09C_1408dd09f_1408dd0EPv
// family 0x140bc40 _ZN3per10at_140bc409C_140bc409f_140bc40Ej
// family 0x140bc70 _ZN3per10at_140bc709C_140bc709f_140bc70Ej
// family 0x140bc80 _ZN3per10at_140bc809C_140bc809f_140bc80Ej
// family 0x140bc90 _ZN3per10at_140bc909C_140bc909f_140bc90Ej
// family 0x140bd40 _ZN3per10at_140bd409C_140bd409f_140bd40EPv
// family 0x140bd50 _ZN3per10at_140bd509C_140bd509f_140bd50Ej
// family 0x140d6c0 _ZN3per10at_140d6c09C_140d6c09f_140d6c0Ev
// family 0x140d6e0 _ZN3per10at_140d6e09C_140d6e09f_140d6e0EPv
// family 0x140d700 _ZN3per10at_140d7009C_140d7009f_140d700Ev
// family 0x140d720 _ZN3per10at_140d7209C_140d7209f_140d720EPvS2_S2_
// family 0x140d760 _ZN3per10at_140d7609C_140d7609f_140d760EPv
// family 0x140d780 _ZN3per10at_140d7809C_140d7809f_140d780Ev
// family 0x140d790 _ZN3per10at_140d7909C_140d7909f_140d790Ev
// family 0x140d7a0 _ZN3per10at_140d7a09C_140d7a09f_140d7a0Ev
// family 0x140d8d0 _ZN3per10at_140d8d09C_140d8d09f_140d8d0Ev
// family 0x140df30 _ZN3per10at_140df309C_140df309f_140df30Ef
// family 0x140df40 _ZN3per10at_140df409C_140df409f_140df40Ev
// family 0x140dfe0 _ZN3per10at_140dfe09C_140dfe09f_140dfe0Ev
// family 0x140f020 _ZN3per10at_140f0209C_140f0209f_140f020Ev
// family 0x140f030 _ZN3per10at_140f0309C_140f0309f_140f030Ev
// family 0x140f040 _ZN3per10at_140f0409C_140f0409f_140f040Ev
