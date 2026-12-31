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
namespace nn { namespace os { struct MutexType; }}
namespace nn { namespace os {
IMPORT void InitializeMutex(nn::os::MutexType*, bool, int) noexcept;
}}

namespace per {
namespace at_14266e0 {
struct C_14266e0 {
    unsigned long f_14266e0();
    char _0[0x25];
    unsigned char m25;
};
unsigned long C_14266e0::f_14266e0() {
    m25 = m25 & 0xffffffbf;
    return 1;
}
}

namespace at_1426b40 {
struct C_1426b40_0;
struct C_1426b40_1;
struct C_1426b40_0 {
    C_1426b40_1* m0;
};
struct C_1426b40_1 {
    char _0[0x18];
    unsigned long m18;
};
extern C_1426b40_0 data_1c961e8;
unsigned long f_1426b40(unsigned long x0) {
    return (unsigned long)((unsigned long)((char*)x0 + data_1c961e8.m0->m18));
}
}

namespace at_142a400 {
struct C_142a400 {
    void sub_13fb1f0(unsigned, unsigned);
    void f_142a400();
};
void C_142a400::f_142a400() {
    sub_13fb1f0(1, 8);
}
}

namespace at_142a410 {
struct C_142a410 {
    void sub_142a200();
    void f_142a410();
    char _0[0x18];
    unsigned m18;
};
void C_142a410::f_142a410() {
    if (!(m18 >> 31 & 1)) {
        return;
    }
    sub_142a200();
}
}

namespace at_142a420 {
struct C_142a420 {
    void sub_13fb1f0(unsigned, unsigned);
    void f_142a420();
};
void C_142a420::f_142a420() {
    sub_13fb1f0(2, 3);
}
}

namespace at_142a430 {
struct C_142a430 {
    void sub_13fb1f0(unsigned, unsigned);
    void f_142a430();
};
void C_142a430::f_142a430() {
    sub_13fb1f0(16, 3);
}
}

namespace at_142a880 {
struct C_142a880;
struct C_142a880_1;
struct C_142a880_3;
struct C_142a880_2;
struct C_142a880 {
    void* f_142a880();
    char _0[0x10];
    C_142a880_1* m10;
};
struct C_142a880_1 {
    char _0[0x48];
    C_142a880_2* m48;
};
struct C_142a880_3 {
};
struct C_142a880_2 {
    char _0[0x10];
    C_142a880_3 m10;
};
void* C_142a880::f_142a880() {
    return &m10->m48->m10;
}
}

namespace at_142ba60 {
struct C_142ba60;
struct C_142ba60_1;
struct C_142ba60 {
    void f_142ba60(void* x1, void* x2, void* x3);
    char _0[0x8];
    C_142ba60_1* m8;
};
struct C_142ba60_1 {
    virtual void v0(void*);
};
void C_142ba60::f_142ba60(void* x1, void* x2, void* x3) {
    m8->v0(x3);
}
}

namespace at_142d250 {
struct C_142d250_0;
struct C_142d250_1;
struct C_142d250_0 {
    C_142d250_1* m0;
};
struct C_142d250_1 {
    void* m0;
};
extern C_142d250_0 data_1c96a40;
void* f_142d250() {
    return data_1c96a40.m0->m0;
}
}

namespace at_142d6f0 {
struct C_142d6f0_0;
struct C_142d6f0_1;
struct C_142d6f0_3;
struct C_142d6f0_2;
struct C_142d6f0_0 {
    C_142d6f0_1* m0;
};
struct C_142d6f0_1 {
    C_142d6f0_2* m0;
};
struct C_142d6f0_3 {
};
struct C_142d6f0_2 {
    char _0[0x18];
    C_142d6f0_3 m18;
};
extern C_142d6f0_0 data_1c96a40;
void* f_142d6f0() {
    return &data_1c96a40.m0->m0->m18;
}
}

namespace at_142d710 {
struct C_142d710 {
    void sub_142d450(void*, void*);
    void f_142d710(void* x1, void* x2);
};
void C_142d710::f_142d710(void* x1, void* x2) {
    sub_142d450(x2, x1);
}
}

namespace at_142d780 {
struct C_142d780 {
    void f_142d780(unsigned p1);
    char _0[0x168];
    unsigned char m168;
};
void C_142d780::f_142d780(unsigned p1) {
    m168 = p1 & 1;
}
}

namespace at_142df20 {
void f_142df20() {
    void* x0;
    nn::os::InitializeMutex((nn::os::MutexType*)x0, 1, 0);
}
}

namespace at_142f860 {
struct C_142f860 {
    void f_142f860();
    void* m0;
    unsigned m8;
};
void C_142f860::f_142f860() {
    m0 = nullptr;
    m8 = 0;
}
}

namespace at_142fd60 {
struct C_142fd60_0 {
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
};
void f_142fd60(C_142fd60_0* x0) {
    if (x0) {
        x0->v14();
        return;
    }
}
}

namespace at_142fdf0 {
struct C_142fdf0_1;
struct C_142fdf0_0;
struct C_142fdf0_1 {
    void sub_142e780();
};
struct C_142fdf0_0 {
    char _0[0x20];
    C_142fdf0_1 m20;
};
void f_142fdf0(void* x0, C_142fdf0_0* x1) {
    x1->m20.sub_142e780();
}
}

}
// family 0x14266e0 _ZN3per10at_14266e09C_14266e09f_14266e0Ev
// family 0x1426b40 _ZN3per10at_1426b409f_1426b40Em
// family 0x142a400 _ZN3per10at_142a4009C_142a4009f_142a400Ev
// family 0x142a410 _ZN3per10at_142a4109C_142a4109f_142a410Ev
// family 0x142a420 _ZN3per10at_142a4209C_142a4209f_142a420Ev
// family 0x142a430 _ZN3per10at_142a4309C_142a4309f_142a430Ev
// family 0x142a880 _ZN3per10at_142a8809C_142a8809f_142a880Ev
// family 0x142ba60 _ZN3per10at_142ba609C_142ba609f_142ba60EPvS2_S2_
// family 0x142d250 _ZN3per10at_142d2509f_142d250Ev
// family 0x142d6f0 _ZN3per10at_142d6f09f_142d6f0Ev
// family 0x142d710 _ZN3per10at_142d7109C_142d7109f_142d710EPvS2_
// family 0x142d780 _ZN3per10at_142d7809C_142d7809f_142d780Ej
// family 0x142df20 _ZN3per10at_142df209f_142df20Ev
// family 0x142f860 _ZN3per10at_142f8609C_142f8609f_142f860Ev
// family 0x142fd60 _ZN3per10at_142fd609f_142fd60EPNS0_11C_142fd60_0E
// family 0x142fdf0 _ZN3per10at_142fdf09f_142fdf0EPvPNS0_11C_142fdf0_0E
