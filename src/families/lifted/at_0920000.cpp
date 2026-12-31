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
#include "actor/copies.h"
#include "actor/length.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace nfp { struct AmiiboSettingsStartParam; struct ApplicationAreaCreateInfo; struct CommonInfo; struct DeviceHandle; struct ModelInfo; struct RegisterInfo; struct TagInfo; }}
namespace nn { namespace os { struct EventType; struct SystemEventType; struct ThreadType; }}
namespace nn { namespace nfp {
IMPORT unsigned GetDeviceState(nn::nfp::DeviceHandle const&) noexcept;
IMPORT void AttachAvailabilityChangeEvent(nn::os::SystemEventType*) noexcept;
IMPORT void Finalize() noexcept;
IMPORT void Initialize() noexcept;
IMPORT void* AttachActivateEvent(nn::os::SystemEventType*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* AttachDeactivateEvent(nn::os::SystemEventType*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* CreateApplicationArea(nn::nfp::DeviceHandle const&, nn::nfp::ApplicationAreaCreateInfo const&) noexcept;
IMPORT void* Flush(nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* GetApplicationArea(void*, unsigned long*, nn::nfp::DeviceHandle const&, unsigned long) noexcept;
IMPORT void* GetCommonInfo(nn::nfp::CommonInfo*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* GetModelInfo(nn::nfp::ModelInfo*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* GetNpadId(unsigned int*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* GetRegisterInfo(nn::nfp::RegisterInfo*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* GetTagInfo(nn::nfp::TagInfo*, nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* ListDevices(nn::nfp::DeviceHandle*, int*, int) noexcept;
IMPORT void* OpenApplicationArea(nn::nfp::DeviceHandle const&, unsigned int) noexcept;
IMPORT void* Restore(nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* SetApplicationArea(nn::nfp::DeviceHandle const&, void const*, unsigned long) noexcept;
IMPORT void* StartDetection(nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* StartGameDataEraser(nn::nfp::DeviceHandle*, nn::nfp::AmiiboSettingsStartParam const&, nn::nfp::TagInfo const&) noexcept;
IMPORT void* StartNicknameAndOwnerSettings(nn::nfp::DeviceHandle*, bool*, nn::nfp::RegisterInfo*, nn::nfp::AmiiboSettingsStartParam const&, nn::nfp::TagInfo const&) noexcept;
IMPORT void* StartRestorer(nn::nfp::DeviceHandle*, nn::nfp::AmiiboSettingsStartParam const&, nn::nfp::TagInfo const&) noexcept;
IMPORT void* StopDetection(nn::nfp::DeviceHandle const&) noexcept;
IMPORT void* Unmount(nn::nfp::DeviceHandle const&) noexcept;
}}
namespace nn { namespace os {
IMPORT unsigned TryWaitEvent(nn::os::EventType*) noexcept;
IMPORT void DestroySystemEvent(nn::os::SystemEventType*) noexcept;
IMPORT void DestroyThread(nn::os::ThreadType*) noexcept;
IMPORT void FinalizeEvent(nn::os::EventType*) noexcept;
IMPORT void SignalEvent(nn::os::EventType*) noexcept;
IMPORT void WaitThread(nn::os::ThreadType*) noexcept;
}}
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_920040 {
struct C_920040_0 {
    char _0[0x70c];
    int m70c;
};
void sub_0920c10(void*);
unsigned lib__ZN2nn2os20TimedWaitSystemEventEPNS0_15SystemEventTypeENS_8TimeSpanE(unsigned long, unsigned) __asm__("_ZN2nn2os20TimedWaitSystemEventEPNS0_15SystemEventTypeENS_8TimeSpanE");
void f_920040(C_920040_0* x0) {
    if (lib__ZN2nn2os20TimedWaitSystemEventEPNS0_15SystemEventTypeENS_8TimeSpanE((long)x0->m70c * 48 + (unsigned long)x0 + 2240, 100000) >> 0 & 1) {
        sub_0920c10(x0);
        return;
    }
}
}

namespace at_920140 {
struct C_920140_1;
struct C_920140_2;
struct C_920140;
struct C_920140_1 {
    void sub_091f390(unsigned);
};
struct C_920140_2 {
};
struct C_920140 {
    void f_920140();
    char _0[0x10];
    C_920140_1 m10;
    char _11[0x65f];
    C_920140_2 m670;
    char _671[0x5e7];
    unsigned mc58;
    char _c5c[0x64];
    unsigned char mcc0;
    char _cc1[0x3];
    unsigned mcc4;
};
void C_920140::f_920140() {
    if (nn::os::TryWaitEvent((nn::os::EventType*)&m670) >> 0 & 1) {
        if (mc58 - 1 >= 2) {
            m10.sub_091f390(24);
            if (mc58 == 3) {
                mcc4 = 49267;
            } else {
                mcc4 = 32883;
                mcc0 = 2;
            }
            return;
        } else {
            m10.sub_091f390(9);
            return;
        }
    }
}
}

namespace at_9206a0 {
struct C_9206a0_1;
struct C_9206a0;
struct C_9206a0_1 {
    void sub_091f390(unsigned);
};
struct C_9206a0 {
    void f_9206a0();
    char _0[0x10];
    C_9206a0_1 m10;
};
void C_9206a0::f_9206a0() {
    m10.sub_091f390(5);
}
}

namespace at_9206c0 {
struct C_9206c0_2;
struct C_9206c0_3;
struct C_9206c0;
struct C_9206c0_1;
struct C_9206c0_2 {
    void sub_091f390(unsigned);
};
struct C_9206c0_3 {
};
struct C_9206c0 {
    void f_9206c0();
    char _0[0x10];
    C_9206c0_2 m10;
    char _11[0x65f];
    C_9206c0_3 m670;
    char _671[0x659];
    unsigned char mcca;
};
struct C_9206c0_1 {
    unsigned m0;
};
extern C_9206c0_1 data_1cb3278;
void C_9206c0::f_9206c0() {
    if (nn::os::TryWaitEvent((nn::os::EventType*)&m670) >> 0 & 1) {
        mcca = (data_1cb3278.m0 == 0 ? 0 : 2);
        m10.sub_091f390(5);
        return;
    }
}
}

namespace at_9207d0 {
struct C_9207d0_4;
struct C_9207d0_5;
struct C_9207d0;
struct C_9207d0_1;
struct C_9207d0_2;
struct C_9207d0_3;
struct C_9207d0_6;
struct C_9207d0_4 {
    void sub_091f390(unsigned);
};
struct C_9207d0_5 {
};
struct C_9207d0 {
    void sub_091f3d0();
    void f_9207d0();
    char _0[0x10];
    C_9207d0_4 m10;
    char _11[0x65f];
    C_9207d0_5 m670;
    char _671[0x627];
    C_9207d0_1* mc98;
};
struct C_9207d0_1 {
    char _0[0x28];
    unsigned char m28;
};
struct C_9207d0_2 {
    C_9207d0_6* m0;
};
struct C_9207d0_3 {
    void* m0;
};
struct C_9207d0_6 {
    char _0[0x8];
    void* m8;
};
extern C_9207d0_2 data_1cb2e20;
extern C_9207d0_3 data_1cb3470;
void C_9207d0::f_9207d0() {
    if (nn::os::TryWaitEvent((nn::os::EventType*)&m670) >> 0 & 1) {
        void* x0_3 = data_1cb3470.m0;
        if (x0_3) {
            ((void (*)(unsigned long))data_1cb2e20.m0->m8)((unsigned long)x0_3);
            data_1cb3470.m0 = nullptr;
        }
        nn::os::FinalizeEvent((nn::os::EventType*)&m670);
        m10.sub_091f390(25);
        sub_091f3d0();
        C_9207d0_1* x20_2 = mc98;
        mc98 = nullptr;
        if (x20_2) {
            if (x20_2->m28 != 0) {
                nn::os::DestroySystemEvent((nn::os::SystemEventType*)x20_2);
            }
            ::operator delete(x20_2);
            return;
        }
        return;
    }
}
}

namespace at_920870 {
struct C_920870_1;
struct C_920870;
struct C_920870_1 {
    void sub_091f390(unsigned);
};
struct C_920870 {
    void f_920870();
    char _0[0x10];
    C_920870_1 m10;
    char _11[0xcaf];
    unsigned char mcc0;
};
void C_920870::f_920870() {
    if (mcc0 == 2) {
        m10.sub_091f390(2);
        return;
    }
    m10.sub_091f390(5);
}
}

namespace at_920900 {
struct C_920900_3;
struct C_920900;
struct C_920900_1;
struct C_920900_2;
struct C_920900_3 {
    void sub_091f390(unsigned);
};
struct C_920900 {
    void f_920900();
    char _0[0x10];
    C_920900_3 m10;
    char _11[0x63f];
    C_920900_1* m650;
};
struct C_920900_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_920900_2 {
    void* m0;
};
C_920900_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_920900::f_920900() {
    C_920900_1* x0_1 = m650;
    if (x0_1) {
        x0_1->v6();
        m10.sub_091f390(13);
        return;
    }
    C_920900_2* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_920c80 {
struct C_920c80_0;
struct C_920c80_1;
struct C_920c80_2;
struct C_920c80_0 {
    void sub_091f390(unsigned);
};
struct C_920c80_1 {
    unsigned m0;
};
struct C_920c80_2 {
    unsigned char m0;
};
void sub_0920cd0();
extern C_920c80_0 data_1cb9fd0;
extern C_920c80_1 data_1cb9fd8;
extern C_920c80_2 data_1cb9fdd;
void f_920c80() {
    if (data_1cb9fdd.m0 == 255) {
        data_1cb9fd0.sub_091f390(0);
    }
    sub_0920cd0();
    data_1cb9fd8.m0 = data_1cb9fd8.m0 + 1;
}
}

namespace at_920d60 {
struct C_920d60_0;
struct C_920d60_1;
struct C_920d60_2;
struct C_920d60_7;
struct C_920d60_3;
struct C_920d60_4;
struct C_920d60_5;
struct C_920d60_6;
struct C_920d60_0 {
    void* m0;
    char _8[0x4];
    int mc;
};
struct C_920d60_1 {
    char _0[0x28];
    unsigned char m28;
};
struct C_920d60_2 {
    C_920d60_0* m0;
};
struct C_920d60_7 {
};
struct C_920d60_3 {
    void sub_091f390(unsigned);
    char _0[0x660];
    C_920d60_7 m660;
};
struct C_920d60_4 {
    unsigned char m0;
};
struct C_920d60_5 {
    char _0[0x628];
    C_920d60_1* m628;
};
struct C_920d60_6 {
    C_920d60_1* m0;
};
void sub_09222a0();
void sub_09224d0(void*, void*);
void lib__ZN2nn2os15InitializeEventEPNS0_9EventTypeEbNS0_14EventClearModeE(void*, unsigned, unsigned) __asm__("_ZN2nn2os15InitializeEventEPNS0_9EventTypeEbNS0_14EventClearModeE");
void lib_operator_delete(void*) __asm__("operator delete");
C_920d60_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1bdb328;
extern C_920d60_0 data_1cb2e20;
extern C_920d60_2 data_1cb3470;
extern C_920d60_3 data_1cb9fd0;
extern C_920d60_4 data_1cb9fdd;
extern C_920d60_5 data_1cba630;
extern C_920d60_6 data_1cbac58;
void f_920d60() {
    if (data_1cb9fdd.m0 != 0) {
        return;
    }
    lib__ZN2nn2os15InitializeEventEPNS0_9EventTypeEbNS0_14EventClearModeE(&data_1cba630, 0, 1);
    sub_09222a0();
    data_1cb2e20.m0 = &data_1bdb328;
    data_1cb3470.m0 = &data_1cb2e20;
    unsigned long x8_6 = (long)data_1cb2e20.mc;
    data_1cb2e20.mc = (unsigned)x8_6 + 1;
    *(unsigned*)((char*)((char*)&data_1cb2e20 + (x8_6 << 2)) + 16) = 1;
    C_920d60_1* x0_3 = (C_920d60_1*)::operator new(48);
    C_920d60_1* x20_2 = data_1cba630.m628;
    x0_3->m28 = 0;
    data_1cba630.m628 = x0_3;
    if (x20_2) {
        if (x20_2->m28 != 0) {
            nn::os::DestroySystemEvent((nn::os::SystemEventType*)x20_2);
        }
        ::operator delete(x20_2);
        x0_3 = data_1cbac58.m0;
    }
    unsigned long x8_10 = (long)data_1cb2e20.mc;
    data_1cb2e20.mc = (unsigned)x8_10 + 1;
    *(unsigned*)((char*)((char*)&data_1cb2e20 + (x8_10 << 2)) + 16) = 25;
    *(C_920d60_1**)((char*)((char*)&data_1cb2e20 + (x8_10 << 6)) + 80) = x0_3;
    sub_09224d0(&data_1cb2e20, &data_1cb9fd0.m660);
    data_1cb9fd0.sub_091f390(1);
}
}

namespace at_920e60 {
struct C_920e60_0;
struct C_920e60_1;
struct C_920e60_2;
struct C_920e60_5;
struct C_920e60_3;
struct C_920e60_4;
struct C_920e60_0 {
    C_920e60_4* m0;
};
struct C_920e60_1 {
    int m0;
};
struct C_920e60_2 {
    unsigned long m0;
};
struct C_920e60_5 {
};
struct C_920e60_3 {
    char _0[0x660];
    C_920e60_5 m660;
    char _661[0x661];
    unsigned char mcc2;
};
struct C_920e60_4 {
    void* m0;
};
void sub_091f390(void*, unsigned);
void sub_09224d0(unsigned long, void*);
void sub_0922510(unsigned long);
extern C_920e60_0 data_1cb2e20;
extern C_920e60_1 data_1cb2e2c;
extern C_920e60_2 data_1cb3470;
extern C_920e60_3 data_1cb9fd0;
void f_920e60() {
    unsigned long x19_1 = data_1cb3470.m0;
    if (((unsigned (*)(unsigned long))data_1cb2e20.m0->m0)(x19_1) >> 0 & 1) {
        sub_0922510(x19_1);
    }
    unsigned long x9_1 = (long)data_1cb2e2c.m0;
    data_1cb2e2c.m0 = (unsigned)x9_1 + 1;
    *(unsigned*)((char*)(x19_1 + (x9_1 << 2)) + 16) = 2;
    sub_09224d0(x19_1, &data_1cb9fd0.m660);
    data_1cb9fd0.mcc2 = 1;
    sub_091f390(&data_1cb9fd0, 23);
}
}

namespace at_920ee0 {
struct C_920ee0_0;
struct C_920ee0_1;
struct C_920ee0_2;
struct C_920ee0_6;
struct C_920ee0_7;
struct C_920ee0_5;
struct C_920ee0_3;
struct C_920ee0_4;
struct C_920ee0_0 {
    char _0[0x50];
    void* m50;
    void* m58;
    unsigned m60;
};
struct C_920ee0_1 {
    int m0;
};
struct C_920ee0_2 {
    unsigned long m0;
};
struct C_920ee0_6 {
};
struct C_920ee0_7 {
};
struct C_920ee0_5 {
};
struct C_920ee0_3 {
    void sub_091f390(unsigned);
    char _0[0x660];
    C_920ee0_5 m660;
    char _661[0x27];
    unsigned char m688;
    char _689[0x3];
    C_920ee0_6 m68c;
    char _68d[0x6b];
    C_920ee0_7 m6f8;
    char _6f9[0x5b7];
    unsigned char mcb0;
};
struct C_920ee0_4 {
    unsigned char m0;
};
void sub_09224d0(unsigned long, void*);
extern C_920ee0_1 data_1cb2e2c;
extern __attribute__((aligned(8))) C_920ee0_2 data_1cb3470;
extern C_920ee0_3 data_1cb9fd0;
extern C_920ee0_4 data_1cb9fdd;
void f_920ee0() {
    if (data_1cb9fdd.m0 == 2) {
        unsigned long x0_1 = data_1cb3470.m0;
        unsigned long x10_1 = (long)data_1cb2e2c.m0;
        data_1cb9fd0.mcb0 = 0;
        data_1cb9fd0.m688 = 0;
        data_1cb2e2c.m0 = (unsigned)x10_1 + 1;
        *(unsigned*)((char*)(x0_1 + (x10_1 << 2)) + 16) = 3;
        C_920ee0_0* x9_3 = (C_920ee0_0*)((char*)x0_1 + (x10_1 << 6));
        x9_3->m50 = &data_1cb9fd0.m68c;
        x9_3->m58 = &data_1cb9fd0.m6f8;
        x9_3->m60 = 9;
        sub_09224d0(x0_1, &data_1cb9fd0.m660);
        data_1cb9fd0.sub_091f390(3);
        return;
    }
}
}

namespace at_921160 {
struct C_921160_0;
struct C_921160_1;
struct C_921160_2;
struct C_921160_3;
struct C_921160_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_921160_1 {
    void sub_0921240();
    void* m0;
    C_921160_2* m8;
    char _10[0x10];
    C_921160_0* m20;
    char _28[0x8];
};
struct C_921160_2 {
    char _0[0xc48];
    void* mc48;
    char _c50[0x70];
    unsigned char mcc0;
    char _cc1[0x8];
    unsigned char mcc9;
    char _cca[0xa];
    unsigned char mcd4;
};
struct C_921160_3 {
    unsigned char m0;
};
extern char data_1bdb298;
extern C_921160_2 data_1cb9fc0;
extern C_921160_3 data_1cb9fdd;
void f_921160(void* x0) {
    C_921160_0* x0_3p;
    C_921160_1 fr0;
    if (data_1cb9fdd.m0 == 5) {
        (unsigned long)__builtin_memcpy(data_1cb9fc0.mc48, x0, 216);
        data_1cb9fc0.mcc0 = 0;
        data_1cb9fc0.mcc9 = 1;
        data_1cb9fc0.mcd4 = 1;
        fr0.m0 = &data_1bdb298;
        fr0.m8 = &data_1cb9fc0;
        fr0.m20 = (C_921160_0*)&fr0;
        {
        auto c6_ = [&]() INLINE {
            C_921160_0* x0_5pe = fr0.m20;
            if ((void*)&fr0 == (void*)x0_5pe) {
                x0_5pe->v4();
            } else {
                if (x0_5pe) {
                    x0_5pe->v5();
                }
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        fr0.sub_0921240();
        c6.on = false;
        }
        x0_3p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3p) {
            x0_3p->v4();
        } else {
            if (x0_3p) {
                x0_3p->v5();
            }
        }
    }
}
}

namespace at_921240 {
struct C_921240_0;
struct C_921240_1;
struct C_921240_2;
struct C_921240_3;
struct C_921240_0 {
    virtual void v0();
    virtual void v1();
    virtual C_921240_1* v2();
    virtual void v3(void*);
};
struct C_921240_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_921240_2 {
    char _0[0x20];
    C_921240_1* m20;
    char _28[0x8];
};
struct C_921240_3 {
    char _0[0x20];
    C_921240_0* m20;
};
void sub_0921010(unsigned, void*);
void f_921240(C_921240_3* x0) {
    C_921240_0* x0_1;
    C_921240_1* x0_3p;
    C_921240_2 fr0;
    x0_1 = x0->m20;
    if (x0_1) {
        if ((void*)x0 == (void*)x0_1) {
            fr0.m20 = (C_921240_1*)&fr0;
            x0_1->v3(&fr0);
        } else {
            fr0.m20 = x0_1->v2();
        }
    } else {
        fr0.m20 = nullptr;
    }
    auto cw_ = [&]() INLINE {
        C_921240_1* x0_6pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6pe) {
            x0_6pe->v4();
        } else {
            if (x0_6pe) {
                x0_6pe->v5();
            }
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0921010(13, &fr0);
    cw.on = false;
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_921520 {
struct C_921520_0;
struct C_921520_1;
struct C_921520_2;
struct C_921520_3;
struct C_921520_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_921520_1 {
    void sub_0921240();
    void* m0;
    C_921520_2* m8;
    char _10[0x10];
    C_921520_0* m20;
    char _28[0x8];
};
struct C_921520_2 {
    char _0[0xc48];
    void* mc48;
    char _c50[0x70];
    unsigned char mcc0;
    char _cc1[0x8];
    unsigned char mcc9;
};
struct C_921520_3 {
    unsigned char m0;
};
extern char data_1bdb2e0;
extern C_921520_2 data_1cb9fc0;
extern C_921520_3 data_1cbac94;
void f_921520(void* x0) {
    void* x0_1;
    C_921520_0* x0_3p;
    C_921520_1 fr0;
    x0_1 = data_1cb9fc0.mc48;
    data_1cb9fc0.mcc9 = 1;
    data_1cb9fc0.mcc0 = 0;
    (unsigned long)__builtin_memcpy(x0_1, x0, 216);
    fr0.m0 = &data_1bdb2e0;
    fr0.m8 = &data_1cb9fc0;
    fr0.m20 = (C_921520_0*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_921520_0* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr0.sub_0921240();
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    data_1cbac94.m0 = 1;
}
}

namespace at_9218c0 {
void* f_9218c0() {
    nn::nfp::Initialize();
    return nullptr;
}
}

namespace at_9218e0 {
void* f_9218e0() {
    nn::nfp::Finalize();
    return nullptr;
}
}

namespace at_921900 {
struct C_921900 {
    unsigned long f_921900();
    void* m0;
    void* m8;
    unsigned m10;
};
unsigned long C_921900::f_921900() {
    return (unsigned long)nn::nfp::ListDevices((nn::nfp::DeviceHandle*)m0, (int*)m8, m10) & 0xffffffff;
}
}

namespace at_921930 {
struct C_921930 {
    unsigned long f_921930();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
unsigned long C_921930::f_921930() {
    unsigned long x0_2 = (unsigned long)nn::nfp::GetNpadId((unsigned int*)m18, *(nn::nfp::DeviceHandle const*)m0);
    if ((unsigned)x0_2 == 0) {
        x0_2 = (unsigned long)nn::nfp::AttachActivateEvent((nn::os::SystemEventType*)m8, *(nn::nfp::DeviceHandle const*)m0);
        if ((unsigned)x0_2 == 0) {
            x0_2 = (unsigned long)nn::nfp::AttachDeactivateEvent((nn::os::SystemEventType*)m10, *(nn::nfp::DeviceHandle const*)m0);
        }
    }
    return x0_2 & 0xffffffff;
}
}

namespace at_921980 {
struct C_921980 {
    unsigned long f_921980();
    void* m0;
};
unsigned long C_921980::f_921980() {
    return (unsigned long)nn::nfp::StartDetection(*(nn::nfp::DeviceHandle const*)m0) & 0xffffffff;
}
}

namespace at_9219a0 {
struct C_9219a0 {
    unsigned long f_9219a0();
    void* m0;
};
unsigned long C_9219a0::f_9219a0() {
    return (unsigned long)nn::nfp::StopDetection(*(nn::nfp::DeviceHandle const*)m0) & 0xffffffff;
}
}

namespace at_9219c0 {
struct C_9219c0 {
    unsigned long f_9219c0();
    void* m0;
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) noexcept __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
unsigned long lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE(void*, unsigned) noexcept __asm__("_ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE");
unsigned long C_9219c0::f_9219c0() {
    unsigned long x0_11;
    unsigned long x0_2;
    unsigned long x20_2;
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE(m0, 0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921aa0;
    }
n1:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE(m0, 0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921aa0;
    }
n2:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE(m0, 0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921aa0;
    }
n3:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE(m0, 0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921aa0;
    }
n4:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_11 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeE(m0, 0);
    x20_2 = x0_11 & 0xffffffff;
    if ((x0_11 & 4190719) != 45171) {
        goto L921aa4;
    }
n5:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    goto L921aa4;
L921aa0:;
    x20_2 = x0_2 & 0xffffffff;
L921aa4:;
    return x20_2;
}
}

namespace at_921ac0 {
struct C_921ac0 {
    unsigned long f_921ac0();
    void* m0;
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) noexcept __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
unsigned long lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(void*, unsigned, unsigned) noexcept __asm__("_ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE");
unsigned long C_921ac0::f_921ac0() {
    unsigned long x0_11;
    unsigned long x0_2;
    unsigned long x20_2;
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 2);
    if ((x0_2 & 4190719) != 45171) {
        goto L921bb4;
    }
n1:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 2);
    if ((x0_2 & 4190719) != 45171) {
        goto L921bb4;
    }
n2:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 2);
    if ((x0_2 & 4190719) != 45171) {
        goto L921bb4;
    }
n3:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 2);
    if ((x0_2 & 4190719) != 45171) {
        goto L921bb4;
    }
n4:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_11 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 2);
    x20_2 = x0_11 & 0xffffffff;
    if ((x0_11 & 4190719) != 45171) {
        goto L921bb8;
    }
n5:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    goto L921bb8;
L921bb4:;
    x20_2 = x0_2 & 0xffffffff;
L921bb8:;
    return x20_2;
}
}

namespace at_921bd0 {
struct C_921bd0 {
    unsigned long f_921bd0();
    void* m0;
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) noexcept __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
unsigned long lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(void*, unsigned, unsigned) noexcept __asm__("_ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE");
unsigned long C_921bd0::f_921bd0() {
    unsigned long x0_11;
    unsigned long x0_2;
    unsigned long x20_2;
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 1);
    if ((x0_2 & 4190719) != 45171) {
        goto L921cc4;
    }
n1:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 1);
    if ((x0_2 & 4190719) != 45171) {
        goto L921cc4;
    }
n2:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 1);
    if ((x0_2 & 4190719) != 45171) {
        goto L921cc4;
    }
n3:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 1);
    if ((x0_2 & 4190719) != 45171) {
        goto L921cc4;
    }
n4:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_11 = (unsigned long)lib__ZN2nn3nfp5MountERKNS0_12DeviceHandleENS0_9ModelTypeENS0_11MountTargetE(m0, 0, 1);
    x20_2 = x0_11 & 0xffffffff;
    if ((x0_11 & 4190719) != 45171) {
        goto L921cc8;
    }
n5:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    goto L921cc8;
L921cc4:;
    x20_2 = x0_2 & 0xffffffff;
L921cc8:;
    return x20_2;
}
}

namespace at_921ce0 {
struct C_921ce0 {
    unsigned long f_921ce0();
    void* m0;
};
unsigned long C_921ce0::f_921ce0() {
    return (unsigned long)nn::nfp::Unmount(*(nn::nfp::DeviceHandle const*)m0) & 0xffffffff;
}
}

namespace at_921d00 {
struct C_921d00 {
    unsigned long sub_0921de0();
    unsigned long f_921d00();
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
unsigned long C_921d00::f_921d00() {
    unsigned long x0_1;
    unsigned long x0_10;
    unsigned long x19_2;
    x0_1 = sub_0921de0();
    if ((x0_1 & 4190719) != 45171) {
        goto L921dc8;
    }
n1:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_1 = sub_0921de0();
    if ((x0_1 & 4190719) != 45171) {
        goto L921dc8;
    }
n2:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_1 = sub_0921de0();
    if ((x0_1 & 4190719) != 45171) {
        goto L921dc8;
    }
n3:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_1 = sub_0921de0();
    if ((x0_1 & 4190719) != 45171) {
        goto L921dc8;
    }
n4:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_10 = sub_0921de0();
    x19_2 = x0_10 & 0xffffffff;
    if ((x0_10 & 4190719) != 45171) {
        goto L921dcc;
    }
n5:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    goto L921dcc;
L921dc8:;
    x19_2 = x0_1 & 0xffffffff;
L921dcc:;
    return x19_2;
}
}

namespace at_921de0 {
struct C_921de0;
struct C_921de0_1;
struct C_921de0 {
    unsigned long f_921de0();
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
};
struct C_921de0_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
unsigned long C_921de0::f_921de0() {
    C_921de0_1 fr0;
    fr0.m0 = m8;
    fr0.m8 = m10;
    fr0.m4 = m18;
    return (unsigned long)nn::nfp::CreateApplicationArea(*(nn::nfp::DeviceHandle const*)m0, *(nn::nfp::ApplicationAreaCreateInfo const*)&fr0) & 0xffffffff;
}
}

namespace at_921e20 {
struct C_921e20 {
    unsigned long f_921e20();
    void* m0;
    unsigned m8;
};
unsigned long C_921e20::f_921e20() {
    return (unsigned long)nn::nfp::OpenApplicationArea(*(nn::nfp::DeviceHandle const*)m0, m8) & 0xffffffff;
}
}

namespace at_921e50 {
struct C_921e50 {
    unsigned long f_921e50();
    void* m0;
    void* m8;
    void* m10;
    unsigned m18;
};
unsigned long C_921e50::f_921e50() {
    return (unsigned long)nn::nfp::GetApplicationArea(m0, (unsigned long*)m8, *(nn::nfp::DeviceHandle const*)m10, m18) & 0xffffffff;
}
}

namespace at_921e80 {
struct C_921e80 {
    unsigned long f_921e80();
    void* m0;
    void* m8;
    unsigned m10;
};
unsigned long C_921e80::f_921e80() {
    return (unsigned long)nn::nfp::SetApplicationArea(*(nn::nfp::DeviceHandle const*)m0, (void const*)m8, m10) & 0xffffffff;
}
}

namespace at_921eb0 {
struct C_921eb0 {
    unsigned long f_921eb0();
    void* m0;
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) noexcept __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
unsigned long C_921eb0::f_921eb0() {
    unsigned long x0_11;
    unsigned long x0_2;
    unsigned long x20_2;
    x0_2 = (unsigned long)nn::nfp::Flush(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921f7c;
    }
n1:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)nn::nfp::Flush(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921f7c;
    }
n2:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)nn::nfp::Flush(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921f7c;
    }
n3:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)nn::nfp::Flush(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L921f7c;
    }
n4:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_11 = (unsigned long)nn::nfp::Flush(*(nn::nfp::DeviceHandle const*)m0);
    x20_2 = x0_11 & 0xffffffff;
    if ((x0_11 & 4190719) != 45171) {
        goto L921f80;
    }
n5:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    goto L921f80;
L921f7c:;
    x20_2 = x0_2 & 0xffffffff;
L921f80:;
    return x20_2;
}
}

namespace at_921fa0 {
struct C_921fa0 {
    unsigned long f_921fa0();
    void* m0;
};
void lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(unsigned long) noexcept __asm__("_ZN2nn2os11SleepThreadENS_8TimeSpanE");
unsigned long C_921fa0::f_921fa0() {
    unsigned long x0_11;
    unsigned long x0_2;
    unsigned long x20_2;
    x0_2 = (unsigned long)nn::nfp::Restore(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L92206c;
    }
n1:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)nn::nfp::Restore(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L92206c;
    }
n2:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)nn::nfp::Restore(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L92206c;
    }
n3:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_2 = (unsigned long)nn::nfp::Restore(*(nn::nfp::DeviceHandle const*)m0);
    if ((x0_2 & 4190719) != 45171) {
        goto L92206c;
    }
n4:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    x0_11 = (unsigned long)nn::nfp::Restore(*(nn::nfp::DeviceHandle const*)m0);
    x20_2 = x0_11 & 0xffffffff;
    if ((x0_11 & 4190719) != 45171) {
        goto L922070;
    }
n5:;
    lib__ZN2nn2os11SleepThreadENS_8TimeSpanE(200000000);
    goto L922070;
L92206c:;
    x20_2 = x0_2 & 0xffffffff;
L922070:;
    return x20_2;
}
}

namespace at_922090 {
struct C_922090 {
    unsigned long f_922090();
    void* m0;
    void* m8;
};
unsigned long C_922090::f_922090() {
    return (unsigned long)nn::nfp::GetTagInfo((nn::nfp::TagInfo*)m0, *(nn::nfp::DeviceHandle const*)m8) & 0xffffffff;
}
}

namespace at_9220b0 {
struct C_9220b0 {
    unsigned long f_9220b0();
    void* m0;
    void* m8;
};
unsigned long C_9220b0::f_9220b0() {
    return (unsigned long)nn::nfp::GetRegisterInfo((nn::nfp::RegisterInfo*)m0, *(nn::nfp::DeviceHandle const*)m8) & 0xffffffff;
}
}

namespace at_9220d0 {
struct C_9220d0 {
    unsigned long f_9220d0();
    void* m0;
    void* m8;
};
unsigned long C_9220d0::f_9220d0() {
    return (unsigned long)nn::nfp::GetCommonInfo((nn::nfp::CommonInfo*)m0, *(nn::nfp::DeviceHandle const*)m8) & 0xffffffff;
}
}

namespace at_9220f0 {
struct C_9220f0 {
    unsigned long f_9220f0();
    void* m0;
    void* m8;
};
unsigned long C_9220f0::f_9220f0() {
    return (unsigned long)nn::nfp::GetModelInfo((nn::nfp::ModelInfo*)m0, *(nn::nfp::DeviceHandle const*)m8) & 0xffffffff;
}
}

namespace at_922110 {
struct C_922110;
struct C_922110_1;
struct C_922110 {
    unsigned long f_922110();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};
struct C_922110_1 {
    unsigned char m0;
};
extern C_922110_1 data_1cb2e18;
unsigned long C_922110::f_922110() {
    data_1cb2e18.m0 = 1;
    unsigned long x0_2 = (unsigned long)nn::nfp::StartNicknameAndOwnerSettings((nn::nfp::DeviceHandle*)m0, (bool*)m8, (nn::nfp::RegisterInfo*)m10, *(nn::nfp::AmiiboSettingsStartParam const*)m18, *(nn::nfp::TagInfo const*)m20);
    data_1cb2e18.m0 = 0;
    return x0_2 & 0xffffffff;
}
}

namespace at_922150 {
struct C_922150;
struct C_922150_1;
struct C_922150 {
    unsigned long f_922150();
    void* m0;
    void* m8;
    void* m10;
};
struct C_922150_1 {
    unsigned char m0;
};
extern C_922150_1 data_1cb2e18;
unsigned long C_922150::f_922150() {
    data_1cb2e18.m0 = 1;
    unsigned long x0_2 = (unsigned long)nn::nfp::StartGameDataEraser((nn::nfp::DeviceHandle*)m0, *(nn::nfp::AmiiboSettingsStartParam const*)m8, *(nn::nfp::TagInfo const*)m10);
    data_1cb2e18.m0 = 0;
    return x0_2 & 0xffffffff;
}
}

namespace at_922190 {
struct C_922190;
struct C_922190_1;
struct C_922190 {
    unsigned long f_922190();
    void* m0;
    void* m8;
    void* m10;
};
struct C_922190_1 {
    unsigned char m0;
};
extern C_922190_1 data_1cb2e18;
unsigned long C_922190::f_922190() {
    data_1cb2e18.m0 = 1;
    unsigned long x0_2 = (unsigned long)nn::nfp::StartRestorer((nn::nfp::DeviceHandle*)m0, *(nn::nfp::AmiiboSettingsStartParam const*)m8, *(nn::nfp::TagInfo const*)m10);
    data_1cb2e18.m0 = 0;
    return x0_2 & 0xffffffff;
}
}

namespace at_9221d0 {
struct C_9221d0;
struct C_9221d0_1;
struct C_9221d0 {
    void* f_9221d0();
    C_9221d0_1* m0;
    void* m8;
};
struct C_9221d0_1 {
    unsigned m0;
};
void* C_9221d0::f_9221d0() {
    unsigned x0_2 = nn::nfp::GetDeviceState(*(nn::nfp::DeviceHandle const*)m8);
    m0->m0 = x0_2;
    return nullptr;
}
}

namespace at_922200 {
struct C_922200 {
    void* f_922200();
    void* m0;
};
void* C_922200::f_922200() {
    nn::nfp::AttachAvailabilityChangeEvent((nn::os::SystemEventType*)m0);
    return nullptr;
}
}

namespace at_922270 {
extern char data_1bdb348;
unsigned long f_922270(void* x0, unsigned p1, void* x2) noexcept {
    unsigned long x1 = p1;
    return (unsigned long)(((unsigned long (*)(unsigned long, unsigned, unsigned long))*(void**)((char*)((char*)&data_1bdb348 + ((long)(int)x1 << 4)) + 8))((unsigned long)x2, (unsigned)x1, (unsigned long)x2) & 0xffffffff);
}
}

namespace at_922470 {
struct C_922470_2;
struct C_922470_1;
struct C_922470;
struct C_922470_2 {
};
struct C_922470_1 {
};
struct C_922470 {
    void f_922470();
    void* m0;
    unsigned char m8;
    char _9[0x45f];
    C_922470_1 m468;
    char _469[0x1bf];
    C_922470_2 m628;
};
extern char data_1bdb4f8;
void C_922470::f_922470() {
    m0 = &data_1bdb4f8;
    m8 = 0;
    nn::os::SignalEvent((nn::os::EventType*)&m628);
    nn::os::WaitThread((nn::os::ThreadType*)&m468);
    nn::os::DestroyThread((nn::os::ThreadType*)&m468);
    nn::os::FinalizeEvent((nn::os::EventType*)&m628);
}
}

namespace at_926840 {
struct C_926840 {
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
    virtual unsigned v44();
    void sub_001f090(unsigned, void*);
    void sub_09275d0(unsigned);
    void f_926840(unsigned long x1, void* x2);
};
void C_926840::f_926840(unsigned long x1, void* x2) {
    sub_001f090((unsigned)x1, x2);
    unsigned x0_2 = v44();
    if (x1 == 0 || x2 || !(x0_2 >> 0 & 1)) {
        return;
    }
    sub_09275d0(1);
}
}

namespace at_926950 {
struct C_926950;
struct C_926950_1;
struct C_926950_2;
struct C_926950 {
    C_926950_1 f_926950();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_926950_1 {
    C_926950_1() {}
    C_926950_1(const C_926950_1&);
    void* m0;
    void* m8;
};
struct C_926950_2 {
    void sub_0927a20(void*, void*);
    void* m0;
    void* m8;
};
C_926950_1 C_926950::f_926950() {
    C_926950_1 result;
    C_926950_2 fr0;
    void* x1_1 = m8;
    void* x2_1 = m10;
    fr0.sub_0927a20(x1_1, x2_1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    return result;
}
}

namespace at_926990 {
struct C_926990;
struct C_926990_1;
struct C_926990_2;
struct C_926990 {
    C_926990_1 f_926990();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_926990_1 {
    C_926990_1() {}
    C_926990_1(const C_926990_1&);
    void* m0;
    void* m8;
};
struct C_926990_2 {
    void sub_0928080(void*, void*);
    void* m0;
    void* m8;
};
void sub_09281e0(void*);
C_926990_1 C_926990::f_926990() {
    C_926990_1 result;
    C_926990_2 fr0;
    void* x1_1 = m8;
    void* x2_1 = m10;
    fr0.sub_0928080(x1_1, x2_1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    sub_09281e0(nullptr);
    return result;
}
}

namespace at_9269d0 {
struct C_9269d0;
struct C_9269d0_1;
struct C_9269d0 {
    C_9269d0_1 f_9269d0();
    char _0[0x2b0];
    void* m2b0;
    Owner* m2b8;
};
struct C_9269d0_1 {
    C_9269d0_1() {}
    C_9269d0_1(const C_9269d0_1&);
    void* m0;
    Owner* m8;
};
C_9269d0_1 C_9269d0::f_9269d0() {
    C_9269d0_1 result;
    result.m0 = m2b0;
    Owner* x9_2 = m2b8;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_9273e0 {
struct C_9273e0 {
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
    virtual unsigned v44();
    void sub_09275d0(unsigned);
    void f_9273e0();
};
void C_9273e0::f_9273e0() {
    if (v44() >> 0 & 1) {
        sub_09275d0(1);
        return;
    }
}
}

namespace at_927440 {
struct C_927440_0 {
    void sub_0924620();
};
void f_927440(void* x0) {
    C_927440_0* x19_1 = (C_927440_0*)((char*)x0 - 680);
    x19_1->sub_0924620();
    ::operator delete(x19_1);
}
}

namespace at_927470 {
struct C_927470_0;
struct C_927470_1;
struct C_927470_0 {
    C_927470_0() {}
    C_927470_0(const C_927470_0&);
    void* m0;
    void* m8;
};
struct C_927470_1 {
    void sub_0927a20(void*, void*);
    void* m0;
    void* m8;
};
C_927470_0 f_927470(void* x0) {
    C_927470_0 result;
    C_927470_1 fr0;
    void* x1_1 = *(void**)((char*)x0 - 672);
    void* x2_1 = *(void**)((char*)x0 - 664);
    fr0.sub_0927a20(x1_1, x2_1);
    void* x8_3 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_3;
    result.m8 = x9_1;
    return result;
}
}

namespace at_9274e0 {
struct C_9274e0;
struct C_9274e0_1;
struct C_9274e0 {
    C_9274e0_1 f_9274e0();
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_9274e0_1 {
    C_9274e0_1() {}
    C_9274e0_1(const C_9274e0_1&);
    void* m0;
    Owner* m8;
};
C_9274e0_1 C_9274e0::f_9274e0() {
    C_9274e0_1 result;
    result.m0 = m8;
    Owner* x9_2 = m10;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_927540 {
struct C_927540_0 {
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
    virtual unsigned v44();
    void sub_09275d0(unsigned);
};
void f_927540(void* x0) {
    C_927540_0* x19_1 = (C_927540_0*)((char*)x0 - 680);
    if (x19_1->v44() >> 0 & 1) {
        x19_1->sub_09275d0(1);
        return;
    }
}
}

namespace at_928600 {
struct C_928600;
struct C_928600_1;
struct C_928600_2;
struct C_928600 {
    C_928600_1 f_928600();
    char _0[0x8];
    C_928600_2* m8;
};
struct C_928600_1 {
    C_928600_1() {}
    C_928600_1(const C_928600_1&);
    void* m0;
};
struct C_928600_2 {
    void sub_0928650();
    char _0[0x40];
    unsigned m40;
};
C_928600_1 C_928600::f_928600() {
    C_928600_1 result;
    C_928600_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742359) == 535) {
        x0_1->sub_0928650();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_928650 {
struct C_928650;
struct C_928650_1;
struct C_928650_2;
struct C_928650 {
    void sub_09286a0();
    void f_928650();
    char _0[0x2b0];
    C_928650_2* m2b0;
};
struct C_928650_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
};
struct C_928650_2 {
    char _0[0x1d8];
    C_928650_1* m1d8;
};
void C_928650::f_928650() {
    C_928650_1* x0_1 = m2b0->m1d8;
    if (!x0_1 || !(x0_1->v3() >> 0 & 1)) {
        return;
    }
    sub_09286a0();
}
}

namespace at_928aa0 {
struct C_928aa0;
struct C_928aa0_1;
struct C_928aa0 {
    float sub_0928ff0() noexcept;
    unsigned long f_928aa0() noexcept;
    char _0[0x2c0];
    C_928aa0_1* m2c0;
};
struct C_928aa0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
unsigned long C_928aa0::f_928aa0() noexcept {
    C_928aa0_1* x19_1 = m2c0;
    if (x19_1->me0 != 0) {
        x19_1->sub_0fb63e0();
    }
    V4 q0_1 = vOne(sub_0928ff0());
    V4 q0_2 = vSub(x19_1->mb0, q0_1);
    unsigned long x0_2 = 7;
    V4 q0_7 = vSqrt(vDots(q0_2, q0_2));
    if (!(vGet(q0_7, 0) <= 4.5f)) {
        unsigned long x8_2 = (unsigned long)(vGet(q0_7, 0) / 0.5625f);
        unsigned x8_3 = ((unsigned)x8_2 < 24 ? (unsigned)x8_2 : 24);
        x0_2 = (x8_3 > 7 ? x8_3 : (unsigned)x0_2);
    }
    return x0_2;
}
}

namespace at_928b30 {
struct C_928b30;
struct C_928b30_1;
struct C_928b30 {
    V4 sub_0928ff0() noexcept;
    V4 f_928b30(unsigned long x1) noexcept;
    char _0[0x2c0];
    C_928b30_1* m2c0;
};
struct C_928b30_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
V4 C_928b30::f_928b30(unsigned long x1) noexcept {
    C_928b30_1* x21_1 = m2c0;
    if (x21_1->me0 != 0) {
        x21_1->sub_0fb63e0();
    }
    V4 q4_1 = x21_1->mb0;
    return vAdd(q4_1, vMul(vUnit(vSub(sub_0928ff0(), q4_1)), vDup(vOne((float)x1 * 0.5625f), 0)));
}
}

namespace at_92b180 {
struct C_92b180;
struct C_92b180_1;
struct C_92b180_2;
struct C_92b180 {
    void f_92b180();
    char _0[0x2e0];
    C_92b180_1* m2e0;
    char _2e8[0x6e8];
    void* m9d0;
    Owner* m9d8;
    char _9e0[0x78];
    float ma58;
    char _a5c[0xf];
    unsigned char ma6b;
    char _a6c[0x5];
    unsigned char ma71;
    char _a72[0x1];
    unsigned char ma73;
};
struct C_92b180_1 {
    char _0[0x60];
    C_92b180_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_92b180_2 {
    void sub_0915ed0(unsigned);
    char _0[0x38];
    unsigned m38;
};
void C_92b180::f_92b180() {
    float s0_3 = (float)randomNext() * 2.3283064365386963e-10f + 1.0f;
    C_92b180_1* x20_1 = m2e0;
    ma58 = s0_3;
    C_92b180_2* x8_4 = x20_1->m60;
    if (x8_4 && __atomic_load_n(&x8_4->m38, __ATOMIC_ACQUIRE) != 0) {
        C_92b180_2* x0_2 = x20_1->m60;
        if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_2->sub_0915ed0(2);
        }
    }
    x20_1->m170 = x20_1->m168;
    unsigned x8_6 = x20_1->m160;
    x20_1->m80 = 0;
    x20_1->m180 = 0;
    x20_1->m188 = nullptr;
    if (x8_6 != 0) {
        x20_1->m160 = 0;
    }
    m9d0 = nullptr;
    Owner* x0_1 = m9d8;
    m9d8 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    ma71 = 0;
    ma73 = 0;
    ma6b = 0;
}
}

namespace at_92c2b0 {
struct C_92c2b0 {
    void f_92c2b0(unsigned p1);
    char _0[0xa71];
    unsigned char ma71;
};
void C_92c2b0::f_92c2b0(unsigned p1) {
    if ((p1 & 255) != 6) {
        ma71 = 0;
    }
}
}

namespace at_92d360 {
struct C_92d360;
struct C_92d360_1;
struct C_92d360_2;
struct C_92d360 {
    void f_92d360();
    char _0[0x2b0];
    void* m2b0;
};
struct C_92d360_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92d360_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16bd8a0;
void C_92d360::f_92d360() {
    C_92d360_1 fr10;
    C_92d360_2 fr0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16bd8a0;
    fr0.m8 = 9;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_92d3f0 {
struct C_92d3f0;
struct C_92d3f0_1;
struct C_92d3f0_2;
struct C_92d3f0 {
    void sub_0927b80(unsigned);
    unsigned sub_09318b0();
    void f_92d3f0();
    char _0[0x2b0];
    C_92d3f0_2* m2b0;
    char _2b8[0x7bc];
    unsigned char ma74;
};
struct C_92d3f0_1 {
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
    virtual bool v23(unsigned);
};
struct C_92d3f0_2 {
    char _0[0xe8];
    C_92d3f0_1* me8;
    Owner* mf0;
};
void C_92d3f0::f_92d3f0() {
    C_92d3f0_1* x0_3;
    bool x0_4;
    Owner* x20_1;
    C_92d3f0_2* x8_2;
    if (sub_09318b0() >> 0 & 1 || ma74 != 0) {
        sub_0927b80(12);
        return;
    }
    x8_2 = m2b0;
    x0_3 = x8_2->me8;
    x20_1 = x8_2->mf0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_4 = x0_3->v23(0);
    cw.on = false;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x0_4) {
        sub_0927b80(0);
        return;
    }
}
}

namespace at_92d500 {
struct C_92d500;
struct C_92d500_1;
struct C_92d500_2;
struct C_92d500 {
    void f_92d500();
    char _0[0x2b0];
    void* m2b0;
};
struct C_92d500_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92d500_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16d0a3e;
void C_92d500::f_92d500() {
    C_92d500_1 fr10;
    C_92d500_2 fr0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16d0a3e;
    fr0.m8 = 5;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_92d590 {
struct C_92d590;
struct C_92d590_1;
struct C_92d590_2;
struct C_92d590 {
    void sub_0927b80(unsigned);
    void f_92d590();
    char _0[0x2b0];
    C_92d590_2* m2b0;
};
struct C_92d590_1 {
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
    virtual bool v23(unsigned);
};
struct C_92d590_2 {
    char _0[0xe8];
    C_92d590_1* me8;
    Owner* mf0;
};
void C_92d590::f_92d590() {
    C_92d590_1* x0_1;
    bool x0_2;
    Owner* x19_1;
    C_92d590_2* x8_1;
    x8_1 = m2b0;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (x19_1) {
        x19_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x0_2) {
        sub_0927b80(0);
        return;
    }
}
}

namespace at_92d680 {
struct C_92d680;
struct C_92d680_1;
struct C_92d680_2;
struct C_92d680 {
    void f_92d680();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x7a0];
    float ma58;
};
struct C_92d680_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92d680_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e7031;
void C_92d680::f_92d680() {
    C_92d680_1 fr10;
    C_92d680_2 fr0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16e7031;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ma58 = 0.5f;
}
}

namespace at_92db50 {
struct C_92db50;
struct C_92db50_1;
struct C_92db50_2;
struct C_92db50_3;
struct C_92db50_4;
struct C_92db50 {
    void f_92db50();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x28];
    C_92db50_3* m2e0;
    char _2e8[0x770];
    float ma58;
};
struct C_92db50_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92db50_2 {
    void* m0;
    unsigned long m8;
};
struct C_92db50_3 {
    char _0[0x60];
    C_92db50_4* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_92db50_4 {
    float sub_0915ed0(unsigned);
    char _0[0x38];
    unsigned m38;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e8390;
void C_92db50::f_92db50() {
    C_92db50_1 fr10;
    C_92db50_2 fr0;
    C_92db50_3* x20_1 = m2e0;
    C_92db50_4* x8_1 = x20_1->m60;
    if (x8_1 && __atomic_load_n(&x8_1->m38, __ATOMIC_ACQUIRE) != 0) {
        C_92db50_4* x0_4 = x20_1->m60;
        if (__atomic_load_n(&x0_4->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_4->sub_0915ed0(2);
        }
    }
    x20_1->m170 = x20_1->m168;
    unsigned x8_3 = x20_1->m160;
    x20_1->m80 = 0;
    x20_1->m180 = 0;
    x20_1->m188 = nullptr;
    if (x8_3 != 0) {
        x20_1->m160 = 0;
    }
    void* x0_1 = m2b0;
    fr0.m0 = &data_16e8390;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ma58 = 1.0f;
}
}

namespace at_92dc50 {
struct C_92dc50;
struct C_92dc50_1;
struct C_92dc50_2;
struct C_92dc50_3;
struct C_92dc50_4;
struct C_92dc50_5;
struct C_92dc50 {
    void sub_0927b80(unsigned);
    unsigned sub_09318b0();
    void f_92dc50();
    char _0[0x2b0];
    C_92dc50_1* m2b0;
    char _2b8[0x7a0];
    float ma58;
    char _a5c[0x18];
    unsigned char ma74;
};
struct C_92dc50_1 {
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
    virtual unsigned v26(void*);
    char _8[0xe0];
    C_92dc50_2* me8;
    Owner* mf0;
};
struct C_92dc50_2 {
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
    virtual bool v23(unsigned);
};
struct C_92dc50_3 {
    void* m0;
    unsigned long m8;
};
struct C_92dc50_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_92dc50_5 {
    float m0;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e7031;
extern char data_16e8390;
extern C_92dc50_5 data_1cc6e88;
void C_92dc50::f_92dc50() {
    float s0_1;
    float s0_2;
    C_92dc50_1* x0_5;
    C_92dc50_2* x0_7;
    bool x0_8;
    C_92dc50_1* x0_9;
    Owner* x19_2;
    Owner* x20_1;
    C_92dc50_1* x8_8;
    s0_1 = data_1cc6e88.m0;
    s0_2 = ma58 - s0_1;
    ma58 = s0_2;
    if (s0_2 <= 0.0f) {
        ma58 = 0;
        sub_0927b80(0);
    }
    if (sub_09318b0() >> 0 & 1 || ma74 != 0) {
        sub_0927b80(12);
        return;
    }
    x0_5 = m2b0;
    C_92dc50_3 fr10;
    C_92dc50_4 fr0;
    fr10.m0 = &data_16e8390;
    fr10.m8 = 4;
    if (x0_5->v26(&fr10) >> 0 & 1) {
        x8_8 = m2b0;
        x0_7 = x8_8->me8;
        x20_1 = x8_8->mf0;
        if (x20_1) {
            x20_1->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            if (x20_1) {
                x20_1->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_8 = x0_7->v23(0);
        c3.on = false;
        }
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (x0_8) {
L92dd2c:;
            x0_9 = m2b0;
            fr10.m0 = &data_16e7031;
            fr10.m8 = 4;
            put<25, unsigned long, unsigned, float>(&fr0, x0_9, (unsigned long)&fr10, 0, -1.0f);
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
    }
}
}

namespace at_92de30 {
struct C_92de30;
struct C_92de30_1;
struct C_92de30_2;
struct C_92de30_3;
struct C_92de30_4;
struct C_92de30 {
    void f_92de30();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x28];
    C_92de30_3* m2e0;
    char _2e8[0x770];
    float ma58;
};
struct C_92de30_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92de30_2 {
    void* m0;
    unsigned long m8;
};
struct C_92de30_3 {
    char _0[0x60];
    C_92de30_4* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_92de30_4 {
    float sub_0915ed0(unsigned);
    char _0[0x38];
    unsigned m38;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16bb982;
void C_92de30::f_92de30() {
    C_92de30_1 fr10;
    C_92de30_2 fr0;
    C_92de30_3* x20_1 = m2e0;
    C_92de30_4* x8_1 = x20_1->m60;
    if (x8_1 && __atomic_load_n(&x8_1->m38, __ATOMIC_ACQUIRE) != 0) {
        C_92de30_4* x0_4 = x20_1->m60;
        if (__atomic_load_n(&x0_4->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_4->sub_0915ed0(2);
        }
    }
    x20_1->m170 = x20_1->m168;
    unsigned x8_3 = x20_1->m160;
    x20_1->m80 = 0;
    x20_1->m180 = 0;
    x20_1->m188 = nullptr;
    if (x8_3 != 0) {
        x20_1->m160 = 0;
    }
    void* x0_1 = m2b0;
    fr0.m0 = &data_16bb982;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ma58 = 1.0f;
}
}

namespace at_92df30 {
struct C_92df30;
struct C_92df30_1;
struct C_92df30_2;
struct C_92df30_3;
struct C_92df30_4;
struct C_92df30_5;
struct C_92df30 {
    void sub_0927b80(unsigned);
    unsigned sub_09318b0();
    void f_92df30();
    char _0[0x2b0];
    C_92df30_1* m2b0;
    char _2b8[0x7a0];
    float ma58;
    char _a5c[0x18];
    unsigned char ma74;
};
struct C_92df30_1 {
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
    virtual unsigned v26(void*);
    char _8[0xe0];
    C_92df30_2* me8;
    Owner* mf0;
};
struct C_92df30_2 {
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
    virtual bool v23(unsigned);
};
struct C_92df30_3 {
    void* m0;
    unsigned long m8;
};
struct C_92df30_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_92df30_5 {
    float m0;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16bb982;
extern char data_16e7031;
extern C_92df30_5 data_1cc6e88;
void C_92df30::f_92df30() {
    float s0_1;
    float s0_2;
    C_92df30_1* x0_5;
    C_92df30_2* x0_7;
    bool x0_8;
    C_92df30_1* x0_9;
    Owner* x19_2;
    Owner* x20_1;
    C_92df30_1* x8_8;
    s0_1 = data_1cc6e88.m0;
    s0_2 = ma58 - s0_1;
    ma58 = s0_2;
    if (s0_2 <= 0.0f) {
        ma58 = 0;
        sub_0927b80(0);
    }
    if (sub_09318b0() >> 0 & 1 || ma74 != 0) {
        sub_0927b80(12);
        return;
    }
    x0_5 = m2b0;
    C_92df30_3 fr10;
    C_92df30_4 fr0;
    fr10.m0 = &data_16bb982;
    fr10.m8 = 4;
    if (x0_5->v26(&fr10) >> 0 & 1) {
        x8_8 = m2b0;
        x0_7 = x8_8->me8;
        x20_1 = x8_8->mf0;
        if (x20_1) {
            x20_1->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            if (x20_1) {
                x20_1->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_8 = x0_7->v23(0);
        c3.on = false;
        }
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (x0_8) {
L92e00c:;
            x0_9 = m2b0;
            fr10.m0 = &data_16e7031;
            fr10.m8 = 4;
            put<25, unsigned long, unsigned, float>(&fr0, x0_9, (unsigned long)&fr10, 0, -1.0f);
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
    }
}
}

namespace at_92ea90 {
struct C_92ea90;
struct C_92ea90_1;
struct C_92ea90_2;
struct C_92ea90 {
    void f_92ea90(unsigned char p1);
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x7a8];
    unsigned ma60;
};
struct C_92ea90_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92ea90_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float, float) __asm__("placedv:25");
extern char data_16e36dd;
void C_92ea90::f_92ea90(unsigned char p1) {
    C_92ea90_1 fr10;
    C_92ea90_2 fr0;
    ma60 = 0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16e36dd;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float, float>(&fr10, x0_1, (unsigned long)&fr0, 1, (p1 == 9 ? 0.0f : -1.0f), 0.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_92ec00 {
struct C_92ec00;
struct C_92ec00_1;
struct C_92ec00_2;
struct C_92ec00 {
    void f_92ec00();
    char _0[0x2b0];
    void* m2b0;
    char _2b8[0x7a8];
    unsigned ma60;
};
struct C_92ec00_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92ec00_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c4a28;
void C_92ec00::f_92ec00() {
    C_92ec00_1 fr10;
    C_92ec00_2 fr0;
    ma60 = 0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16c4a28;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_92ee60 {
struct C_92ee60 {
    void f_92ee60();
    char _0[0x9c0];
    Wide m9c0;
};
void C_92ee60::f_92ee60() {
    put16(m9c0, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_92fd20 {
struct C_92fd20_0;
struct C_92fd20_1;
struct C_92fd20_0 {
    void sub_0929ae0(void*);
    C_92fd20_1* m0;
    Owner* m8;
};
struct C_92fd20_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void f_92fd20(void* x0) {
    C_92fd20_0 fr0;
    fr0.sub_0929ae0(x0);
    Owner* x19_1 = fr0.m8;
    fr0.m0->m1c4 = 1;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_92fd90 {
struct C_92fd90;
struct C_92fd90_1;
struct C_92fd90_2;
struct C_92fd90 {
    void f_92fd90();
    char _0[0x2b0];
    void* m2b0;
};
struct C_92fd90_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92fd90_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e7031;
void C_92fd90::f_92fd90() {
    C_92fd90_1 fr10;
    C_92fd90_2 fr0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16e7031;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

}
// family 0x0920040 _ZN3per9at_9200408f_920040EPNS0_10C_920040_0E
// family 0x0920140 _ZN3per9at_9201408C_9201408f_920140Ev
// family 0x09206a0 _ZN3per9at_9206a08C_9206a08f_9206a0Ev
// family 0x09206c0 _ZN3per9at_9206c08C_9206c08f_9206c0Ev
// family 0x09207d0 _ZN3per9at_9207d08C_9207d08f_9207d0Ev
// family 0x0920870 _ZN3per9at_9208708C_9208708f_920870Ev
// family 0x0920900 _ZN3per9at_9209008C_9209008f_920900Ev
// family 0x0920c80 _ZN3per9at_920c808f_920c80Ev
// family 0x0920d60 _ZN3per9at_920d608f_920d60Ev
// family 0x0920e60 _ZN3per9at_920e608f_920e60Ev
// family 0x0920ee0 _ZN3per9at_920ee08f_920ee0Ev
// family 0x0921160 _ZN3per9at_9211608f_921160EPv
// family 0x0921240 _ZN3per9at_9212408f_921240EPNS0_10C_921240_3E
// family 0x0921520 _ZN3per9at_9215208f_921520EPv
// family 0x09218c0 _ZN3per9at_9218c08f_9218c0Ev
// family 0x09218e0 _ZN3per9at_9218e08f_9218e0Ev
// family 0x0921900 _ZN3per9at_9219008C_9219008f_921900Ev
// family 0x0921930 _ZN3per9at_9219308C_9219308f_921930Ev
// family 0x0921980 _ZN3per9at_9219808C_9219808f_921980Ev
// family 0x09219a0 _ZN3per9at_9219a08C_9219a08f_9219a0Ev
// family 0x09219c0 _ZN3per9at_9219c08C_9219c08f_9219c0Ev
// family 0x0921ac0 _ZN3per9at_921ac08C_921ac08f_921ac0Ev
// family 0x0921bd0 _ZN3per9at_921bd08C_921bd08f_921bd0Ev
// family 0x0921ce0 _ZN3per9at_921ce08C_921ce08f_921ce0Ev
// family 0x0921d00 _ZN3per9at_921d008C_921d008f_921d00Ev
// family 0x0921de0 _ZN3per9at_921de08C_921de08f_921de0Ev
// family 0x0921e20 _ZN3per9at_921e208C_921e208f_921e20Ev
// family 0x0921e50 _ZN3per9at_921e508C_921e508f_921e50Ev
// family 0x0921e80 _ZN3per9at_921e808C_921e808f_921e80Ev
// family 0x0921eb0 _ZN3per9at_921eb08C_921eb08f_921eb0Ev
// family 0x0921fa0 _ZN3per9at_921fa08C_921fa08f_921fa0Ev
// family 0x0922090 _ZN3per9at_9220908C_9220908f_922090Ev
// family 0x09220b0 _ZN3per9at_9220b08C_9220b08f_9220b0Ev
// family 0x09220d0 _ZN3per9at_9220d08C_9220d08f_9220d0Ev
// family 0x09220f0 _ZN3per9at_9220f08C_9220f08f_9220f0Ev
// family 0x0922110 _ZN3per9at_9221108C_9221108f_922110Ev
// family 0x0922150 _ZN3per9at_9221508C_9221508f_922150Ev
// family 0x0922190 _ZN3per9at_9221908C_9221908f_922190Ev
// family 0x09221d0 _ZN3per9at_9221d08C_9221d08f_9221d0Ev
// family 0x0922200 _ZN3per9at_9222008C_9222008f_922200Ev
// family 0x0922270 _ZN3per9at_9222708f_922270EPvjS1_
// family 0x0922470 _ZN3per9at_9224708C_9224708f_922470Ev
// family 0x0926840 _ZN3per9at_9268408C_9268408f_926840EmPv
// family 0x0926950 _ZN3per9at_9269508C_9269508f_926950Ev
// family 0x0926990 _ZN3per9at_9269908C_9269908f_926990Ev
// family 0x09269d0 _ZN3per9at_9269d08C_9269d08f_9269d0Ev
// family 0x09273e0 _ZN3per9at_9273e08C_9273e08f_9273e0Ev
// family 0x0927440 _ZN3per9at_9274408f_927440EPv
// family 0x0927470 _ZN3per9at_9274708f_927470EPv
// family 0x09274e0 _ZN3per9at_9274e08C_9274e08f_9274e0Ev
// family 0x0927540 _ZN3per9at_9275408f_927540EPv
// family 0x0928600 _ZN3per9at_9286008C_9286008f_928600Ev
// family 0x0928650 _ZN3per9at_9286508C_9286508f_928650Ev
// family 0x0928aa0 _ZN3per9at_928aa08C_928aa08f_928aa0Ev
// family 0x0928b30 _ZN3per9at_928b308C_928b308f_928b30Em
// family 0x092b180 _ZN3per9at_92b1808C_92b1808f_92b180Ev
// family 0x092c2b0 _ZN3per9at_92c2b08C_92c2b08f_92c2b0Ej
// family 0x092d360 _ZN3per9at_92d3608C_92d3608f_92d360Ev
// family 0x092d3f0 _ZN3per9at_92d3f08C_92d3f08f_92d3f0Ev
// family 0x092d500 _ZN3per9at_92d5008C_92d5008f_92d500Ev
// family 0x092d590 _ZN3per9at_92d5908C_92d5908f_92d590Ev
// family 0x092d680 _ZN3per9at_92d6808C_92d6808f_92d680Ev
// family 0x092db50 _ZN3per9at_92db508C_92db508f_92db50Ev
// family 0x092dc50 _ZN3per9at_92dc508C_92dc508f_92dc50Ev
// family 0x092de30 _ZN3per9at_92de308C_92de308f_92de30Ev
// family 0x092df30 _ZN3per9at_92df308C_92df308f_92df30Ev
// family 0x092ea90 _ZN3per9at_92ea908C_92ea908f_92ea90Eh
// family 0x092ec00 _ZN3per9at_92ec008C_92ec008f_92ec00Ev
// family 0x092ee60 _ZN3per9at_92ee608C_92ee608f_92ee60Ev
// family 0x092fd20 _ZN3per9at_92fd208f_92fd20EPv
// family 0x092fd90 _ZN3per9at_92fd908C_92fd908f_92fd90Ev
