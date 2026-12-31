// build: lto
// Members of std::function for lambdas that keep two shared pointers of which the second is mostly empty, and
// destructors of classes with two shared pointers of which one or both are mostly empty. Names are guesses.
#include "lib/captures.h"

namespace per {
template <int N> struct Extra : Class {};        // what the pointers point to
CAPTURES(MainAndExtra, std::shared_ptr<Extra<1>> a; std::shared_ptr<Extra<2>> b;)
CAPTURES(MainPtrExtra, std::shared_ptr<Extra<1>> a; Class* p; std::shared_ptr<Extra<2>> b;)
CAPTURES(MainAndSeldom, std::shared_ptr<Extra<1>> a; std::shared_ptr<Extra<5>> b;)          // empty a little less often
CAPTURES(MainPtrSeldom, std::shared_ptr<Extra<1>> a; Class* p; std::shared_ptr<Extra<5>> b;)

CAPTURES(WeakThreeShared, std::weak_ptr<Class> a; std::shared_ptr<Extra<7>> b; std::shared_ptr<Extra<8>> c; std::shared_ptr<Extra<8>> d;)
CAPTURES(FourShared, std::shared_ptr<Extra<8>> a; std::shared_ptr<Extra<7>> b; std::shared_ptr<Extra<8>> c; std::shared_ptr<Extra<8>> d;)

struct Based { virtual ~Based(); };              // 0x111f2b0 for most of these classes
template <int At, int Next> struct Loaded : Based {
    char _8[At - 8];
    std::shared_ptr<Extra<3>> a;                 // At
    char _a[Next - At - 0x10];                   // may be empty
    std::shared_ptr<Extra<4>> b;                 // Next
    ~Loaded() override {}
};
struct Unowned { virtual ~Unowned() {} };        // a base that has nothing to destroy
template <int At, int Next> struct Paired : Unowned {
    char _8[At - 8];
    std::shared_ptr<Extra<1>> a;
    char _a[Next - At - 0x10];
    std::shared_ptr<Extra<2>> b;
    ~Paired() override {}
};
KEEP void constructPaired(void* p, void* q) { new (p) Paired<0x2e0, 0x2f0>; new (q) Paired<0x2a8, 0x2b8>; }
template <int At> struct Only : Based {
    char _8[At - 8];
    std::shared_ptr<Extra<6>> a;                 // At
    ~Only() override {}
};
template <int At> KEEP void constructOnly(void* p) { new (p) Only<At>; }
template <int At, int Next> KEEP void construct(void* p) { new (p) Loaded<At, Next>; }
template void construct<0x10, 0x28>(void*);
template void construct<0x78, 0x90>(void*);
template void construct<0x90, 0xa8>(void*);
template void construct<0x98, 0xb0>(void*);
template void construct<0xd0, 0xe8>(void*);
template void construct<0x138, 0x150>(void*);
template void construct<0x148, 0x158>(void*);
template void construct<0x298, 0x2b0>(void*);
template void construct<0x2a8, 0x2b8>(void*);
template void construct<0x2e0, 0x2f0>(void*);
template void constructOnly<0x18>(void*);
template void constructOnly<0x20>(void*);
template void constructOnly<0x30>(void*);
template void constructOnly<0x40>(void*);
template void constructOnly<0x78>(void*);
template void constructOnly<0x90>(void*);
template void constructOnly<0xb0>(void*);
template void constructOnly<0xb8>(void*);
template void constructOnly<0xd0>(void*);
template void constructOnly<0x188>(void*);
template void constructOnly<0x1c8>(void*);
template void constructOnly<0x298>(void*);
template void constructOnly<0x2d0>(void*);
template void constructOnly<0x2e0>(void*);
template void constructOnly<0x2f8>(void*);
template void constructOnly<0x5d0>(void*);

}
// family 0x003d4d0 _ZNKSt3__110__function6__funcIN3per15WeakThreeSharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x02616a0 _ZNKSt3__110__function6__funcIN3per10FourSharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f55c0 _ZNSt3__110__function6__funcIN3per12MainAndExtraENS_9allocatorIS3_EEFvvEED2Ev
// family 0x00f5670 _ZNSt3__110__function6__funcIN3per12MainAndExtraENS_9allocatorIS3_EEFvvEED0Ev
// family 0x00f58c0 _ZNSt3__110__function6__funcIN3per13MainAndSeldomENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x081b540 _ZNSt3__110__function6__funcIN3per12MainPtrExtraENS_9allocatorIS3_EEFvvEED2Ev
// family 0x081b5f0 _ZNSt3__110__function6__funcIN3per12MainPtrExtraENS_9allocatorIS3_EEFvvEED0Ev
// family 0x081b840 _ZNSt3__110__function6__funcIN3per13MainPtrSeldomENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0025eb0 _ZN3per4OnlyILi48EED2Ev
// family 0x0058dd0 _ZN3per4OnlyILi24EED2Ev
// family 0x0136890 _ZN3per4OnlyILi392EED2Ev
// family 0x04161b0 _ZN3per4OnlyILi184EED2Ev
// family 0x08076e0 _ZN3per4OnlyILi32EED2Ev
// family 0x09d6570 _ZN3per4OnlyILi736EED2Ev
// family 0x09fef10 _ZN3per4OnlyILi720EED2Ev
// family 0x0a9f3f0 _ZN3per4OnlyILi760EED2Ev
// family 0x0e8af60 _ZN3per4OnlyILi120EED2Ev
// family 0x0eb3e80 _ZN3per4OnlyILi144EED2Ev
// family 0x0eef710 _ZN3per4OnlyILi664EED2Ev
// family 0x0f37750 _ZN3per4OnlyILi208EED2Ev
// family 0x0f8eeb0 _ZN3per4OnlyILi1488EED2Ev
// family 0x0fcdd30 _ZN3per4OnlyILi64EED2Ev
// family 0x0025f20 _ZN3per4OnlyILi48EED0Ev
// family 0x0058e40 _ZN3per4OnlyILi24EED0Ev
// family 0x0416220 _ZN3per4OnlyILi184EED0Ev
// family 0x05ab470 _ZN3per4OnlyILi176EED0Ev
// family 0x0884470 _ZN3per4OnlyILi456EED0Ev
// family 0x09d65e0 _ZN3per4OnlyILi736EED0Ev
// family 0x09fef80 _ZN3per4OnlyILi720EED0Ev
// family 0x0c0fcc0 _ZN3per4OnlyILi760EED0Ev
// family 0x0e8afd0 _ZN3per4OnlyILi120EED0Ev
// family 0x0f07c40 _ZN3per4OnlyILi144EED0Ev
// family 0x0f377c0 _ZN3per4OnlyILi208EED0Ev
// family 0x0f54f10 _ZN3per4OnlyILi664EED0Ev
// family 0x0f8ef20 _ZN3per4OnlyILi1488EED0Ev
// family 0x0fcdda0 _ZN3per4OnlyILi64EED0Ev
// family 0x0903e10 _ZN3per6LoadedILi16ELi40EED2Ev
// family 0x0a719d0 _ZN3per6LoadedILi736ELi752EED2Ev
// family 0x0a7fea0 _ZN3per6LoadedILi680ELi696EED2Ev
// family 0x0e53960 _ZN3per6LoadedILi328ELi344EED2Ev
// family 0x0e71cd0 _ZN3per6LoadedILi312ELi336EED2Ev
// family 0x0e720c0 _ZN3per6LoadedILi144ELi168EED2Ev
// family 0x0e85000 _ZN3per6LoadedILi208ELi232EED2Ev
// family 0x0ea54a0 _ZN3per6LoadedILi152ELi176EED2Ev
// family 0x0ec4010 _ZN3per6LoadedILi120ELi144EED2Ev
// family 0x0eefa20 _ZN3per6LoadedILi664ELi688EED2Ev
// family 0x0903ec0 _ZN3per6LoadedILi16ELi40EED0Ev
// family 0x0a71a80 _ZN3per6LoadedILi736ELi752EED0Ev
// family 0x0a7ff50 _ZN3per6LoadedILi680ELi696EED0Ev
// family 0x0e53a10 _ZN3per6LoadedILi328ELi344EED0Ev
