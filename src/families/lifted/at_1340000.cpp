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
namespace at_13415c0 {
struct C_13415c0 {
    unsigned long f_13415c0();
    char _0[0x47];
    unsigned char m47;
    unsigned long m48;
};
unsigned long C_13415c0::f_13415c0() {
    return (unsigned long)((unsigned long)((char*)m48 + (unsigned long)m47 * 20));
}
}

namespace at_13424c0 {
struct C_13424c0;
struct C_13424c0_1;
struct C_13424c0 {
    C_13424c0_1 f_13424c0();
    char _0[0x5c];
    unsigned char m5c;
};
struct C_13424c0_1 {
    C_13424c0_1() {}
    C_13424c0_1(const C_13424c0_1&);
    unsigned char m0;
};
C_13424c0_1 C_13424c0::f_13424c0() {
    C_13424c0_1 result;
    result.m0 = m5c;
    return result;
}
}

namespace at_1345730 {
struct C_1345730;
struct C_1345730_1;
struct C_1345730_2;
struct C_1345730_3;
struct C_1345730_4;
struct C_1345730_5;
struct C_1345730_6;
struct C_1345730_7;
struct C_1345730_8;
struct C_1345730 {
    bool sub_134a880(void*, unsigned, void*);
    bool f_1345730(void* x1, C_1345730_7* x2, C_1345730_8* x3, void* x4, void* x5);
};
struct C_1345730_1 {
    bool sub_12cde30(void*, void*, void*, void*, void*, void*, void*);
    void sub_133cab0(void*);
    unsigned m0;
    char _4[0x4c];
};
struct C_1345730_2 {
    void sub_133cab0(void*);
    unsigned m0;
    char _4[0x4c];
};
struct C_1345730_3 {
    void* m0;
    unsigned m8;
    char _c[0x4];
};
struct C_1345730_4 {
    unsigned m0;
    unsigned m4;
    char _8[0xff8];
    unsigned m1000;
    char _1004[0xc];
};
struct C_1345730_5 {
    void* m0;
    unsigned long m8;
    void* m10;
    unsigned m18;
    char _1c[0x4];
};
struct C_1345730_6 {
    void* m0;
    float m8;
    char _c[0x4];
};
struct C_1345730_7 {
    char _0[0x4];
    unsigned m4;
};
struct C_1345730_8 {
    char _0[0x10];
    void* m10;
    unsigned m18;
};
bool C_1345730::f_1345730(void* x1, C_1345730_7* x2, C_1345730_8* x3, void* x4, void* x5) {
    C_1345730_1 fr10a0;
    C_1345730_2 fr1050;
    C_1345730_3 fr1040;
    C_1345730_4 fr30;
    C_1345730_5 fr10;
    C_1345730_6 fr0;
    unsigned x8_1 = x2->m4;
    void* x23_1 = x3->m10;
    unsigned x24_1 = x3->m18;
    fr10a0.m0 = 0xffffffff;
    fr30.m0 = 0;
    fr30.m4 = x8_1;
    fr10a0.sub_133cab0(&fr30);
    fr1050.m0 = 0xffffffff;
    fr1050.sub_133cab0(x4);
    fr10.m0 = nullptr;
    fr10.m8 = 0x3f80000000000000ul;
    fr1040.m0 = nullptr;
    fr1040.m8 = 0;
    fr30.m1000 = 0;
    fr10.m10 = x23_1;
    fr10.m18 = x24_1;
    fr0.m0 = nullptr;
    fr0.m8 = 1.0f;
    if (!fr10a0.sub_12cde30(&fr1050, &fr10, x5, &fr0, &fr1040, &fr30, nullptr))
        return false;
    if (!sub_134a880(x1, fr30.m1000, &fr30))
        return false;
    return fr30.m1000 != 0;
}
}

namespace at_134a790 {
struct C_134a790;
struct C_134a790_1;
struct C_134a790_2;
struct C_134a790_3;
struct C_134a790_4;
struct C_134a790_5;
struct C_134a790 {
    bool sub_134a880(void*, unsigned, void*);
    bool f_134a790(void* x1, void* x2, void* x3, void* x4, void* x5);
};
struct C_134a790_1 {
    bool sub_12c64e0(void*, void*, void*, void*, void*, void*, void*);
    void sub_133cab0(void*);
    unsigned m0;
    char _4[0x4c];
};
struct C_134a790_2 {
    void sub_133cab0(void*);
    unsigned m0;
    char _4[0x4c];
};
struct C_134a790_3 {
    void* m0;
    unsigned m8;
    char _c[0x4];
};
struct C_134a790_4 {
    char _0[0x1000];
    unsigned m1000;
    char _1004[0xc];
};
struct C_134a790_5 {
    void* m0;
    float m8;
    char _c[0x4];
};
bool C_134a790::f_134a790(void* x1, void* x2, void* x3, void* x4, void* x5) {
    C_134a790_1 fr1080;
    C_134a790_2 fr1030;
    C_134a790_3 fr1020;
    C_134a790_4 fr10;
    C_134a790_5 fr0;
    fr1080.m0 = 0xffffffff;
    fr1080.sub_133cab0(x2);
    fr1030.m0 = 0xffffffff;
    fr1030.sub_133cab0(x4);
    fr1020.m0 = nullptr;
    fr1020.m8 = 0;
    fr10.m1000 = 0;
    fr0.m0 = nullptr;
    fr0.m8 = 1.0f;
    if (!fr1080.sub_12c64e0(&fr1030, x3, x5, &fr0, &fr1020, &fr10, nullptr))
        return false;
    if (!sub_134a880(x1, fr10.m1000, &fr10))
        return false;
    return fr10.m1000 != 0;
}
}

namespace at_134d920 {
extern __attribute__((visibility("default"))) char slot_1c96590;
void* f_134d920() {
    return &slot_1c96590;
}
}

}
// family 0x13415c0 _ZN3per10at_13415c09C_13415c09f_13415c0Ev
// family 0x13424c0 _ZN3per10at_13424c09C_13424c09f_13424c0Ev
// family 0x1345730 _ZN3per10at_13457309C_13457309f_1345730EPvPNS0_11C_1345730_7EPNS0_11C_1345730_8ES2_S2_
// family 0x134a790 _ZN3per10at_134a7909C_134a7909f_134a790EPvS2_S2_S2_S2_
// family 0x134d920 _ZN3per10at_134d9209f_134d920Ev
