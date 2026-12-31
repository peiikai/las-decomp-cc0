// build: lto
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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace account { struct Uid; }}
namespace nn { namespace fs {
IMPORT void Commit(char const*) noexcept;
IMPORT void MountSaveData(char const*, nn::account::Uid const&) noexcept;
IMPORT void Unmount(char const*) noexcept;
}}

namespace per {
namespace at_e02030 {
struct C_e02030;
struct C_e02030_1;
struct C_e02030_2;
struct C_e02030_3;
struct C_e02030_5;
struct C_e02030_4;
struct C_e02030 {
    ELSEWHERE void b_e02030();
    void f_e02030();
    char _0[0x8];
    C_e02030_4* m8;
};
struct C_e02030_1 {
    void* m0;
    void* m8;
};
struct C_e02030_2 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_e02030_3 {
    unsigned char m0;
};
struct C_e02030_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_e02030_4 {
    void sub_0e077d0();
    char _0[0x8];
    C_e02030_5 m8;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16d76b8;
extern __attribute__((aligned(8))) C_e02030_2 data_1ca1d58;
extern C_e02030_3 data_1cab278;
void C_e02030::b_e02030() {
    C_e02030_1 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab278.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab278) != 0) {
        data_1ca1d58.m0 = nullptr;
        data_1ca1d58.m8 = nullptr;
        data_1ca1d58.m10 = 0;
        __cxa_guard_release(&data_1cab278);
    }
    void* x8_6 = data_1ca1d58.m8;
    fr0.m0 = data_1ca1d58.m0;
    fr0.m8 = x8_6;
    nn::fs::MountSaveData((char const*)&data_16d76b8, *(nn::account::Uid const*)&fr0);
    m8->sub_0e077d0();
    nn::fs::Commit((char const*)&data_16d76b8);
    nn::fs::Unmount((char const*)&data_16d76b8);
}
__attribute__((used)) void C_e02030::f_e02030() {
    b_e02030();
    itself(m8->m8).v6();
}
}

namespace at_e05fd0 {
struct C_e05fd0;
struct C_e05fd0_1;
struct C_e05fd0_2;
struct C_e05fd0_3;
struct C_e05fd0_5;
struct C_e05fd0_4;
struct C_e05fd0 {
    ELSEWHERE void b_e05fd0();
    void f_e05fd0();
    char _0[0x10];
    C_e05fd0_4* m10;
};
struct C_e05fd0_1 {
    void* m0;
    void* m8;
};
struct C_e05fd0_2 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_e05fd0_3 {
    unsigned char m0;
};
struct C_e05fd0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_e05fd0_4 {
    void sub_0e077d0();
    char _0[0x8];
    C_e05fd0_5 m8;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16d76b8;
extern __attribute__((aligned(8))) C_e05fd0_2 data_1ca1d58;
extern C_e05fd0_3 data_1cab278;
void C_e05fd0::b_e05fd0() {
    C_e05fd0_1 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab278.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab278) != 0) {
        data_1ca1d58.m0 = nullptr;
        data_1ca1d58.m8 = nullptr;
        data_1ca1d58.m10 = 0;
        __cxa_guard_release(&data_1cab278);
    }
    void* x8_6 = data_1ca1d58.m8;
    fr0.m0 = data_1ca1d58.m0;
    fr0.m8 = x8_6;
    nn::fs::MountSaveData((char const*)&data_16d76b8, *(nn::account::Uid const*)&fr0);
    m10->sub_0e077d0();
    nn::fs::Commit((char const*)&data_16d76b8);
    nn::fs::Unmount((char const*)&data_16d76b8);
}
__attribute__((used)) void C_e05fd0::f_e05fd0() {
    b_e05fd0();
    itself(m10->m8).v6();
}
}

namespace at_e06d70 {
struct C_e06d70;
struct C_e06d70_1;
struct C_e06d70_2;
struct C_e06d70_3;
struct C_e06d70_5;
struct C_e06d70_4;
struct C_e06d70 {
    ELSEWHERE void b_e06d70();
    void f_e06d70();
    char _0[0x8];
    C_e06d70_4* m8;
};
struct C_e06d70_1 {
    void* m0;
    void* m8;
};
struct C_e06d70_2 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_e06d70_3 {
    unsigned char m0;
};
struct C_e06d70_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_e06d70_4 {
    void sub_0e07a00();
    char _0[0x18];
    C_e06d70_5 m18;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16d76b8;
extern __attribute__((aligned(8))) C_e06d70_2 data_1ca1d58;
extern C_e06d70_3 data_1cab278;
void C_e06d70::b_e06d70() {
    C_e06d70_1 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab278.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab278) != 0) {
        data_1ca1d58.m0 = nullptr;
        data_1ca1d58.m8 = nullptr;
        data_1ca1d58.m10 = 0;
        __cxa_guard_release(&data_1cab278);
    }
    void* x8_6 = data_1ca1d58.m8;
    fr0.m0 = data_1ca1d58.m0;
    fr0.m8 = x8_6;
    nn::fs::MountSaveData((char const*)&data_16d76b8, *(nn::account::Uid const*)&fr0);
    m8->sub_0e07a00();
    nn::fs::Commit((char const*)&data_16d76b8);
    nn::fs::Unmount((char const*)&data_16d76b8);
}
__attribute__((used)) void C_e06d70::f_e06d70() {
    b_e06d70();
    itself(m8->m18).v6();
}
}

namespace at_ea1020 {
struct C_ea1020_0;
struct C_ea1020_1;
struct C_ea1020_2;
struct C_ea1020_3;
struct C_ea1020_0 {
    char _0[0x58];
    unsigned char m58;
    char _59[0x138];
    unsigned char m191;
};
struct C_ea1020_1 {
    char _0[0x108];
};
struct C_ea1020_2 {
    char _0[0xf0];
};
struct C_ea1020_3 {
    char _0[0x2a8];
    C_ea1020_0* m2a8;
    char _2b0[0x30];
    unsigned char m2e0;
};
void sub_0908e90(void*, void*);
void sub_0e6bda0(void*, void*);
void sub_0e6c230(void*) noexcept;
void sub_0ea10d0(void*);
void sub_10de6f0(void*, void*);
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
ELSEWHERE void b_ea1020(C_ea1020_3* x0, void* x1) {
    C_ea1020_0* x20_1;
    C_ea1020_0* x8_1;
    C_ea1020_1 frf8;
    C_ea1020_2 fr8;
    x8_1 = x0->m2a8;
    x8_1->m58 = x8_1->m58 | 1;
    x20_1 = x0->m2a8;
    (unsigned long)__builtin_memset(&frf8, 0, 264);
    sub_0e6bda0(&fr8, &frf8);
    {
    auto c2_ = [&]() INLINE {
        sub_0e6c230(&fr8);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    sub_0908e90(&fr8, x1);
    x20_1->m191 = 1;
    sub_10de6f0(x20_1, &frf8);
    c2.on = false;
    }
    sub_0e6c230(&fr8);
    x0->m2e0 = 0;
}
__attribute__((used)) void f_ea1020(C_ea1020_3* x0, void* x1) {
    b_ea1020(x0, x1);
    sub_0ea10d0(x0);
}
}

}
// family 0x0e02030 _ZN3per9at_e020308C_e020308f_e02030Ev
// family 0x0e05fd0 _ZN3per9at_e05fd08C_e05fd08f_e05fd0Ev
// family 0x0e06d70 _ZN3per9at_e06d708C_e06d708f_e06d70Ev
// family 0x0ea1020 _ZN3per9at_ea10208f_ea1020EPNS0_10C_ea1020_3EPv
