// level: O3 no-exceptions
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
namespace at_1153770 {
struct C_1153770_1;
struct C_1153770_2;
struct C_1153770_5;
struct C_1153770_4;
struct C_1153770_3;
struct C_1153770;
struct C_1153770_1 {
    void sub_11466c0();
    char _0[0x1c];
};
struct C_1153770_2 {
    void sub_1146460();
    char _0[0x28];
};
struct C_1153770_5 {
    void sub_113e400();
};
struct C_1153770_4 {
    void sub_113e400();
};
struct C_1153770_3 {
    void sub_11405b0();
};
struct C_1153770 {
    void f_1153770();
    char _0[0x88];
    C_1153770_3 m88;
    char _89[0x11f];
    C_1153770_4 m1a8;
    char _1a9[0x57];
    C_1153770_5 m200;
    char _201[0x6f];
    C_1153770_2 m270;
    char _298[0xc8];
    C_1153770_1 m360;
};
void C_1153770::f_1153770() {
    C_1153770_1* ar0 = &m360;
    C_1153770_1* el0 = ar0 + 3;
    do {
        el0 = el0 - 1;
        el0->sub_11466c0();
    } while (el0 != ar0);
    C_1153770_2* ar1 = &m270;
    C_1153770_2* el1 = ar1 + 6;
    do {
        el1 = el1 - 1;
        el1->sub_1146460();
    } while (el1 != ar1);
    m200.sub_113e400();
    m1a8.sub_113e400();
    m88.sub_11405b0();
}
}

namespace at_115d7c0 {
struct C_115d7c0;
struct C_115d7c0_1;
struct C_115d7c0 {
    unsigned f_115d7c0(C_115d7c0_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
};
struct C_115d7c0_1 {
    char _0[0x10];
    unsigned m10;
    char _14[0xc];
    void* m20;
    void* m28;
};
int lib___builtin_strcmp(void*, void*) __asm__("__builtin_strcmp");
unsigned C_115d7c0::f_115d7c0(C_115d7c0_1* x1) {
    if (x1->m10 == 8) {
        if ((unsigned long)__builtin_strcmp((char*)x1->m20, (char*)m10) != 0) {
            return 0;
        }
        return (unsigned long)__builtin_strcmp((char*)x1->m28, (char*)m18) == 0;
    }
    return 0;
}
}

namespace at_115de20 {
struct C_115de20_0;
struct C_115de20_1;
struct C_115de20_0 {
    unsigned char m0;
};
struct C_115de20_1 {
    void* m0;
};
void* sub_115df70();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern __attribute__((visibility("default"))) C_115de20_0 slot_1c959e0;
extern __attribute__((visibility("default"))) C_115de20_1 slot_1c959e8;
void* f_115de20() {
    if (!unset(&slot_1c959e0.m0) || __cxa_guard_acquire(&slot_1c959e0) == 0) {
        return &slot_1c959e8;
    }
    slot_1c959e8.m0 = sub_115df70();
    __cxa_guard_release(&slot_1c959e0);
    return &slot_1c959e8;
}
}

namespace at_115dec0 {
struct C_115dec0_0;
struct C_115dec0_1;
struct C_115dec0_0 {
    unsigned char m0;
};
struct C_115dec0_1 {
    void* m0;
};
void* sub_115df70();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern __attribute__((visibility("default"))) C_115dec0_0 slot_1c959f0;
extern __attribute__((visibility("default"))) C_115dec0_1 slot_1c959f8;
void* f_115dec0() {
    if (!unset(&slot_1c959f0.m0) || __cxa_guard_acquire(&slot_1c959f0) == 0) {
        return &slot_1c959f8;
    }
    slot_1c959f8.m0 = sub_115df70();
    __cxa_guard_release(&slot_1c959f0);
    return &slot_1c959f8;
}
}

namespace at_115df70 {
struct C_115df70_0;
struct C_115df70_1;
struct C_115df70_2;
struct C_115df70_3;
struct C_115df70_4;
struct C_115df70_5;
struct C_115df70_0 {
    void* m0;
};
struct C_115df70_1 {
    C_115df70_0* m0;
};
struct C_115df70_2 {
    unsigned char m0;
};
struct C_115df70_3 {
    unsigned char m0;
};
struct C_115df70_4 {
    unsigned char m0;
};
struct C_115df70_5 {
    C_115df70_1* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern __attribute__((visibility("default"))) C_115df70_2 slot_1c957c0;
extern __attribute__((visibility("default"))) C_115df70_1 slot_1c957c8;
extern __attribute__((visibility("default"))) C_115df70_3 slot_1c957d0;
extern __attribute__((visibility("default"))) C_115df70_0 slot_1c957d8;
extern __attribute__((visibility("default"))) C_115df70_4 slot_1c95a00;
extern __attribute__((visibility("default"))) C_115df70_5 slot_1c95a08;
void* f_115df70() {
    if (!unset(&slot_1c95a00.m0) || __cxa_guard_acquire(&slot_1c95a00) == 0) {
        return &slot_1c95a08;
    }
    if (unset(&slot_1c957c0.m0) && __cxa_guard_acquire(&slot_1c957c0) != 0) {
        if (unset(&slot_1c957d0.m0) && __cxa_guard_acquire(&slot_1c957d0) != 0) {
            slot_1c957d8.m0 = nullptr;
            __cxa_guard_release(&slot_1c957d0);
        }
        slot_1c957c8.m0 = &slot_1c957d8;
        __cxa_guard_release(&slot_1c957c0);
    }
    slot_1c95a08.m0 = &slot_1c957c8;
    __cxa_guard_release(&slot_1c95a00);
    return &slot_1c95a08;
}
}

namespace at_115f3f0 {
struct C_115f3f0_0;
struct C_115f3f0_1;
struct C_115f3f0_2;
struct C_115f3f0_3;
struct C_115f3f0_4;
struct C_115f3f0_5;
struct C_115f3f0_0 {
    void* m0;
};
struct C_115f3f0_1 {
    C_115f3f0_0* m0;
};
struct C_115f3f0_2 {
    unsigned char m0;
};
struct C_115f3f0_3 {
    unsigned char m0;
};
struct C_115f3f0_4 {
    unsigned char m0;
};
struct C_115f3f0_5 {
    C_115f3f0_1* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern __attribute__((visibility("default"))) C_115f3f0_2 slot_1c957c0;
extern __attribute__((visibility("default"))) C_115f3f0_1 slot_1c957c8;
extern __attribute__((visibility("default"))) C_115f3f0_3 slot_1c957d0;
extern __attribute__((visibility("default"))) C_115f3f0_0 slot_1c957d8;
extern __attribute__((visibility("default"))) C_115f3f0_4 slot_1c95a28;
extern __attribute__((visibility("default"))) C_115f3f0_5 slot_1c95a30;
void* f_115f3f0() {
    if (!unset(&slot_1c95a28.m0) || __cxa_guard_acquire(&slot_1c95a28) == 0) {
        return &slot_1c95a30;
    }
    if (unset(&slot_1c957c0.m0) && __cxa_guard_acquire(&slot_1c957c0) != 0) {
        if (unset(&slot_1c957d0.m0) && __cxa_guard_acquire(&slot_1c957d0) != 0) {
            slot_1c957d8.m0 = nullptr;
            __cxa_guard_release(&slot_1c957d0);
        }
        slot_1c957c8.m0 = &slot_1c957d8;
        __cxa_guard_release(&slot_1c957c0);
    }
    slot_1c95a30.m0 = &slot_1c957c8;
    __cxa_guard_release(&slot_1c95a28);
    return &slot_1c95a30;
}
}

}
// family 0x1153770 _ZN3per10at_11537709C_11537709f_1153770Ev
// family 0x115d7c0 _ZN3per10at_115d7c09C_115d7c09f_115d7c0EPNS0_11C_115d7c0_1E
// family 0x115de20 _ZN3per10at_115de209f_115de20Ev
// family 0x115dec0 _ZN3per10at_115dec09f_115dec0Ev
// family 0x115df70 _ZN3per10at_115df709f_115df70Ev
// family 0x115f3f0 _ZN3per10at_115f3f09f_115f3f0Ev
