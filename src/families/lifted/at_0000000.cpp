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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace os { struct ThreadType; }}
namespace nn { namespace fs {
IMPORT void Unmount(char const*) noexcept;
}}
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Allocate(unsigned long, unsigned long) noexcept; void Finalize() noexcept; void Free(void*) noexcept; void Reallocate(void*, unsigned long) noexcept; void* Allocate(unsigned long) noexcept; };
}}
namespace nn { namespace os {
IMPORT void DestroyThread(nn::os::ThreadType*) noexcept;
IMPORT void WaitThread(nn::os::ThreadType*) noexcept;
}}
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT condition_variable { void notify_all() noexcept; ~condition_variable(); };
struct IMPORT mutex { void lock(); void unlock() noexcept; ~mutex(); };
IMPORT void* __next_prime(unsigned long);
}}

namespace per {
namespace at_1f0 {
extern __attribute__((visibility("default"))) char slot_1c93dc8;
void* f_1f0() {
    return &slot_1c93dc8;
}
}

namespace at_200 {
extern __attribute__((visibility("default"))) char slot_1c93dd0;
void* f_200() {
    return &slot_1c93dd0;
}
}

namespace at_1b90 {
struct C_1b90_0;
struct C_1b90_1;
struct C_1b90_0 {
    void* m0;
    void* m8;
};
struct C_1b90_1 {
    void* m0;
    void* m8;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
    unsigned m40;
    unsigned m44;
    unsigned m48;
    unsigned m4c;
    unsigned m50;
    unsigned m54;
    unsigned m58;
    unsigned m5c;
    unsigned m60;
    unsigned m64;
    unsigned m68;
    unsigned m6c;
    unsigned m70;
    unsigned m74;
    unsigned m78;
    unsigned m7c;
    unsigned m80;
    unsigned m84;
    unsigned m88;
    unsigned m8c;
    unsigned m90;
    unsigned m94;
    unsigned m98;
    unsigned m9c;
    unsigned ma0;
    unsigned ma4;
    unsigned ma8;
    unsigned mac;
    unsigned mb0;
    unsigned mb4;
    unsigned mb8;
    unsigned mbc;
    unsigned mc0;
    unsigned mc4;
    unsigned mc8;
    unsigned mcc;
    unsigned md0;
    unsigned md4;
    unsigned md8;
    unsigned mdc;
    unsigned me0;
    unsigned me4;
    unsigned me8;
    unsigned mec;
    unsigned mf0;
    unsigned mf4;
    unsigned mf8;
    unsigned mfc;
    unsigned m100;
    char _104[0x4];
    unsigned long m108;
};
extern C_1b90_0 data_16d5834;
extern C_1b90_1 data_1cb25c8;
void f_1b90() {
    data_1cb25c8.m108 = 19;
    data_1cb25c8.m10 = 7562610;
    void* x10_1 = data_16d5834.m0;
    void* x9_6 = data_16d5834.m8;
    data_1cb25c8.mfc = 0;
    data_1cb25c8.m100 = 0;
    data_1cb25c8.mf4 = 0;
    data_1cb25c8.mf8 = 0;
    data_1cb25c8.mec = 0;
    data_1cb25c8.mf0 = 0;
    data_1cb25c8.me4 = 0;
    data_1cb25c8.me8 = 0;
    data_1cb25c8.mdc = 0;
    data_1cb25c8.me0 = 0;
    data_1cb25c8.md4 = 0;
    data_1cb25c8.md8 = 0;
    data_1cb25c8.mcc = 0;
    data_1cb25c8.md0 = 0;
    data_1cb25c8.mc4 = 0;
    data_1cb25c8.mc8 = 0;
    data_1cb25c8.mbc = 0;
    data_1cb25c8.mc0 = 0;
    data_1cb25c8.mb4 = 0;
    data_1cb25c8.mb8 = 0;
    data_1cb25c8.mac = 0;
    data_1cb25c8.mb0 = 0;
    data_1cb25c8.ma4 = 0;
    data_1cb25c8.ma8 = 0;
    data_1cb25c8.m9c = 0;
    data_1cb25c8.ma0 = 0;
    data_1cb25c8.m94 = 0;
    data_1cb25c8.m98 = 0;
    data_1cb25c8.m8c = 0;
    data_1cb25c8.m90 = 0;
    data_1cb25c8.m84 = 0;
    data_1cb25c8.m88 = 0;
    data_1cb25c8.m7c = 0;
    data_1cb25c8.m80 = 0;
    data_1cb25c8.m74 = 0;
    data_1cb25c8.m78 = 0;
    data_1cb25c8.m6c = 0;
    data_1cb25c8.m70 = 0;
    data_1cb25c8.m64 = 0;
    data_1cb25c8.m68 = 0;
    data_1cb25c8.m5c = 0;
    data_1cb25c8.m60 = 0;
    data_1cb25c8.m54 = 0;
    data_1cb25c8.m58 = 0;
    data_1cb25c8.m4c = 0;
    data_1cb25c8.m50 = 0;
    data_1cb25c8.m44 = 0;
    data_1cb25c8.m48 = 0;
    data_1cb25c8.m3c = 0;
    data_1cb25c8.m40 = 0;
    data_1cb25c8.m34 = 0;
    data_1cb25c8.m38 = 0;
    data_1cb25c8.m2c = 0;
    data_1cb25c8.m30 = 0;
    data_1cb25c8.m24 = 0;
    data_1cb25c8.m28 = 0;
    data_1cb25c8.m1c = 0;
    data_1cb25c8.m20 = 0;
    data_1cb25c8.m14 = 0;
    data_1cb25c8.m18 = 0;
    data_1cb25c8.m0 = x10_1;
    data_1cb25c8.m8 = x9_6;
}
}

namespace at_4e00 {
void sub_00001c0(void*, void*, void*);
void sub_0fa2580();
void lib__ZN2nn3mem17StandardAllocatorC1Ev(void*) __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
extern char data_1b50000;
extern char data_1cc3d00;
extern char data_1cc3d48;
void f_4e00() {
    lib__ZN2nn3mem17StandardAllocatorC1Ev(&data_1cc3d00);
    sub_00001c0((void*)sub_0fa2580, &data_1cc3d00, &data_1b50000);
    lib__ZN2nn3mem17StandardAllocatorC1Ev(&data_1cc3d48);
    sub_00001c0((void*)sub_0fa2580, &data_1cc3d48, &data_1b50000);
}
}

namespace at_4ed0 {
struct C_4ed0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
extern C_4ed0_0 data_1cc6e10;
void f_4ed0() {
    void* x11_1 = *(void**)&nn::util::Vector3f::ConstantZero;
    data_1cc6e10.m8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    data_1cc6e10.m0 = x11_1;
    void* x10_3 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    data_1cc6e10.m10 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    data_1cc6e10.m18 = x10_3;
    void* x8_6 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    data_1cc6e10.m20 = *(void**)&nn::util::Vector3f::ConstantOne;
    data_1cc6e10.m28 = x8_6;
}
}

namespace at_4f70 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c348d0;
void f_4f70() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c348d0, &data_1b50000);
}
}

namespace at_4f90 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c34c70;
void f_4f90() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c34c70, &data_1b50000);
}
}

namespace at_4fb0 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c34cf8;
void f_4fb0() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c34cf8, &data_1b50000);
}
}

namespace at_5010 {
struct C_5010_0;
struct C_5010_2;
struct C_5010_1;
struct C_5010_0 {
    void sub_0fe7880();
};
struct C_5010_2 {
    void sub_11487b0();
};
struct C_5010_1 {
    void sub_1140590();
    char _0[0x120];
    C_5010_2 m120;
    char _121[0x67];
    void* m188;
    void* m190;
    char _198[0x8];
    void* m1a0;
    void* m1a8;
    void* m1b0;
    void* m1b8;
    void* m1c0;
    unsigned char m1c8;
};
void sub_00001c0(void*, void*, void*);
void sub_0fe0c20();
void sub_0fe7d00();
extern char data_1b50000;
extern C_5010_0 data_1cc6f98;
extern C_5010_1 data_1cc8960;
void f_5010() {
    data_1cc6f98.sub_0fe7880();
    sub_00001c0((void*)sub_0fe7d00, &data_1cc6f98, &data_1b50000);
    data_1cc8960.sub_1140590();
    data_1cc8960.m120.sub_11487b0();
    data_1cc8960.m188 = nullptr;
    data_1cc8960.m190 = nullptr;
    data_1cc8960.m1a0 = nullptr;
    data_1cc8960.m1a8 = nullptr;
    data_1cc8960.m1b8 = nullptr;
    data_1cc8960.m1c0 = nullptr;
    data_1cc8960.m1b0 = nullptr;
    *(unsigned short*)((char*)&data_1cc8960 + 424) = 1;
    *(unsigned char*)((char*)&data_1cc8960 + 426) = 0;
    data_1cc8960.m1c8 = 0;
    sub_00001c0((void*)sub_0fe0c20, &data_1cc8960, &data_1b50000);
}
}

namespace at_50a0 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c35438;
void f_50a0() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c35438, &data_1b50000);
}
}

namespace at_5100 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c45a78;
void f_5100() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c45a78, &data_1b50000);
}
}

namespace at_5120 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c46cb8;
void f_5120() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c46cb8, &data_1b50000);
}
}

namespace at_5160 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c47b58;
void f_5160() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c47b58, &data_1b50000);
}
}

namespace at_5180 {
void sub_00001c0(void*, void*, void*);
extern __attribute__((visibility("default"))) char lib__ZNSt3__15mutexD1Ev __asm__("_ZNSt3__15mutexD1Ev");
extern char data_1b50000;
extern char data_1c47ba8;
void f_5180() {
    sub_00001c0(&lib__ZNSt3__15mutexD1Ev, &data_1c47ba8, &data_1b50000);
}
}

namespace at_51c0 {
void sub_00001c0(void*, void*, void*);
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern __attribute__((visibility("default"))) char lib__ZNSt3__115recursive_mutexD1Ev __asm__("_ZNSt3__115recursive_mutexD1Ev");
extern char data_1b50000;
extern char data_1cc8f18;
extern char data_1cc8f38;
void f_51c0() {
    lib__ZNSt3__115recursive_mutexC1Ev(&data_1cc8f18);
    sub_00001c0(&lib__ZNSt3__115recursive_mutexD1Ev, &data_1cc8f18, &data_1b50000);
    lib__ZNSt3__115recursive_mutexC1Ev(&data_1cc8f38);
    sub_00001c0(&lib__ZNSt3__115recursive_mutexD1Ev, &data_1cc8f38, &data_1b50000);
}
}

namespace at_5270 {
struct C_5270_1;
struct C_5270_0;
struct C_5270_1 {
};
struct C_5270_0 {
    void* m0;
    C_5270_1 m8;
};
void sub_00001c0(void*, void*, void*);
void sub_10c1e00();
void sub_10c5770();
void lib__ZN2nn3mem17StandardAllocatorC1Ev(void*) __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
extern char data_1b50000;
extern char data_1c50cd0;
extern C_5270_0 data_1ccf660;
extern char data_1ccf6b0;
void f_5270() {
    data_1ccf660.m0 = &data_1c50cd0;
    lib__ZN2nn3mem17StandardAllocatorC1Ev(&data_1ccf660.m8);
    sub_00001c0((void*)sub_10c1e00, &data_1ccf660, &data_1b50000);
    sub_00001c0((void*)sub_10c5770, &data_1ccf6b0, &data_1b50000);
}
}

namespace at_5320 {
struct C_5320 {
    void f_5320() noexcept;
    void* m0;
    void* m8;
};
void C_5320::f_5320() noexcept {
    void* x0_1 = m0;
    m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m8)((unsigned long)x0_1);
    }
}
}

namespace at_5350 {
void lib___cxa_begin_catch(void*) __asm__("__cxa_begin_catch");
void f_5350() {
    void* x0;
    lib___cxa_begin_catch(x0);
    std::terminate();
}
}

namespace at_5390 {
extern nn::mem::StandardAllocator data_1cab190;
void f_5390(void* x0) {
    if (x0) {
        data_1cab190.Free(x0);
        return;
    }
}
}

namespace at_53b0 {
struct C_53b0;
struct C_53b0_1;
struct C_53b0 {
    void f_53b0();
    void* m0;
    C_53b0_1* m8;
    void* m10;
};
struct C_53b0_1 {
    char _0[0x40];
    unsigned char m40;
};
extern char data_1b50058;
extern nn::mem::StandardAllocator data_1cab190;
void C_53b0::f_53b0() {
    m0 = &data_1b50058;
    C_53b0_1* x0_1 = m8;
    if (!x0_1) {
        ::operator delete(this);
        return;
    }
    if ((x0_1->m40 | 2) != 3) {
        void* x1_1 = m10;
        if (x1_1) {
            data_1cab190.Free(x1_1);
            x0_1 = m8;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)x0_1);
        C_53b0_1* x0_5 = m8;
        m8 = nullptr;
        if (x0_5) {
            ::operator delete(x0_5);
        }
        ::operator delete(this);
        return;
    }
    std::terminate();
}
}

namespace at_5430 {
struct C_5430;
struct C_5430_1;
struct C_5430 {
    void f_5430();
    void* m0;
    C_5430_1* m8;
    void* m10;
};
struct C_5430_1 {
    char _0[0x40];
    unsigned char m40;
};
extern char data_1b50058;
extern nn::mem::StandardAllocator data_1cab190;
void C_5430::f_5430() {
    m0 = &data_1b50058;
    C_5430_1* x0_1 = m8;
    if (!x0_1) {
        m8 = nullptr;
        return;
    }
    if ((x0_1->m40 | 2) != 3) {
        void* x1_1 = m10;
        if (x1_1) {
            data_1cab190.Free(x1_1);
            x0_1 = m8;
        }
        nn::os::DestroyThread((nn::os::ThreadType*)x0_1);
        C_5430_1* x0_4 = m8;
        m8 = nullptr;
        if (x0_4) {
            ::operator delete(x0_4);
            return;
        }
        return;
    }
    std::terminate();
}
}

namespace at_54b0 {
extern nn::mem::StandardAllocator data_1cab190;
void f_54b0(void* x0) {
    data_1cab190.Allocate((unsigned long)x0);
}
}

namespace at_54d0 {
extern nn::mem::StandardAllocator data_1cab190;
void* f_54d0(unsigned long x0, unsigned long x1) {
    unsigned long x19_1 = x1 * x0;
    void* x0_3 = data_1cab190.Allocate(x19_1);
    if (x0_3) {
        (unsigned long)__builtin_memset(x0_3, 0, x19_1);
    }
    return x0_3;
}
}

namespace at_5520 {
extern nn::mem::StandardAllocator data_1cab190;
void f_5520(void* x0, void* x1) {
    data_1cab190.Reallocate(x0, (unsigned long)x1);
}
}

namespace at_5540 {
extern nn::mem::StandardAllocator data_1cab190;
void f_5540(void* x0, void* x1) {
    data_1cab190.Allocate((unsigned long)x1, (unsigned long)x0);
}
}

namespace at_6d10 {
struct C_6d10;
struct C_6d10_1;
struct C_6d10 {
    void f_6d10() noexcept;
    void* m0;
    char _8[0x8];
    C_6d10_1* m10;
};
struct C_6d10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern char data_1b50100;
void C_6d10::f_6d10() noexcept {
    m0 = &data_1b50100;
    C_6d10_1* x0_1 = m10;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
}
}

namespace at_6d60 {
struct C_6d60;
struct C_6d60_1;
struct C_6d60 {
    void f_6d60() noexcept;
    void* m0;
    char _8[0x8];
    C_6d60_1* m10;
};
struct C_6d60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern char data_1b50100;
void C_6d60::f_6d60() noexcept {
    m0 = &data_1b50100;
    C_6d60_1* x0_1 = m10;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
    ::operator delete(this);
}
}

namespace at_6dc0 {
struct C_6dc0;
struct C_6dc0_1;
struct C_6dc0 {
    void f_6dc0(C_6dc0_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_6dc0_1 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1b50100;
void C_6dc0::f_6dc0(C_6dc0_1* x1) {
    x1->m0 = &data_1b50100;
    x1->m8 = m8;
    void* x8_4 = m10;
    x1->m10 = x8_4;
    if (x8_4) {
        __atomic_fetch_add((unsigned*)((char*)x8_4 + 8), 1, __ATOMIC_ACQ_REL);
    }
}
}

namespace at_6e00 {
struct C_6e00;
struct C_6e00_1;
struct C_6e00 {
    void f_6e00() noexcept;
    char _0[0x10];
    C_6e00_1* m10;
};
struct C_6e00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_6e00::f_6e00() noexcept {
    C_6e00_1* x0_1 = m10;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
}
}

namespace at_6e50 {
struct C_6e50;
struct C_6e50_1;
struct C_6e50 {
    void f_6e50() noexcept;
    char _0[0x10];
    C_6e50_1* m10;
};
struct C_6e50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_6e50::f_6e50() noexcept {
    C_6e50_1* x0_1 = m10;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
    ::operator delete(this);
}
}

namespace at_7040 {
struct C_7040_2;
struct C_7040_3;
struct C_7040;
struct C_7040_1;
struct C_7040_2 {
};
struct C_7040_3 {
};
struct C_7040 {
    void f_7040() noexcept;
    void* m0;
    char _8[0x18];
    C_7040_2 m20;
    char _21[0x1f];
    C_7040_1* m40;
    char _48[0x8];
    C_7040_3 m50;
};
struct C_7040_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__17promiseIvED1Ev(void*) noexcept __asm__("_ZNSt3__17promiseIvED1Ev");
extern char data_1b500c8;
void C_7040::f_7040() noexcept {
    m0 = &data_1b500c8;
    void* x20_1 = &m20;
    lib__ZNSt3__17promiseIvED1Ev(&m50);
    C_7040_1* x0_2p = m40;
    if (x0_2p == (__typeof__(x0_2p))x20_1) {
        x0_2p->v3();
    } else {
        if (x0_2p) {
            x0_2p->v4();
        }
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_70b0 {
struct C_70b0_2;
struct C_70b0_3;
struct C_70b0;
struct C_70b0_1;
struct C_70b0_2 {
};
struct C_70b0_3 {
};
struct C_70b0 {
    void f_70b0() noexcept;
    void* m0;
    char _8[0x18];
    C_70b0_2 m20;
    char _21[0x1f];
    C_70b0_1* m40;
    char _48[0x8];
    C_70b0_3 m50;
};
struct C_70b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__17promiseIvED1Ev(void*) noexcept __asm__("_ZNSt3__17promiseIvED1Ev");
extern char data_1b500c8;
void C_70b0::f_70b0() noexcept {
    m0 = &data_1b500c8;
    void* x20_1 = &m20;
    lib__ZNSt3__17promiseIvED1Ev(&m50);
    C_70b0_1* x0_2p = m40;
    if (x0_2p == (__typeof__(x0_2p))x20_1) {
        x0_2p->v3();
    } else {
        if (x0_2p) {
            x0_2p->v4();
        }
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_7120 {
struct C_7120_2;
struct C_7120_3;
struct C_7120;
struct C_7120_1;
struct C_7120_2 {
};
struct C_7120_3 {
};
struct C_7120 {
    void f_7120() noexcept;
    char _0[0x20];
    C_7120_2 m20;
    char _21[0x1f];
    C_7120_1* m40;
    char _48[0x8];
    C_7120_3 m50;
};
struct C_7120_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
void lib__ZNSt3__17promiseIvED1Ev(void*) noexcept __asm__("_ZNSt3__17promiseIvED1Ev");
void C_7120::f_7120() noexcept {
    void* x20_1 = &m20;
    lib__ZNSt3__17promiseIvED1Ev(&m50);
    C_7120_1* x0_2p = m40;
    if (x0_2p == (__typeof__(x0_2p))x20_1) {
        x0_2p->v3();
    } else {
        if (x0_2p) {
            x0_2p->v4();
        }
    }
}
}

namespace at_76c0 {
struct C_76c0_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_76c0_0() {}
    C_76c0_0(const C_76c0_0&);
};
C_76c0_0 f_76c0(void* x0, void* x1) {
    C_76c0_0 result;
    result.sub_00081b0(4097, 65536, x1);
    return result;
}
}

namespace at_7af0 {
struct C_7af0;
struct C_7af0_1;
struct C_7af0 {
    void f_7af0();
    void* m0;
    C_7af0_1* m8;
};
struct C_7af0_1 {
    unsigned char m0;
};
extern char data_1c308c8;
void C_7af0::f_7af0() {
    C_7af0_1* x19_1 = m8;
    m0 = &data_1c308c8;
    m8 = nullptr;
    if (!x19_1) {
        return;
    }
    if (x19_1->m0 != 0) {
        ((nn::mem::StandardAllocator*)x19_1)->nn::mem::StandardAllocator::Finalize();
    }
    ::operator delete(x19_1);
}
}

namespace at_7b40 {
struct C_7b40_1;
struct C_7b40;
struct C_7b40_1 {
};
struct C_7b40 {
    void f_7b40();
    void* m0;
    C_7b40_1 m8;
};
void C_7b40::f_7b40() {
    nn::fs::Unmount((char const*)&m8);
    void* x0_2 = m0;
    m0 = nullptr;
    if (x0_2) {
        delete[] (char*)x0_2;
        return;
    }
}
}

namespace at_7b80 {
struct C_7b80_2;
struct C_7b80;
struct C_7b80_1;
struct C_7b80_2 {
    void sub_0007f60() noexcept;
    void sub_0008020() noexcept;
};
struct C_7b80 {
    void sub_0007fb0() noexcept;
    void f_7b80() noexcept;
    C_7b80_1* m0;
    C_7b80_1* m8;
    char _10[0x8];
    C_7b80_2 m18;
    char _19[0x2f];
    std::__1::mutex m48;
    char _49[0x1f];
    std::__1::condition_variable m68;
    char _69[0x7];
    unsigned char m70;
};
struct C_7b80_1 {
    char _0[0x8];
    void* m8;
    char _10[0x8];
};
void C_7b80::f_7b80() noexcept {
    C_7b80_1* x22_1;
    C_7b80_1* x23_1;
    auto cw_ = [&]() INLINE {
        m68.~condition_variable();
        m48.~mutex();
        m18.sub_0008020();
        sub_0007fb0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m48.lock();
    cw.on = false;
    m70 = 1;
    m48.unlock();
    m68.notify_all();
    x22_1 = m0;
    x23_1 = m8;
    if (x22_1 != x23_1) {
        do {
            nn::os::WaitThread((nn::os::ThreadType*)x22_1->m8);
            x22_1 = x22_1 + 1;
        } while (x23_1 != x22_1);
    }
    m68.~condition_variable();
    m48.~mutex();
    m18.sub_0007f60();
    sub_0007fb0();
}
}

namespace at_7c40 {
struct C_7c40;
struct C_7c40_1;
struct C_7c40 {
    void sub_0007dd0();
    void sub_0007f20();
    void f_7c40();
    char _0[0x8];
    C_7c40_1* m8;
    C_7c40_1* m10;
};
struct C_7c40_1 {
    void* m0;
};
void C_7c40::f_7c40() {
    sub_0007dd0();
    C_7c40_1* x20_1 = m8;
    C_7c40_1* x21_1 = m10;
    if (x20_1 != x21_1) {
        do {
            void* x0_1 = x20_1->m0;
            x20_1 = x20_1 + 1;
            ::operator delete(x0_1);
        } while (x21_1 != x20_1);
    }
    sub_0007f20();
}
}

namespace at_7c90 {
struct C_7c90;
struct C_7c90_1;
struct C_7c90 {
    void f_7c90();
    void* m0;
    char _8[0x8];
    C_7c90_1* m10;
};
struct C_7c90_1 {
    C_7c90_1* m0;
};
void C_7c90::f_7c90() {
    C_7c90_1* x20_1;
    C_7c90_1* x0_1 = m10;
    if (x0_1) {
        do {
            x20_1 = x0_1->m0;
            ::operator delete(x0_1);
            x0_1 = x20_1;
        } while (x20_1);
    }
    void* x0_2 = m0;
    m0 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_7ce0 {
struct C_7ce0_3;
struct C_7ce0_0;
struct C_7ce0_1;
struct C_7ce0_2;
struct C_7ce0_3 {
    void sub_0007d20();
};
struct C_7ce0_0 {
    C_7ce0_1* m0;
    C_7ce0_2* m8;
    char _10[0x18];
    C_7ce0_3 m28;
};
struct C_7ce0_1 {
    void sub_0007ce0();
};
struct C_7ce0_2 {
    void sub_0007ce0();
};
void f_7ce0(C_7ce0_0* x0) {
    if (x0) {
        x0->m0->sub_0007ce0();
        x0->m8->sub_0007ce0();
        x0->m28.sub_0007d20();
        ::operator delete(x0);
        return;
    }
}
}

namespace at_7d60 {
struct C_7d60_3;
struct C_7d60_2;
struct C_7d60;
struct C_7d60_1;
struct C_7d60_3 {
};
struct C_7d60_2 {
};
struct C_7d60 {
    void f_7d60();
    C_7d60* m0;
    char _8[0x18];
    C_7d60_2 m20;
    char _21[0x1f];
    C_7d60_1* m40;
    char _48[0x8];
    C_7d60_3 m50;
};
struct C_7d60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void lib__ZNSt3__16futureIvED1Ev(void*) __asm__("_ZNSt3__16futureIvED1Ev");
void C_7d60::f_7d60() {
    C_7d60* x19_1 = this;
    while (x19_1) {
        C_7d60* x20_1 = x19_1;
        x19_1 = x19_1->m0;
        lib__ZNSt3__16futureIvED1Ev(&x20_1->m50);
        C_7d60_1* x0_2p = x20_1->m40;
        if ((void*)&x20_1->m20 == (void*)x0_2p) {
            x0_2p->v4();
        } else {
            if (x0_2p) {
                x0_2p->v5();
            }
        }
        ::operator delete(x20_1);
    }
}
}

namespace at_7fb0 {
struct C_7fb0;
struct C_7fb0_1;
struct C_7fb0 {
    void f_7fb0();
    C_7fb0_1* m0;
    C_7fb0_1* m8;
};
struct C_7fb0_1 {
    virtual void v0();
};
void C_7fb0::f_7fb0() {
    C_7fb0_1* x21_1 = m0;
    if (x21_1) {
        C_7fb0_1* x20_1 = m8;
        while (x20_1 != x21_1) {
            x20_1 = (C_7fb0_1*)((char*)x20_1 - 24);
            x20_1->v0();
        }
        C_7fb0_1* x0_2 = m0;
        m8 = x21_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_8480 {
struct C_8480_0;
struct C_8480_2;
struct C_8480_1;
struct C_8480_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct C_8480_2 {
};
struct C_8480_1 {
    void sub_00067e0() noexcept;
    char _0[0x20];
    C_8480_0* m20;
    char _28[0x8];
    C_8480_2 m30;
};
void lib__ZNSt3__17promiseIvED1Ev(void*) noexcept __asm__("_ZNSt3__17promiseIvED1Ev");
void f_8480(C_8480_1* x0) noexcept {
    x0->sub_00067e0();
    if (x0) {
        lib__ZNSt3__17promiseIvED1Ev(&x0->m30);
        C_8480_0* x0_2 = x0->m20;
        if ((unsigned long)x0 == (unsigned long)x0_2) {
            x0_2->v3();
        } else {
            if (x0_2) {
                x0_2->v4();
            }
        }
        ::operator delete(x0);
        return;
    }
}
}

namespace at_8680 {
struct C_8680;
struct C_8680_1;
struct C_8680_2;
struct C_8680 {
    void f_8680();
    char _0[0x30];
    C_8680_1* m30;
};
struct C_8680_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_8680_2 {
    void* m0;
};
C_8680_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_8680::f_8680() {
    C_8680_1* x0_1 = m30;
    if (x0_1) {
        x0_1->v6();
        return;
    }
    C_8680_2* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_9010 {
struct C_9010_9;
struct C_9010_8;
struct C_9010_6;
struct C_9010_5;
struct C_9010_4;
struct C_9010_3;
struct C_9010_2;
struct C_9010;
struct C_9010_1;
struct C_9010_7;
struct C_9010_9 {
    void sub_107cbf0() noexcept;
};
struct C_9010_8 {
    void sub_0007880() noexcept;
};
struct C_9010_6 {
    void sub_0007ab0() noexcept;
};
struct C_9010_5 {
    void sub_0007ab0() noexcept;
};
struct C_9010_4 {
    void sub_0007ab0() noexcept;
};
struct C_9010_3 {
    void sub_0fcff80() noexcept;
};
struct C_9010_2 {
    void sub_0007af0() noexcept;
};
struct C_9010 {
    void f_9010() noexcept;
    C_9010_1* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    void* m20;
    C_9010_2 m28;
    char _29[0x37];
    C_9010_3 m60;
    char _61[0x14f];
    C_9010_4 m1b0;
    char _1b1[0xf7];
    C_9010_5 m2a8;
    char _2a9[0xf7];
    C_9010_6 m3a0;
    char _3a1[0xff];
    Owner* m4a0;
    char _4a8[0x8];
    Owner* m4b0;
    char _4b8[0x8];
    Owner* m4c0;
    char _4c8[0x58];
    Owner* m520;
    char _528[0x10];
    Owner* m538;
    char _540[0x8];
    Owner* m548;
    char _550[0x8];
    Owner* m558;
    char _560[0x8];
    Owner* m568;
    char _570[0x8];
    C_9010_7* m578;
    char _580[0x8];
    Owner* m588;
    char _590[0x8];
    Owner* m598;
    char _5a0[0x8];
    void* m5a8;
    char _5b0[0x8];
    Owner* m5b8;
    C_9010_8 m5c0;
    char _5c1[0x7f];
    Owner* m640;
    C_9010_9 m648;
};
struct C_9010_1 {
    void sub_0007b40() noexcept;
};
struct C_9010_7 {
    void sub_0007a50() noexcept;
};
void C_9010::f_9010() noexcept {
    m648.sub_107cbf0();
    Owner* x20_1 = m640;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m5c0.sub_0007880();
    Owner* x20_2 = m5b8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    void* x0_3 = m5a8;
    m5a8 = nullptr;
    if (x0_3) {
        ::operator delete(x0_3);
    }
    Owner* x20_3 = m598;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m588;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m578->sub_0007a50();
    Owner* x20_5 = m568;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m558;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m548;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m538;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m520;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m4c0;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m4b0;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m4a0;
    if (x20_12) {
        x20_12->__release_shared();
    }
    m3a0.sub_0007ab0();
    m2a8.sub_0007ab0();
    m1b0.sub_0007ab0();
    m60.sub_0fcff80();
    m28.sub_0007af0();
    void* x0_10 = m18;
    m18 = nullptr;
    if (x0_10) {
        ((void (*)(unsigned long))m20)((unsigned long)x0_10);
    }
    Owner* x20_13 = m10;
    if (x20_13) {
        x20_13->__release_shared();
    }
    C_9010_1* x20_14 = m0;
    m0 = nullptr;
    if (!x20_14) {
        return;
    }
    x20_14->sub_0007b40();
    ::operator delete(x20_14);
}
}

namespace at_a910 {
struct C_a910_0;
struct C_a910_1;
struct C_a910_2;
struct C_a910_0 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_a910_1 {
    unsigned char m0;
};
struct C_a910_2 {
    void sub_0dfc5d0();
    void sub_0dfcc90();
};
void sub_0e080f0();
extern C_a910_0 data_1ca1d58;
extern C_a910_1 data_1cab278;
extern C_a910_2 data_1cbb1e0;
void f_a910() {
    if (!((unsigned long)__atomic_load_n(&data_1cab278.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab278) != 0) {
        data_1ca1d58.m10 = 0;
        data_1ca1d58.m0 = nullptr;
        data_1ca1d58.m8 = nullptr;
        __cxa_guard_release(&data_1cab278);
    }
    sub_0e080f0();
    data_1cbb1e0.sub_0dfc5d0();
    data_1cbb1e0.sub_0dfcc90();
}
}

namespace at_b990 {
struct C_b990_2;
struct C_b990;
struct C_b990_1;
struct C_b990_2 {
};
struct C_b990 {
    void f_b990();
    char _0[0x4c8];
    C_b990_2 m4c8;
};
struct C_b990_1 {
    void sub_0fba110(void*);
    char _0[0x470];
    std::__1::mutex m470;
};
void sub_0fb9660();
extern Single<1208>* data_1cc6db8;
void C_b990::f_b990() {
    C_b990_1* x19_1;
    void* x21_1;
    x19_1 = (C_b990_1*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    x21_1 = &m4c8;
    x19_1->m470.lock();
    {
    auto c10_ = [&]() INLINE {
        x19_1->m470.unlock();
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x19_1->sub_0fba110(x21_1);
    c10.on = false;
    }
    x19_1->m470.unlock();
}
}

namespace at_bf00 {
struct C_bf00_0;
struct C_bf00_1;
struct C_bf00_0 {
    void sub_009d3b0();
};
struct C_bf00_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_009d840();
extern char data_1b50000;
extern C_bf00_0 data_1ca1d70;
extern C_bf00_1 data_1cab240;
void f_bf00() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_009d840();
}
}

namespace at_c440 {
void f_c440(void* x0) {
    if (x0) {
        ::operator delete(x0);
        return;
    }
}
}

namespace at_c830 {
struct C_c830;
struct C_c830_1;
struct C_c830_2;
struct C_c830 {
    void f_c830();
    char _0[0x18];
    C_c830_1* m18;
    C_c830_2* m20;
};
struct C_c830_1 {
    virtual void v0();
    virtual void v1();
};
struct C_c830_2 {
    unsigned m0;
};
void C_c830::f_c830() {
    C_c830_1* x0_1 = m18;
    if (x0_1) {
        C_c830_2* x19_1 = m20;
        x0_1->v1();
        x19_1->m0 = x19_1->m0 - 1;
    }
}
}

namespace at_d420 {
struct C_d420_1;
struct C_d420_0;
struct C_d420_1 {
    void sub_0facb80() noexcept;
};
struct C_d420_0 {
    char _0[0x4e0];
    C_d420_1 m4e0;
};
void sub_0fac140();
void sub_0facb00();
extern std::unique_ptr<Single<1760>, void (*)(Single<1760>*)> data_1cc6d98;
void f_d420() {
    ((C_d420_0*)single<1760>(&data_1cc6d98, (void*)sub_0fac140, (void*)sub_0facb00))->m4e0.sub_0facb80();
}
}

namespace at_e5a0 {
struct C_e5a0 {
    void sub_000ff90(unsigned long);
    void f_e5a0(unsigned long x1);
    char _0[0x8];
    unsigned long m8;
    char _10[0x8];
    unsigned long m18;
    float m20;
};
void C_e5a0::f_e5a0(unsigned long x1) {
    C_e5a0* x0_3;
    unsigned long x0_5;
    unsigned long x1_1;
    unsigned long x20_1;
    bool x8_2;
    unsigned long x8_1 = x1 - 1;
    if (x8_1 != 0) {
        x20_1 = x1;
        if ((x8_1 & x1) != 0) {
            x20_1 = (unsigned long)std::__1::__next_prime(x20_1);
        }
    } else {
        x20_1 = 2;
    }
    unsigned long x21_1 = m8;
    unsigned long t4 = x20_1;
    if (t4 > x21_1) {
        x0_3 = this;
        x1_1 = x20_1;
        x0_3->sub_000ff90(x1_1);
        return;
    }
    if (t4 >= x21_1) {
        return;
    }
    if (x21_1 >= 3) {
        x8_2 = (x21_1 - 1 & x21_1) == 0;
    } else {
        x8_2 = 0;
    }
    unsigned long x0_4 = (unsigned long)__builtin_ceilf((float)m18 / m20);
    if (x8_2 != 0) {
        void* x8_3 = (void*)(x0_4 - 1);
        x0_5 = (x0_4 < 2 ? x0_4 : (unsigned long)(1ul << -(unsigned long)(x8_3 ? __builtin_clzl((unsigned long)x8_3) : 64)));
    } else {
        x0_5 = (unsigned long)std::__1::__next_prime(x0_4);
    }
    x1_1 = (x20_1 < x0_5 ? x0_5 : x20_1);
    if (x1_1 >= x21_1) {
        return;
    }
    x0_3 = this;
    x0_3->sub_000ff90(x1_1);
}
}

namespace at_edc0 {
struct C_edc0_0;
struct C_edc0_1;
struct C_edc0_0 {
    C_edc0_0* m0;
    C_edc0_0* m8;
    C_edc0_0* m10;
    unsigned char m18;
};
struct C_edc0_1 {
    unsigned char m0;
};
void f_edc0(void* x0, C_edc0_0* x1) {
    C_edc0_0* t1;
    C_edc0_0* t5;
    C_edc0_0* x10_10;
    C_edc0_1* x10_2;
    C_edc0_0* x10_3;
    C_edc0_0* x10_5;
    C_edc0_0* x10_6;
    C_edc0_0* x10_7;
    C_edc0_0* x10_9;
    C_edc0_0* x11_6;
    C_edc0_0* x12_1;
    C_edc0_1* x12_2;
    C_edc0_0* x12_4;
    C_edc0_0* x8_3;
    C_edc0_0* x8_4;
    C_edc0_0* x8_5;
    C_edc0_0* x9_1;
    C_edc0_0* x9_4;
    C_edc0_0* x9_6;
    t1 = x1;
    x1->m18 = (void*)t1 == (void*)x0;
    if ((void*)t1 == (void*)x0) {
        goto Lee1c;
    }
Ledd4:;
    x9_1 = x1->m10;
    x10_2 = &(*(C_edc0_1*)((char*)x9_1 + 24));
    if (x10_2->m0 != 0) {
        goto Lee1c;
    }
n2:;
    x8_3 = x9_1->m10;
    x12_1 = x8_3->m0;
    if (x12_1 == x9_1) {
        goto Lee78;
    }
n3:;
    if (!x12_1) {
        goto Lee20;
    }
n4:;
    x12_2 = &(*(C_edc0_1*)((char*)x12_1 + 24));
    if (x12_2->m0 != 0) {
        goto Lee20;
    }
Lee00:;
    t5 = x8_3;
    x1 = x8_3;
    x10_2->m0 = 1;
    x8_3->m18 = (void*)t5 == (void*)x0;
    x12_2->m0 = 1;
    if ((void*)t5 != (void*)x0) {
        goto Ledd4;
    }
Lee1c:;
    return;
Lee20:;
    if (x9_1->m0 == x1) {
        goto Lef1c;
    }
Lee2c:;
    x10_2->m0 = 1;
    x9_4 = x8_3->m8;
    x8_3->m18 = 0;
    x10_3 = x9_4->m0;
    x8_3->m8 = x10_3;
    if (!x10_3) {
        goto Lee4c;
    }
n8:;
    x10_3->m10 = x8_3;
Lee4c:;
    x9_4->m10 = x8_3->m10;
    x10_5 = x8_3->m10;
    *(C_edc0_0**)((char*)x10_5 + (unsigned long)(x10_5->m0 == x8_3 ? 0 : 8)) = x9_4;
    x9_4->m0 = x8_3;
    x8_3->m10 = x9_4;
    return;
Lee78:;
    x12_4 = x8_3->m8;
    if (x12_4) {
        goto Lef60;
    }
Lee80:;
    if (x9_1->m0 == x1) {
        goto Leed0;
    }
n10:;
    x10_6 = x9_1->m8;
    x11_6 = x10_6->m0;
    x9_1->m8 = x11_6;
    if (!x11_6) {
        goto Leea4;
    }
n11:;
    x11_6->m10 = x9_1;
    x8_3 = x9_1->m10;
Leea4:;
    x10_6->m10 = x8_3;
    x8_4 = x9_1->m10;
    *(C_edc0_0**)((char*)x8_4 + (unsigned long)(x8_4->m0 == x9_1 ? 0 : 8)) = x10_6;
    x10_6->m0 = x9_1;
    x9_1->m10 = x10_6;
    x8_3 = x10_6->m10;
    x10_2 = &(*(C_edc0_1*)((char*)x10_6 + 24));
Leed0:;
    x10_2->m0 = 1;
    x9_6 = x8_3->m0;
    x8_3->m18 = 0;
    x10_7 = x9_6->m8;
    x8_3->m0 = x10_7;
    if (!x10_7) {
        goto Leef0;
    }
n12:;
    x10_7->m10 = x8_3;
Leef0:;
    x9_6->m10 = x8_3->m10;
    x10_9 = x8_3->m10;
    *(C_edc0_0**)((char*)x10_9 + (unsigned long)(x10_9->m0 == x8_3 ? 0 : 8)) = x9_6;
    x9_6->m8 = x8_3;
    x8_3->m10 = x9_6;
    return;
Lef1c:;
    x10_10 = x1->m8;
    x9_1->m0 = x10_10;
    if (!x10_10) {
        goto Lef30;
    }
n13:;
    x10_10->m10 = x9_1;
    x8_3 = x9_1->m10;
Lef30:;
    x1->m10 = x8_3;
    x8_5 = x9_1->m10;
    *(C_edc0_0**)((char*)x8_5 + (unsigned long)(x8_5->m0 == x9_1 ? 0 : 8)) = x1;
    x1->m8 = x9_1;
    x9_1->m10 = x1;
    x8_3 = x1->m10;
    x10_2 = &(*(C_edc0_1*)((char*)x1 + 24));
    goto Lee2c;
Lef60:;
    x12_2 = &(*(C_edc0_1*)((char*)x12_4 + 24));
    if (x12_2->m0 == 0) {
        goto Lee00;
    }
    goto Lee80;
}
}

}
// family 0x00001f0 _ZN3per6at_1f05f_1f0Ev
// family 0x0000200 _ZN3per6at_2005f_200Ev
// family 0x0001b90 _ZN3per7at_1b906f_1b90Ev
// family 0x0004e00 _ZN3per7at_4e006f_4e00Ev
// family 0x0004ed0 _ZN3per7at_4ed06f_4ed0Ev
// family 0x0004f70 _ZN3per7at_4f706f_4f70Ev
// family 0x0004f90 _ZN3per7at_4f906f_4f90Ev
// family 0x0004fb0 _ZN3per7at_4fb06f_4fb0Ev
// family 0x0005010 _ZN3per7at_50106f_5010Ev
// family 0x00050a0 _ZN3per7at_50a06f_50a0Ev
// family 0x0005100 _ZN3per7at_51006f_5100Ev
// family 0x0005120 _ZN3per7at_51206f_5120Ev
// family 0x0005160 _ZN3per7at_51606f_5160Ev
// family 0x0005180 _ZN3per7at_51806f_5180Ev
// family 0x00051c0 _ZN3per7at_51c06f_51c0Ev
// family 0x0005270 _ZN3per7at_52706f_5270Ev
// family 0x0005320 _ZN3per7at_53206C_53206f_5320Ev
// family 0x0005350 _ZN3per7at_53506f_5350Ev
// family 0x0005390 _ZN3per7at_53906f_5390EPv
// family 0x00053b0 _ZN3per7at_53b06C_53b06f_53b0Ev
// family 0x0005430 _ZN3per7at_54306C_54306f_5430Ev
// family 0x00054b0 _ZN3per7at_54b06f_54b0EPv
// family 0x00054d0 _ZN3per7at_54d06f_54d0Emm
// family 0x0005520 _ZN3per7at_55206f_5520EPvS1_
// family 0x0005540 _ZN3per7at_55406f_5540EPvS1_
// family 0x0006d10 _ZN3per7at_6d106C_6d106f_6d10Ev
// family 0x0006d60 _ZN3per7at_6d606C_6d606f_6d60Ev
// family 0x0006dc0 _ZN3per7at_6dc06C_6dc06f_6dc0EPNS0_8C_6dc0_1E
// family 0x0006e00 _ZN3per7at_6e006C_6e006f_6e00Ev
// family 0x0006e50 _ZN3per7at_6e506C_6e506f_6e50Ev
// family 0x0007040 _ZN3per7at_70406C_70406f_7040Ev
// family 0x00070b0 _ZN3per7at_70b06C_70b06f_70b0Ev
// family 0x0007120 _ZN3per7at_71206C_71206f_7120Ev
// family 0x00076c0 _ZN3per7at_76c06f_76c0EPvS1_
// family 0x0007af0 _ZN3per7at_7af06C_7af06f_7af0Ev
// family 0x0007b40 _ZN3per7at_7b406C_7b406f_7b40Ev
// family 0x0007b80 _ZN3per7at_7b806C_7b806f_7b80Ev
// family 0x0007c40 _ZN3per7at_7c406C_7c406f_7c40Ev
// family 0x0007c90 _ZN3per7at_7c906C_7c906f_7c90Ev
// family 0x0007ce0 _ZN3per7at_7ce06f_7ce0EPNS0_8C_7ce0_0E
// family 0x0007d60 _ZN3per7at_7d606C_7d606f_7d60Ev
// family 0x0007fb0 _ZN3per7at_7fb06C_7fb06f_7fb0Ev
// family 0x0008480 _ZN3per7at_84806f_8480EPNS0_8C_8480_1E
// family 0x0008680 _ZN3per7at_86806C_86806f_8680Ev
// family 0x0009010 _ZN3per7at_90106C_90106f_9010Ev
// family 0x000a910 _ZN3per7at_a9106f_a910Ev
// family 0x000b990 _ZN3per7at_b9906C_b9906f_b990Ev
// family 0x000bf00 _ZN3per7at_bf006f_bf00Ev
// family 0x000c440 _ZN3per7at_c4406f_c440EPv
// family 0x000c830 _ZN3per7at_c8306C_c8306f_c830Ev
// family 0x000d420 _ZN3per7at_d4206f_d420Ev
// family 0x000e5a0 _ZN3per7at_e5a06C_e5a06f_e5a0Em
// family 0x000edc0 _ZN3per7at_edc06f_edc0EPvPNS0_8C_edc0_0E
