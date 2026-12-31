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
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Free(void*) noexcept; void* Finalize() noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; };
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; };
}}

namespace per {
namespace at_1079060 {
struct C_1079060_0;
struct C_1079060_1;
struct C_1079060_0 {
    void* m0;
};
struct C_1079060_1 {
    void* m0;
};
extern C_1079060_0 data_1cc8f08;
extern C_1079060_1 data_1cc8f10;
void f_1079060() noexcept {
    void* x0_1 = data_1cc8f08.m0;
    data_1cc8f08.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cc8f10.m0)((unsigned long)x0_1);
    }
}
}

namespace at_1079300 {
struct C_1079300_0;
struct C_1079300_1;
struct C_1079300_0 {
    virtual void v0(void*);
};
struct C_1079300_1 {
    char _0[0x48];
    int m48;
};
void sub_0fdf0d0();
extern char data_1cc6f60;
void f_1079300(C_1079300_1* x0) {
    C_1079300_0* x19_1 = *(C_1079300_0**)((char*)((unsigned long)x0 + ((long)x0->m48 << 5)) + 8);
    sub_0fdf0d0();
    if (x19_1) {
        x19_1->v0(&data_1cc6f60);
        return;
    }
}
}

namespace at_107a990 {
struct C_107a990;
struct C_107a990_1;
struct C_107a990_2;
struct C_107a990_3;
struct C_107a990_4;
struct C_107a990_5;
struct C_107a990_6;
struct C_107a990_7;
struct C_107a990_8;
struct C_107a990_9;
struct C_107a990_10;
struct C_107a990_11;
struct C_107a990_12;
struct C_107a990_13;
struct C_107a990_14;
struct C_107a990 {
    void f_107a990() noexcept;
    char _0[0x28];
    C_107a990_7* m28;
    char _30[0x8];
    C_107a990_8* m38;
};
struct C_107a990_1 {
    char _0[0x88];
    C_107a990_9* m88;
    void* m90;
};
struct C_107a990_2 {
    char _0[0x88];
    C_107a990_10* m88;
    void* m90;
};
struct C_107a990_3 {
    char _0[0x88];
    C_107a990_11* m88;
    void* m90;
};
struct C_107a990_4 {
    char _0[0x88];
    C_107a990_12* m88;
    void* m90;
};
struct C_107a990_5 {
    char _0[0x88];
    C_107a990_13* m88;
    void* m90;
};
struct C_107a990_6 {
    char _0[0x88];
    C_107a990_14* m88;
    void* m90;
};
struct C_107a990_7 {
    C_107a990_1* m0;
    C_107a990_2* m8;
    C_107a990_3* m10;
    C_107a990_4* m18;
    C_107a990_5* m20;
};
struct C_107a990_8 {
    char _0[0x4];
    unsigned m4;
};
struct C_107a990_9 {
    void* sub_107a730() noexcept;
};
struct C_107a990_10 {
    void* sub_107a730() noexcept;
};
struct C_107a990_11 {
    void* sub_107a730() noexcept;
};
struct C_107a990_12 {
    void* sub_107a730() noexcept;
};
struct C_107a990_13 {
    void* sub_107a730() noexcept;
};
struct C_107a990_14 {
    void* sub_107a730() noexcept;
};
extern std::__1::recursive_mutex data_1cc8f18;
void C_107a990::f_107a990() noexcept {
    data_1cc8f18.lock();
    unsigned long x20_1 = m38->m4;
    if ((int)x20_1 >= 1) {
        C_107a990_1* x21_1 = m28->m0;
        x21_1->m90 = x21_1->m88->sub_107a730();
        if ((unsigned)x20_1 != 1) {
            C_107a990_2* x21_2 = m28->m8;
            x21_2->m90 = x21_2->m88->sub_107a730();
            if ((unsigned)x20_1 != 2) {
                C_107a990_3* x21_3 = m28->m10;
                x21_3->m90 = x21_3->m88->sub_107a730();
                if ((unsigned)x20_1 != 3) {
                    C_107a990_4* x21_4 = m28->m18;
                    x21_4->m90 = x21_4->m88->sub_107a730();
                    if ((unsigned)x20_1 != 4) {
                        C_107a990_5* x21_5 = m28->m20;
                        x21_5->m90 = x21_5->m88->sub_107a730();
                        if ((unsigned)x20_1 != 5) {
                            unsigned long x21_6 = 5;
                            do {
                                C_107a990_6* x22_1 = *(C_107a990_6**)((char*)m28 + (x21_6 << 3));
                                x22_1->m90 = x22_1->m88->sub_107a730();
                                x21_6 = x21_6 + 1;
                            } while (x20_1 != x21_6);
                        }
                    }
                }
            }
        }
    }
    data_1cc8f18.unlock();
}
}

namespace at_107b5d0 {
struct C_107b5d0 {
    void sub_107b620(void*);
    void f_107b5d0(void* x1);
    char _0[0x28];
    unsigned char m28;
    char _29[0x7];
    std::__1::mutex m30;
};
LOCAL void C_107b5d0::f_107b5d0(void* x1) {
    if (m28 != 0) {
        m30.lock();
        sub_107b620(x1);
        m30.unlock();
    }
}
}

namespace at_107b730 {
struct C_107b730_0 {
    void sub_107b770(void*, void*);
    void* m0;
    char _8[0x10];
};
extern nn::mem::StandardAllocator data_1cab190;
void f_107b730(void* x0, void* x1) {
    C_107b730_0 fr8;
    fr8.sub_107b770(x0, x1);
    void* x1_2 = fr8.m0;
    fr8.m0 = nullptr;
    if (x1_2) {
        data_1cab190.Free(x1_2);
    }
}
}

namespace at_107c5c0 {
struct C_107c5c0;
struct C_107c5c0_1;
struct C_107c5c0_2;
struct C_107c5c0_3;
struct C_107c5c0_4;
struct C_107c5c0_5;
struct C_107c5c0 {
    void f_107c5c0(C_107c5c0_3* x1, C_107c5c0_4* x2);
    char _0[0x8];
    C_107c5c0_5* m8;
};
struct C_107c5c0_1 {
    void sub_113e280();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_107c5c0_2 {
    void sub_113e260();
};
struct C_107c5c0_3 {
    char _0[0x18];
    void* m18;
};
struct C_107c5c0_4 {
    char _0[0x10];
    void* m10;
    char _18[0xa0];
    unsigned mb8;
    unsigned mbc;
};
struct C_107c5c0_5 {
    void sub_113f410(void*, void*, void*);
};
void C_107c5c0::f_107c5c0(C_107c5c0_3* x1, C_107c5c0_4* x2) {
    C_107c5c0_1 fr0;
    fr0.m20 = nullptr;
    fr0.m28 = nullptr;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.sub_113e280();
    *(unsigned*)((char*)&fr0 + 4) = x2->mb8;
    *(unsigned*)((char*)&fr0 + 8) = x2->mbc;
    (*(C_107c5c0_2*)((char*)&fr0 + 12)).sub_113e260();
    *(unsigned*)((char*)&fr0 + 24) = x2->mb8;
    *(unsigned*)((char*)&fr0 + 28) = x2->mbc;
    m8->sub_113f410(x1->m18, x2->m10, &fr0);
}
}

namespace at_107cbf0 {
struct C_107cbf0 {
    void f_107cbf0();
    unsigned char m0;
    char _1[0xf];
    void* m10;
    void* m18;
    char _20[0x8];
    void* m28;
    void* m30;
    char _38[0x10];
    Owner* m48;
    char _50[0x8];
    void* m58;
    void* m60;
};
void C_107cbf0::f_107cbf0() {
    m0 = 0;
    void* x0_1 = m58;
    if (x0_1) {
        m60 = x0_1;
        ::operator delete(x0_1);
    }
    Owner* x0_2 = m48;
    if (x0_2) {
        x0_2->__release_weak();
    }
    void* x0_3 = m28;
    if (x0_3) {
        m30 = x0_3;
        ::operator delete(x0_3);
    }
    void* x0_4 = m10;
    if (x0_4) {
        m18 = x0_4;
        ::operator delete(x0_4);
        return;
    }
}
}

namespace at_107d9c0 {
struct C_107d9c0;
struct C_107d9c0_1;
struct C_107d9c0_2;
struct C_107d9c0 {
    unsigned f_107d9c0(C_107d9c0_1* x1, C_107d9c0_2* x2);
    unsigned m0;
};
struct C_107d9c0_1 {
    unsigned m0;
};
struct C_107d9c0_2 {
    unsigned m0;
};
unsigned C_107d9c0::f_107d9c0(C_107d9c0_1* x1, C_107d9c0_2* x2) {
    unsigned x9_1 = x1->m0;
    unsigned x8_1 = m0;
    unsigned x10_1 = x2->m0;
    if ((int)x9_1 >= (int)x8_1) {
        if ((int)x10_1 >= (int)x9_1) {
            return 0;
        }
        x1->m0 = x10_1;
        x2->m0 = x9_1;
        unsigned x9_2 = x1->m0;
        unsigned x8_2 = m0;
        if ((int)x9_2 < (int)x8_2) {
            m0 = x9_2;
            x1->m0 = x8_2;
            return 2;
        }
        return 1;
    }
    if ((int)x10_1 < (int)x9_1) {
        m0 = x10_1;
        x2->m0 = x8_1;
        return 1;
    }
    m0 = x9_1;
    x1->m0 = x8_1;
    unsigned x9_3 = x2->m0;
    if ((int)x9_3 < (int)x8_1) {
        x1->m0 = x9_3;
        x2->m0 = x8_1;
        return 2;
    }
    return 1;
}
}

namespace at_107ddd0 {
struct C_107ddd0;
struct C_107ddd0_1;
struct C_107ddd0_2;
struct C_107ddd0_3;
struct C_107ddd0_4;
struct C_107ddd0 {
    void f_107ddd0();
    C_107ddd0_1* m0;
};
struct C_107ddd0_1 {
    C_107ddd0_2* sub_1188d80();
    C_107ddd0_3* sub_1188db0();
    C_107ddd0_4* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
};
struct C_107ddd0_2 {
    char _0[0xb];
    unsigned char mb;
};
struct C_107ddd0_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_107ddd0_4 {
    char _0[0x2c];
    unsigned m2c;
};
void C_107ddd0::f_107ddd0() {
    C_107ddd0_1* x0_1;
    C_107ddd0_2* x0_10;
    C_107ddd0_3* x0_2;
    C_107ddd0_1* x0_3;
    C_107ddd0_3* x0_4;
    C_107ddd0_2* x0_6;
    C_107ddd0_1* x0_7;
    C_107ddd0_3* x0_8;
    C_107ddd0_4* x8_1;
    C_107ddd0_1* x8_10;
    C_107ddd0_1* x8_11;
    C_107ddd0_4* x8_12;
    C_107ddd0_4* x8_5;
    unsigned x9_1;
    unsigned x9_2;
    unsigned x9_5;
    x0_1 = m0;
    if (!x0_1) {
        goto L107de90;
    }
n1:;
    x8_1 = x0_1->m0;
    if (!x8_1) {
        goto L107de80;
    }
n2:;
    x9_1 = x0_1->m8;
    if (x9_1 != x8_1->m2c) {
        goto L107de80;
    }
n3:;
    x0_2 = x0_1->sub_1188db0();
    if (!x0_2 || (int)x0_2->m17c < 1 || x0_2->mc == 0) {
        goto L107de80;
    }
n6:;
    x0_3 = m0;
    if (!x0_3) {
        goto L107de90;
    }
n7:;
    x8_5 = x0_3->m0;
    if (!x8_5) {
        goto L107de6c;
    }
n8:;
    x9_2 = x0_3->m8;
    if (x9_2 != x8_5->m2c) {
        goto L107de6c;
    }
n9:;
    x0_4 = x0_3->sub_1188db0();
    if (!x0_4 || (int)x0_4->m17c < 1 || x0_4->mc == 0) {
        goto L107de6c;
    }
n12:;
    x0_6 = m0->sub_1188d80();
    if (x0_6 && x0_6->mb != 0) {
        goto L107de9c;
    }
L107de6c:;
    x8_10 = m0;
    if (!x8_10) {
        goto L107de90;
    }
n15:;
    x8_10->m18 = x8_10->m18 | 1;
L107de80:;
    x8_11 = m0;
    if (!x8_11) {
        goto L107de90;
    }
n16:;
    x8_11->m10 = nullptr;
    m0 = nullptr;
L107de90:;
    return;
L107de9c:;
    x0_7 = m0;
    if (!x0_7) {
        goto L107de90;
    }
n17:;
    x8_12 = x0_7->m0;
    if (!x8_12) {
        goto L107de80;
    }
n18:;
    x9_5 = x0_7->m8;
    if (x9_5 != x8_12->m2c) {
        goto L107de80;
    }
n19:;
    x0_8 = x0_7->sub_1188db0();
    if (!x0_8 || (int)x0_8->m17c < 1 || x0_8->mc == 0) {
        goto L107de80;
    }
n22:;
    x0_10 = m0->sub_1188d80();
    if (x0_10 && x0_10->mb == 0) {
        goto L107de6c;
    }
    goto L107de80;
}
}

namespace at_107def0 {
struct C_107def0;
struct C_107def0_1;
struct C_107def0_2;
struct C_107def0_3;
struct C_107def0_4;
struct C_107def0 {
    void f_107def0();
    C_107def0_1* m0;
};
struct C_107def0_1 {
    C_107def0_4* sub_1188d80();
    C_107def0_3* sub_1188db0();
    C_107def0_2* m0;
    unsigned m8;
    char _c[0x14];
    unsigned m20;
};
struct C_107def0_2 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_107def0_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_107def0_4 {
    char _0[0xb];
    unsigned char mb;
};
void C_107def0::f_107def0() {
    C_107def0_1* x0_1 = m0;
    if (x0_1) {
        C_107def0_2* x8_1 = x0_1->m0;
        if (x8_1 && x0_1->m8 == x8_1->m2c) {
            C_107def0_3* x0_2 = x0_1->sub_1188db0();
            if (x0_2 && (int)x0_2->m17c >= 1 && x0_2->mc != 0) {
                C_107def0_4* x0_4 = m0->sub_1188d80();
                if (x0_4) {
                    x0_4->mb = 1;
                    m0->m20 = 0;
                }
            }
        }
    }
}
}

namespace at_107df70 {
struct C_107df70;
struct C_107df70_1;
struct C_107df70_2;
struct C_107df70_3;
struct C_107df70_4;
struct C_107df70 {
    void f_107df70(void* x1);
    C_107df70_1* m0;
};
struct C_107df70_1 {
    C_107df70_4* sub_1188d80();
    C_107df70_3* sub_1188db0();
    C_107df70_2* m0;
    unsigned m8;
};
struct C_107df70_2 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_107df70_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_107df70_4 {
    void sub_1188d30(void*);
};
void C_107df70::f_107df70(void* x1) {
    C_107df70_1* x0_1 = m0;
    if (x0_1) {
        C_107df70_2* x8_1 = x0_1->m0;
        if (!x8_1 || x0_1->m8 != x8_1->m2c) {
            return;
        }
        C_107df70_3* x0_2 = x0_1->sub_1188db0();
        if (!x0_2 || (int)x0_2->m17c < 1 || x0_2->mc == 0) {
            return;
        }
        C_107df70_4* x0_4 = m0->sub_1188d80();
        if (x0_4) {
            x0_4->sub_1188d30(x1);
            return;
        }
        return;
    }
}
}

namespace at_107dff0 {
struct C_107dff0;
struct C_107dff0_1;
struct C_107dff0_2;
struct C_107dff0_3;
struct C_107dff0_4;
struct C_107dff0_5;
struct C_107dff0 {
    void f_107dff0(C_107dff0_5* x1);
    C_107dff0_1* m0;
};
struct C_107dff0_1 {
    C_107dff0_4* sub_1188d80();
    C_107dff0_3* sub_1188db0();
    C_107dff0_2* m0;
    unsigned m8;
};
struct C_107dff0_2 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_107dff0_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_107dff0_4 {
    char _0[0x90];
    V4 m90;
};
struct C_107dff0_5 {
    V4 m0;
};
void C_107dff0::f_107dff0(C_107dff0_5* x1) {
    C_107dff0_1* x0_1 = m0;
    if (x0_1) {
        C_107dff0_2* x8_1 = x0_1->m0;
        if (x8_1 && x0_1->m8 == x8_1->m2c) {
            C_107dff0_3* x0_2 = x0_1->sub_1188db0();
            if (x0_2 && (int)x0_2->m17c >= 1 && x0_2->mc != 0) {
                C_107dff0_4* x0_4 = m0->sub_1188d80();
                if (x0_4) {
                    x1->m0 = x0_4->m90;
                }
            }
        }
    }
}
}

namespace at_107e060 {
struct C_107e060;
struct C_107e060_1;
struct C_107e060_2;
struct C_107e060_3;
struct C_107e060_4;
struct C_107e060_5;
struct C_107e060 {
    void f_107e060(C_107e060_5* x1);
    C_107e060_1* m0;
};
struct C_107e060_1 {
    C_107e060_4* sub_1188d80();
    C_107e060_3* sub_1188db0();
    C_107e060_2* m0;
    unsigned m8;
};
struct C_107e060_2 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_107e060_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_107e060_4 {
    char _0[0x1f0];
    void* m1f0;
    void* m1f8;
};
struct C_107e060_5 {
    void* m0;
    void* m8;
};
void C_107e060::f_107e060(C_107e060_5* x1) {
    C_107e060_1* x0_1 = m0;
    if (x0_1) {
        C_107e060_2* x8_1 = x0_1->m0;
        if (x8_1 && x0_1->m8 == x8_1->m2c) {
            C_107e060_3* x0_2 = x0_1->sub_1188db0();
            if (x0_2 && (int)x0_2->m17c >= 1 && x0_2->mc != 0) {
                C_107e060_4* x0_4 = m0->sub_1188d80();
                if (x0_4) {
                    x0_4->m1f8 = x1->m8;
                    x0_4->m1f0 = x1->m0;
                }
            }
        }
    }
}
}

namespace at_107e7d0 {
struct C_107e7d0;
struct C_107e7d0_1;
struct C_107e7d0_2;
struct C_107e7d0_3;
struct C_107e7d0_4;
struct C_107e7d0 {
    void f_107e7d0();
    C_107e7d0_2* m0;
    C_107e7d0_1* m8;
    void* m10;
};
struct C_107e7d0_1 {
    C_107e7d0_4* m0;
    C_107e7d0_1* m8;
};
struct C_107e7d0_2 {
    char _0[0x8];
    C_107e7d0_3* m8;
};
struct C_107e7d0_3 {
    C_107e7d0_4* m0;
};
struct C_107e7d0_4 {
    char _0[0x8];
    C_107e7d0_3* m8;
};
void C_107e7d0::f_107e7d0() {
    C_107e7d0_1* x20_1;
    if (m10) {
        C_107e7d0_2* x8_2 = m0;
        C_107e7d0_1* x0_1 = m8;
        x0_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x0_1->m0;
        m10 = nullptr;
        if ((void*)x0_1 != (void*)this) {
            do {
                x20_1 = x0_1->m8;
                ::operator delete(x0_1);
                x0_1 = x20_1;
            } while ((void*)x20_1 != (void*)this);
        }
    }
}
}

namespace at_107e890 {
struct C_107e890;
struct C_107e890_1;
struct C_107e890_2;
struct C_107e890_3;
struct C_107e890_4;
struct C_107e890 {
    void f_107e890();
    C_107e890_2* m0;
    C_107e890_1* m8;
    void* m10;
};
struct C_107e890_1 {
    C_107e890_4* m0;
    C_107e890_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_107e890_2 {
    char _0[0x8];
    C_107e890_3* m8;
};
struct C_107e890_3 {
    C_107e890_4* m0;
};
struct C_107e890_4 {
    char _0[0x8];
    C_107e890_3* m8;
};
void C_107e890::f_107e890() {
    C_107e890_1* x22_1;
    if (m10) {
        C_107e890_2* x8_2 = m0;
        C_107e890_1* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if ((void*)x20_1 != (void*)this) {
            do {
                x22_1 = x20_1->m8;
                Owner* x21_1 = x20_1->m18;
                if (x21_1) {
                    x21_1->__release_shared();
                }
                ::operator delete(x20_1);
                x20_1 = x22_1;
            } while ((void*)x22_1 != (void*)this);
        }
    }
}
}

namespace at_107e940 {
struct C_107e940_0 {
    void* m0;
    unsigned char m8;
    char _9[0x47];
    unsigned char m50;
    char _51[0x7];
    void* m58;
};
extern char data_1c4ba08;
void* f_107e940(C_107e940_0* x0) {
    x0->m0 = &data_1c4ba08;
    C_107e940_0* x20_1 = x0;
    nn::mem::StandardAllocator* x19_1 = &(*(nn::mem::StandardAllocator*)((char*)x0 + 8));
    if (x0->m50 != 0) {
        x0 = (C_107e940_0*)x19_1->Finalize();
        x20_1->m50 = 0;
        x20_1->m58 = nullptr;
    }
    if (x20_1->m8 != 0) {
        return x19_1->Finalize();
    }
    return x0;
}
}

namespace at_107e9d0 {
struct C_107e9d0_1;
struct C_107e9d0;
struct C_107e9d0_1 {
};
struct C_107e9d0 {
    void* f_107e9d0();
    char _0[0x8];
    C_107e9d0_1 m8;
    char _9[0x47];
    unsigned char m50;
};
void* lib__ZN2nn3mem17StandardAllocator8AllocateEmm(void*, void*) __asm__("_ZN2nn3mem17StandardAllocator8AllocateEmm");
void* C_107e9d0::f_107e9d0() {
    void* x1;
    if (m50 != 0) {
        return lib__ZN2nn3mem17StandardAllocator8AllocateEmm(&m8, x1);
    }
    return nullptr;
}
}

namespace at_107ef40 {
struct C_107ef40_5;
struct C_107ef40_4;
struct C_107ef40;
struct C_107ef40_1;
struct C_107ef40_2;
struct C_107ef40_3;
struct C_107ef40_5 {
    C_107ef40_1* sub_107f3c0(void*);
};
struct C_107ef40_4 {
};
struct C_107ef40 {
    void f_107ef40();
    C_107ef40_2* m0;
    C_107ef40_4 m8;
    char _9[0x10f];
    C_107ef40_5 m118;
    char _119[0x7];
    C_107ef40_1* m120;
};
struct C_107ef40_1 {
    char _0[0x10];
    void* m10;
    Owner* m18;
    int m20;
};
struct C_107ef40_2 {
    void sub_11a5550(void*, unsigned, void*, void*, void*, void*, void*, float, float, float, float, float, float, float, float);
    char _0[0x98];
    unsigned long m98;
};
struct C_107ef40_3 {
    float sub_119b650(void*, void*);
    char _0[0x9];
    unsigned char m9;
};
void sub_107f020();
void C_107ef40::f_107ef40() {
    float s1;
    float s2;
    float s3;
    float s4;
    float s5;
    float s6;
    float s7;
    C_107ef40_1* x0_4;
    void* x3;
    void* x4;
    void* x5;
    void* x6;
    void* x7;
    C_107ef40_1* x21_1p = m120;
    C_107ef40_1* x21_1 = x21_1p;
    if ((void*)&m118 != (void*)x21_1p) {
        do {
            C_107ef40_2* x8_1 = m0;
            unsigned long x9_1 = (long)x21_1->m20;
            C_107ef40_3* x0_1 = *(C_107ef40_3**)((char*)x8_1->m98 + (x9_1 << 3));
            if (x0_1 && x0_1->m9 != 0) {
                float s0_1 = x0_1->sub_119b650((void*)sub_107f020, nullptr);
                m0->sub_11a5550(&m8, (unsigned)x21_1->m20, x3, x4, x5, x6, x7, s0_1, s1, s2, s3, s4, s5, s6, s7);
            }
            Owner* x24_1 = x21_1->m18;
            x21_1->m10 = nullptr;
            x21_1->m18 = nullptr;
            if (x24_1) {
                x24_1->__release_shared();
            }
            x0_4 = m118.sub_107f3c0(x21_1);
            x21_1 = x0_4;
        } while ((void*)&m118 != (void*)x0_4);
    }
}
}

namespace at_107f3c0 {
struct C_107f3c0;
struct C_107f3c0_1;
struct C_107f3c0_2;
struct C_107f3c0_3;
struct C_107f3c0 {
    void* f_107f3c0(C_107f3c0_3* x1);
    char _0[0x10];
    unsigned long m10;
};
struct C_107f3c0_1 {
    C_107f3c0_2* m0;
};
struct C_107f3c0_2 {
    char _0[0x8];
    C_107f3c0_1* m8;
};
struct C_107f3c0_3 {
    C_107f3c0_2* m0;
    C_107f3c0_1* m8;
    char _10[0x8];
    Owner* m18;
};
void* C_107f3c0::f_107f3c0(C_107f3c0_3* x1) {
    C_107f3c0_1* x20_1 = x1->m8;
    x1->m0->m8 = x20_1;
    x1->m8->m0 = x1->m0;
    m10 = m10 - 1;
    Owner* x21_1 = x1->m18;
    if (x21_1) {
        x21_1->__release_shared();
    }
    ::operator delete(x1);
    return x20_1;
}
}

namespace at_107f450 {
struct C_107f450_0;
struct C_107f450_1;
struct C_107f450_0 {
    void* m0;
};
struct C_107f450_1 {
    void* m0;
};
extern C_107f450_0 data_1ccef58;
extern C_107f450_1 data_1ccef60;
void f_107f450() noexcept {
    void* x0_1 = data_1ccef58.m0;
    data_1ccef58.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1ccef60.m0)((unsigned long)x0_1);
    }
}
}

}
// family 0x1079060 _ZN3per10at_10790609f_1079060Ev
// family 0x1079300 _ZN3per10at_10793009f_1079300EPNS0_11C_1079300_1E
// family 0x107a990 _ZN3per10at_107a9909C_107a9909f_107a990Ev
// family 0x107b5d0 _ZN3per10at_107b5d09C_107b5d09f_107b5d0EPv
// family 0x107b730 _ZN3per10at_107b7309f_107b730EPvS1_
// family 0x107c5c0 _ZN3per10at_107c5c09C_107c5c09f_107c5c0EPNS0_11C_107c5c0_3EPNS0_11C_107c5c0_4E
// family 0x107cbf0 _ZN3per10at_107cbf09C_107cbf09f_107cbf0Ev
// family 0x107d9c0 _ZN3per10at_107d9c09C_107d9c09f_107d9c0EPNS0_11C_107d9c0_1EPNS0_11C_107d9c0_2E
// family 0x107ddd0 _ZN3per10at_107ddd09C_107ddd09f_107ddd0Ev
// family 0x107def0 _ZN3per10at_107def09C_107def09f_107def0Ev
// family 0x107df70 _ZN3per10at_107df709C_107df709f_107df70EPv
// family 0x107dff0 _ZN3per10at_107dff09C_107dff09f_107dff0EPNS0_11C_107dff0_5E
// family 0x107e060 _ZN3per10at_107e0609C_107e0609f_107e060EPNS0_11C_107e060_5E
// family 0x107e7d0 _ZN3per10at_107e7d09C_107e7d09f_107e7d0Ev
// family 0x107e890 _ZN3per10at_107e8909C_107e8909f_107e890Ev
// family 0x107e940 _ZN3per10at_107e9409f_107e940EPNS0_11C_107e940_0E
// family 0x107e9d0 _ZN3per10at_107e9d09C_107e9d09f_107e9d0Ev
// family 0x107ef40 _ZN3per10at_107ef409C_107ef409f_107ef40Ev
// family 0x107f3c0 _ZN3per10at_107f3c09C_107f3c09f_107f3c0EPNS0_11C_107f3c0_3E
// family 0x107f450 _ZN3per10at_107f4509f_107f450Ev
