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
namespace at_13e0440 {
struct C_13e0440;
struct C_13e0440_1;
struct C_13e0440 {
    void f_13e0440(void* x1, unsigned p2);
    char _0[0x50];
    C_13e0440_1* m50;
};
struct C_13e0440_1 {
    virtual void v0();
    virtual void v1(void*, unsigned);
};
void C_13e0440::f_13e0440(void* x1, unsigned p2) {
    m50->v1(x1, p2 & 1);
}
}

namespace at_13e5340 {
struct C_13e5340;
struct C_13e5340_1;
struct C_13e5340 {
    Ret f_13e5340();
    char _0[0x20];
    C_13e5340_1* m20;
};
struct C_13e5340_1 {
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
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual Ret v81();
};
Ret C_13e5340::f_13e5340() {
    return m20->v81();
}
}

namespace at_13e5a10 {
struct C_13e5a10;
struct C_13e5a10_1;
struct C_13e5a10 {
    void f_13e5a10(unsigned long x1, unsigned p2);
    char _0[0x20];
    C_13e5a10_1* m20;
};
struct C_13e5a10_1 {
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
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90(unsigned long, unsigned long);
};
void C_13e5a10::f_13e5a10(unsigned long x1, unsigned p2) {
    m20->v90(x1, x1 + ((unsigned long)p2 << 2));
}
}

namespace at_13e6880 {
struct C_13e6880;
struct C_13e6880_1;
struct C_13e6880 {
    Ret f_13e6880();
    char _0[0x20];
    C_13e6880_1* m20;
};
struct C_13e6880_1 {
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
    virtual Ret v29();
};
Ret C_13e6880::f_13e6880() {
    return m20->v29();
}
}

namespace at_13e6890 {
struct C_13e6890;
struct C_13e6890_1;
struct C_13e6890 {
    void f_13e6890(void* x1);
    char _0[0x20];
    C_13e6890_1* m20;
};
struct C_13e6890_1 {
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
    virtual void v28(void*);
};
void C_13e6890::f_13e6890(void* x1) {
    m20->v28(x1);
}
}

namespace at_13e68a0 {
struct C_13e68a0;
struct C_13e68a0_1;
struct C_13e68a0 {
    Ret f_13e68a0();
    char _0[0x20];
    C_13e68a0_1* m20;
};
struct C_13e68a0_1 {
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
    virtual Ret v31();
};
Ret C_13e68a0::f_13e68a0() {
    return m20->v31();
}
}

namespace at_13e68b0 {
struct C_13e68b0;
struct C_13e68b0_1;
struct C_13e68b0 {
    void f_13e68b0(void* x1);
    char _0[0x20];
    C_13e68b0_1* m20;
};
struct C_13e68b0_1 {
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
    virtual void v30(void*);
};
void C_13e68b0::f_13e68b0(void* x1) {
    m20->v30(x1);
}
}

namespace at_13e68c0 {
struct C_13e68c0;
struct C_13e68c0_1;
struct C_13e68c0 {
    Ret f_13e68c0();
    char _0[0x20];
    C_13e68c0_1* m20;
};
struct C_13e68c0_1 {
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
    virtual Ret v33();
};
Ret C_13e68c0::f_13e68c0() {
    return m20->v33();
}
}

namespace at_13e68d0 {
struct C_13e68d0;
struct C_13e68d0_1;
struct C_13e68d0 {
    void f_13e68d0(void* x1);
    char _0[0x20];
    C_13e68d0_1* m20;
};
struct C_13e68d0_1 {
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
    virtual void v32(void*);
};
void C_13e68d0::f_13e68d0(void* x1) {
    m20->v32(x1);
}
}

namespace at_13e6930 {
struct C_13e6930;
struct C_13e6930_1;
struct C_13e6930 {
    void f_13e6930(void* x1);
    char _0[0x20];
    C_13e6930_1* m20;
};
struct C_13e6930_1 {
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
    virtual void v22(void*);
};
void C_13e6930::f_13e6930(void* x1) {
    m20->v22(x1);
}
}

namespace at_13e6940 {
struct C_13e6940;
struct C_13e6940_1;
struct C_13e6940 {
    Ret f_13e6940();
    char _0[0x20];
    C_13e6940_1* m20;
};
struct C_13e6940_1 {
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
    virtual Ret v23();
};
Ret C_13e6940::f_13e6940() {
    return m20->v23();
}
}

namespace at_13e6970 {
struct C_13e6970;
struct C_13e6970_1;
struct C_13e6970 {
    void f_13e6970(void* x1);
    char _0[0x20];
    C_13e6970_1* m20;
};
struct C_13e6970_1 {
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
    virtual void v24(void*);
};
void C_13e6970::f_13e6970(void* x1) {
    m20->v24(x1);
}
}

namespace at_13e6980 {
struct C_13e6980;
struct C_13e6980_1;
struct C_13e6980 {
    Ret f_13e6980();
    char _0[0x20];
    C_13e6980_1* m20;
};
struct C_13e6980_1 {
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
    virtual Ret v25();
};
Ret C_13e6980::f_13e6980() {
    return m20->v25();
}
}

namespace at_13e6990 {
struct C_13e6990;
struct C_13e6990_1;
struct C_13e6990 {
    void f_13e6990(void* x1);
    char _0[0x20];
    C_13e6990_1* m20;
};
struct C_13e6990_1 {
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
    virtual void v26(void*);
};
void C_13e6990::f_13e6990(void* x1) {
    m20->v26(x1);
}
}

namespace at_13e69a0 {
struct C_13e69a0;
struct C_13e69a0_1;
struct C_13e69a0 {
    Ret f_13e69a0();
    char _0[0x20];
    C_13e69a0_1* m20;
};
struct C_13e69a0_1 {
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
    virtual Ret v27();
};
Ret C_13e69a0::f_13e69a0() {
    return m20->v27();
}
}

namespace at_13e6d20 {
struct C_13e6d20;
struct C_13e6d20_1;
struct C_13e6d20 {
    C_13e6d20_1 f_13e6d20();
    char _0[0x50];
    unsigned short m50;
};
struct C_13e6d20_1 {
    C_13e6d20_1() {}
    C_13e6d20_1(const C_13e6d20_1&);
    unsigned short m0;
};
C_13e6d20_1 C_13e6d20::f_13e6d20() {
    C_13e6d20_1 result;
    result.m0 = m50;
    return result;
}
}

namespace at_13ef040 {
struct C_13ef040;
struct C_13ef040_1;
struct C_13ef040 {
    void f_13ef040(unsigned p1);
    C_13ef040_1* m0;
    char _8[0x7];
    unsigned char mf;
};
struct C_13ef040_1 {
    void sub_13ef470();
};
void C_13ef040::f_13ef040(unsigned p1) {
    mf = p1;
    C_13ef040_1* x0_1 = m0;
    if (x0_1) {
        x0_1->sub_13ef470();
        return;
    }
}
}

namespace at_13ef350 {
struct C_13ef350;
struct C_13ef350_1;
struct C_13ef350 {
    void f_13ef350(C_13ef350_1* x1);
    char _0[0x38];
    C_13ef350_1* m38;
};
struct C_13ef350_1 {
    char _0[0x8];
    C_13ef350_1* m8;
};
void C_13ef350::f_13ef350(C_13ef350_1* x1) {
    x1->m8 = m38;
    m38 = x1;
}
}

namespace at_13efb10 {
struct C_13efb10 {
    void f_13efb10(unsigned p1);
    char _0[0x80];
    unsigned char m80;
};
void C_13efb10::f_13efb10(unsigned p1) {
    m80 = p1 & 1;
}
}

namespace at_13efba0 {
struct C_13efba0 {
    void f_13efba0(unsigned p1);
    char _0[0x98];
    unsigned char m98;
};
void C_13efba0::f_13efba0(unsigned p1) {
    m98 = p1 & 1;
}
}

}
// family 0x13e0440 _ZN3per10at_13e04409C_13e04409f_13e0440EPvj
// family 0x13e5340 _ZN3per10at_13e53409C_13e53409f_13e5340Ev
// family 0x13e5a10 _ZN3per10at_13e5a109C_13e5a109f_13e5a10Emj
// family 0x13e6880 _ZN3per10at_13e68809C_13e68809f_13e6880Ev
// family 0x13e6890 _ZN3per10at_13e68909C_13e68909f_13e6890EPv
// family 0x13e68a0 _ZN3per10at_13e68a09C_13e68a09f_13e68a0Ev
// family 0x13e68b0 _ZN3per10at_13e68b09C_13e68b09f_13e68b0EPv
// family 0x13e68c0 _ZN3per10at_13e68c09C_13e68c09f_13e68c0Ev
// family 0x13e68d0 _ZN3per10at_13e68d09C_13e68d09f_13e68d0EPv
// family 0x13e6930 _ZN3per10at_13e69309C_13e69309f_13e6930EPv
// family 0x13e6940 _ZN3per10at_13e69409C_13e69409f_13e6940Ev
// family 0x13e6970 _ZN3per10at_13e69709C_13e69709f_13e6970EPv
// family 0x13e6980 _ZN3per10at_13e69809C_13e69809f_13e6980Ev
// family 0x13e6990 _ZN3per10at_13e69909C_13e69909f_13e6990EPv
// family 0x13e69a0 _ZN3per10at_13e69a09C_13e69a09f_13e69a0Ev
// family 0x13e6d20 _ZN3per10at_13e6d209C_13e6d209f_13e6d20Ev
// family 0x13ef040 _ZN3per10at_13ef0409C_13ef0409f_13ef040Ej
// family 0x13ef350 _ZN3per10at_13ef3509C_13ef3509f_13ef350EPNS0_11C_13ef350_1E
// family 0x13efb10 _ZN3per10at_13efb109C_13efb109f_13efb10Ej
// family 0x13efba0 _ZN3per10at_13efba09C_13efba09f_13efba0Ej
