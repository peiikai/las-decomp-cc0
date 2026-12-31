// build: lto
// Captured variables of callbacks. Written by tools/gen_calls.py.
// Members are named after their offsets. The number behind Set and Call says how often such a member was set (config/profile.csv).
#include "lib/captures.h"

namespace per {
template <int Level> struct Set;
template <int Use> struct Call;
template <class T> struct One { T v; One(const One& o) : v(o.v) {} };        // a value in a class with its own copy constructor
template <class T> struct Two { T a, b; Two(const Two& o) : a(o.a), b(o.b) {} };
CAPTURES(K1b52360_11, std::weak_ptr<Set<0>> m8; std::shared_ptr<Set<13>> m18; std::shared_ptr<Set<13>> m28; std::shared_ptr<Set<13>> m38;)
CAPTURES(K1b530f0_0, long m8; std::weak_ptr<Set<0>> m10; std::weak_ptr<Set<0>> m20; int m30;)
CAPTURES(K1b53150_0, long m8; std::weak_ptr<Set<0>> m10; std::weak_ptr<Set<0>> m20; int m30;)
CAPTURES(K1b53198_11, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<13>> m20; std::shared_ptr<Set<13>> m30; std::shared_ptr<Set<13>> m40;)
CAPTURES(K1b53198_5, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<0>> m30; std::shared_ptr<Set<0>> m40;)
CAPTURES(K1b5bdb8_2, std::shared_ptr<Set<10>> m8;)
CAPTURES(K1b5c370_10, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18;)
CAPTURES(K1b5c3b8_10, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18;)
CAPTURES(K1b5c400_2, std::shared_ptr<Set<10>> m8;)
CAPTURES(K1b5c448_1, std::weak_ptr<Set<5>> m8;)
CAPTURES(K1b5c448_2, std::weak_ptr<Set<10>> m8;)
CAPTURES(K1b5c490_2, std::weak_ptr<Set<10>> m8;)
CAPTURES(K1b5c6e8_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1b5c730_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1b5c8e0_25, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; One<long> m28; One<long> m30;)
CAPTURES(K1b5dbb8_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1b5dc00_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1b5dc48_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28; One<long> m30;)
CAPTURES(K1b5fb20_0, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<0>> m20; std::shared_ptr<Set<0>> m30; std::shared_ptr<Set<0>> m40; std::shared_ptr<Set<0>> m50; std::shared_ptr<Set<0>> m60;)
CAPTURES(K1b5fb20_8, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<13>> m20; std::shared_ptr<Set<0>> m30; std::shared_ptr<Set<13>> m40; std::shared_ptr<Set<5>> m50; std::shared_ptr<Set<5>> m60;)
CAPTURES(K1b5ff68_0, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; long m28; long m30; std::shared_ptr<Set<0>> m38; std::shared_ptr<Set<0>> m48; std::shared_ptr<Set<0>> m58; bool m68;)
CAPTURES(K1b5ff68_68, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<5>> m18; One<long> m28; One<long> m30; std::shared_ptr<Set<5>> m38; std::shared_ptr<Set<10>> m48; std::shared_ptr<Set<26>> m58; One<bool> m68;)
CAPTURES(K1b6eff0_5, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38;)
CAPTURES(K1b714e0_1, One<long> m8; One<long> m10; One<long> m18; One<int> m20;)
CAPTURES(K1b71528_1, One<long> m8; One<long> m10; One<long> m18; One<int> m20;)
CAPTURES(K1b72df8_5, std::weak_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1b72e40_5, std::weak_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1b748e8_0, long m8; std::weak_ptr<Set<0>> m10; int m20;)
CAPTURES(K1b75c98_1, long m10; std::weak_ptr<Set<0>> m18; std::function<void(Call<1>)> m30;)
CAPTURES(K1b75ce0_1, long m10; std::weak_ptr<Set<0>> m18; std::function<void(Call<1>)> m30;)
CAPTURES(K1b75ce0_5, long m10; std::weak_ptr<Set<0>> m18; std::function<void(Call<6>)> m30;)
CAPTURES(K1b770b8_1, long m10; std::weak_ptr<Set<0>> m18; std::function<void(Call<1>)> m30;)
CAPTURES(K1b77100_1, long m10; std::weak_ptr<Set<0>> m18; std::function<void(Call<1>)> m30;)
CAPTURES(K1b77100_5, long m10; std::weak_ptr<Set<0>> m18; std::function<void(Call<6>)> m30;)
CAPTURES(K1b84bc8_1, std::weak_ptr<Set<0>> m10; std::function<void(Call<1>)> m20;)
CAPTURES(K1b85110_1, One<long> m8; One<long> m10; One<long> m18; One<int> m20;)
CAPTURES(K1b85158_1, One<long> m8; One<long> m10; One<long> m18; One<int> m20;)
CAPTURES(K1b8c0b8_1, std::weak_ptr<Set<0>> m10; std::function<void(Call<1>)> m20;)
CAPTURES(K1b9c318_1, One<long> m8; One<long> m10; One<long> m18;)
CAPTURES(K1b9c360_1, One<long> m8; One<long> m10; One<long> m18;)
CAPTURES(K1ba0a50_1, std::weak_ptr<Set<0>> m10; std::function<void(Call<1>)> m20;)
CAPTURES(K1ba0f50_1, One<long> m8; One<long> m10; One<long> m18; One<int> m20;)
CAPTURES(K1ba0f98_1, One<long> m8; One<long> m10; One<long> m18; One<int> m20;)
CAPTURES(K1bb3e70_1, std::weak_ptr<Set<0>> m10; std::function<void(Call<1>)> m20;)
CAPTURES(K1bb3fd8_5, std::weak_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1bb4020_5, std::weak_ptr<Set<0>> m8; One<long> m18; One<long> m20; One<int> m28;)
CAPTURES(K1bbbff0_1, One<long> m8; One<long> m10;)
CAPTURES(K1bbd530_0, long m8; int m10; std::weak_ptr<Set<0>> m18;)
CAPTURES(K1bbd530_1, long m8; int m10; std::weak_ptr<Set<5>> m18;)
CAPTURES(K1bbd578_0, int m8; std::weak_ptr<Set<0>> m10;)
CAPTURES(K1bbd578_1, int m8; std::weak_ptr<Set<5>> m10;)
CAPTURES(K1bbd8a0_10, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18; int m28;)
CAPTURES(K1bbd8e8_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1bbd930_1, One<long> m8; One<long> m10;)
CAPTURES(K1bbda98_35, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18; One<long> m28; One<long> m30; One<int> m38;)
CAPTURES(K1bbdae0_5, One<long> m8; One<long> m10; std::shared_ptr<Set<0>> m18;)
CAPTURES(K1bbdb70_1, One<long> m8; One<long> m10;)
CAPTURES(K1bbdc48_0, long m8; long m10; int m18; std::shared_ptr<Set<0>> m20;)
CAPTURES(K1bbdc48_5, One<long> m8; One<long> m10; One<int> m18; std::shared_ptr<Set<0>> m20;)
CAPTURES(K1bbdcd8_1, One<long> m8; One<long> m10;)
}
// family 0x003d760 _ZNSt3__110__function6__funcIN3per11K1b52360_11ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0056040 _ZNKSt3__110__function6__funcIN3per10K1b530f0_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00560d0 _ZNKSt3__110__function6__funcIN3per10K1b530f0_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0056180 _ZNSt3__110__function6__funcIN3per10K1b530f0_0ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0056b00 _ZNKSt3__110__function6__funcIN3per10K1b53150_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0056b90 _ZNKSt3__110__function6__funcIN3per10K1b53150_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00578a0 _ZNKSt3__110__function6__funcIN3per10K1b53198_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0057980 _ZNKSt3__110__function6__funcIN3per10K1b53198_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0057b30 _ZNSt3__110__function6__funcIN3per11K1b53198_11ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x00eace0 _ZNKSt3__110__function6__funcIN3per10K1b5bdb8_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00ead40 _ZNKSt3__110__function6__funcIN3per10K1b5bdb8_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f5230 _ZNKSt3__110__function6__funcIN3per10K1b5c400_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f5290 _ZNKSt3__110__function6__funcIN3per10K1b5c400_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f5720 _ZNKSt3__110__function6__funcIN3per11K1b5c3b8_10ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f57b0 _ZNKSt3__110__function6__funcIN3per11K1b5c3b8_10ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f5f50 _ZNKSt3__110__function6__funcIN3per11K1b5c370_10ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f5fe0 _ZNKSt3__110__function6__funcIN3per11K1b5c370_10ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f6870 _ZNKSt3__110__function6__funcIN3per10K1b5c490_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f68d0 _ZNKSt3__110__function6__funcIN3per10K1b5c490_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f6af0 _ZNKSt3__110__function6__funcIN3per10K1b5c448_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f6b50 _ZNKSt3__110__function6__funcIN3per10K1b5c448_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f6b90 _ZNSt3__110__function6__funcIN3per10K1b5c448_1ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x00f6ba0 _ZNSt3__110__function6__funcIN3per10K1b5c448_2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x00f8be0 _ZNKSt3__110__function6__funcIN3per10K1b5c730_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f8c50 _ZNKSt3__110__function6__funcIN3per10K1b5c730_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f91e0 _ZNKSt3__110__function6__funcIN3per10K1b5c6e8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00f9250 _ZNKSt3__110__function6__funcIN3per10K1b5c6e8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00fc880 _ZNKSt3__110__function6__funcIN3per11K1b5c8e0_25ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x00fc910 _ZNKSt3__110__function6__funcIN3per11K1b5c8e0_25ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0119580 _ZNKSt3__110__function6__funcIN3per10K1b5dc48_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0119600 _ZNKSt3__110__function6__funcIN3per10K1b5dc48_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0119960 _ZNKSt3__110__function6__funcIN3per10K1b5dc00_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x01199d0 _ZNKSt3__110__function6__funcIN3per10K1b5dc00_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0119be0 _ZNKSt3__110__function6__funcIN3per10K1b5dbb8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0119c50 _ZNKSt3__110__function6__funcIN3per10K1b5dbb8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0141140 _ZNSt3__110__function6__funcIN3per10K1b5fb20_0ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0141170 _ZNKSt3__110__function6__funcIN3per10K1b5fb20_8ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x01412a0 _ZNKSt3__110__function6__funcIN3per10K1b5fb20_8ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0149d40 _ZNSt3__110__function6__funcIN3per10K1b5ff68_0ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0149d70 _ZNKSt3__110__function6__funcIN3per11K1b5ff68_68ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0149e90 _ZNKSt3__110__function6__funcIN3per11K1b5ff68_68ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0261780 _ZNKSt3__110__function6__funcIN3per10K1b6eff0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x028cb50 _ZNKSt3__110__function6__funcIN3per10K1b71528_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x028cba0 _ZNKSt3__110__function6__funcIN3per10K1b71528_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x028cc90 _ZNKSt3__110__function6__funcIN3per10K1b714e0_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x028cce0 _ZNKSt3__110__function6__funcIN3per10K1b714e0_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x02b01b0 _ZNKSt3__110__function6__funcIN3per10K1b72e40_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x02b0220 _ZNKSt3__110__function6__funcIN3per10K1b72e40_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x02b0460 _ZNKSt3__110__function6__funcIN3per10K1b72df8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x02b04d0 _ZNKSt3__110__function6__funcIN3per10K1b72df8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x02d7b80 _ZNKSt3__110__function6__funcIN3per10K1b748e8_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x02d7bf0 _ZNKSt3__110__function6__funcIN3per10K1b748e8_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x02e4810 _ZNKSt3__110__function6__funcIN3per10K1b75c98_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x02e48e0 _ZNKSt3__110__function6__funcIN3per10K1b75c98_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x02e4f00 _ZNSt3__110__function6__funcIN3per10K1b75ce0_5ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x02e4f70 _ZNKSt3__110__function6__funcIN3per10K1b75ce0_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x02e5040 _ZNKSt3__110__function6__funcIN3per10K1b75ce0_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0307a20 _ZNKSt3__110__function6__funcIN3per10K1b770b8_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0307af0 _ZNKSt3__110__function6__funcIN3per10K1b770b8_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0308080 _ZNSt3__110__function6__funcIN3per10K1b77100_5ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x03080f0 _ZNKSt3__110__function6__funcIN3per10K1b77100_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x03081c0 _ZNKSt3__110__function6__funcIN3per10K1b77100_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0405240 _ZNKSt3__110__function6__funcIN3per10K1b84bc8_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0405310 _ZNKSt3__110__function6__funcIN3per10K1b84bc8_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x040bfb0 _ZNKSt3__110__function6__funcIN3per10K1b85158_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x040c000 _ZNKSt3__110__function6__funcIN3per10K1b85158_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x040c190 _ZNKSt3__110__function6__funcIN3per10K1b85110_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x040c1e0 _ZNKSt3__110__function6__funcIN3per10K1b85110_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0485730 _ZNKSt3__110__function6__funcIN3per10K1b8c0b8_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0485800 _ZNKSt3__110__function6__funcIN3per10K1b8c0b8_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x059a360 _ZNKSt3__110__function6__funcIN3per10K1b9c360_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x059a3b0 _ZNKSt3__110__function6__funcIN3per10K1b9c360_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x059a500 _ZNKSt3__110__function6__funcIN3per10K1b9c318_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x059a550 _ZNKSt3__110__function6__funcIN3per10K1b9c318_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x05ebe90 _ZNKSt3__110__function6__funcIN3per10K1ba0a50_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x05ebf60 _ZNKSt3__110__function6__funcIN3per10K1ba0a50_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x05f2cf0 _ZNKSt3__110__function6__funcIN3per10K1ba0f98_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x05f2d40 _ZNKSt3__110__function6__funcIN3per10K1ba0f98_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x05f2ed0 _ZNKSt3__110__function6__funcIN3per10K1ba0f50_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x05f2f20 _ZNKSt3__110__function6__funcIN3per10K1ba0f50_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x073bee0 _ZNKSt3__110__function6__funcIN3per10K1bb3e70_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x073bfb0 _ZNKSt3__110__function6__funcIN3per10K1bb3e70_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x073eb10 _ZNKSt3__110__function6__funcIN3per10K1bb4020_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x073eb80 _ZNKSt3__110__function6__funcIN3per10K1bb4020_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x073eea0 _ZNKSt3__110__function6__funcIN3per10K1bb3fd8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x073ef10 _ZNKSt3__110__function6__funcIN3per10K1bb3fd8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x07e47b0 _ZNKSt3__110__function6__funcIN3per10K1bbbff0_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x07e47f0 _ZNKSt3__110__function6__funcIN3per10K1bbbff0_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x07fdaf0 _ZNKSt3__110__function6__funcIN3per10K1bbd578_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x07fdb50 _ZNKSt3__110__function6__funcIN3per10K1bbd578_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x07fdb90 _ZNSt3__110__function6__funcIN3per10K1bbd578_1ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x07fddc0 _ZNKSt3__110__function6__funcIN3per10K1bbd530_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x07fde30 _ZNKSt3__110__function6__funcIN3per10K1bbd530_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x07fde80 _ZNSt3__110__function6__funcIN3per10K1bbd530_1ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x08021a0 _ZNKSt3__110__function6__funcIN3per11K1bbd8a0_10ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0802230 _ZNKSt3__110__function6__funcIN3per11K1bbd8a0_10ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x08037f0 _ZNKSt3__110__function6__funcIN3per10K1bbd930_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0803830 _ZNKSt3__110__function6__funcIN3per10K1bbd930_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x08039f0 _ZNKSt3__110__function6__funcIN3per10K1bbd8e8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0803a60 _ZNKSt3__110__function6__funcIN3per10K1bbd8e8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0804610 _ZNKSt3__110__function6__funcIN3per11K1bbda98_35ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08046b0 _ZNKSt3__110__function6__funcIN3per11K1bbda98_35ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0805480 _ZNKSt3__110__function6__funcIN3per10K1bbdae0_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08054f0 _ZNKSt3__110__function6__funcIN3per10K1bbdae0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x08062e0 _ZNKSt3__110__function6__funcIN3per10K1bbdb70_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0806320 _ZNKSt3__110__function6__funcIN3per10K1bbdb70_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0807750 _ZNKSt3__110__function6__funcIN3per10K1bbdc48_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08077c0 _ZNKSt3__110__function6__funcIN3per10K1bbdc48_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0807870 _ZNSt3__110__function6__funcIN3per10K1bbdc48_0ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0807d10 _ZNKSt3__110__function6__funcIN3per10K1bbdcd8_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0807d50 _ZNKSt3__110__function6__funcIN3per10K1bbdcd8_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
