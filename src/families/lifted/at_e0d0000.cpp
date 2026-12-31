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
#include "lib/vec.h"
#include "actor/length.h"
#include "actor/place_of.h"

namespace per {
namespace at_d8e580 {
struct C_d8e580;
struct C_d8e580_1;
struct C_d8e580_2;
struct C_d8e580_3;
struct C_d8e580_4;
struct C_d8e580 {
    unsigned sub_0d8e250();
    unsigned f_d8e580();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x3b2];
    unsigned char m1b39;
};
struct C_d8e580_1 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_d8e580_2 {
    V4 m0;
};
struct C_d8e580_3 {
    C_d8e580_4* m0;
};
struct C_d8e580_4 {
    char _0[0xac];
    unsigned char mac;
};
C_d8e580_2* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_d8e580_3 data_1cc1368;
__attribute__((used)) unsigned C_d8e580::f_d8e580() {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_2;
    C_d8e580_1 fr20;
    if (sub_0d8e250() >> 0 & 1) {
        goto Ld8e5cc;
    }
n1:;
    if (m1b39 != 0) {
        goto Ld8e608;
    }
n2:;
    if (m1784 != 0 && (m1700 & 960) == 448 && m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto n6;
    }
Ld8e5cc:;
    x0_2 = 63;
Ld8e5d0:;
    return x0_2;
n6:;
    x0_2 = 152;
    goto Ld8e5d0;
Ld8e608:;
    q2_1 = vOne(vGet(((C_d8e580_2*)&placeOf(m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_d8e580_2*)&placeOf(m80))->m0, 1) + 0.725)));
    q1_2 = ((C_d8e580_2*)&placeOf(m80))->m0;
    fr20.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    if (!(fr20.sub_013c850(nullptr) >> 0 & 1)) {
        goto Ld8e5cc;
    }
n7:;
    x0_2 = (m1b39 != 0 ? 153 : 152);
    goto Ld8e5d0;
}
}

namespace at_da19c0 {
struct C_da19c0;
struct C_da19c0_1;
struct C_da19c0_2;
struct C_da19c0_3;
struct C_da19c0_4;
struct C_da19c0_5;
struct C_da19c0_6;
struct C_da19c0 {
    unsigned f_da19c0(C_da19c0_4* x1);
    char _0[0x8];
    C_da19c0_1* m8;
};
struct C_da19c0_1 {
    char _0[0x18c];
    unsigned char m18c;
    char _18d[0x6];
    unsigned char m193;
};
struct C_da19c0_2 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_da19c0_3 {
    V4 m0;
};
struct C_da19c0_4 {
    unsigned sub_0d8e250();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    unsigned char m1787;
    char _1788[0x3b1];
    unsigned char m1b39;
};
struct C_da19c0_5 {
    C_da19c0_6* m0;
};
struct C_da19c0_6 {
    char _0[0xac];
    unsigned char mac;
};
C_da19c0_3* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_da19c0_5 data_1cc1368;
__attribute__((used)) unsigned C_da19c0::f_da19c0(C_da19c0_4* x1) {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_1;
    C_da19c0_1* x20_1;
    C_da19c0_2 fr20;
    x20_1 = m8;
    if (x20_1->m18c != 0) {
        goto Lda1a00;
    }
Lda19e4:;
    x0_1 = 0;
Lda19e8:;
    return x0_1;
Lda1a00:;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Lda1a38;
    }
n2:;
    if (x1->m1b39 != 0) {
        goto Lda1a90;
    }
n3:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto Lda1a44;
    }
Lda1a38:;
    if (x1->m1784 == 0 && x1->m1787 == 0) {
        goto Lda1a50;
    }
Lda1a44:;
    if (!(x1->sub_0d8e250() >> 0 & 1)) {
        goto Lda19e4;
    }
Lda1a50:;
    x0_1 = x20_1->m193 == 0;
    goto Lda19e8;
Lda1a90:;
    q2_1 = vOne(vGet(((C_da19c0_3*)&placeOf(x1->m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_da19c0_3*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_2 = ((C_da19c0_3*)&placeOf(x1->m80))->m0;
    fr20.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    x20_1 = x20_1;
    if (fr20.sub_013c850(nullptr) >> 0 & 1) {
        goto Lda1a44;
    }
    goto Lda1a38;
}
}

namespace at_da1cc0 {
struct C_da1cc0_0;
struct C_da1cc0_1;
struct C_da1cc0_2;
struct C_da1cc0_3;
struct C_da1cc0_4;
struct C_da1cc0_0 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_da1cc0_1 {
    V4 m0;
};
struct C_da1cc0_2 {
    unsigned sub_0d8e250();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x3b2];
    unsigned char m1b39;
    char _1b3a[0x52];
    unsigned char m1b8c;
};
struct C_da1cc0_3 {
    C_da1cc0_4* m0;
};
struct C_da1cc0_4 {
    char _0[0xac];
    unsigned char mac;
};
C_da1cc0_1* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_da1cc0_3 data_1cc1368;
__attribute__((used)) unsigned f_da1cc0(unsigned p0, C_da1cc0_2* x1) {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_3;
    C_da1cc0_0 fr10;
    if ((unsigned long)x1->m1b8c >> 0 & 1) {
        goto Lda1d30;
    }
n1:;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Lda1d18;
    }
n2:;
    if (x1->m1b39 != 0) {
        goto Lda1d5c;
    }
n3:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto Lda1d54;
    }
Lda1d18:;
    x0_3 = 0;
Lda1d1c:;
    return x0_3;
Lda1d30:;
    x0_3 = 22;
    goto Lda1d1c;
Lda1d54:;
    x0_3 = 30;
    goto Lda1d1c;
Lda1d5c:;
    q2_1 = vOne(vGet(((C_da1cc0_1*)&placeOf(x1->m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_da1cc0_1*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_2 = ((C_da1cc0_1*)&placeOf(x1->m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    if (!(fr10.sub_013c850(nullptr) >> 0 & 1)) {
        goto Lda1d18;
    }
    goto Lda1d54;
}
}

namespace at_da9010 {
struct C_da9010_0;
struct C_da9010_1;
struct C_da9010_2;
struct C_da9010_3;
struct C_da9010_4;
struct C_da9010_0 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_da9010_1 {
    V4 m0;
};
struct C_da9010_2 {
    unsigned sub_0d8e250();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x34d];
    unsigned m1ad4;
    char _1ad8[0x61];
    unsigned char m1b39;
};
struct C_da9010_3 {
    C_da9010_4* m0;
};
struct C_da9010_4 {
    char _0[0xac];
    unsigned char mac;
};
C_da9010_1* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_da9010_3 data_1cc1368;
__attribute__((used)) unsigned f_da9010(unsigned p0, C_da9010_2* x1) {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_3;
    C_da9010_0 fr10;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Lda9060;
    }
n1:;
    if (x1->m1b39 != 0) {
        goto Lda90a4;
    }
n2:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto Lda9098;
    }
Lda9060:;
    x0_3 = 0;
Lda9064:;
    return x0_3;
Lda9098:;
    x0_3 = 1;
    x1->m1ad4 = x0_3;
    goto Lda9064;
Lda90a4:;
    q2_1 = vOne(vGet(((C_da9010_1*)&placeOf(x1->m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_da9010_1*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_2 = ((C_da9010_1*)&placeOf(x1->m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    if (!(fr10.sub_013c850(nullptr) >> 0 & 1)) {
        goto Lda9060;
    }
    goto Lda9098;
}
}

namespace at_dabc50 {
struct C_dabc50_0;
struct C_dabc50_1;
struct C_dabc50_2;
struct C_dabc50_3;
struct C_dabc50_4;
struct C_dabc50_0 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_dabc50_1 {
    V4 m0;
};
struct C_dabc50_2 {
    unsigned sub_0d8e250();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x3b2];
    unsigned char m1b39;
    char _1b3a[0x52];
    unsigned m1b8c;
    char _1b90[0x4];
    unsigned char m1b94;
};
struct C_dabc50_3 {
    C_dabc50_4* m0;
};
struct C_dabc50_4 {
    char _0[0xac];
    unsigned char mac;
};
C_dabc50_1* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_dabc50_3 data_1cc1368;
__attribute__((used)) unsigned f_dabc50(unsigned p0, C_dabc50_2* x1) {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_1;
    unsigned x9_1;
    C_dabc50_0 fr10;
    x0_1 = x1->m1b94;
    x9_1 = x1->m1b8c;
    if (x0_1 != 255 && (x9_1 & 1) == 0) {
        goto Ldabce8;
    }
n1:;
    if (x9_1 >> 0 & 1) {
        goto Ldabce0;
    }
n2:;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Ldabcc4;
    }
n3:;
    if (x1->m1b39 != 0) {
        goto Ldabd18;
    }
n4:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto Ldabd10;
    }
Ldabcc4:;
    x0_1 = 0;
Ldabcc8:;
    return x0_1;
Ldabce0:;
    x0_1 = 22;
    goto Ldabcc8;
Ldabce8:;
    x1->m1b94 = 255;
    goto Ldabcc8;
Ldabd10:;
    x0_1 = 30;
    goto Ldabcc8;
Ldabd18:;
    q2_1 = vOne(vGet(((C_dabc50_1*)&placeOf(x1->m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_dabc50_1*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_2 = ((C_dabc50_1*)&placeOf(x1->m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    if (!(fr10.sub_013c850(nullptr) >> 0 & 1)) {
        goto Ldabcc4;
    }
    goto Ldabd10;
}
}

namespace at_db19d0 {
struct C_db19d0;
struct C_db19d0_1;
struct C_db19d0_2;
struct C_db19d0_3;
struct C_db19d0_4;
struct C_db19d0 {
    unsigned sub_0d8e250();
    unsigned f_db19d0();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x3b2];
    unsigned char m1b39;
};
struct C_db19d0_1 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_db19d0_2 {
    V4 m0;
};
struct C_db19d0_3 {
    C_db19d0_4* m0;
};
struct C_db19d0_4 {
    char _0[0xac];
    unsigned char mac;
};
C_db19d0_2* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_db19d0_3 data_1cc1368;
__attribute__((used)) unsigned C_db19d0::f_db19d0() {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_1;
    unsigned x8_2;
    C_db19d0_1 fr10;
    x8_2 = m1700 >> 6 & 15;
    if (x8_2 == 7) {
        goto Ldb1a84;
    }
n1:;
    if (x8_2 == 8) {
        goto Ldb1a30;
    }
n2:;
    if (m1b39 != 0 && !(sub_0d8e250() >> 0 & 1)) {
        goto n4;
    }
Ldb1a14:;
    x0_1 = 0;
Ldb1a18:;
    return x0_1;
Ldb1a30:;
    x0_1 = 2;
    goto Ldb1a18;
n4:;
    if (m1b39 != 0) {
        goto Ldb1a8c;
    }
n5:;
    if (m1784 == 0 || (m1700 & 960) != 448 || m1786 == 0 || !((unsigned long)data_1cc1368.m0->mac >> 0 & 1)) {
        goto Ldb1a14;
    }
Ldb1a84:;
    x0_1 = 1;
    goto Ldb1a18;
Ldb1a8c:;
    q2_1 = vOne(vGet(((C_db19d0_2*)&placeOf(m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_db19d0_2*)&placeOf(m80))->m0, 1) + 0.725)));
    q1_2 = ((C_db19d0_2*)&placeOf(m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    if (!(fr10.sub_013c850(nullptr) >> 0 & 1)) {
        goto Ldb1a14;
    }
    goto Ldb1a84;
}
}

namespace at_db9ad0 {
struct C_db9ad0_0;
struct C_db9ad0_1;
struct C_db9ad0_2;
struct C_db9ad0_3;
struct C_db9ad0_4;
struct C_db9ad0_0 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_db9ad0_1 {
    V4 m0;
};
struct C_db9ad0_2 {
    unsigned sub_0d8e250();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x34d];
    unsigned m1ad4;
    char _1ad8[0x61];
    unsigned char m1b39;
};
struct C_db9ad0_3 {
    C_db9ad0_4* m0;
};
struct C_db9ad0_4 {
    char _0[0xac];
    unsigned char mac;
};
C_db9ad0_1* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_db9ad0_3 data_1cc1368;
__attribute__((used)) unsigned f_db9ad0(unsigned p0, C_db9ad0_2* x1) {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_3;
    C_db9ad0_0 fr10;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Ldb9b20;
    }
n1:;
    if (x1->m1b39 != 0) {
        goto Ldb9b64;
    }
n2:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto Ldb9b58;
    }
Ldb9b20:;
    x0_3 = 0;
Ldb9b24:;
    return x0_3;
Ldb9b58:;
    x0_3 = 1;
    x1->m1ad4 = x0_3;
    goto Ldb9b24;
Ldb9b64:;
    q2_1 = vOne(vGet(((C_db9ad0_1*)&placeOf(x1->m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_db9ad0_1*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_2 = ((C_db9ad0_1*)&placeOf(x1->m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    if (fr10.sub_013c850(nullptr) >> 0 & 1) {
        goto Ldb9b58;
    }
    goto Ldb9b20;
}
}

namespace at_dc97f0 {
struct C_dc97f0_0;
struct C_dc97f0_1;
struct C_dc97f0_2;
struct C_dc97f0_3;
struct C_dc97f0_4;
struct C_dc97f0_0 {
    unsigned sub_013c850(void*);
    V4 m0;
};
struct C_dc97f0_1 {
    V4 m0;
};
struct C_dc97f0_2 {
    unsigned sub_0d8e250();
    char _0[0x80];
    void* m80;
    char _88[0x1678];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x3b2];
    unsigned char m1b39;
};
struct C_dc97f0_3 {
    C_dc97f0_4* m0;
};
struct C_dc97f0_4 {
    char _0[0xac];
    unsigned char mac;
};
C_dc97f0_1* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_dc97f0_3 data_1cc1368;
__attribute__((used)) unsigned f_dc97f0(unsigned p0, C_dc97f0_2* x1) {
    V4 q0_4;
    V4 q1_2;
    V4 q2_1;
    unsigned x0_3;
    C_dc97f0_0 fr10;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Ldc983c;
    }
n1:;
    if (x1->m1b39 != 0) {
        goto Ldc9878;
    }
n2:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0) {
        goto n5;
    }
Ldc983c:;
    x0_3 = 0;
Ldc9840:;
    return (unsigned long)(x0_3 & 1);
n5:;
    x0_3 = data_1cc1368.m0->mac & 1;
    goto Ldc9840;
Ldc9878:;
    q2_1 = vOne(vGet(((C_dc97f0_1*)&placeOf(x1->m80))->m0, 0));
    q0_4 = vOne((float)vGetD(vOneD((double)vGet(((C_dc97f0_1*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_2 = ((C_dc97f0_1*)&placeOf(x1->m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_4, 0), vGet(q1_2, 2));
    x0_3 = fr10.sub_013c850(nullptr);
    goto Ldc9840;
}
}

namespace at_ddd6e0 {
struct C_ddd6e0_0;
struct C_ddd6e0_2;
struct C_ddd6e0_1;
struct C_ddd6e0_3;
struct C_ddd6e0_4;
struct C_ddd6e0_5;
struct C_ddd6e0_6;
struct C_ddd6e0_7;
struct C_ddd6e0_0 {
    unsigned sub_01274b0(V4) noexcept;
    char _0[0x5a];
    unsigned short m5a;
};
struct C_ddd6e0_2 {
    char _0[0x10];
    V4 m10;
};
struct C_ddd6e0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_ddd6e0_2 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_ddd6e0_3 {
    unsigned sub_013c850(void*) noexcept;
    V4 m0;
};
struct C_ddd6e0_4 {
    V4 m0;
};
struct C_ddd6e0_5 {
    unsigned sub_0d8e250() noexcept;
    char _0[0x80];
    C_ddd6e0_1* m80;
    char _88[0x310];
    C_ddd6e0_0* m398;
    Owner* m3a0;
    char _3a8[0x123c];
    float m15e4;
    char _15e8[0x118];
    unsigned m1700;
    char _1704[0x80];
    unsigned char m1784;
    char _1785[0x1];
    unsigned char m1786;
    char _1787[0x3b2];
    unsigned char m1b39;
};
struct C_ddd6e0_6 {
    C_ddd6e0_7* m0;
};
struct C_ddd6e0_7 {
    char _0[0xac];
    unsigned char mac;
};
C_ddd6e0_4* lib_placeOf(void*) __asm__("placeOf");
extern __attribute__((aligned(8))) C_ddd6e0_6 data_1cc1368;
extern C_ddd6e0_2 data_1cc6e10;
__attribute__((used)) unsigned f_ddd6e0(unsigned p0, C_ddd6e0_5* x1) noexcept {
    V4 q0_6;
    V4 q1_3;
    V4 q2_1;
    Owner* x19_1;
    unsigned x20_1;
    C_ddd6e0_0* x21_1;
    C_ddd6e0_1* x22_2;
    C_ddd6e0_2* x8_15;
    C_ddd6e0_3 fr10;
    x21_1 = x1->m398;
    x19_1 = x1->m3a0;
    if (!x19_1) {
        goto Lddd720;
    }
n1:;
    x19_1->__add_shared();
Lddd720:;
    if (x21_1->m5a != 0) {
        goto Lddd784;
    }
Lddd728:;
    x20_1 = 0;
    if (!x19_1) {
        goto Lddd748;
    }
Lddd730:;
    x19_1->__release_shared();
Lddd748:;
    return x20_1;
Lddd784:;
    if (x1->m1b39 == 0) {
        goto Lddd7e8;
    }
n5:;
    if (x1->sub_0d8e250() >> 0 & 1) {
        goto Lddd7c4;
    }
n6:;
    if (x1->m1b39 != 0) {
        goto Lddd85c;
    }
n7:;
    if (x1->m1784 != 0 && (x1->m1700 & 960) == 448 && x1->m1786 != 0 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        goto Lddd728;
    }
Lddd7c4:;
    if (x21_1->m5a != 3) {
        goto Lddd728;
    }
Lddd7d0:;
    x20_1 = x1->m15e4 > 0.5f;
    if (x19_1) {
        goto Lddd730;
    }
    goto Lddd748;
Lddd7e8:;
    x22_2 = x1->m80;
    if (!x22_2) {
        goto Lddd850;
    }
n12:;
    if (x22_2->me0 != 0) {
        goto Lddd824;
    }
Lddd7f8:;
    x8_15 = &x22_2->mb0;
Lddd7fc:;
    if (!(x21_1->sub_01274b0(x8_15->m10) >> 0 & 1)) {
        goto Lddd728;
    }
n14:;
    if (x21_1->m5a == 3) {
        goto Lddd7d0;
    }
n15:;
    x20_1 = 1;
    if (x19_1) {
        goto Lddd730;
    }
    goto Lddd748;
Lddd824:;
    x22_2->sub_0fb63e0();
    goto Lddd7f8;
Lddd850:;
    x8_15 = &data_1cc6e10;
    goto Lddd7fc;
Lddd85c:;
    q2_1 = vOne(vGet(((C_ddd6e0_4*)&placeOf(x1->m80))->m0, 0));
    q0_6 = vOne((float)vGetD(vOneD((double)vGet(((C_ddd6e0_4*)&placeOf(x1->m80))->m0, 1) + 0.725)));
    q1_3 = ((C_ddd6e0_4*)&placeOf(x1->m80))->m0;
    fr10.m0 = vXYZ(vGet(q2_1, 0), vGet(q0_6, 0), vGet(q1_3, 2));
    if (fr10.sub_013c850(nullptr) >> 0 & 1) {
        goto Lddd728;
    }
    goto Lddd7c4;
}
}

namespace at_de7de0 {
struct C_de7de0;
struct C_de7de0_1;
struct C_de7de0_2;
struct C_de7de0_3;
struct C_de7de0 {
    void f_de7de0(C_de7de0_3* x1) noexcept;
    char _0[0x58];
    unsigned m58;
    char _5c[0x4];
    V4 m60;
    float m70;
    unsigned short m74;
    unsigned char m76;
};
struct C_de7de0_1 {
    void sub_0ded130(unsigned, unsigned, float) noexcept;
    void sub_0ded260() noexcept;
};
struct C_de7de0_2 {
    V4 m0;
};
struct C_de7de0_3 {
    void sub_0d3e390(unsigned, unsigned);
    char _0[0x80];
    void* m80;
    char _88[0x14e0];
    C_de7de0_1* m1568;
    char _1570[0x400];
    V4 m1970;
    unsigned char m1980;
    char _1981[0x20b];
    unsigned m1b8c;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
__attribute__((used)) void C_de7de0::f_de7de0(C_de7de0_3* x1) noexcept {
    unsigned x1_3;
    m74 = 0;
    unsigned x21_1 = x1->m1980;
    m76 = x21_1;
    x1->m1b8c = x1->m1b8c & 0xfffffffd;
    x1->sub_0d3e390(0, 0);
    if (!((unsigned long)*(unsigned char*)((char*)x1 + 7052) >> 1 & 1)) {
        x1->sub_0d3e390(1, 0);
    }
    x1->m1568->sub_0ded260();
    C_de7de0_1* x0_4 = x1->m1568;
    if (x21_1 == 0) {
        x1_3 = 102;
    } else {
        x1_3 = 166;
    }
    x0_4->sub_0ded130(x1_3, 0, 0.0f);
    if (m76 != 0) {
        m70 = 1.0f;
        C_de7de0_2* x8_9 = ((C_de7de0_2*)&placeOf(x1->m80));
        V4 q0_2 = x1->m1970;
        V4 q0_3 = vAdd(q0_2, vUnit(vMix(vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), vSub(q0_2, x8_9->m0)), vOne(0.0f), 0, 4, 2, 3)));
        m60 = q0_3;
        V4 q0_4 = vSub(x1->m1970, q0_3);
        m58 = (unsigned)(long)(atan2f(vGet(q0_4, 0), vGet(q0_4, 2)) * 2147483648.0f / 3.1415927410125732f);
    }
}
}

}
// family 0x0d8e580 _ZN3per9at_d8e5808C_d8e5808f_d8e580Ev
// family 0x0da19c0 _ZN3per9at_da19c08C_da19c08f_da19c0EPNS0_10C_da19c0_4E
// family 0x0da1cc0 _ZN3per9at_da1cc08f_da1cc0EjPNS0_10C_da1cc0_2E
// family 0x0da9010 _ZN3per9at_da90108f_da9010EjPNS0_10C_da9010_2E
// family 0x0dabc50 _ZN3per9at_dabc508f_dabc50EjPNS0_10C_dabc50_2E
// family 0x0db19d0 _ZN3per9at_db19d08C_db19d08f_db19d0Ev
// family 0x0db9ad0 _ZN3per9at_db9ad08f_db9ad0EjPNS0_10C_db9ad0_2E
// family 0x0dc97f0 _ZN3per9at_dc97f08f_dc97f0EjPNS0_10C_dc97f0_2E
// family 0x0ddd6e0 _ZN3per9at_ddd6e08f_ddd6e0EjPNS0_10C_ddd6e0_5E
// family 0x0de7de0 _ZN3per9at_de7de08C_de7de08f_de7de0EPNS0_10C_de7de0_3E
