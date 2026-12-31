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
namespace nn { namespace detail {
IMPORT void UnexpectedDefaultImpl(char const*, char const*, int) noexcept;
}}
namespace nn { namespace mem {
struct IMPORT NumberLineAllocator { void Finalize() noexcept; void Free(int) noexcept; };
}}
namespace nn { namespace os {
IMPORT void InitializeMutex(nn::os::MutexType*, bool, int) noexcept;
}}

namespace per {
namespace at_11402e0 {
struct C_11402e0 {
    void f_11402e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
void C_11402e0::f_11402e0() {
    m30 = nullptr;
    m38 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_11404b0 {
struct C_11404b0;
struct C_11404b0_1;
struct C_11404b0_2;
struct C_11404b0 {
    void f_11404b0(void* x1, C_11404b0_1* x2);
    char _0[0x10];
    void* m10;
};
struct C_11404b0_1 {
    char _0[0x8];
    void* m8;
};
struct C_11404b0_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11404b0_2 slot_1c94978;
void C_11404b0::f_11404b0(void* x1, C_11404b0_1* x2) {
    void* x0_1 = m10;
    void* x2_1 = x2->m8;
    ((void (*)(unsigned long, unsigned long, unsigned long))slot_1c94978.m0)((unsigned long)x0_1, (unsigned long)x1, (unsigned long)x2_1);
}
}

namespace at_11404d0 {
struct C_11404d0;
struct C_11404d0_1;
struct C_11404d0_2;
struct C_11404d0 {
    void f_11404d0(void* x1, C_11404d0_1* x2);
    char _0[0x10];
    void* m10;
};
struct C_11404d0_1 {
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_11404d0_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11404d0_2 slot_1c94980;
void C_11404d0::f_11404d0(void* x1, C_11404d0_1* x2) {
    void* x0_1 = m10;
    void* x8_1 = x2->m8;
    void* x3_1 = x2->m10;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long))slot_1c94980.m0)((unsigned long)x0_1, (unsigned long)x1, (unsigned long)x8_1, (unsigned long)x3_1);
}
}

namespace at_11404f0 {
struct C_11404f0;
struct C_11404f0_1;
struct C_11404f0 {
    void* f_11404f0(C_11404f0_1* x1, unsigned p2);
    char _0[0x1];
    unsigned char m1;
    char _2[0xe];
    unsigned long m10;
};
struct C_11404f0_1 {
    void* m0;
};
extern char data_16e565c;
void* C_11404f0::f_11404f0(C_11404f0_1* x1, unsigned p2) {
    unsigned long x2;
    x2 = p2;
    switch (m1) {
    case 0: goto n2;
    case 1: case 2: goto n1;
    default: goto L1140520;
    }
n1:;
    x1->m0 = (void*)(long)(int)x2;
    return this;
n2:;
    x1->m0 = (void*)((char*)m10 + ((long)(int)x2 << 4));
    return this;
L1140520:;
    nn::detail::UnexpectedDefaultImpl((char const*)&data_16e565c, (char const*)&data_16e565c, 0);
}
}

namespace at_1140540 {
struct C_1140540;
struct C_1140540_1;
struct C_1140540 {
    unsigned f_1140540(C_1140540_1* x1);
    char _0[0x1];
    unsigned char m1;
    char _2[0xe];
    unsigned m10;
};
struct C_1140540_1 {
    unsigned m0;
};
unsigned C_1140540::f_1140540(C_1140540_1* x1) {
    if (m1 != 0) {
        return x1->m0;
    }
    unsigned x8_2 = m10;
    unsigned x8_3 = x1->m0 - x8_2;
    return (unsigned)((int)((int)x8_3 < 0 ? x8_3 + 15 : x8_3) >> 4);
}
}

namespace at_1140590 {
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
LOCAL void f_1140590(void* x0) {
    (unsigned long)__builtin_memset(x0, 0, 288);
}
}

namespace at_11405c0 {
struct C_11405c0_6;
struct C_11405c0;
struct C_11405c0_1;
struct C_11405c0_2;
struct C_11405c0_3;
struct C_11405c0_4;
struct C_11405c0_5;
struct C_11405c0_6 {
};
struct C_11405c0 {
    void f_11405c0(C_11405c0_2* x1, C_11405c0_3* x2);
    void* m0;
    void* m8;
    C_11405c0_6 m10;
    char _11[0xff];
    unsigned char m110;
    unsigned char m111;
};
struct C_11405c0_1 {
    void sub_11444e0(void*);
    char _0[0x40];
};
struct C_11405c0_2 {
    void* m0;
};
struct C_11405c0_3 {
    char _0[0x8];
    void* m8;
};
struct C_11405c0_4 {
    void* m0;
};
struct C_11405c0_5 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11405c0_4 slot_1c94988;
extern __attribute__((visibility("default"))) C_11405c0_5 slot_1c94990;
void C_11405c0::f_11405c0(C_11405c0_2* x1, C_11405c0_3* x2) {
    C_11405c0_1 fr0;
    m0 = &m10;
    void* x8_2 = x2->m8;
    m8 = x8_2;
    void* x1_1 = x1->m0;
    void* x8_5 = slot_1c94988.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_5)((unsigned long)&fr0, (unsigned long)x1_1, (unsigned long)x2);
    fr0.sub_11444e0(x2);
    void* x0_3 = m0;
    void* x8_8 = slot_1c94990.m0;
    ((void (*)(unsigned long, unsigned long))x8_8)((unsigned long)x0_3, (unsigned long)&fr0);
    m111 = m111 & 254;
    m110 = 1;
}
}

namespace at_1140650 {
struct C_1140650;
struct C_1140650_1;
struct C_1140650 {
    void f_1140650();
    void* m0;
    void* m8;
    char _10[0x100];
    unsigned char m110;
};
struct C_1140650_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1140650_1 slot_1c94998;
void C_1140650::f_1140650() {
    void* x0_1 = m0;
    ((void (*)(unsigned long))slot_1c94998.m0)((unsigned long)x0_1);
    m8 = nullptr;
    m110 = 0;
}
}

namespace at_1140690 {
struct C_1140690;
struct C_1140690_1;
struct C_1140690_2;
struct C_1140690 {
    void f_1140690();
    void* m0;
};
struct C_1140690_1 {
    void* m0;
};
struct C_1140690_2 {
    C_1140690_1* m0;
};
extern C_1140690_2 data_1c949a0;
void C_1140690::f_1140690() {
    C_1140690_1* x8_2 = data_1c949a0.m0;
    void* x0_1 = m0;
    ((void (*)(unsigned long))x8_2->m0)((unsigned long)x0_1);
}
}

namespace at_1144050 {
extern char data_16ed380;
unsigned long f_1144050(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_16ed380 + ((unsigned long)p0 << 2));
}
}

namespace at_1144080 {
extern char data_170b550;
unsigned long f_1144080(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b550 + ((unsigned long)p0 << 2));
}
}

namespace at_1144090 {
extern char data_170b564;
unsigned long f_1144090(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b564 + ((unsigned long)p0 << 2));
}
}

namespace at_11440a0 {
extern char data_170b5b0;
unsigned long f_11440a0(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b5b0 + ((unsigned long)p0 << 2));
}
}

namespace at_11440b0 {
extern char data_1701e18;
unsigned long f_11440b0(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_1701e18 + ((unsigned long)p0 << 2));
}
}

namespace at_11440c0 {
extern char data_170b644;
unsigned long f_11440c0(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b644 + ((unsigned long)p0 << 2));
}
}

namespace at_11440d0 {
extern char data_170b5f0;
unsigned long f_11440d0(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b5f0 + ((unsigned long)p0 << 2));
}
}

namespace at_11440e0 {
extern char data_170b62c;
unsigned long f_11440e0(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b62c + ((unsigned long)p0 << 2));
}
}

namespace at_1144160 {
struct C_1144160;
struct C_1144160_1;
struct C_1144160 {
    void f_1144160(C_1144160_1* x1);
    char _0[0x1];
    unsigned char m1;
    char _2[0xa];
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
};
struct C_1144160_1 {
    char _0[0x4];
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
void C_1144160::f_1144160(C_1144160_1* x1) {
    m1 = 2;
    *(void**)((char*)this + 2) = (void*)0x1000100000000ul;
    mc = x1->m4;
    m10 = 1152;
    m14 = x1->m8;
    m18 = x1->mc;
    m1c = 1;
    m20 = 1;
}
}

namespace at_1144460 {
extern char data_170b680;
unsigned long f_1144460(unsigned p0) {
    return (unsigned long)*(unsigned*)((char*)&data_170b680 + ((unsigned long)p0 << 3));
}
}

namespace at_1144480 {
struct C_1144480_0;
struct C_1144480_1;
struct C_1144480_2;
struct C_1144480_0 {
    unsigned char m0;
};
struct C_1144480_1 {
    void* m0;
};
struct C_1144480_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1144480_1 slot_1c94ab0;
extern __attribute__((visibility("default"))) C_1144480_2 slot_1c94ac8;
void f_1144480(void* x0, C_1144480_0* x1) {
    ((void (*)(unsigned long, unsigned long))slot_1c94ab0.m0)((unsigned long)x0, (unsigned long)x1);
    if (!(x1->m0 >> 1 & 1)) {
        ((void (*)(unsigned long, unsigned long))slot_1c94ac8.m0)((unsigned long)x0, 0);
        return;
    }
}
}

namespace at_11444e0 {
struct C_11444e0_0;
struct C_11444e0_1;
struct C_11444e0_2;
struct C_11444e0_3;
struct C_11444e0_0 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_11444e0_1 {
    void* m0;
};
struct C_11444e0_2 {
    void* m0;
};
struct C_11444e0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11444e0_1 slot_1c94c70;
extern __attribute__((visibility("default"))) C_11444e0_2 slot_1c94c78;
extern __attribute__((visibility("default"))) C_11444e0_3 slot_1c94c80;
void f_11444e0(void* x0, C_11444e0_0* x1) {
    void* x8_3 = slot_1c94c70.m0;
    ((void (*)(unsigned long, unsigned long))x8_3)((unsigned long)x0, (unsigned long)x1);
    unsigned x1_1 = x1->m0;
    void* x8_6 = slot_1c94c80.m0;
    ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0, x1_1);
    void* x1_2 = x1->m8;
    unsigned x2_1 = x1->m4;
    ((void (*)(unsigned long, unsigned long, unsigned))slot_1c94c78.m0)((unsigned long)x0, (unsigned long)x1_2, x2_1);
}
}

namespace at_1144980 {
struct C_1144980_0 {
    unsigned char m0;
    char _1[0x7];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
};
extern C_1144980_0 data_1cd8430;
extern char data_1cd8438;
void* f_1144980() {
    if (!((unsigned long)__atomic_load_n(&data_1cd8430.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cd8430) != 0) {
        data_1cd8430.m8 = nullptr;
        data_1cd8430.m48 = nullptr;
        data_1cd8430.m10 = nullptr;
        data_1cd8430.m38 = nullptr;
        data_1cd8430.m20 = nullptr;
        data_1cd8430.m30 = nullptr;
        data_1cd8430.m28 = nullptr;
        data_1cd8430.m40 = nullptr;
        data_1cd8430.m18 = nullptr;
        __cxa_guard_release(&data_1cd8430);
    }
    return &data_1cd8438;
}
}

namespace at_11449f0 {
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
LOCAL void f_11449f0(void* x0) {
    (unsigned long)__builtin_memset(x0, 0, 8232);
}
}

namespace at_1144a20 {
struct C_1144a20_5;
struct C_1144a20;
struct C_1144a20_1;
struct C_1144a20_2;
struct C_1144a20_3;
struct C_1144a20_4;
struct C_1144a20_5 {
};
struct C_1144a20 {
    void f_1144a20(C_1144a20_2* x1, void* x2);
    C_1144a20_2* m0;
    void* m8;
    C_1144a20_5 m10;
    char _11[0x1fff];
    unsigned char m2010;
    unsigned char m2011;
};
struct C_1144a20_1 {
    void sub_1144480(void*);
    char _0[0x40];
};
struct C_1144a20_2 {
    void* m0;
};
struct C_1144a20_3 {
    void* m0;
};
struct C_1144a20_4 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1144a20_3 slot_1c94aa8;
extern __attribute__((visibility("default"))) C_1144a20_4 slot_1c94b40;
void C_1144a20::f_1144a20(C_1144a20_2* x1, void* x2) {
    C_1144a20_1 fr0;
    m0 = x1;
    m8 = &m10;
    void* x1_1 = x1->m0;
    void* x8_4 = slot_1c94aa8.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_4)((unsigned long)&fr0, (unsigned long)x1_1, (unsigned long)x2);
    fr0.sub_1144480(x2);
    void* x0_3 = m8;
    void* x8_7 = slot_1c94b40.m0;
    ((void (*)(unsigned long, unsigned long))x8_7)((unsigned long)x0_3, (unsigned long)&fr0);
    m2011 = m2011 & 254;
    m2010 = 1;
}
}

namespace at_1144ab0 {
struct C_1144ab0;
struct C_1144ab0_3;
struct C_1144ab0_1;
struct C_1144ab0_2;
struct C_1144ab0 {
    void f_1144ab0(void* x1);
    char _0[0x8];
    void* m8;
    char _10[0x2000];
    unsigned char m2010;
    char _2011[0xf];
    C_1144ab0_1* m2020;
};
struct C_1144ab0_3 {
    void sub_113e7f0(void*);
};
struct C_1144ab0_1 {
    void sub_0005390();
    void sub_1140650(void*);
    char _0[0x120];
    C_1144ab0_3 m120;
    char _121[0xe7];
    void* m208;
};
struct C_1144ab0_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1144ab0_2 slot_1c94b48;
void C_1144ab0::f_1144ab0(void* x1) {
    ((void (*)(unsigned long, unsigned long))slot_1c94b48.m0)((unsigned long)m8, (unsigned long)x1);
    C_1144ab0_1* x21_1 = m2020;
    m8 = nullptr;
    if (x21_1) {
        x21_1->m120.sub_113e7f0(x1);
        x21_1->sub_1140650(x1);
        x21_1->m208 = nullptr;
        m2020->sub_0005390();
        m2020 = nullptr;
    }
    m2010 = 0;
}
}

namespace at_1144ba0 {
struct C_1144ba0;
struct C_1144ba0_1;
struct C_1144ba0_2;
struct C_1144ba0 {
    void f_1144ba0();
    char _0[0x8];
    void* m8;
};
struct C_1144ba0_1 {
    void* m0;
};
struct C_1144ba0_2 {
    C_1144ba0_1* m0;
};
extern C_1144ba0_2 data_1c94b68;
void C_1144ba0::f_1144ba0() {
    C_1144ba0_1* x8_2 = data_1c94b68.m0;
    void* x0_1 = m8;
    ((void (*)(unsigned long))x8_2->m0)((unsigned long)x0_1);
}
}

namespace at_1144f80 {
extern char data_170bb68;
void* f_1144f80(unsigned long x0, unsigned p1) {
    return *(void**)((char*)x0 + *(unsigned long*)((char*)&data_170bb68 + ((unsigned long)p1 << 3)));
}
}

namespace at_1144fa0 {
struct C_1144fa0 {
    void f_1144fa0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};
void C_1144fa0::f_1144fa0() {
    m0 = nullptr;
    m70 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m60 = nullptr;
    m28 = nullptr;
    m50 = nullptr;
    m38 = nullptr;
    m40 = nullptr;
    m48 = nullptr;
    m30 = nullptr;
    m58 = nullptr;
    m20 = nullptr;
    m68 = nullptr;
    m10 = nullptr;
}
}

namespace at_1144fe0 {
struct C_1144fe0_6;
struct C_1144fe0;
struct C_1144fe0_1;
struct C_1144fe0_2;
struct C_1144fe0_3;
struct C_1144fe0_4;
struct C_1144fe0_5;
struct C_1144fe0_6 {
};
struct C_1144fe0 {
    void f_1144fe0(C_1144fe0_2* x1, void* x2);
    unsigned char m0;
    unsigned char m1;
    char _2[0x6];
    void* m8;
    C_1144fe0_6 m10;
};
struct C_1144fe0_1 {
    void sub_11447b0(void*);
    char _0[0x60];
};
struct C_1144fe0_2 {
    void* m0;
    char _8[0x3004];
    unsigned char m300c;
};
struct C_1144fe0_3 {
    void* m0;
};
struct C_1144fe0_4 {
    void* m0;
};
struct C_1144fe0_5 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1144fe0_3 slot_1c94fe0;
extern __attribute__((visibility("default"))) C_1144fe0_4 slot_1c95038;
extern __attribute__((visibility("default"))) C_1144fe0_5 slot_1c950a8;
void C_1144fe0::f_1144fe0(C_1144fe0_2* x1, void* x2) {
    C_1144fe0_1 fr0;
    void* x1_1 = x1->m0;
    void* x8_3 = slot_1c94fe0.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_3)((unsigned long)&fr0, (unsigned long)x1_1, (unsigned long)x2);
    fr0.sub_11447b0(x2);
    if (!((unsigned long)x1->m300c >> 0 & 1)) {
        ((void (*)(unsigned long, unsigned))slot_1c95038.m0)((unsigned long)&fr0, 0);
    }
    m8 = &m10;
    void* x8_11 = slot_1c950a8.m0;
    ((void (*)(unsigned long, unsigned long))x8_11)((unsigned long)&m10, (unsigned long)&fr0);
    m1 = m1 & 254;
    m0 = 1;
}
}

namespace at_1145090 {
struct C_1145090;
struct C_1145090_1;
struct C_1145090 {
    void f_1145090();
    unsigned char m0;
    char _1[0x7];
    void* m8;
};
struct C_1145090_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1145090_1 slot_1c950b0;
void C_1145090::f_1145090() {
    void* x0_1 = m8;
    ((void (*)(unsigned long))slot_1c950b0.m0)((unsigned long)x0_1);
    m8 = nullptr;
    m0 = 0;
}
}

namespace at_1146240 {
struct C_1146240 {
    void f_1146240();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void C_1146240::f_1146240() {
    m20 = nullptr;
    m28 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_1146440 {
struct C_1146440 {
    unsigned long f_1146440();
    unsigned char m0;
};
unsigned long C_1146440::f_1146440() {
    return (unsigned long)m0 << 3;
}
}

namespace at_1146450 {
struct C_1146450 {
    void f_1146450();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};
void C_1146450::f_1146450() {
    m0 = nullptr;
    m20 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m10 = nullptr;
}
}

namespace at_1146470 {
struct C_1146470 {
    void f_1146470(void* x1, unsigned p2);
    void* m0;
    char _8[0x18];
    unsigned m20;
};
void C_1146470::f_1146470(void* x1, unsigned p2) {
    m0 = x1;
    m20 = p2;
}
}

namespace at_11466b0 {
struct C_11466b0 {
    void f_11466b0();
    void* m0;
    void* m8;
    void* m10;
    unsigned m18;
};
void C_11466b0::f_11466b0() {
    m18 = 0;
    m8 = nullptr;
    m10 = nullptr;
    m0 = nullptr;
}
}

namespace at_11466d0 {
struct C_11466d0;
struct C_11466d0_1;
struct C_11466d0_2;
struct C_11466d0_3;
struct C_11466d0_4;
struct C_11466d0_5;
struct C_11466d0_6;
struct C_11466d0_7;
struct C_11466d0_8;
struct C_11466d0 {
    void f_11466d0(unsigned p1, C_11466d0_1* x2);
    char _0[0x8];
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned char m18;
    char _19[0x1];
    unsigned short m1a;
};
struct C_11466d0_1 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char _3[0x1];
    unsigned short m4;
    char _6[0x2];
    unsigned char m8;
    unsigned char m9;
    unsigned char ma;
    unsigned char mb;
    unsigned char mc;
    char _d[0xb];
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
    unsigned char m1b;
    unsigned char m1c;
};
struct C_11466d0_2 {
    void* m0;
};
struct C_11466d0_3 {
    void* m0;
};
struct C_11466d0_4 {
    void* m0;
};
struct C_11466d0_5 {
    void* m0;
};
struct C_11466d0_6 {
    void* m0;
};
struct C_11466d0_7 {
    void* m0;
};
struct C_11466d0_8 {
    void* m0;
};
unsigned sub_1144050(unsigned);
unsigned sub_1144060(unsigned);
unsigned sub_1144070(unsigned);
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_2 slot_1c952e8;
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_3 slot_1c952f0;
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_4 slot_1c952f8;
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_5 slot_1c95300;
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_6 slot_1c95308;
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_7 slot_1c95310;
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11466d0_8 slot_1c95318;
void C_11466d0::f_11466d0(unsigned p1, C_11466d0_1* x2) {
    m1a = x2->m4;
    ((void (*)(unsigned long))slot_1c952e8.m0)((unsigned long)this);
    unsigned x1_1 = *(unsigned char*)((char*)x2 + 4) & 1;
    ((void (*)(unsigned long, unsigned))slot_1c952f0.m0)((unsigned long)this, x1_1);
    unsigned x1_2 = x2->m4 >> 1 & 1;
    ((void (*)(unsigned long, unsigned))slot_1c952f8.m0)((unsigned long)this, x1_2);
    unsigned x1_3 = x2->m4 >> 2 & 1;
    ((void (*)(unsigned long, unsigned))slot_1c95308.m0)((unsigned long)this, x1_3);
    unsigned x1_4 = sub_1144050(x2->m0);
    ((void (*)(unsigned long, unsigned))slot_1c95300.m0)((unsigned long)this, x1_4);
    unsigned x2_1 = sub_1144070(x2->m1b);
    ((void (*)(unsigned long, unsigned, unsigned))slot_1c95310.m0)((unsigned long)this, 2, x2_1);
    unsigned x21_1 = sub_1144060(x2->m18);
    unsigned x22_1 = sub_1144060(x2->m19);
    unsigned x4_1 = sub_1144060(x2->m1a);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned, unsigned))slot_1c95318.m0)((unsigned long)this, 2, x21_1, x22_1, x4_1);
    unsigned x2_3 = sub_1144070(x2->mb);
    ((void (*)(unsigned long, unsigned, unsigned))slot_1c95310.m0)((unsigned long)this, 1, x2_3);
    unsigned x21_2 = sub_1144060(x2->m8);
    unsigned x22_2 = sub_1144060(x2->m9);
    unsigned x4_2 = sub_1144060(x2->ma);
    ((void (*)(unsigned long, unsigned, unsigned, unsigned, unsigned))slot_1c95318.m0)((unsigned long)this, 1, x21_2, x22_2, x4_2);
    m10 = x2->m1c;
    m14 = x2->mc;
    m8 = x2->m1;
    mc = x2->m2;
    m18 = 1;
}
}

namespace at_1146900 {
struct C_1146900 {
    void f_1146900();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void C_1146900::f_1146900() {
    m0 = nullptr;
    m18 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
}
}

namespace at_1146920 {
struct C_1146920 {
    void f_1146920(void* x1, unsigned p2);
    char _0[0xc];
    unsigned mc;
    void* m10;
};
void C_1146920::f_1146920(void* x1, unsigned p2) {
    m10 = x1;
    mc = p2;
}
}

namespace at_1146eb0 {
struct C_1146eb0;
struct C_1146eb0_1;
struct C_1146eb0_2;
struct C_1146eb0_3;
struct C_1146eb0 {
    unsigned long sub_1147590(void*);
    unsigned long sub_1147640(void*);
    unsigned long f_1146eb0(C_1146eb0_3* x1);
};
struct C_1146eb0_1 {
    void sub_1144160(void*);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_1146eb0_2 {
    void sub_1144160(void*);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_1146eb0_3 {
    unsigned char m0;
};
unsigned long C_1146eb0::f_1146eb0(C_1146eb0_3* x1) {
    C_1146eb0_1 fr40;
    C_1146eb0_2 fr0;
    fr0.m30 = nullptr;
    fr0.m38 = nullptr;
    fr0.m20 = nullptr;
    fr0.m28 = nullptr;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.sub_1144160(x1);
    unsigned long x21_1 = sub_1147640(&fr0);
    fr40.m30 = nullptr;
    fr40.m38 = nullptr;
    fr40.m20 = nullptr;
    fr40.m28 = nullptr;
    fr40.m10 = nullptr;
    fr40.m18 = nullptr;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    fr40.sub_1144160(x1);
    unsigned long x0_6 = sub_1147590(&fr40);
    return (x21_1 + x0_6 - 1 & -x0_6) * (unsigned long)x1->m0;
}
}

namespace at_1146f50 {
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
LOCAL void f_1146f50(void* x0) {
    (unsigned long)__builtin_memset(x0, 0, 1576);
}
}

namespace at_11471a0 {
struct C_11471a0_1;
struct C_11471a0_2;
struct C_11471a0;
struct C_11471a0_3;
struct C_11471a0_1 {
    void sub_1147900(void*);
    char _0[0xd8];
};
struct C_11471a0_2 {
    void sub_1147bd0(void*);
    char _0[0x48];
};
struct C_11471a0 {
    void f_11471a0(void* x1);
    char _0[0x8];
    void* m8;
    char _10[0x180];
    unsigned char m190;
    char _191[0x7];
    unsigned m198;
    char _19c[0x4];
    C_11471a0_1 m1a0;
    char _278[0x288];
    C_11471a0_2 m500;
};
struct C_11471a0_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11471a0_3 slot_1c94be8;
void C_11471a0::f_11471a0(void* x1) {
    ((void (*)(unsigned long, unsigned long))slot_1c94be8.m0)((unsigned long)m8, (unsigned long)x1);
    unsigned t1 = m198;
    m8 = nullptr;
    if ((int)t1 >= 1) {
        unsigned long x23_1 = 0;
        C_11471a0_1* x21_1 = &m1a0;
        C_11471a0_2* x22_1 = &m500;
        do {
            x22_1->sub_1147bd0(x1);
            x21_1->sub_1147900(x1);
            x23_1 = x23_1 + 1;
            x21_1 = x21_1 + 1;
            x22_1 = x22_1 + 1;
        } while ((long)x23_1 < (long)(int)m198);
    }
    m190 = 0;
}
}

namespace at_1147380 {
struct C_1147380;
struct C_1147380_1;
struct C_1147380_2;
struct C_1147380_3;
struct C_1147380_4;
struct C_1147380 {
    unsigned f_1147380(C_1147380_1* x1, C_1147380_2* x2, C_1147380_3* x3);
    char _0[0x8];
    void* m8;
    char _10[0x181];
    unsigned char m191;
    char _192[0x2];
    unsigned m194;
};
struct C_1147380_1 {
    unsigned m0;
};
struct C_1147380_2 {
    char _0[0x8];
    void* m8;
};
struct C_1147380_3 {
    char _0[0x8];
    void* m8;
};
struct C_1147380_4 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147380_4 slot_1c94bf8;
unsigned C_1147380::f_1147380(C_1147380_1* x1, C_1147380_2* x2, C_1147380_3* x3) {
    void* x0_1 = m8;
    void* x1_1 = x2->m8;
    void* x8_3 = slot_1c94bf8.m0;
    unsigned x0_2 = ((unsigned (*)(unsigned long, unsigned long, unsigned long, unsigned long))x8_3)((unsigned long)x0_1, (unsigned long)x1_1, (unsigned long)x1, (unsigned long)x3);
    m194 = x1->m0;
    if (x3) {
        x3->m8 = x2->m8;
    }
    m191 = m191 | 2;
    return (unsigned long)(x0_2 != 0);
}
}

namespace at_1147400 {
struct C_1147400 {
    void f_1147400();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
};
void C_1147400::f_1147400() {
    m0 = nullptr;
    m50 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m40 = nullptr;
    m28 = nullptr;
    m30 = nullptr;
    m38 = nullptr;
    m20 = nullptr;
    m48 = nullptr;
    m10 = nullptr;
}
}

namespace at_1147420 {
struct C_1147420_3;
struct C_1147420;
struct C_1147420_1;
struct C_1147420_2;
struct C_1147420_3 {
};
struct C_1147420 {
    void f_1147420(C_1147420_1* x1);
    C_1147420_1* m0;
    void* m8;
    C_1147420_3 m10;
    char _11[0x3f];
    unsigned char m50;
};
struct C_1147420_1 {
    void* m0;
};
struct C_1147420_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147420_2 slot_1c95658;
void C_1147420::f_1147420(C_1147420_1* x1) {
    m0 = x1;
    m8 = &m10;
    void* x1_1 = x1->m0;
    ((void (*)(unsigned long, unsigned long))slot_1c95658.m0)((unsigned long)&m10, (unsigned long)x1_1);
    m50 = 1;
}
}

namespace at_1147460 {
struct C_1147460_2;
struct C_1147460;
struct C_1147460_1;
struct C_1147460_3;
struct C_1147460_2 {
};
struct C_1147460 {
    void f_1147460();
    char _0[0x8];
    void* m8;
    C_1147460_2 m10;
    char _11[0x3f];
    unsigned char m50;
};
struct C_1147460_1 {
    C_1147460_3* m0;
};
struct C_1147460_3 {
    void* m0;
};
extern C_1147460_1 data_1c95660;
void C_1147460::f_1147460() {
    ((void (*)(unsigned long))data_1c95660.m0->m0)((unsigned long)&m10);
    m8 = nullptr;
    m50 = 0;
}
}

namespace at_1147550 {
struct C_1147550;
struct C_1147550_1;
struct C_1147550 {
    void f_1147550();
    char _0[0x8];
    void* m8;
    char _10[0x40];
    unsigned char m50;
};
struct C_1147550_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147550_1 slot_1c95660;
void C_1147550::f_1147550() {
    void* x0_1 = m8;
    ((void (*)(unsigned long))slot_1c95660.m0)((unsigned long)x0_1);
    m8 = nullptr;
    m50 = 0;
}
}

namespace at_1147590 {
struct C_1147590;
struct C_1147590_1;
struct C_1147590_2;
struct C_1147590_3;
struct C_1147590 {
    void* f_1147590(void* x1);
    void* m0;
};
struct C_1147590_1 {
    void sub_1144540(void*);
    char _0[0x80];
};
struct C_1147590_2 {
    void* m0;
};
struct C_1147590_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147590_2 slot_1c94d70;
extern __attribute__((visibility("default"))) C_1147590_3 slot_1c94df0;
void* C_1147590::f_1147590(void* x1) {
    C_1147590_1 fr0;
    ((void (*)(unsigned long, unsigned long))slot_1c94d70.m0)((unsigned long)&fr0, (unsigned long)m0);
    fr0.sub_1144540(x1);
    return (void*)((unsigned long (*)(unsigned long))slot_1c94df0.m0)((unsigned long)&fr0);
}
}

namespace at_11475f0 {
struct C_11475f0;
struct C_11475f0_1;
struct C_11475f0_2;
struct C_11475f0 {
    void f_11475f0(void* x1);
    void* m0;
};
struct C_11475f0_1 {
    void* m0;
};
struct C_11475f0_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11475f0_1 slot_1c94d70;
extern __attribute__((visibility("default"))) C_11475f0_2 slot_1c94df0;
void C_11475f0::f_11475f0(void* x1) {
    ((void (*)(unsigned long, unsigned long))slot_1c94d70.m0)((unsigned long)x1, (unsigned long)m0);
    ((void (*)(unsigned long))slot_1c94df0.m0)((unsigned long)x1);
}
}

namespace at_1147640 {
struct C_1147640;
struct C_1147640_1;
struct C_1147640_2;
struct C_1147640_3;
struct C_1147640 {
    void* f_1147640(void* x1);
    void* m0;
};
struct C_1147640_1 {
    void sub_1144540(void*);
    char _0[0x80];
};
struct C_1147640_2 {
    void* m0;
};
struct C_1147640_3 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147640_2 slot_1c94d70;
extern __attribute__((visibility("default"))) C_1147640_3 slot_1c94de8;
void* C_1147640::f_1147640(void* x1) {
    C_1147640_1 fr0;
    ((void (*)(unsigned long, unsigned long))slot_1c94d70.m0)((unsigned long)&fr0, (unsigned long)m0);
    fr0.sub_1144540(x1);
    return (void*)((unsigned long (*)(unsigned long))slot_1c94de8.m0)((unsigned long)&fr0);
}
}

namespace at_11476a0 {
struct C_11476a0;
struct C_11476a0_1;
struct C_11476a0_2;
struct C_11476a0 {
    void f_11476a0(void* x1);
    void* m0;
};
struct C_11476a0_1 {
    void* m0;
};
struct C_11476a0_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11476a0_1 slot_1c94d70;
extern __attribute__((visibility("default"))) C_11476a0_2 slot_1c94de8;
void C_11476a0::f_11476a0(void* x1) {
    ((void (*)(unsigned long, unsigned long))slot_1c94d70.m0)((unsigned long)x1, (unsigned long)m0);
    ((void (*)(unsigned long))slot_1c94de8.m0)((unsigned long)x1);
}
}

namespace at_11476f0 {
struct C_11476f0 {
    void f_11476f0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
};
void C_11476f0::f_11476f0() {
    m0 = nullptr;
    md0 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    mc0 = nullptr;
    m28 = nullptr;
    mb0 = nullptr;
    m38 = nullptr;
    ma0 = nullptr;
    m48 = nullptr;
    m90 = nullptr;
    m58 = nullptr;
    m80 = nullptr;
    m68 = nullptr;
    m70 = nullptr;
    m78 = nullptr;
    m60 = nullptr;
    m88 = nullptr;
    m50 = nullptr;
    m98 = nullptr;
    m40 = nullptr;
    ma8 = nullptr;
    m30 = nullptr;
    mb8 = nullptr;
    m20 = nullptr;
    mc8 = nullptr;
    m10 = nullptr;
}
}

namespace at_1147740 {
struct C_1147740_8;
struct C_1147740;
struct C_1147740_1;
struct C_1147740_2;
struct C_1147740_3;
struct C_1147740_4;
struct C_1147740_5;
struct C_1147740_6;
struct C_1147740_7;
struct C_1147740_8 {
};
struct C_1147740 {
    void f_1147740(C_1147740_2* x1, C_1147740_3* x2, C_1147740_4* x3, void* x4, void* x5);
    unsigned char m0;
    unsigned char m1;
    char _2[0x6];
    void* m8;
    C_1147740_8 m10;
};
struct C_1147740_1 {
    void sub_1144540(void*);
    void sub_11485f0(void*, void*, void*);
    char _0[0x80];
};
struct C_1147740_2 {
    void* m0;
};
struct C_1147740_3 {
    char _0[0x10];
    unsigned char m10;
};
struct C_1147740_4 {
    void* m0;
};
struct C_1147740_5 {
    void* m0;
};
struct C_1147740_6 {
    void* m0;
};
struct C_1147740_7 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147740_5 slot_1c94d70;
extern __attribute__((visibility("default"))) C_1147740_6 slot_1c94df8;
extern __attribute__((visibility("default"))) C_1147740_7 slot_1c94f10;
void C_1147740::f_1147740(C_1147740_2* x1, C_1147740_3* x2, C_1147740_4* x3, void* x4, void* x5) {
    C_1147740_1 fr0;
    void* x1_1 = x1->m0;
    void* x8_3 = slot_1c94d70.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long))x8_3)((unsigned long)&fr0, (unsigned long)x1_1, (unsigned long)x2, (unsigned long)x3, (unsigned long)x4, (unsigned long)x5);
    fr0.sub_1144540(x2);
    void* x1_3 = x3->m0;
    void* x8_6 = slot_1c94df8.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_6)((unsigned long)&fr0, (unsigned long)x1_3, (unsigned long)x4);
    if (x2->m10 >> 5 & 1) {
        fr0.sub_11485f0(x3, x4, x5);
    }
    m8 = &m10;
    void* x8_10 = slot_1c94f10.m0;
    ((void (*)(unsigned long, unsigned long))x8_10)((unsigned long)&m10, (unsigned long)&fr0);
    m1 = m1 & 254;
    m0 = 1;
}
}

namespace at_1147810 {
struct C_1147810_8;
struct C_1147810;
struct C_1147810_1;
struct C_1147810_2;
struct C_1147810_3;
struct C_1147810_4;
struct C_1147810_5;
struct C_1147810_6;
struct C_1147810_7;
struct C_1147810_8 {
};
struct C_1147810 {
    void f_1147810(C_1147810_2* x1, C_1147810_3* x2, C_1147810_4* x3, void* x4, void* x5);
    unsigned char m0;
    unsigned char m1;
    char _2[0x6];
    void* m8;
    C_1147810_8 m10;
};
struct C_1147810_1 {
    void sub_11485f0(void*, void*, void*);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};
struct C_1147810_2 {
    void* m0;
};
struct C_1147810_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};
struct C_1147810_4 {
    void* m0;
};
struct C_1147810_5 {
    void* m0;
};
struct C_1147810_6 {
    void* m0;
};
struct C_1147810_7 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147810_5 slot_1c94d70;
extern __attribute__((visibility("default"))) C_1147810_6 slot_1c94df8;
extern __attribute__((visibility("default"))) C_1147810_7 slot_1c94f10;
void C_1147810::f_1147810(C_1147810_2* x1, C_1147810_3* x2, C_1147810_4* x3, void* x4, void* x5) {
    C_1147810_1 fr0;
    void* x8_1 = x2->m0;
    void* x9_1 = x2->m8;
    void* x10_1 = x2->m10;
    void* x11_1 = x2->m18;
    fr0.m10 = x10_1;
    fr0.m18 = x11_1;
    fr0.m0 = x8_1;
    fr0.m8 = x9_1;
    void* x8_2 = x2->m20;
    void* x9_2 = x2->m28;
    void* x10_2 = x2->m30;
    void* x11_2 = x2->m38;
    fr0.m30 = x10_2;
    fr0.m38 = x11_2;
    fr0.m20 = x8_2;
    fr0.m28 = x9_2;
    void* x8_3 = x2->m40;
    void* x9_3 = x2->m48;
    void* x10_3 = x2->m50;
    void* x11_3 = x2->m58;
    fr0.m50 = x10_3;
    fr0.m58 = x11_3;
    fr0.m40 = x8_3;
    fr0.m48 = x9_3;
    void* x8_4 = x2->m60;
    void* x9_4 = x2->m68;
    void* x10_4 = x2->m70;
    void* x11_4 = x2->m78;
    fr0.m70 = x10_4;
    fr0.m78 = x11_4;
    fr0.m60 = x8_4;
    fr0.m68 = x9_4;
    void* x1_1 = x1->m0;
    void* x8_7 = slot_1c94d70.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long))x8_7)((unsigned long)&fr0, (unsigned long)x1_1, (unsigned long)x2, (unsigned long)x3, (unsigned long)x4, (unsigned long)x5);
    void* x1_2 = x3->m0;
    void* x8_10 = slot_1c94df8.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_10)((unsigned long)&fr0, (unsigned long)x1_2, (unsigned long)x4);
    fr0.sub_11485f0(x3, x4, x5);
    m8 = &m10;
    void* x8_13 = slot_1c94f10.m0;
    ((void (*)(unsigned long, unsigned long))x8_13)((unsigned long)&m10, (unsigned long)&fr0);
    m1 = m1 & 254;
    m0 = 1;
}
}

namespace at_1147900 {
struct C_1147900;
struct C_1147900_1;
struct C_1147900 {
    void f_1147900();
    unsigned char m0;
    char _1[0x7];
    void* m8;
};
struct C_1147900_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1147900_1 slot_1c94f20;
void C_1147900::f_1147900() {
    void* x0_1 = m8;
    ((void (*)(unsigned long))slot_1c94f20.m0)((unsigned long)x0_1);
    m8 = nullptr;
    m0 = 0;
}
}

namespace at_1147ab0 {
struct C_1147ab0 {
    void f_1147ab0();
    unsigned char m0;
    char _1[0x7];
    void* m8;
    void* m10;
};
void C_1147ab0::f_1147ab0() {
    m0 = 0;
    m8 = nullptr;
    m10 = nullptr;
}
}

namespace at_1147ce0 {
struct C_1147ce0 {
    void f_1147ce0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
};
void C_1147ce0::f_1147ce0() {
    m90 = nullptr;
    m98 = nullptr;
    m80 = nullptr;
    m88 = nullptr;
    m70 = nullptr;
    m78 = nullptr;
    m60 = nullptr;
    m68 = nullptr;
    m50 = nullptr;
    m58 = nullptr;
    m40 = nullptr;
    m48 = nullptr;
    m30 = nullptr;
    m38 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_1148360 {
struct C_1148360;
struct C_1148360_1;
struct C_1148360_2;
struct C_1148360 {
    void f_1148360(unsigned p1);
    char _0[0x80];
    unsigned char m80;
    char _81[0x7];
    unsigned m88;
    char _8c[0xc];
    unsigned m98;
};
struct C_1148360_1 {
    C_1148360_2* m0;
};
struct C_1148360_2 {
    void* m0;
};
extern C_1148360_1 data_1c94d98;
void C_1148360::f_1148360(unsigned p1) {
    unsigned t1;
    unsigned long x1;
    unsigned x8_2;
    x1 = p1;
    t1 = m80;
    m98 = (unsigned)x1;
    if (t1 != 1) {
        goto L114837c;
    }
n1:;
    x8_2 = m88;
    if (x8_2 > 1) {
        goto L1148380;
    }
L114837c:;
    x8_2 = (unsigned)x1;
L1148380:;
    ((void (*)(unsigned long, unsigned))data_1c94d98.m0->m0)((unsigned long)this, x8_2);
}
}

namespace at_11483a0 {
struct C_11483a0;
struct C_11483a0_1;
struct C_11483a0_2;
struct C_11483a0_3;
struct C_11483a0 {
    void f_11483a0(unsigned p1);
    char _0[0x80];
    unsigned char m80;
    char _81[0x1];
    unsigned short m82;
    char _84[0x4];
    unsigned m88;
    char _8c[0xc];
    unsigned m98;
    unsigned m9c;
};
struct C_11483a0_1 {
    void* m0;
};
struct C_11483a0_2 {
    void* m0;
};
struct C_11483a0_3 {
    void* m0;
};
unsigned long sub_11400d0(unsigned, unsigned, unsigned);
unsigned sub_1144040(unsigned);
extern __attribute__((visibility("default"))) C_11483a0_1 slot_1c94d88;
extern __attribute__((visibility("default"))) C_11483a0_2 slot_1c94d98;
extern __attribute__((visibility("default"))) C_11483a0_3 slot_1c94da0;
void C_11483a0::f_11483a0(unsigned p1) {
    unsigned long x1;
    unsigned x1_2;
    unsigned x1_3;
    unsigned x1_4;
    x1 = p1;
    m88 = (unsigned)x1;
    x1_2 = sub_1144040((unsigned)sub_11400d0(m80, (unsigned)x1 > 1, m82 > 1));
    ((void (*)(unsigned long, unsigned))slot_1c94d88.m0)((unsigned long)this, x1_2);
    if (m80 != 1) {
        goto L1148404;
    }
n1:;
    x1_3 = m88;
    if (x1_3 > 1) {
        goto L1148408;
    }
L1148404:;
    x1_3 = m98;
L1148408:;
    ((void (*)(unsigned long, unsigned))slot_1c94d98.m0)((unsigned long)this, x1_3);
    if (m80 != 2) {
        goto L1148434;
    }
n3:;
    x1_4 = m88;
    if (x1_4 > 1) {
        goto L1148438;
    }
L1148434:;
    x1_4 = m9c;
L1148438:;
    ((void (*)(unsigned long, unsigned))slot_1c94da0.m0)((unsigned long)this, x1_4);
}
}

namespace at_1148470 {
struct C_1148470_0 {
    unsigned sub_1148710();
};
C_1148470_0* sub_1144980();
void sub_1148700();
void f_1148470() {
    if (sub_1144980()->sub_1148710() >> 0 & 1) {
        ((void (*)())sub_1144980)();
        sub_1148700();
        return;
    }
}
}

namespace at_11484a0 {
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
LOCAL void f_11484a0(void* x0) {
    (unsigned long)__builtin_memset(x0, 0, 12312);
}
}

namespace at_11485a0 {
struct C_11485a0;
struct C_11485a0_1;
struct C_11485a0 {
    void f_11485a0();
    void* m0;
    char _8[0x3000];
    unsigned char m3008;
};
struct C_11485a0_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_11485a0_1 slot_1c949c8;
void C_11485a0::f_11485a0() {
    void* x0_1 = m0;
    ((void (*)(unsigned long))slot_1c949c8.m0)((unsigned long)x0_1);
    m0 = nullptr;
    m3008 = 0;
}
}

namespace at_1148600 {
struct C_1148600_0;
struct C_1148600_1;
struct C_1148600_0 {
    C_1148600_1* m0;
};
struct C_1148600_1 {
    void* m0;
};
extern C_1148600_0 data_1c94ed0;
void f_1148600(void* x0, void* x1) {
    ((void (*)(unsigned long, unsigned long))data_1c94ed0.m0->m0)((unsigned long)x0, (unsigned long)x1);
}
}

namespace at_1148610 {
unsigned long f_1148610(unsigned long x0) {
    unsigned long x8_3 = (unsigned long)((__int128)(long)(x0 * 625) * (__int128)0x2aaaaaaaaaaaaaabul >> 64);
    return (unsigned long)((unsigned long)((char*)((long)x8_3 >> 6) + (x8_3 >> 63)));
}
}

namespace at_1148730 {
extern __attribute__((visibility("default"))) char lib_glslcCompilePreSpecialized __asm__("glslcCompilePreSpecialized");
void* f_1148730() {
    return &lib_glslcCompilePreSpecialized;
}
}

namespace at_1148740 {
extern __attribute__((visibility("default"))) char lib_glslcCompileSpecialized __asm__("glslcCompileSpecialized");
void* f_1148740() {
    return &lib_glslcCompileSpecialized;
}
}

namespace at_1148750 {
extern __attribute__((visibility("default"))) char lib_glslcInitialize __asm__("glslcInitialize");
void* f_1148750() {
    return &lib_glslcInitialize;
}
}

namespace at_1148760 {
extern __attribute__((visibility("default"))) char lib_glslcFinalize __asm__("glslcFinalize");
void* f_1148760() {
    return &lib_glslcFinalize;
}
}

namespace at_1148770 {
extern __attribute__((visibility("default"))) char lib_glslcCompile __asm__("glslcCompile");
void* f_1148770() {
    return &lib_glslcCompile;
}
}

namespace at_1148780 {
extern __attribute__((visibility("default"))) char lib_glslcGetVersion __asm__("glslcGetVersion");
void* f_1148780() {
    return &lib_glslcGetVersion;
}
}

namespace at_1148790 {
extern __attribute__((visibility("default"))) char lib_glslcSetAllocator __asm__("glslcSetAllocator");
void* f_1148790() {
    return &lib_glslcSetAllocator;
}
}

namespace at_11487a0 {
extern __attribute__((visibility("default"))) char lib_glslcGetDefaultOptions __asm__("glslcGetDefaultOptions");
void* f_11487a0() {
    return &lib_glslcGetDefaultOptions;
}
}

namespace at_11487b0 {
struct C_11487b0_1;
struct C_11487b0;
struct C_11487b0_1 {
};
struct C_11487b0 {
    void f_11487b0();
    void* m0;
    char _8[0x10];
    C_11487b0_1 m18;
    char _19[0x1f];
    unsigned char m38;
    char _39[0x7];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned char m60;
};
void C_11487b0::f_11487b0() {
    m0 = nullptr;
    nn::os::InitializeMutex((nn::os::MutexType*)&m18, 0, 0);
    m38 = 0;
    m60 = 0;
    m50 = nullptr;
    m58 = nullptr;
    m40 = nullptr;
    m48 = nullptr;
}
}

namespace at_1148850 {
struct C_1148850 {
    void f_1148850();
    char _0[0x40];
    void* m40;
    char _48[0x18];
    unsigned char m60;
};
void C_1148850::f_1148850() {
    ((nn::mem::NumberLineAllocator*)this)->nn::mem::NumberLineAllocator::Finalize();
    m40 = nullptr;
    m60 = 0;
}
}

namespace at_1148900 {
struct C_1148900 {
    void f_1148900(unsigned long x1);
    char _0[0x48];
    unsigned long m48;
};
void C_1148900::f_1148900(unsigned long x1) {
    if (x1 != 0xfffffffffffffffful) {
        ((nn::mem::NumberLineAllocator*)this)->nn::mem::NumberLineAllocator::Free(x1 - m48 >> 8);
        return;
    }
}
}

namespace at_1148920 {
struct C_1148920_1;
struct C_1148920;
struct C_1148920_1 {
};
struct C_1148920 {
    void f_1148920();
    void* m0;
    char _8[0x10];
    C_1148920_1 m18;
    char _19[0x1f];
    unsigned char m38;
    char _39[0x7];
    void* m40;
    void* m48;
    unsigned char m50;
};
void C_1148920::f_1148920() {
    m0 = nullptr;
    nn::os::InitializeMutex((nn::os::MutexType*)&m18, 0, 0);
    m38 = 0;
    m40 = nullptr;
    m50 = 0;
    m48 = nullptr;
}
}

namespace at_11489b0 {
struct C_11489b0 {
    void f_11489b0();
    char _0[0x40];
    void* m40;
    char _48[0x8];
    unsigned char m50;
};
void C_11489b0::f_11489b0() {
    ((nn::mem::NumberLineAllocator*)this)->nn::mem::NumberLineAllocator::Finalize();
    m40 = nullptr;
    m50 = 0;
}
}

namespace at_1148a30 {
struct C_1148a30 {
    void f_1148a30(unsigned p1);
    char _0[0x48];
    unsigned m48;
};
void C_1148a30::f_1148a30(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 != 0xffffffff) {
        ((nn::mem::NumberLineAllocator*)this)->nn::mem::NumberLineAllocator::Free((unsigned)x1 - m48);
        return;
    }
}
}

namespace at_1148a50 {
struct C_1148a50;
struct C_1148a50_1;
struct C_1148a50 {
    void* f_1148a50(void* x1);
    void* m0;
};
struct C_1148a50_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1148a50_1 slot_1c94ca8;
void* C_1148a50::f_1148a50(void* x1) {
    return (void*)((unsigned long (*)(unsigned long, unsigned long))slot_1c94ca8.m0)((unsigned long)m0, (unsigned long)x1);
}
}

namespace at_1148a70 {
struct C_1148a70;
struct C_1148a70_1;
struct C_1148a70 {
    void* f_1148a70(void* x1);
    char _0[0x8];
    void* m8;
};
struct C_1148a70_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1148a70_1 slot_1c94d48;
void* C_1148a70::f_1148a70(void* x1) {
    return (void*)((unsigned long (*)(unsigned long, unsigned long))slot_1c94d48.m0)((unsigned long)m8, (unsigned long)x1);
}
}

namespace at_1148a90 {
struct C_1148a90;
struct C_1148a90_1;
struct C_1148a90 {
    void* f_1148a90(void* x1);
    char _0[0x8];
    void* m8;
};
struct C_1148a90_1 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1148a90_1 slot_1c950b8;
void* C_1148a90::f_1148a90(void* x1) {
    return (void*)((unsigned long (*)(unsigned long, unsigned long))slot_1c950b8.m0)((unsigned long)m8, (unsigned long)x1);
}
}

namespace at_1148b20 {
struct C_1148b20 {
    unsigned long f_1148b20();
    char _0[0x18];
    unsigned m18;
};
unsigned long C_1148b20::f_1148b20() {
    unsigned x8_1 = m18;
    unsigned long x9_2 = ((x8_1 & 1) == 0 ? 0 : 12);
    unsigned long x9_3 = ((x8_1 & 2) == 0 ? x9_2 : x9_2 + 12);
    return ((x8_1 & 4) == 0 ? x9_3 : x9_3 + 8);
}
}

namespace at_1148bc0 {
struct C_1148bc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*, void*, void*, void*);
    void f_1148bc0(void* x1, void* x2, void* x3, void* x4);
};
void C_1148bc0::f_1148bc0(void* x1, void* x2, void* x3, void* x4) {
    v2(x1, x2, x3, x4);
}
}

namespace at_1148c20 {
struct C_1148c20 {
    void f_1148c20(unsigned p1);
    char _0[0x1c];
    unsigned m1c;
    char _20[0x8];
    unsigned m28;
};
void C_1148c20::f_1148c20(unsigned p1) {
    unsigned long x1 = p1;
    m1c = ((int)x1 >= 65536 ? 2 : 1);
    m28 = (unsigned)x1;
}
}

namespace at_114c910 {
struct C_114c910;
struct C_114c910_1;
struct C_114c910 {
    unsigned long f_114c910();
    char _0[0x18];
    C_114c910_1* m18;
};
struct C_114c910_1 {
    char _0[0x8];
    unsigned short m8;
};
unsigned long C_114c910::f_114c910() {
    return (unsigned long)m18->m8;
}
}

namespace at_114c930 {
struct C_114c930 {
    void f_114c930(unsigned p1);
    char _0[0x24];
    unsigned char m24;
};
void C_114c930::f_114c930(unsigned p1) {
    m24 = p1 & 1;
}
}

namespace at_114c940 {
struct C_114c940;
struct C_114c940_1;
struct C_114c940 {
    unsigned long f_114c940();
    char _0[0x18];
    C_114c940_1* m18;
};
struct C_114c940_1 {
    char _0[0xa];
    unsigned char ma;
};
unsigned long C_114c940::f_114c940() {
    return (unsigned long)(m18->ma != 0);
}
}

namespace at_114c960 {
struct C_114c960;
struct C_114c960_1;
struct C_114c960 {
    unsigned long f_114c960();
    char _0[0x18];
    C_114c960_1* m18;
};
struct C_114c960_1 {
    char _0[0x8];
    unsigned short m8;
};
unsigned long C_114c960::f_114c960() {
    return (unsigned long)(m18->m8 == 0);
}
}

namespace at_114ca50 {
struct C_114ca50;
struct C_114ca50_1;
struct C_114ca50_2;
struct C_114ca50 {
    void f_114ca50(void* x1, void* x2, C_114ca50_1* x3);
    C_114ca50_2* m0;
};
struct C_114ca50_1 {
    char _0[0xe];
    unsigned short me;
};
struct C_114ca50_2 {
    char _0[0x48];
    void* m48;
};
void C_114ca50::f_114ca50(void* x1, void* x2, C_114ca50_1* x3) {
    void* x5_1 = m0->m48;
    ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned))x5_1)((unsigned long)this, (unsigned long)x1, (unsigned long)x2, (unsigned long)x3, x3->me);
}
}

namespace at_114d6a0 {
struct C_114d6a0;
struct C_114d6a0_1;
struct C_114d6a0_3;
struct C_114d6a0_2;
struct C_114d6a0 {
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
    virtual void v14(void*);
    void f_114d6a0(C_114d6a0_2* x1);
};
struct C_114d6a0_1 {
    char _0[0x8];
    C_114d6a0_1* m8;
    void* m10;
};
struct C_114d6a0_3 {
};
struct C_114d6a0_2 {
    char _0[0x18];
    C_114d6a0_3 m18;
    char _19[0x7];
    C_114d6a0_1* m20;
};
void C_114d6a0::f_114d6a0(C_114d6a0_2* x1) {
    C_114d6a0_1* x21_1pa;
    C_114d6a0_1* x21_1p = x1->m20;
    C_114d6a0_1* x21_1 = x21_1p;
    if ((void*)&x1->m18 != (void*)x21_1p) {
        do {
            v14(x21_1->m10);
            x21_1pa = x21_1->m8;
            x21_1 = x21_1pa;
        } while ((void*)&x1->m18 != (void*)x21_1pa);
    }
}
}

namespace at_114d830 {
struct C_114d830;
struct C_114d830_1;
struct C_114d830_2;
struct C_114d830_3;
struct C_114d830 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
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
    virtual void v19(void*, void*);
    void f_114d830(C_114d830_2* x1);
    char _8[0x1c];
    unsigned char m24;
    char _25[0xb];
    C_114d830_3* m30;
    unsigned short m38;
};
struct C_114d830_1 {
    void* m0;
    C_114d830_2* m8;
};
struct C_114d830_2 {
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
    virtual unsigned v10();
    virtual void* v11(unsigned);
};
struct C_114d830_3 {
    char _0[0x8];
    C_114d830_1 m8;
};
void C_114d830::f_114d830(C_114d830_2* x1) {
    if (m24 != 0) {
        unsigned long x8_2 = m38;
        if (x8_2 != 0) {
            unsigned long x9_1 = 0;
            C_114d830_1* x10_2 = &m30->m8;
            do {
                if (x10_2[-1].m8 != x1) {
                    x9_1 = x9_1 + 1;
                    x10_2 = x10_2 + 1;
                    if (x9_1 < x8_2) {
                        continue;
                    }
                } else {
                    break;
                }
                return;
            } while (1);
            void* x2_1 = x10_2->m0;
            v19(x1, x2_1);
            unsigned t5 = x1->v10();
            unsigned x21_1 = 0;
            while ((t5 & 255) != x21_1) {
                void* x0_5 = x1->v11(x21_1);
                if (x0_5) {
                    v7(x0_5);
                }
                x21_1 = x21_1 + 1;
            }
        }
    }
}
}

namespace at_114d900 {
struct C_114d900;
struct C_114d900_1;
struct C_114d900_2;
struct C_114d900 {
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
    virtual bool v20(void*, void*);
    void f_114d900(void* x1);
    char _8[0x1c];
    unsigned char m24;
    char _25[0xb];
    C_114d900_2* m30;
    unsigned short m38;
};
struct C_114d900_1 {
    void* m0;
    void* m8;
};
struct C_114d900_2 {
    char _0[0x8];
    C_114d900_1 m8;
};
void C_114d900::f_114d900(void* x1) {
    if (m24 != 0) {
        unsigned long x8_2 = m38;
        if (x8_2 != 0) {
            unsigned long x9_1 = 0;
            C_114d900_1* x10_2 = &m30->m8;
            do {
                if (x10_2[-1].m8 != x1) {
                    x9_1 = x9_1 + 1;
                    x10_2 = x10_2 + 1;
                    if (x9_1 >= x8_2) {
                        break;
                    }
                    continue;
                }
                v20(x1, x10_2->m0);
                return;
            } while (1);
            return;
        }
        return;
    }
}
}

namespace at_114efd0 {
struct C_114efd0;
struct C_114efd0_1;
struct C_114efd0 {
    unsigned f_114efd0();
    char _0[0x10];
    C_114efd0_1* m10;
};
struct C_114efd0_1 {
    char _0[0xa];
    unsigned short ma;
};
unsigned C_114efd0::f_114efd0() {
    C_114efd0_1* x8_1 = m10;
    if (x8_1) {
        return x8_1->ma;
    }
    return 0;
}
}

namespace at_114eff0 {
struct C_114eff0;
struct C_114eff0_1;
struct C_114eff0 {
    unsigned long f_114eff0();
    char _0[0x10];
    C_114eff0_1* m10;
};
struct C_114eff0_1 {
    char _0[0x10];
    unsigned m10;
};
unsigned long C_114eff0::f_114eff0() {
    C_114eff0_1* x8_1 = m10;
    if (x8_1) {
        return (unsigned long)((unsigned long)((char*)x8_1 + (unsigned long)x8_1->m10));
    }
    return 0;
}
}

namespace at_114f010 {
struct C_114f010;
struct C_114f010_1;
struct C_114f010 {
    unsigned f_114f010();
    char _0[0x10];
    C_114f010_1* m10;
};
struct C_114f010_1 {
    char _0[0x1c];
    unsigned char m1c;
};
unsigned C_114f010::f_114f010() {
    C_114f010_1* x8_1 = m10;
    if (x8_1) {
        return x8_1->m1c & 1;
    }
    return 0;
}
}

namespace at_114f030 {
struct C_114f030;
struct C_114f030_1;
struct C_114f030 {
    unsigned f_114f030();
    char _0[0x18];
    C_114f030_1* m18;
};
struct C_114f030_1 {
    char _0[0xc];
    unsigned short mc;
};
unsigned C_114f030::f_114f030() {
    C_114f030_1* x8_1 = m18;
    if (x8_1) {
        return x8_1->mc;
    }
    return 0;
}
}

namespace at_114f050 {
struct C_114f050;
struct C_114f050_1;
struct C_114f050 {
    unsigned long f_114f050();
    char _0[0x18];
    C_114f050_1* m18;
};
struct C_114f050_1 {
    char _0[0x8];
    unsigned m8;
};
unsigned long C_114f050::f_114f050() {
    C_114f050_1* x8_1 = m18;
    if (x8_1) {
        return (unsigned long)((unsigned long)((char*)x8_1 + (unsigned long)x8_1->m8));
    }
    return 0;
}
}

namespace at_114fb70 {
struct C_114fb70_5;
struct C_114fb70_4;
struct C_114fb70_3;
struct C_114fb70_2;
struct C_114fb70;
struct C_114fb70_1;
struct C_114fb70_7;
struct C_114fb70_6;
struct C_114fb70_5 {
    void sub_116f6a0();
};
struct C_114fb70_4 {
    void sub_1173430();
};
struct C_114fb70_3 {
    void sub_11522a0();
};
struct C_114fb70_2 {
    void sub_1151200();
};
struct C_114fb70 {
    void f_114fb70();
    void* m0;
    C_114fb70_2 m8;
    char _9[0x77];
    C_114fb70_3 m80;
    char _81[0xf];
    C_114fb70_4 m90;
    char _91[0xf];
    C_114fb70_5 ma0;
};
struct C_114fb70_1 {
    C_114fb70_6* m0;
};
struct C_114fb70_7 {
};
struct C_114fb70_6 {
    char _0[0x10];
    C_114fb70_7 m10;
};
extern C_114fb70_1 data_1c957e0;
void C_114fb70::f_114fb70() {
    m0 = &data_1c957e0.m0->m10;
    ma0.sub_116f6a0();
    m90.sub_1173430();
    m80.sub_11522a0();
    m8.sub_1151200();
}
}

namespace at_114fbc0 {
struct C_114fbc0_5;
struct C_114fbc0_4;
struct C_114fbc0_3;
struct C_114fbc0_2;
struct C_114fbc0;
struct C_114fbc0_1;
struct C_114fbc0_7;
struct C_114fbc0_6;
struct C_114fbc0_5 {
    void sub_116f6a0();
};
struct C_114fbc0_4 {
    void sub_1173430();
};
struct C_114fbc0_3 {
    void sub_11522a0();
};
struct C_114fbc0_2 {
    void sub_1151200();
};
struct C_114fbc0 {
    void f_114fbc0();
    void* m0;
    C_114fbc0_2 m8;
    char _9[0x77];
    C_114fbc0_3 m80;
    char _81[0xf];
    C_114fbc0_4 m90;
    char _91[0xf];
    C_114fbc0_5 ma0;
};
struct C_114fbc0_1 {
    C_114fbc0_6* m0;
};
struct C_114fbc0_7 {
};
struct C_114fbc0_6 {
    char _0[0x10];
    C_114fbc0_7 m10;
};
extern C_114fbc0_1 data_1c957e0;
void C_114fbc0::f_114fbc0() {
    m0 = &data_1c957e0.m0->m10;
    ma0.sub_116f6a0();
    m90.sub_1173430();
    m80.sub_11522a0();
    m8.sub_1151200();
    ::operator delete(this);
}
}

}
// family 0x11402e0 _ZN3per10at_11402e09C_11402e09f_11402e0Ev
// family 0x11404b0 _ZN3per10at_11404b09C_11404b09f_11404b0EPvPNS0_11C_11404b0_1E
// family 0x11404d0 _ZN3per10at_11404d09C_11404d09f_11404d0EPvPNS0_11C_11404d0_1E
// family 0x11404f0 _ZN3per10at_11404f09C_11404f09f_11404f0EPNS0_11C_11404f0_1Ej
// family 0x1140540 _ZN3per10at_11405409C_11405409f_1140540EPNS0_11C_1140540_1E
// family 0x1140590 _ZN3per10at_11405909f_1140590EPv
// family 0x11405c0 _ZN3per10at_11405c09C_11405c09f_11405c0EPNS0_11C_11405c0_2EPNS0_11C_11405c0_3E
// family 0x1140650 _ZN3per10at_11406509C_11406509f_1140650Ev
// family 0x1140690 _ZN3per10at_11406909C_11406909f_1140690Ev
// family 0x1144050 _ZN3per10at_11440509f_1144050Ej
// family 0x1144080 _ZN3per10at_11440809f_1144080Ej
// family 0x1144090 _ZN3per10at_11440909f_1144090Ej
// family 0x11440a0 _ZN3per10at_11440a09f_11440a0Ej
// family 0x11440b0 _ZN3per10at_11440b09f_11440b0Ej
// family 0x11440c0 _ZN3per10at_11440c09f_11440c0Ej
// family 0x11440d0 _ZN3per10at_11440d09f_11440d0Ej
// family 0x11440e0 _ZN3per10at_11440e09f_11440e0Ej
// family 0x1144160 _ZN3per10at_11441609C_11441609f_1144160EPNS0_11C_1144160_1E
// family 0x1144460 _ZN3per10at_11444609f_1144460Ej
// family 0x1144480 _ZN3per10at_11444809f_1144480EPvPNS0_11C_1144480_0E
// family 0x11444e0 _ZN3per10at_11444e09f_11444e0EPvPNS0_11C_11444e0_0E
// family 0x1144980 _ZN3per10at_11449809f_1144980Ev
// family 0x11449f0 _ZN3per10at_11449f09f_11449f0EPv
// family 0x1144a20 _ZN3per10at_1144a209C_1144a209f_1144a20EPNS0_11C_1144a20_2EPv
// family 0x1144ab0 _ZN3per10at_1144ab09C_1144ab09f_1144ab0EPv
// family 0x1144ba0 _ZN3per10at_1144ba09C_1144ba09f_1144ba0Ev
// family 0x1144f80 _ZN3per10at_1144f809f_1144f80Emj
// family 0x1144fa0 _ZN3per10at_1144fa09C_1144fa09f_1144fa0Ev
// family 0x1144fe0 _ZN3per10at_1144fe09C_1144fe09f_1144fe0EPNS0_11C_1144fe0_2EPv
// family 0x1145090 _ZN3per10at_11450909C_11450909f_1145090Ev
// family 0x1146240 _ZN3per10at_11462409C_11462409f_1146240Ev
// family 0x1146440 _ZN3per10at_11464409C_11464409f_1146440Ev
// family 0x1146450 _ZN3per10at_11464509C_11464509f_1146450Ev
// family 0x1146470 _ZN3per10at_11464709C_11464709f_1146470EPvj
// family 0x11466b0 _ZN3per10at_11466b09C_11466b09f_11466b0Ev
// family 0x11466d0 _ZN3per10at_11466d09C_11466d09f_11466d0EjPNS0_11C_11466d0_1E
// family 0x1146900 _ZN3per10at_11469009C_11469009f_1146900Ev
// family 0x1146920 _ZN3per10at_11469209C_11469209f_1146920EPvj
// family 0x1146eb0 _ZN3per10at_1146eb09C_1146eb09f_1146eb0EPNS0_11C_1146eb0_3E
// family 0x1146f50 _ZN3per10at_1146f509f_1146f50EPv
// family 0x11471a0 _ZN3per10at_11471a09C_11471a09f_11471a0EPv
// family 0x1147380 _ZN3per10at_11473809C_11473809f_1147380EPNS0_11C_1147380_1EPNS0_11C_1147380_2EPNS0_11C_1147380_3E
// family 0x1147400 _ZN3per10at_11474009C_11474009f_1147400Ev
// family 0x1147420 _ZN3per10at_11474209C_11474209f_1147420EPNS0_11C_1147420_1E
// family 0x1147460 _ZN3per10at_11474609C_11474609f_1147460Ev
// family 0x1147550 _ZN3per10at_11475509C_11475509f_1147550Ev
// family 0x1147590 _ZN3per10at_11475909C_11475909f_1147590EPv
// family 0x11475f0 _ZN3per10at_11475f09C_11475f09f_11475f0EPv
// family 0x1147640 _ZN3per10at_11476409C_11476409f_1147640EPv
// family 0x11476a0 _ZN3per10at_11476a09C_11476a09f_11476a0EPv
// family 0x11476f0 _ZN3per10at_11476f09C_11476f09f_11476f0Ev
// family 0x1147740 _ZN3per10at_11477409C_11477409f_1147740EPNS0_11C_1147740_2EPNS0_11C_1147740_3EPNS0_11C_1147740_4EPvS8_
// family 0x1147810 _ZN3per10at_11478109C_11478109f_1147810EPNS0_11C_1147810_2EPNS0_11C_1147810_3EPNS0_11C_1147810_4EPvS8_
// family 0x1147900 _ZN3per10at_11479009C_11479009f_1147900Ev
// family 0x1147ab0 _ZN3per10at_1147ab09C_1147ab09f_1147ab0Ev
// family 0x1147ce0 _ZN3per10at_1147ce09C_1147ce09f_1147ce0Ev
// family 0x1148360 _ZN3per10at_11483609C_11483609f_1148360Ej
// family 0x11483a0 _ZN3per10at_11483a09C_11483a09f_11483a0Ej
// family 0x1148470 _ZN3per10at_11484709f_1148470Ev
// family 0x11484a0 _ZN3per10at_11484a09f_11484a0EPv
// family 0x11485a0 _ZN3per10at_11485a09C_11485a09f_11485a0Ev
// family 0x1148600 _ZN3per10at_11486009f_1148600EPvS1_
// family 0x1148610 _ZN3per10at_11486109f_1148610Em
// family 0x1148730 _ZN3per10at_11487309f_1148730Ev
// family 0x1148740 _ZN3per10at_11487409f_1148740Ev
// family 0x1148750 _ZN3per10at_11487509f_1148750Ev
// family 0x1148760 _ZN3per10at_11487609f_1148760Ev
// family 0x1148770 _ZN3per10at_11487709f_1148770Ev
// family 0x1148780 _ZN3per10at_11487809f_1148780Ev
// family 0x1148790 _ZN3per10at_11487909f_1148790Ev
// family 0x11487a0 _ZN3per10at_11487a09f_11487a0Ev
// family 0x11487b0 _ZN3per10at_11487b09C_11487b09f_11487b0Ev
// family 0x1148850 _ZN3per10at_11488509C_11488509f_1148850Ev
// family 0x1148900 _ZN3per10at_11489009C_11489009f_1148900Em
// family 0x1148920 _ZN3per10at_11489209C_11489209f_1148920Ev
// family 0x11489b0 _ZN3per10at_11489b09C_11489b09f_11489b0Ev
// family 0x1148a30 _ZN3per10at_1148a309C_1148a309f_1148a30Ej
// family 0x1148a50 _ZN3per10at_1148a509C_1148a509f_1148a50EPv
// family 0x1148a70 _ZN3per10at_1148a709C_1148a709f_1148a70EPv
// family 0x1148a90 _ZN3per10at_1148a909C_1148a909f_1148a90EPv
// family 0x1148b20 _ZN3per10at_1148b209C_1148b209f_1148b20Ev
// family 0x1148bc0 _ZN3per10at_1148bc09C_1148bc09f_1148bc0EPvS2_S2_S2_
// family 0x1148c20 _ZN3per10at_1148c209C_1148c209f_1148c20Ej
// family 0x114c910 _ZN3per10at_114c9109C_114c9109f_114c910Ev
// family 0x114c930 _ZN3per10at_114c9309C_114c9309f_114c930Ej
// family 0x114c940 _ZN3per10at_114c9409C_114c9409f_114c940Ev
// family 0x114c960 _ZN3per10at_114c9609C_114c9609f_114c960Ev
// family 0x114ca50 _ZN3per10at_114ca509C_114ca509f_114ca50EPvS2_PNS0_11C_114ca50_1E
// family 0x114d6a0 _ZN3per10at_114d6a09C_114d6a09f_114d6a0EPNS0_11C_114d6a0_2E
// family 0x114d830 _ZN3per10at_114d8309C_114d8309f_114d830EPNS0_11C_114d830_2E
// family 0x114d900 _ZN3per10at_114d9009C_114d9009f_114d900EPv
// family 0x114efd0 _ZN3per10at_114efd09C_114efd09f_114efd0Ev
// family 0x114eff0 _ZN3per10at_114eff09C_114eff09f_114eff0Ev
// family 0x114f010 _ZN3per10at_114f0109C_114f0109f_114f010Ev
// family 0x114f030 _ZN3per10at_114f0309C_114f0309f_114f030Ev
// family 0x114f050 _ZN3per10at_114f0509C_114f0509f_114f050Ev
// family 0x114fb70 _ZN3per10at_114fb709C_114fb709f_114fb70Ev
// family 0x114fbc0 _ZN3per10at_114fbc09C_114fbc09f_114fbc0Ev
