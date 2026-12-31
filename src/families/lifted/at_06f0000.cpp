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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_6f5a80 {
struct C_6f5a80_5;
struct C_6f5a80_4;
struct C_6f5a80;
struct C_6f5a80_1;
struct C_6f5a80_2;
struct C_6f5a80_3;
struct C_6f5a80_5 {
    void sub_06f6820(unsigned);
};
struct C_6f5a80_4 {
};
struct C_6f5a80 {
    void f_6f5a80();
    char _0[0x80];
    C_6f5a80_1* m80;
    char _88[0x1d8];
    C_6f5a80_4 m260;
    char _261[0xd8f];
    C_6f5a80_5 mff0;
    char _ff1[0x377];
    C_6f5a80_2* m1368;
    char _1370[0x28];
    C_6f5a80_3* m1398;
    char _13a0[0xb0];
    void* m1450;
    void* m1458;
    void* m1460;
    void* m1468;
    void* m1470;
    void* m1478;
    void* m1480;
    void* m1488;
    void* m1490;
    void* m1498;
    void* m14a0;
    void* m14a8;
    void* m14b0;
    void* m14b8;
    void* m14c0;
    void* m14c8;
    void* m14d0;
    void* m14d8;
    void* m14e0;
    void* m14e8;
    void* m14f0;
    void* m14f8;
    void* m1500;
    void* m1508;
    void* m1510;
    void* m1518;
    void* m1520;
    void* m1528;
    void* m1530;
    void* m1538;
    void* m1540;
    void* m1548;
    void* m1550;
    void* m1558;
    void* m1560;
    void* m1568;
    void* m1570;
    void* m1578;
    void* m1580;
    void* m1588;
    void* m1590;
    void* m1598;
    void* m15a0;
    void* m15a8;
    void* m15b0;
    void* m15b8;
    void* m15c0;
    void* m15c8;
    void* m15d0;
    void* m15d8;
    void* m15e0;
    void* m15e8;
    void* m15f0;
    void* m15f8;
    void* m1600;
    void* m1608;
    void* m1610;
    void* m1618;
    void* m1620;
    void* m1628;
    void* m1630;
    void* m1638;
    void* m1640;
    void* m1648;
    void* m1650;
    void* m1658;
    void* m1660;
    void* m1668;
    void* m1670;
    void* m1678;
    void* m1680;
    void* m1688;
    void* m1690;
    void* m1698;
    void* m16a0;
    void* m16a8;
    void* m16b0;
    void* m16b8;
    void* m16c0;
    void* m16c8;
    void* m16d0;
    void* m16d8;
    void* m16e0;
    void* m16e8;
    void* m16f0;
    void* m16f8;
    void* m1700;
    void* m1708;
    void* m1710;
    void* m1718;
    void* m1720;
    void* m1728;
    void* m1730;
    void* m1738;
    void* m1740;
    void* m1748;
    void* m1750;
    void* m1758;
    void* m1760;
    void* m1768;
    void* m1770;
    void* m1778;
    void* m1780;
    void* m1788;
    void* m1790;
    void* m1798;
    void* m17a0;
    void* m17a8;
    void* m17b0;
    void* m17b8;
    void* m17c0;
    void* m17c8;
    void* m17d0;
    void* m17d8;
    void* m17e0;
    void* m17e8;
    void* m17f0;
    void* m17f8;
    void* m1800;
    void* m1808;
    void* m1810;
    void* m1818;
    void* m1820;
    void* m1828;
    void* m1830;
    void* m1838;
    void* m1840;
    void* m1848;
    void* m1850;
    void* m1858;
    void* m1860;
    void* m1868;
    void* m1870;
    void* m1878;
    void* m1880;
    void* m1888;
    void* m1890;
    void* m1898;
    void* m18a0;
    void* m18a8;
    void* m18b0;
    void* m18b8;
    void* m18c0;
    void* m18c8;
    void* m18d0;
    void* m18d8;
    void* m18e0;
    void* m18e8;
    void* m18f0;
    void* m18f8;
    void* m1900;
    void* m1908;
    void* m1910;
    void* m1918;
    void* m1920;
    void* m1928;
    void* m1930;
    void* m1938;
    void* m1940;
    void* m1948;
    void* m1950;
    void* m1958;
    void* m1960;
    void* m1968;
    void* m1970;
    void* m1978;
    void* m1980;
    void* m1988;
    void* m1990;
    void* m1998;
    void* m19a0;
    void* m19a8;
    void* m19b0;
    void* m19b8;
    void* m19c0;
    void* m19c8;
    void* m19d0;
    void* m19d8;
    void* m19e0;
    void* m19e8;
};
struct C_6f5a80_1 {
    void sub_0fb68e0(void*);
};
struct C_6f5a80_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    unsigned char me0;
};
struct C_6f5a80_3 {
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
};
void C_6f5a80::f_6f5a80() {
    C_6f5a80_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_6f5a80_2* x20_1 = m1368;
    if (x20_1->me0 != 0) {
        [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    }
    m1458 = x20_1->mb8;
    m1450 = x20_1->mb0;
    void* x8_4 = x20_1->mc8;
    m1478 = x20_1->md8;
    void* x9_2 = x20_1->mc0;
    m1470 = x20_1->md0;
    m1468 = x8_4;
    m1460 = x9_2;
    m1488 = x20_1->mb8;
    void* x8_6 = x20_1->mc8;
    m14a8 = x20_1->md8;
    void* x9_4 = x20_1->mc0;
    m14a0 = x20_1->md0;
    m1490 = x9_4;
    m1480 = x20_1->mb0;
    m1498 = x8_6;
    void* x8_7 = x20_1->mb0;
    m14b8 = x20_1->mb8;
    m14b0 = x8_7;
    void* x8_8 = x20_1->mc0;
    void* x9_7 = x20_1->mc8;
    void* x10_3 = x20_1->md0;
    m14d8 = x20_1->md8;
    m14d0 = x10_3;
    m14c8 = x9_7;
    m14c0 = x8_8;
    void* x8_9 = x20_1->mb0;
    m14e8 = x20_1->mb8;
    m14e0 = x8_9;
    void* x8_10 = x20_1->mc0;
    void* x9_9 = x20_1->mc8;
    void* x10_4 = x20_1->md0;
    m1508 = x20_1->md8;
    m1500 = x10_4;
    m14f8 = x9_9;
    m14f0 = x8_10;
    void* x8_11 = x20_1->mb0;
    m1518 = x20_1->mb8;
    m1510 = x8_11;
    void* x8_12 = x20_1->mc0;
    void* x9_11 = x20_1->mc8;
    void* x10_5 = x20_1->md0;
    m1538 = x20_1->md8;
    m1530 = x10_5;
    m1528 = x9_11;
    m1520 = x8_12;
    void* x8_13 = x20_1->mb0;
    m1548 = x20_1->mb8;
    m1540 = x8_13;
    void* x8_14 = x20_1->mc0;
    void* x9_13 = x20_1->mc8;
    void* x10_6 = x20_1->md0;
    m1568 = x20_1->md8;
    m1560 = x10_6;
    m1558 = x9_13;
    m1550 = x8_14;
    void* x8_15 = x20_1->mb0;
    m1578 = x20_1->mb8;
    m1570 = x8_15;
    void* x8_16 = x20_1->mc0;
    void* x9_15 = x20_1->mc8;
    void* x10_7 = x20_1->md0;
    m1598 = x20_1->md8;
    m1590 = x10_7;
    m1588 = x9_15;
    m1580 = x8_16;
    void* x8_17 = x20_1->mb0;
    m15a8 = x20_1->mb8;
    m15a0 = x8_17;
    void* x8_18 = x20_1->mc0;
    void* x9_17 = x20_1->mc8;
    void* x10_8 = x20_1->md0;
    m15c8 = x20_1->md8;
    m15c0 = x10_8;
    m15b8 = x9_17;
    m15b0 = x8_18;
    void* x8_19 = x20_1->mb0;
    m15d8 = x20_1->mb8;
    m15d0 = x8_19;
    void* x8_20 = x20_1->mc0;
    void* x9_19 = x20_1->mc8;
    void* x10_9 = x20_1->md0;
    m15f8 = x20_1->md8;
    m15f0 = x10_9;
    m15e8 = x9_19;
    m15e0 = x8_20;
    void* x8_21 = x20_1->mb0;
    m1608 = x20_1->mb8;
    m1600 = x8_21;
    void* x8_22 = x20_1->mc0;
    void* x9_21 = x20_1->mc8;
    void* x10_10 = x20_1->md0;
    m1628 = x20_1->md8;
    m1620 = x10_10;
    m1618 = x9_21;
    m1610 = x8_22;
    void* x8_23 = x20_1->mb0;
    m1638 = x20_1->mb8;
    m1630 = x8_23;
    void* x8_24 = x20_1->mc0;
    void* x9_23 = x20_1->mc8;
    void* x10_11 = x20_1->md0;
    m1658 = x20_1->md8;
    m1650 = x10_11;
    m1648 = x9_23;
    m1640 = x8_24;
    void* x8_25 = x20_1->mb0;
    m1668 = x20_1->mb8;
    m1660 = x8_25;
    void* x8_26 = x20_1->mc0;
    void* x9_25 = x20_1->mc8;
    void* x10_12 = x20_1->md0;
    m1688 = x20_1->md8;
    m1680 = x10_12;
    m1678 = x9_25;
    m1670 = x8_26;
    void* x8_27 = x20_1->mb0;
    m1698 = x20_1->mb8;
    m1690 = x8_27;
    void* x8_28 = x20_1->mc0;
    void* x9_27 = x20_1->mc8;
    void* x10_13 = x20_1->md0;
    m16b8 = x20_1->md8;
    m16b0 = x10_13;
    m16a8 = x9_27;
    m16a0 = x8_28;
    void* x8_29 = x20_1->mb0;
    m16c8 = x20_1->mb8;
    m16c0 = x8_29;
    void* x8_30 = x20_1->mc0;
    void* x9_29 = x20_1->mc8;
    void* x10_14 = x20_1->md0;
    m16e8 = x20_1->md8;
    m16e0 = x10_14;
    m16d8 = x9_29;
    m16d0 = x8_30;
    void* x8_31 = x20_1->mb0;
    m16f8 = x20_1->mb8;
    m16f0 = x8_31;
    void* x8_32 = x20_1->mc0;
    void* x9_31 = x20_1->mc8;
    void* x10_15 = x20_1->md0;
    m1718 = x20_1->md8;
    m1710 = x10_15;
    m1708 = x9_31;
    m1700 = x8_32;
    void* x8_33 = x20_1->mb0;
    m1728 = x20_1->mb8;
    m1720 = x8_33;
    void* x8_34 = x20_1->mc0;
    void* x9_33 = x20_1->mc8;
    void* x10_16 = x20_1->md0;
    m1748 = x20_1->md8;
    m1740 = x10_16;
    m1738 = x9_33;
    m1730 = x8_34;
    void* x8_35 = x20_1->mb0;
    m1758 = x20_1->mb8;
    m1750 = x8_35;
    void* x8_36 = x20_1->mc0;
    void* x9_35 = x20_1->mc8;
    void* x10_17 = x20_1->md0;
    m1778 = x20_1->md8;
    m1770 = x10_17;
    m1768 = x9_35;
    m1760 = x8_36;
    void* x8_37 = x20_1->mb0;
    m1788 = x20_1->mb8;
    m1780 = x8_37;
    void* x8_38 = x20_1->mc0;
    void* x9_37 = x20_1->mc8;
    void* x10_18 = x20_1->md0;
    m17a8 = x20_1->md8;
    m17a0 = x10_18;
    m1798 = x9_37;
    m1790 = x8_38;
    void* x8_39 = x20_1->mb0;
    m17b8 = x20_1->mb8;
    m17b0 = x8_39;
    void* x8_40 = x20_1->mc0;
    void* x9_39 = x20_1->mc8;
    void* x10_19 = x20_1->md0;
    m17d8 = x20_1->md8;
    m17d0 = x10_19;
    m17c8 = x9_39;
    m17c0 = x8_40;
    void* x8_41 = x20_1->mb0;
    m17e8 = x20_1->mb8;
    m17e0 = x8_41;
    void* x8_42 = x20_1->mc0;
    void* x9_41 = x20_1->mc8;
    void* x10_20 = x20_1->md0;
    m1808 = x20_1->md8;
    m1800 = x10_20;
    m17f8 = x9_41;
    m17f0 = x8_42;
    void* x8_43 = x20_1->mb0;
    m1818 = x20_1->mb8;
    m1810 = x8_43;
    void* x8_44 = x20_1->mc0;
    void* x9_43 = x20_1->mc8;
    void* x10_21 = x20_1->md0;
    m1838 = x20_1->md8;
    m1830 = x10_21;
    m1828 = x9_43;
    m1820 = x8_44;
    void* x8_45 = x20_1->mb0;
    m1848 = x20_1->mb8;
    m1840 = x8_45;
    void* x8_46 = x20_1->mc0;
    void* x9_45 = x20_1->mc8;
    void* x10_22 = x20_1->md0;
    m1868 = x20_1->md8;
    m1860 = x10_22;
    m1858 = x9_45;
    m1850 = x8_46;
    void* x8_47 = x20_1->mb0;
    m1878 = x20_1->mb8;
    m1870 = x8_47;
    void* x8_48 = x20_1->mc0;
    void* x9_47 = x20_1->mc8;
    void* x10_23 = x20_1->md0;
    m1898 = x20_1->md8;
    m1890 = x10_23;
    m1888 = x9_47;
    m1880 = x8_48;
    void* x8_49 = x20_1->mb0;
    m18a8 = x20_1->mb8;
    m18a0 = x8_49;
    void* x8_50 = x20_1->mc0;
    void* x9_49 = x20_1->mc8;
    void* x10_24 = x20_1->md0;
    m18c8 = x20_1->md8;
    m18c0 = x10_24;
    m18b8 = x9_49;
    m18b0 = x8_50;
    void* x8_51 = x20_1->mb0;
    m18d8 = x20_1->mb8;
    m18d0 = x8_51;
    void* x8_52 = x20_1->mc0;
    void* x9_51 = x20_1->mc8;
    void* x10_25 = x20_1->md0;
    m18f8 = x20_1->md8;
    m18f0 = x10_25;
    m18e8 = x9_51;
    m18e0 = x8_52;
    void* x8_53 = x20_1->mb0;
    m1908 = x20_1->mb8;
    m1900 = x8_53;
    void* x8_54 = x20_1->mc0;
    void* x9_53 = x20_1->mc8;
    void* x10_26 = x20_1->md0;
    m1928 = x20_1->md8;
    m1920 = x10_26;
    m1918 = x9_53;
    m1910 = x8_54;
    void* x8_55 = x20_1->mb0;
    m1938 = x20_1->mb8;
    m1930 = x8_55;
    void* x8_56 = x20_1->mc0;
    void* x9_55 = x20_1->mc8;
    void* x10_27 = x20_1->md0;
    m1958 = x20_1->md8;
    m1950 = x10_27;
    m1948 = x9_55;
    m1940 = x8_56;
    void* x8_57 = x20_1->mb0;
    m1968 = x20_1->mb8;
    m1960 = x8_57;
    void* x8_58 = x20_1->mc0;
    void* x9_57 = x20_1->mc8;
    void* x10_28 = x20_1->md0;
    m1988 = x20_1->md8;
    m1980 = x10_28;
    m1978 = x9_57;
    m1970 = x8_58;
    void* x8_59 = x20_1->mb0;
    m1998 = x20_1->mb8;
    m1990 = x8_59;
    void* x8_60 = x20_1->mc0;
    void* x9_59 = x20_1->mc8;
    void* x10_29 = x20_1->md0;
    m19b8 = x20_1->md8;
    m19b0 = x10_29;
    m19a8 = x9_59;
    m19a0 = x8_60;
    void* x8_61 = x20_1->mb0;
    m19c8 = x20_1->mb8;
    m19c0 = x8_61;
    void* x8_62 = x20_1->mc0;
    void* x9_61 = x20_1->mc8;
    void* x10_30 = x20_1->md0;
    void* x11_28 = x20_1->md8;
    C_6f5a80_3* x0_2 = m1398;
    m19e8 = x11_28;
    m19e0 = x10_30;
    m19d8 = x9_61;
    m19d0 = x8_62;
    x0_2->v24();
    mff0.sub_06f6820(0);
}
}

namespace at_6f8a40 {
struct C_6f8a40;
struct C_6f8a40_1;
struct C_6f8a40_2;
struct C_6f8a40_3;
struct C_6f8a40 {
    void sub_06f81d0(unsigned, unsigned, unsigned) noexcept;
    void sub_06f8ef0(unsigned) noexcept;
    void f_6f8a40() noexcept;
    char _0[0x80];
    C_6f8a40_2* m80;
    char _88[0x1270];
    float m12f8;
    unsigned m12fc;
};
struct C_6f8a40_1 {
    char _0[0x10];
    V4 m10;
};
struct C_6f8a40_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_6f8a40_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_6f8a40_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
float lib_atan2f(float, float) __asm__("atan2f");
extern C_6f8a40_3 data_1c341f8;
extern C_6f8a40_1 data_1cc6e10;
void C_6f8a40::f_6f8a40() noexcept {
    C_6f8a40_1* x8_4;
    sub_06f81d0(5, 0, 1);
    C_6f8a40_2* x20_1 = m80;
    m12f8 = 0.11f;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_4 = &x20_1->mb0;
    } else {
        x8_4 = &data_1cc6e10;
    }
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_4->m10);
    m12fc = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    unsigned x9_3 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_4 = x9_3 ^ x9_3 << 11;
    unsigned x9_7 = x9_4 ^ x9_4 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_7;
    sub_06f8ef0(x9_7 & 1);
}
}

namespace at_6f8c30 {
struct C_6f8c30;
struct C_6f8c30_1;
struct C_6f8c30 {
    void sub_06f8ef0(unsigned);
    void f_6f8c30();
    char _0[0x12f4];
    short m12f4;
    short m12f6;
    char _12f8[0x4];
    unsigned m12fc;
    unsigned m1300;
};
struct C_6f8c30_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_6f8c30_1 data_1c341f8;
void C_6f8c30::f_6f8c30() {
    unsigned x8_1 = (unsigned)m12f4;
    unsigned x9_1 = (unsigned)m12f6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m12f4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        m12fc = m1300 + m12fc;
        return;
    }
    unsigned x9_3 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_4 = x9_3 << 11 ^ x9_3;
    unsigned x9_7 = x11_1 >> 19 ^ (x11_1 ^ (x9_4 >> 8 ^ x9_4));
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_7;
    sub_06f8ef0(x9_7 & 1);
}
}

namespace at_6f8df0 {
struct C_6f8df0;
struct C_6f8df0_2;
struct C_6f8df0_1;
struct C_6f8df0 {
    void f_6f8df0(unsigned p1);
    C_6f8df0_1* m0;
    Owner* m8;
};
struct C_6f8df0_2 {
    void sub_06f6820(unsigned);
};
struct C_6f8df0_1 {
    char _0[0xff0];
    C_6f8df0_2 mff0;
};
void C_6f8df0::f_6f8df0(unsigned p1) {
    Owner* x0_2;
    C_6f8df0_1* x22_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x22_1 = nullptr;
    } else {
        x22_1 = m0;
    }
    if (isAlive(RareCopy((const void*)x22_1, (Owner*)x0_2))) {
        x22_1->mff0.sub_06f6820(p1);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_6f9c70 {
struct Own;
struct C_6f9c70;
struct C_6f9c70_1;
struct C_6f9c70 {
    void f_6f9c70(C_6f9c70_1* x1, bool p2);
    void* m0;
};
struct C_6f9c70_1 {
    char _0[0x20];
    V4 m20;
};
void sub_06f9db0(unsigned long, bool, V4);
void C_6f9c70::f_6f9c70(C_6f9c70_1* x1, bool p2) {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        sub_06f9db0(x22_2, p2, x1->m20);
    }
}
}

namespace at_6fa310 {
struct Own;
struct C_6fa310;
struct C_6fa310_1;
struct C_6fa310_2;
struct C_6fa310 {
    void f_6fa310(C_6fa310_1* x1, C_6fa310_2* x2);
    char _0[0x8];
    void* m8;
};
struct C_6fa310_1 {
    char _0[0x20];
    V4 m20;
};
struct C_6fa310_2 {
    unsigned char m0;
};
void sub_06f9db0(unsigned long, unsigned, V4);
void C_6fa310::f_6fa310(C_6fa310_1* x1, C_6fa310_2* x2) {
    unsigned x23_1 = x2->m0;
    std::shared_ptr<Item<Own, 0>> x21_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m8)->lock();
    unsigned long x21_2 = (unsigned long)x21_2_s.get();
    if (isAlive<Own, 0>(x21_2_s)) {
        sub_06f9db0(x21_2, x23_1 != 0, x1->m20);
    }
}
}

}
// family 0x06f5a80 _ZN3per9at_6f5a808C_6f5a808f_6f5a80Ev
// family 0x06f8a40 _ZN3per9at_6f8a408C_6f8a408f_6f8a40Ev
// family 0x06f8c30 _ZN3per9at_6f8c308C_6f8c308f_6f8c30Ev
// family 0x06f8df0 _ZN3per9at_6f8df08C_6f8df08f_6f8df0Ej
// family 0x06f9c70 _ZN3per9at_6f9c708C_6f9c708f_6f9c70EPNS0_10C_6f9c70_1Eb
// family 0x06fa310 _ZN3per9at_6fa3108C_6fa3108f_6fa310EPNS0_10C_6fa310_1EPNS0_10C_6fa310_2E
