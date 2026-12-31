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
namespace nn { namespace audio { struct AudioOut; struct ResamplerType; }}
namespace nn { namespace os { struct ThreadType; }}
namespace nn { namespace audio {
IMPORT void CloseAudioOut(nn::audio::AudioOut*) noexcept;
IMPORT void ProcessResamplerBuffer(nn::audio::ResamplerType*, int*, short*, unsigned long, short const*, int) noexcept;
}}
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void* Allocate(unsigned long, unsigned long) noexcept; };
}}
namespace nn { namespace oe {
IMPORT void* GetDesiredLanguage() noexcept;
}}
namespace nn { namespace os {
IMPORT void SetThreadName(nn::os::ThreadType*, char const*) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT ios_base { void init(void*); };
}}

namespace per {
namespace at_900750 {
struct C_900750;
struct C_900750_1;
struct C_900750_2;
struct C_900750 {
    void f_900750();
    char _0[0x8];
    C_900750_1* m8;
    void* m10;
    C_900750_2* m18;
};
struct C_900750_1 {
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
};
struct C_900750_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_900750::f_900750() {
    C_900750_1* x8_1 = m8;
    void* x20_1 = m10;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_900750_1* x0_1 = m8;
        x0_1->v38();
        m18->m58 = 1;
    }
}
}

namespace at_900c40 {
struct C_900c40_0;
struct C_900c40_1;
struct C_900c40_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_900c40_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_900c40_0 data_1c971c0;
extern C_900c40_1 data_1cab1d8;
void f_900c40() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(36);
}
}

namespace at_901520 {
struct C_901520_0;
struct C_901520_1;
struct C_901520_0 {
    void* m0;
};
struct C_901520_1 {
    unsigned m0;
};
unsigned lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(void*, void*) noexcept __asm__("_ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE");
unsigned f_901520() {
    unsigned x0_4;
    C_901520_0 fr8;
    unsigned fr4_; C_901520_1& fr4 = *(C_901520_1*)&fr4_;
    fr8.m0 = nn::oe::GetDesiredLanguage();
    fr4.m0 = 0;
    x0_4 = 1;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L90155c;
    }
L901550:;
    return x0_4;
L90155c:;
    fr4.m0 = x0_4;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901578;
    }
n2:;
    x0_4 = 2;
    goto L901550;
L901578:;
    fr4.m0 = 13;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901598;
    }
n3:;
    x0_4 = 4;
    goto L901550;
L901598:;
    fr4.m0 = 14;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L9015b8;
    }
n4:;
    x0_4 = 8;
    goto L901550;
L9015b8:;
    fr4.m0 = 12;
    if (lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1) {
        goto L9015e8;
    }
n5:;
    fr4.m0 = 9;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L9015f0;
    }
L9015e8:;
    x0_4 = 16;
    goto L901550;
L9015f0:;
    fr4.m0 = 2;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901610;
    }
n7:;
    x0_4 = 32;
    goto L901550;
L901610:;
    fr4.m0 = 5;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901630;
    }
n8:;
    x0_4 = 64;
    goto L901550;
L901630:;
    fr4.m0 = 3;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901650;
    }
n9:;
    x0_4 = 128;
    goto L901550;
L901650:;
    fr4.m0 = 4;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901670;
    }
n10:;
    x0_4 = 256;
    goto L901550;
L901670:;
    fr4.m0 = 8;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L901690;
    }
n11:;
    x0_4 = 512;
    goto L901550;
L901690:;
    fr4.m0 = 10;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L9016b0;
    }
n12:;
    x0_4 = 1024;
    goto L901550;
L9016b0:;
    fr4.m0 = 15;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L9016d0;
    }
n13:;
    x0_4 = 2048;
    goto L901550;
L9016d0:;
    fr4.m0 = 16;
    if (!(lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) >> 0 & 1)) {
        goto L9016f0;
    }
n14:;
    x0_4 = 4096;
    goto L901550;
L9016f0:;
    fr4.m0 = 7;
    x0_4 = ((lib__ZN2nn8settingseqERKNS0_12LanguageCodeERKNS0_8LanguageE(&fr8, &fr4) & 1) != 0 ? 8192 : 1);
    goto L901550;
}
}

namespace at_901b10 {
struct C_901b10_1;
struct C_901b10_0;
struct C_901b10_1 {
};
struct C_901b10_0 {
    void* m0;
    C_901b10_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void sub_0902420(void*, void*);
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1bda718;
extern char data_1bda748;
extern char data_1bda798;
void f_901b10(C_901b10_0* x0, void* x1) {
    x0->m58 = ((char*)&data_1bda798 + 40);
    x0->m0 = &data_1bda798;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(nullptr);
    cw.on = false;
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
    x0->m0 = &data_1bda748;
    x0->m58 = ((char*)&data_1bda748 + 40);
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1bda718);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0902420(&x0->m8, x1);
    c6.on = false;
    }
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x0->m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1bda718);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(&x0->m8);
    c7.on = false;
    }
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
}
}

namespace at_9020a0 {
struct C_9020a0_0;
struct C_9020a0_1;
struct C_9020a0_2;
struct C_9020a0_0 {
    void* m0;
};
struct C_9020a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_9020a0_2 {
    void* m0;
    void* m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_9020a0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_9020a0(C_9020a0_1* x0, C_9020a0_2* x1) {
    C_9020a0_0* x0_3;
    C_9020a0_1* x19_1;
    void* x1_1;
    unsigned long x2_1;
    x0->m0 = nullptr;
    x0->m8 = 0;
    x1_1 = x1->m0;
    auto v_8_ = x1->m8;
    x2_1 = (unsigned long)((!x1_1 ? 0 : v_8_));
    if (x2_1 >= 8) {
        x0_3 = lib___cxa_allocate_exception(16);
        auto cw_ = [&]() INLINE {
            lib___cxa_free_exception(x0_3);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e564e);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_3, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x19_1 = x0;
        x0->m8 = x2_1;
        if (x2_1 != 0) {
            (unsigned long)__builtin_memcpy(x19_1, x1_1, x2_1);
            x19_1 = (C_9020a0_1*)((char*)x19_1 + x19_1->m8);
        }
        *(unsigned char*)x19_1 = 0;
    }
}
}

namespace at_902150 {
struct C_902150_1;
struct C_902150;
struct C_902150_1 {
};
struct C_902150 {
    void f_902150() noexcept;
    void* m0;
    C_902150_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
extern char data_1bda718;
extern char data_1bda748;
void C_902150::f_902150() noexcept {
    m0 = &data_1bda748;
    m58 = ((char*)&data_1bda748 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1bda718);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1bda718);
}
}

namespace at_902420 {
struct C_902420;
struct C_902420_1;
struct C_902420 {
    void f_902420(C_902420_1* x1);
    void* m0;
    char _8[0x8];
    unsigned long m10;
    unsigned long m18;
    void* m20;
    unsigned long m28;
    unsigned long m30;
    void* m38;
    unsigned char m40;
    char _41[0x7];
    C_902420_1* m48;
};
struct C_902420_1 {
    char _0[0xf];
    unsigned char mf;
    unsigned long m10;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
extern char data_1bda7e0;
void C_902420::f_902420(C_902420_1* x1) {
    unsigned long x21_1 = (unsigned long)((unsigned long)((char*)x1 + x1->m10));
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(this);
    m40 = 1;
    x1->mf = 0;
    m20 = &x1->mf;
    m28 = x21_1;
    m48 = x1;
    m30 = x21_1;
    m38 = &x1->mf;
    m0 = &data_1bda7e0;
    m10 = x21_1;
    m18 = x21_1;
}
}

namespace at_9024b0 {
struct C_9024b0;
struct C_9024b0_1;
struct C_9024b0_2;
struct C_9024b0 {
    unsigned f_9024b0();
    char _0[0x30];
    C_9024b0_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_9024b0_2* m48;
};
struct C_9024b0_1 {
    unsigned char m0;
};
struct C_9024b0_2 {
    char _0[0x10];
    void* m10;
};
unsigned C_9024b0::f_9024b0() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_9024b0_1* x8_3 = m30;
    C_9024b0_2* x9_1 = m48;
    x9_1->m10 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_9024e0 {
struct C_9024e0_0;
struct C_9024e0_1;
struct C_9024e0_2;
struct C_9024e0_0 {
    char _0[0x10];
    void* m10;
};
struct C_9024e0_1 {
    C_9024e0_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_9024e0_0* m48;
};
struct C_9024e0_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_9024e0(C_9024e0_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_9024e0_0* x9_1 = x0->m48;
    x9_1->m10 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_902580 {
struct C_902580_0;
struct C_902580_1;
struct C_902580_0 {
    void sub_0900a10();
};
struct C_902580_1 {
    C_902580_0* m0;
};
extern C_902580_1 data_1cb2db8;
void f_902580() {
    C_902580_0* x19_1 = data_1cb2db8.m0;
    data_1cb2db8.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_0900a10();
    ::operator delete(x19_1);
}
}

namespace at_902bf0 {
struct C_902bf0_0;
struct C_902bf0_1;
struct C_902bf0_2;
struct C_902bf0_0 {
    void sub_0902cc0(void*);
    void* m0;
    Owner* m8;
};
struct C_902bf0_1 {
    char _0[0x10];
    void* m10;
    Owner* m18;
};
struct C_902bf0_2 {
    C_902bf0_1* m0;
};
extern C_902bf0_2 data_1cb2db8;
void f_902bf0(void* x0) {
    C_902bf0_0 fr0;
    if (data_1cb2db8.m0) {
        fr0.sub_0902cc0(x0);
        C_902bf0_1* x8_2 = data_1cb2db8.m0;
        void* x9_1 = fr0.m0;
        Owner* x10_1 = fr0.m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        Owner* x19_2 = x8_2->m18;
        x8_2->m10 = x9_1;
        x8_2->m18 = x10_1;
        if (x19_2) {
            x19_2->__release_shared();
        }
        Owner* x19_3 = fr0.m8;
        if (x19_3) {
            x19_3->__release_shared();
        }
    }
}
}

namespace at_902e00 {
struct C_902e00;
struct C_902e00_1;
struct C_902e00_2;
struct C_902e00 {
    void f_902e00(C_902e00_2* x1);
    C_902e00_1* m0;
    Owner* m8;
};
struct C_902e00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*);
};
struct C_902e00_2 {
    C_902e00_1* m0;
    Owner* m8;
};
void sub_0902e80();
extern char data_1cb2dc8;
void C_902e00::f_902e00(C_902e00_2* x1) {
    C_902e00_1* x21_1 = x1->m0;
    sub_0902e80();
    if (!x21_1 || !(x21_1->v5(&data_1cb2dc8) >> 0 & 1)) {
        m0 = nullptr;
        m8 = nullptr;
    } else {
        Owner* x8_3 = x1->m8;
        m0 = x21_1;
        m8 = x8_3;
        if (x8_3) {
            x8_3->__add_shared();
        }
    }
}
}

namespace at_903230 {
struct C_903230_0;
struct C_903230_1;
struct C_903230_2;
struct C_903230_0 {
    void sub_10addb0(void*);
    C_903230_0() {}
    C_903230_0(const C_903230_0&);
    void* m0;
    void* m8;
};
struct C_903230_1 {
    char _0[0x10];
    void* m10;
};
struct C_903230_2 {
    C_903230_1* m0;
};
extern C_903230_2 data_1cb2db8;
C_903230_0 f_903230() {
    C_903230_0 result;
    C_903230_1* x9_2 = data_1cb2db8.m0;
    if (x9_2) {
        result.sub_10addb0(x9_2->m10);
        return result;
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_9037b0 {
struct C_9037b0_0;
struct C_9037b0_1;
struct C_9037b0_2;
struct C_9037b0_3;
struct C_9037b0_0 {
    void sub_0ed9c00(void*, unsigned);
    void* m0;
    void* m8;
};
struct C_9037b0_1 {
    void* m0;
    void* m8;
};
struct C_9037b0_2 {
    void sub_0ecc6e0();
};
struct C_9037b0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_9037b0_2 data_1c971c0;
extern C_9037b0_3 data_1cab1d8;
void f_9037b0(C_9037b0_1* __restrict x0) {
    void* x8_801;
    void* x9_1;
    C_9037b0_0 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1c971c0.sub_0ecc6e0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.sub_0ed9c00(&data_1c971c0, 36);
    x8_801 = fr0.m0;
    x9_1 = fr0.m8;
    x0->m0 = x8_801;
    x0->m8 = x9_1;
}
}

namespace at_903860 {
struct C_903860;
struct C_903860_1;
struct C_903860_2;
struct C_903860 {
    void f_903860(C_903860_2* x1);
    char _0[0x48];
    void* m48;
    C_903860_1* m50;
};
struct C_903860_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_903860_2 {
    void* m0;
    C_903860_1* m8;
};
void C_903860::f_903860(C_903860_2* x1) {
    void* x9_1 = x1->m0;
    C_903860_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_903860_1* x19_1 = m50;
    m48 = x9_1;
    m50 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_904a00 {
struct C_904a00;
struct C_904a00_1;
struct C_904a00_2;
struct C_904a00 {
    void f_904a00(C_904a00_2* x1);
    char _0[0x108];
    unsigned m108;
    unsigned m10c;
};
struct C_904a00_1 {
    char _0[0xc];
    unsigned mc;
    unsigned m10;
    float m14;
    float m18;
};
struct C_904a00_2 {
    C_904a00_1* m0;
};
void sub_111f590();
void C_904a00::f_904a00(C_904a00_2* x1) {
    sub_111f590();
    m108 = x1->m0->mc;
    m10c = x1->m0->m10;
    C_904a00_1* x8_5 = x1->m0;
    float s0_2, s1_2;
    s0_2 = (float)(int)x8_5->m14;
    s1_2 = (float)(int)x8_5->m18;
    x8_5->m14 = s0_2;
    x8_5->m18 = s1_2;
}
}

namespace at_904c20 {
struct C_904c20_0;
struct C_904c20_1;
struct C_904c20_0 {
    unsigned char m0;
};
struct C_904c20_1 {
    void* m0;
};
extern C_904c20_0 data_1cb2df0;
extern C_904c20_1 data_1cb2df8;
void* f_904c20() {
    if (!((unsigned long)__atomic_load_n(&data_1cb2df0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2df0) != 0) {
        data_1cb2df8.m0 = nullptr;
        __cxa_guard_release(&data_1cb2df0);
    }
    return &data_1cb2df8;
}
}

namespace at_905aa0 {
struct C_905aa0;
struct C_905aa0_1;
struct C_905aa0 {
    void sub_0905ad0(void*, void*);
    void f_905aa0(C_905aa0_1* x1);
    void* m0;
    void* m8;
    void* m10;
};
struct C_905aa0_1 {
    unsigned char m0;
    char _1[0x7];
    void* m8;
    void* m10;
};
void C_905aa0::f_905aa0(C_905aa0_1* x1) {
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
    if (!(x1->m0 >> 0 & 1)) {
        void* x8_2 = *(void**)x1;
        auto v_6_ = x1->m8;
        void* x10_1 = x1->m10;
        m10 = x10_1;
        m8 = v_6_;
        m0 = x8_2;
        return;
    }
    void* x2_1 = x1->m8;
    sub_0905ad0(x1->m10, x2_1);
}
}

namespace at_909770 {
struct C_909770_4;
struct C_909770_0;
struct C_909770_1;
struct C_909770_2;
struct C_909770_3;
struct C_909770_4 {
};
struct C_909770_0 {
    char _0[0x30];
    C_909770_4 m30;
    char _31[0x3f];
    void* m70;
};
struct C_909770_1 {
    unsigned long sub_0904c70();
    C_909770_2* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_909770_2 {
    char _0[0x40];
    Owner* m40;
};
struct C_909770_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    char _8[0x10];
    unsigned char m18;
};
void f_909770(C_909770_3* x0, C_909770_2* x1) {
    Owner* x19_2;
    Owner* x8_2;
    C_909770_0* x8_4;
    void* x8_5;
    void* x9_2;
    C_909770_1 fr0;
    if (x0->m18 == 20) {
        x8_2 = x1->m40;
        fr0.m0 = x1;
        fr0.m8 = x8_2;
        x8_4 = (C_909770_0*)((char*)x0 + (fr0.sub_0904c70() & 1) * 72);
        x9_2 = &x8_4->m30;
        x8_5 = x8_4->m70;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        fr0.m10 = x9_2;
        fr0.m18 = x8_5;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0->v2(&fr0);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_90a0d0 {
struct C_90a0d0_4;
struct C_90a0d0_0;
struct C_90a0d0_1;
struct C_90a0d0_2;
struct C_90a0d0_3;
struct C_90a0d0_4 {
};
struct C_90a0d0_0 {
    char _0[0x30];
    C_90a0d0_4 m30;
    char _31[0x3f];
    void* m70;
};
struct C_90a0d0_1 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_90a0d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    char _8[0x10];
    unsigned char m18;
};
struct C_90a0d0_3 {
    unsigned long sub_0904d60(void*);
    char _0[0x40];
    void* m40;
};
void f_90a0d0(C_90a0d0_2* x0, C_90a0d0_3* x1) {
    Owner* x19_2;
    C_90a0d0_0* x8_4;
    void* x8_5;
    void* x9_2;
    C_90a0d0_1 fr0;
    if (x0->m18 == 21) {
        x8_4 = (C_90a0d0_0*)((char*)x0 + (x1->sub_0904d60(x1->m40) & 1) * 72);
        x9_2 = &x8_4->m30;
        x8_5 = x8_4->m70;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        fr0.m10 = x9_2;
        fr0.m18 = x8_5;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0->v2(&fr0);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_90aa90 {
struct C_90aa90;
struct C_90aa90_1;
struct C_90aa90 {
    void f_90aa90(void* x1, void* x2);
    void* m0;
};
struct C_90aa90_1 {
    void sub_090ab00(void*, void*);
    char _0[0x208];
};
void lib__ZNSt13runtime_errorC2EPKc(void*, void*) __asm__("_ZNSt13runtime_errorC2EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern __attribute__((visibility("default"))) char lib__ZTVSt14overflow_error __asm__("_ZTVSt14overflow_error");
void C_90aa90::f_90aa90(void* x1, void* x2) {
    C_90aa90_1 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_090ab00(x1, x2);
    lib__ZNSt13runtime_errorC2EPKc(this, &fr8);
    m0 = ((char*)&lib__ZTVSt14overflow_error + 16);
}
}

namespace at_90b2a0 {
struct C_90b2a0;
struct C_90b2a0_1;
struct C_90b2a0 {
    void f_90b2a0(void* x1, void* x2, void* x3, void* x4);
    void* m0;
};
struct C_90b2a0_1 {
    void sub_090b770(void*, void*, void*, void*);
    char _0[0x208];
};
void lib__ZNSt11logic_errorC2EPKc(void*, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
void C_90b2a0::f_90b2a0(void* x1, void* x2, void* x3, void* x4) {
    C_90b2a0_1 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_090b770(x1, x2, x3, x4);
    lib__ZNSt11logic_errorC2EPKc(this, &fr8);
    m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
}
}

namespace at_90b330 {
struct C_90b330;
struct C_90b330_1;
struct C_90b330 {
    void f_90b330(void* x1, void* x2);
    void* m0;
};
struct C_90b330_1 {
    void sub_090b3a0(void*, void*);
    char _0[0x208];
};
void lib__ZNSt11logic_errorC2EPKc(void*, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
void C_90b330::f_90b330(void* x1, void* x2) {
    C_90b330_1 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_090b3a0(x1, x2);
    lib__ZNSt11logic_errorC2EPKc(this, &fr8);
    m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
}
}

namespace at_90b770 {
struct C_90b770;
struct C_90b770_1;
struct C_90b770_4;
struct C_90b770_5;
struct C_90b770_2;
struct C_90b770_3;
struct C_90b770 {
    void f_90b770(C_90b770_3* x1, void* x2, void* x3, void* x4);
    char _0[0x200];
    void* m200;
};
struct C_90b770_1 {
    void sub_090b830(void*, void*, void*, void*, void*);
    void* m0;
};
struct C_90b770_4 {
};
struct C_90b770_5 {
};
struct C_90b770_2 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_90b770_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_90b770_5 m60;
    char _61[0x97];
};
struct C_90b770_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_90b770::f_90b770(C_90b770_3* x1, void* x2, void* x3, void* x4) {
    void* at1;
    C_90b770_1 frh;
    C_90b770_2 fr8;
    fr8.sub_0023f80(this, 512);
    frh.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    frh.sub_090b830(x1->m0, x1->m8, x2, x3, x4);
    c2.on = false;
    }
    m200 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_90bd60 {
struct C_90bd60;
struct C_90bd60_1;
struct C_90bd60_2;
struct C_90bd60_3;
struct C_90bd60 {
    unsigned sub_090a1c0(unsigned);
    unsigned sub_090a7c0(unsigned);
    unsigned sub_090bed0();
    unsigned f_90bd60();
    char _0[0x28];
    unsigned long m28;
    unsigned m30;
};
struct C_90bd60_1 {
    void* m0;
};
struct C_90bd60_2 {
    void* m0;
    unsigned long m8;
};
struct C_90bd60_3 {
    unsigned char m0;
    char _1[0x3];
};
void sub_090aa90(void*, void*, void*);
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_90bd60_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZNSt14overflow_errorD1Ev __asm__("_ZNSt14overflow_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16cb672;
extern char data_16d2cb5;
extern char data_1b50ee0;
extern char data_1bdab70;
unsigned C_90bd60::f_90bd60() {
    C_90bd60_1* x0_17;
    unsigned x0_3;
    C_90bd60_1* x0_5;
    C_90bd60_1* x20_1;
    C_90bd60_1* x20_1a;
    unsigned x8_1;
    C_90bd60_2 fr10;
    unsigned char frc_; C_90bd60_3& frc = *(C_90bd60_3*)&frc_;
    x8_1 = sub_090a1c0(3) & 255;
    if (x8_1 != 9) {
        if (x8_1 == 3) {
            x0_3 = sub_090a7c0(3);
            if (x0_3 >> 31 & 1 || (int)m30 <= (int)x0_3) {
                x0_5 = lib___cxa_allocate_exception(16);
                x20_1 = x0_5;
                {
                auto c18_ = [&]() INLINE {
                    lib___cxa_free_exception(x20_1);
                };
                Guard<decltype(c18_)> c18{c18_, true};
                lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16d2cb5);
                c18.on = false;
                }
                x20_1->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
                lib___cxa_throw(x20_1, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
                __builtin_unreachable();
            }
            return *(unsigned char*)((char*)m28 + (long)(int)x0_3);
        }
L90be0c:;
        x20_1a = lib___cxa_allocate_exception(16);
        fr10.m0 = &data_16cb672;
        fr10.m8 = 54;
        {
        auto c19_ = [&]() INLINE {
            lib___cxa_free_exception(x20_1a);
        };
        Guard<decltype(c19_)> c19{c19_, true};
        frc.m0 = sub_090a1c0(3);
        sub_090aa90(x20_1a, &fr10, &frc);
        c19.on = false;
        }
        {
        auto c20_ = [&]() INLINE {
        };
        Guard<decltype(c20_)> c20{c20_, true};
        lib___cxa_throw(x20_1a, &data_1bdab70, &lib__ZNSt14overflow_errorD1Ev);
        c20.on = false;
        }
        __builtin_unreachable();
    }
    if ((int)sub_090bed0() <= 127) {
        x0_3 = sub_090a7c0(3);
        if (x0_3 >> 31 & 1 || (int)m30 <= (int)x0_3) {
            x0_17 = lib___cxa_allocate_exception(16);
            x20_1 = x0_17;
            {
            auto c21_ = [&]() INLINE {
                lib___cxa_free_exception(x20_1);
            };
            Guard<decltype(c21_)> c21{c21_, true};
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_17, &data_16d2cb5);
            c21.on = false;
            }
            x20_1->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
            lib___cxa_throw(x20_1, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
            __builtin_unreachable();
        }
        return *(unsigned char*)((char*)m28 + (long)(int)x0_3);
    }
    goto L90be0c;
}
}

namespace at_90c100 {
struct C_90c100;
struct C_90c100_1;
struct C_90c100 {
    void f_90c100(void* x1, void* x2, void* x3);
    void* m0;
};
struct C_90c100_1 {
    void sub_090c180(void*, void*, void*);
    char _0[0x208];
};
void lib__ZNSt11logic_errorC2EPKc(void*, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
void C_90c100::f_90c100(void* x1, void* x2, void* x3) {
    C_90c100_1 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_090c180(x1, x2, x3);
    lib__ZNSt11logic_errorC2EPKc(this, &fr8);
    m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
}
}

namespace at_90c180 {
struct C_90c180;
struct C_90c180_4;
struct C_90c180_5;
struct C_90c180_1;
struct C_90c180_2;
struct C_90c180_3;
struct C_90c180 {
    void f_90c180(C_90c180_3* x1, void* x2, void* x3);
    char _0[0x200];
    void* m200;
};
struct C_90c180_4 {
};
struct C_90c180_5 {
};
struct C_90c180_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_90c180_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_90c180_5 m60;
    char _61[0x97];
};
struct C_90c180_2 {
    void sub_090c230(void*, void*, void*, void*);
    void* m0;
};
struct C_90c180_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_90c180::f_90c180(C_90c180_3* x1, void* x2, void* x3) {
    void* at1;
    C_90c180_1 fr8;
    C_90c180_2 fr0;
    fr8.sub_0023f80(this, 512);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_090c230(x1->m0, x1->m8, x2, x3);
    c2.on = false;
    }
    m200 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_90c840 {
struct C_90c840_0;
struct C_90c840_1;
struct C_90c840_2;
struct C_90c840_0 {
    unsigned char m0;
};
struct C_90c840_1 {
    unsigned char m0;
};
struct C_90c840_2 {
    unsigned char m0;
    C_90c840_0 m1;
    char _2[0x6];
    unsigned long m8;
    C_90c840_0* m10;
};
[[noreturn]] void lib__ZNKSt3__121__basic_string_commonILb1EE20__throw_length_errorEv(void*) __asm__("_ZNKSt3__121__basic_string_commonILb1EE20__throw_length_errorEv");
void f_90c840(C_90c840_2* x0, C_90c840_1* x1, C_90c840_1* x2) {
    C_90c840_0* x19_2;
    unsigned long x23_1 = (unsigned long)x2 - (unsigned long)x1;
    if (x23_1 >= 0xfffffffffffffff0ul) {
        lib__ZNKSt3__121__basic_string_commonILb1EE20__throw_length_errorEv(x0);
    } else {
        C_90c840_1* x21_1 = x1;
        if (x23_1 <= 22) {
            x0->m0 = (unsigned)x23_1 << 1;
            x19_2 = &x0->m1;
        } else {
            unsigned long x22_1 = x23_1 + 16 & 0xfffffffffffffff0ul;
            C_90c840_0* x0_2 = (C_90c840_0*)::operator new(x22_1);
            x0->m10 = x0_2;
            x0->m8 = x23_1;
            *(void**)x0 = (void*)(x22_1 | 1);
            x19_2 = x0_2;
        }
        if (x21_1 != x2) {
            C_90c840_0* x8_4 = x19_2;
            do {
                unsigned x9_1 = x21_1->m0;
                x21_1 = x21_1 + 1;
                x8_4->m0 = x9_1;
                x8_4 = x8_4 + 1;
            } while (x2 != x21_1);
            x19_2 = (C_90c840_0*)((char*)x19_2 + x23_1);
        }
        x19_2->m0 = 0;
        return;
    }
}
}

namespace at_90dfe0 {
struct C_90dfe0;
struct C_90dfe0_3;
struct C_90dfe0_1;
struct C_90dfe0_2;
struct C_90dfe0 {
    void f_90dfe0(C_90dfe0_1* x1);
    char _0[0x8];
    C_90dfe0_2* m8;
};
struct C_90dfe0_3 {
};
struct C_90dfe0_1 {
    char _0[0x10];
    C_90dfe0_3 m10;
};
struct C_90dfe0_2 {
    void sub_0025190(void*);
};
void C_90dfe0::f_90dfe0(C_90dfe0_1* x1) {
    m8->sub_0025190(&x1->m10);
}
}

namespace at_90dff0 {
struct C_90dff0;
struct C_90dff0_1;
struct C_90dff0 {
    void f_90dff0();
    char _0[0x8];
    C_90dff0_1* m8;
};
struct C_90dff0_1 {
    void sub_0024f30(void*, unsigned);
};
extern char data_16dc46a;
void C_90dff0::f_90dff0() {
    m8->sub_0024f30(&data_16dc46a, 1);
}
}

namespace at_90e7b0 {
struct C_90e7b0_3;
struct C_90e7b0;
struct C_90e7b0_1;
struct C_90e7b0_2;
struct C_90e7b0_3 {
};
struct C_90e7b0 {
    void f_90e7b0(void* x1, void* x2, void* x3, C_90e7b0_2* x4);
    char _0[0x230];
    unsigned m230;
    char _234[0x4];
    C_90e7b0_3 m238;
    char _239[0xaf];
    unsigned char m2e8;
    char _2e9[0x7];
    int m2f0;
    char _2f4[0x4];
    void* m2f8;
};
struct C_90e7b0_1 {
    unsigned m0;
};
struct C_90e7b0_2 {
    void* m0;
};
unsigned lib__ZN2nn5audio17GetSampleByteSizeENS0_12SampleFormatE(unsigned) noexcept __asm__("_ZN2nn5audio17GetSampleByteSizeENS0_12SampleFormatE");
void C_90e7b0::f_90e7b0(void* x1, void* x2, void* x3, C_90e7b0_2* x4) {
    unsigned fre4_; C_90e7b0_1& fre4 = *(C_90e7b0_1*)&fre4_;
    if (x1 && x2 && x4) {
        fre4.m0 = 0;
        if (m2e8 != 0) {
            nn::audio::ProcessResamplerBuffer((nn::audio::ResamplerType*)&m238, (int*)&fre4, (short*)x1, (unsigned long)m2f8, (short const*)x2, (unsigned long)x3 / ((long)m2f0 << 1));
            unsigned x8_3 = fre4.m0;
            x4->m0 = (void*)(long)(int)((unsigned)m2f0 * x8_3 * lib__ZN2nn5audio17GetSampleByteSizeENS0_12SampleFormatE(m230));
        }
    }
}
}

namespace at_90e840 {
struct C_90e840_1;
struct C_90e840_2;
struct C_90e840;
struct C_90e840_1 {
    void* m0;
    void* m8;
};
struct C_90e840_2 {
};
struct C_90e840 {
    void f_90e840() noexcept;
    char _0[0xd];
    unsigned char md;
    char _e[0xba];
    C_90e840_2 mc8;
    char _c9[0x18f];
    C_90e840_1 m258;
    char _268[0x70];
    void* m2d8;
    void* m2e0;
};
void C_90e840::f_90e840() noexcept {
    if (md != 0) {
        nn::audio::CloseAudioOut((nn::audio::AudioOut*)&mc8);
        md = 0;
    }
    C_90e840_1* ar0 = &m258;
    C_90e840_1* el0 = ar0;
    do {
        void* x0_2 = el0[4].m0;
        el0[4].m0 = 0;
        if (x0_2) {
            ((void (*)(unsigned long))el0[4].m8)((unsigned long)x0_2);
        }
        void* x0_3 = el0->m0;
        el0->m0 = nullptr;
        if (x0_3) {
            ((void (*)(unsigned long))el0->m8)((unsigned long)x0_3);
        }
        el0 = el0 + 1;
    } while ((void*)el0 != (void*)(ar0 + 4));
    void* x0_10 = m2d8;
    m2d8 = nullptr;
    if (x0_10) {
        ((void (*)(unsigned long))m2e0)((unsigned long)x0_10);
    }
}
}

namespace at_90ea60 {
struct C_90ea60_3;
struct C_90ea60_4;
struct C_90ea60_5;
struct C_90ea60_2;
struct C_90ea60;
struct C_90ea60_1;
struct C_90ea60_3 {
    void sub_090ebd0();
};
struct C_90ea60_4 {
    void sub_090ec90();
};
struct C_90ea60_5 {
    void sub_090ec90();
};
struct C_90ea60_2 {
};
struct C_90ea60 {
    unsigned f_90ea60(void* x1);
    void* m0;
    char _8[0x8];
    C_90ea60_1* m10;
    unsigned m18;
    unsigned char m1c;
    char _1d[0x3];
    void* m20;
    char _28[0x8];
    unsigned m30;
    char _34[0x4];
    void* m38;
    void* m40;
    unsigned long m48;
    void* m50;
    C_90ea60_2 m58;
    char _59[0x1bf];
    unsigned long m218;
    char _220[0x18];
    unsigned char m238;
    char _239[0x7];
    C_90ea60_3 m240;
    char _241[0x17];
    C_90ea60_4 m258;
    char _259[0x17];
    C_90ea60_5 m270;
    char _271[0x1f];
    unsigned long m290;
    unsigned long m298;
    char _2a0[0x28];
    void* m2c8;
    unsigned long m2d0;
    unsigned long m2d8;
    void* m2e0;
    unsigned char m2e8;
    char _2e9[0x1];
    unsigned char m2ea;
    char _2eb[0x15];
    unsigned long m300;
    void* m308;
    char _310[0x8];
    unsigned m318;
};
struct C_90ea60_1 {
    unsigned m0;
    char _4[0xc];
    void* m10;
    unsigned long m18;
};
void sub_090e3e0(unsigned);
void sub_090eda0(void*);
void sub_090eea0();
unsigned lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(void*, void*, void*, unsigned long, void*, unsigned, unsigned) noexcept __asm__("_ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii");
extern char data_16ebd92;
extern nn::mem::StandardAllocator data_1cab190;
unsigned C_90ea60::f_90ea60(void* x1) {
    unsigned x0_11;
    unsigned x0_13;
    C_90ea60_1* x0_5;
    unsigned long x0_9;
    C_90ea60_1* x20_1;
    unsigned long x3_1;
    C_90ea60_1* x8_5;
    m30 = 2;
    m290 = 5;
    m218 = 16;
    m0 = nullptr;
    m20 = nullptr;
    m18 = 0;
    m38 = nullptr;
    m298 = 32768;
    m1c = 0;
    m2c8 = x1;
    m2d8 = 0xfffffffffffffffful;
    m2d0 = 0xfffffffffffffffful;
    m2e0 = nullptr;
    m2e8 = 0;
    m238 = 0;
    m2ea = 0;
    m300 = 32768;
    m308 = nullptr;
    m240.sub_090ebd0();
    m258.sub_090ec90();
    m270.sub_090ec90();
    m318 = 0;
    x0_5 = (C_90ea60_1*)::operator new(768);
    sub_090e3e0((unsigned)(unsigned long)x0_5);
    x20_1 = m10;
    m10 = x0_5;
    if (x20_1) {
        sub_090eda0(x20_1);
        ::operator delete(x20_1);
        if (!m10) {
            goto L90ebac;
        }
    }
    x3_1 = (unsigned long)data_1cab190.Allocate((unsigned long)m40, 4096);
    x0_9 = m48;
    m48 = x3_1;
    if (x0_9 != 0) {
        [&]() INLINE noexcept { ((void (*)(unsigned))m50)((unsigned)x0_9); }();
        x3_1 = m48;
    }
    if (x3_1 != 0) {
        x0_11 = lib__ZN2nn2os12CreateThreadEPNS0_10ThreadTypeEPFvPvES3_S3_mii(&m58, (void*)sub_090eea0, this, x3_1, m40, 12, 1);
        *(unsigned char*)((char*)this + 26) = 1;
        if (x0_11 == 0) {
            nn::os::SetThreadName((nn::os::ThreadType*)&m58, (char const*)&data_16ebd92);
        }
        x8_5 = m10;
        x0_13 = 0;
        x8_5->m0 = 0;
        x8_5->m10 = nullptr;
        x8_5->m18 = 16;
    } else {
L90ebac:;
        x0_13 = 4098;
    }
    return x0_13;
}
}

}
// family 0x0900750 _ZN3per9at_9007508C_9007508f_900750Ev
// family 0x0900c40 _ZN3per9at_900c408f_900c40Ev
// family 0x0901520 _ZN3per9at_9015208f_901520Ev
// family 0x0901b10 _ZN3per9at_901b108f_901b10EPNS0_10C_901b10_0EPv
// family 0x09020a0 _ZN3per9at_9020a08f_9020a0EPNS0_10C_9020a0_1EPNS0_10C_9020a0_2E
// family 0x0902150 _ZN3per9at_9021508C_9021508f_902150Ev
// family 0x0902420 _ZN3per9at_9024208C_9024208f_902420EPNS0_10C_902420_1E
// family 0x09024b0 _ZN3per9at_9024b08C_9024b08f_9024b0Ev
// family 0x09024e0 _ZN3per9at_9024e08f_9024e0EPNS0_10C_9024e0_1E
// family 0x0902580 _ZN3per9at_9025808f_902580Ev
// family 0x0902bf0 _ZN3per9at_902bf08f_902bf0EPv
// family 0x0902e00 _ZN3per9at_902e008C_902e008f_902e00EPNS0_10C_902e00_2E
// family 0x0903230 _ZN3per9at_9032308f_903230Ev
// family 0x09037b0 _ZN3per9at_9037b08f_9037b0EPNS0_10C_9037b0_1E
// family 0x0903860 _ZN3per9at_9038608C_9038608f_903860EPNS0_10C_903860_2E
// family 0x0904a00 _ZN3per9at_904a008C_904a008f_904a00EPNS0_10C_904a00_2E
// family 0x0904c20 _ZN3per9at_904c208f_904c20Ev
// family 0x0905aa0 _ZN3per9at_905aa08C_905aa08f_905aa0EPNS0_10C_905aa0_1E
// family 0x0909770 _ZN3per9at_9097708f_909770EPNS0_10C_909770_3EPNS0_10C_909770_2E
// family 0x090a0d0 _ZN3per9at_90a0d08f_90a0d0EPNS0_10C_90a0d0_2EPNS0_10C_90a0d0_3E
// family 0x090aa90 _ZN3per9at_90aa908C_90aa908f_90aa90EPvS2_
// family 0x090b2a0 _ZN3per9at_90b2a08C_90b2a08f_90b2a0EPvS2_S2_S2_
// family 0x090b330 _ZN3per9at_90b3308C_90b3308f_90b330EPvS2_
// family 0x090b770 _ZN3per9at_90b7708C_90b7708f_90b770EPNS0_10C_90b770_3EPvS4_S4_
// family 0x090bd60 _ZN3per9at_90bd608C_90bd608f_90bd60Ev
// family 0x090c100 _ZN3per9at_90c1008C_90c1008f_90c100EPvS2_S2_
// family 0x090c180 _ZN3per9at_90c1808C_90c1808f_90c180EPNS0_10C_90c180_3EPvS4_
// family 0x090c840 _ZN3per9at_90c8408f_90c840EPNS0_10C_90c840_2EPNS0_10C_90c840_1ES4_
// family 0x090dfe0 _ZN3per9at_90dfe08C_90dfe08f_90dfe0EPNS0_10C_90dfe0_1E
// family 0x090dff0 _ZN3per9at_90dff08C_90dff08f_90dff0Ev
// family 0x090e7b0 _ZN3per9at_90e7b08C_90e7b08f_90e7b0EPvS2_S2_PNS0_10C_90e7b0_2E
// family 0x090e840 _ZN3per9at_90e8408C_90e8408f_90e840Ev
// family 0x090ea60 _ZN3per9at_90ea608C_90ea608f_90ea60EPv
