// build: lto
// Captured variables of callbacks. Written by tools/gen_calls.py.
// Members are named after their offsets. The number behind Set and Call says how often such a member was set (config/profile.csv).
#include "lib/captures.h"

namespace per {
template <int Level> struct Set;
template <int Use> struct Call;
template <class T> struct One { T v; One(const One& o) : v(o.v) {} };        // a value in a class with its own copy constructor
template <class T> struct Two { T a, b; Two(const Two& o) : a(o.a), b(o.b) {} };
CAPTURES(K1bbdd20_1, One<long> m8; One<long> m10;)
CAPTURES(K1bc1880_0, std::shared_ptr<Set<0>> m8; long m18; std::shared_ptr<Set<0>> m20;)
CAPTURES(K1bc29e8_4, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<0>> m30;)
CAPTURES(K1bc29e8_8, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<13>> m20; std::shared_ptr<Set<10>> m30;)
CAPTURES(K1bc39d0_1, One<long> m8; One<long> m10;)
CAPTURES(K1bc5018_10, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18;)
CAPTURES(K1bcb6d8_0, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; long m28; long m30; std::shared_ptr<Set<0>> m38; std::shared_ptr<Set<0>> m48; std::shared_ptr<Set<0>> m58; bool m68;)
CAPTURES(K1bcb6d8_68, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<5>> m18; One<long> m28; One<long> m30; std::shared_ptr<Set<5>> m38; std::shared_ptr<Set<10>> m48; std::shared_ptr<Set<26>> m58; One<bool> m68;)
CAPTURES(K1bcc860_12, std::weak_ptr<Set<10>> m8; std::weak_ptr<Set<10>> m18;)
CAPTURES(K1bcc860_2, std::weak_ptr<Set<0>> m8; std::weak_ptr<Set<10>> m18;)
CAPTURES(K1bda860_10, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18;)
CAPTURES(K1bdb200_0, short m8;)
CAPTURES(K1bdc9e8_0, std::shared_ptr<Set<0>> m8; long m18; std::shared_ptr<Set<0>> m20;)
CAPTURES(K1bdc9e8_1, std::shared_ptr<Set<0>> m8; long m18; std::shared_ptr<Set<5>> m20;)
CAPTURES(K1bdd5d8_0, std::weak_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38; std::shared_ptr<Set<0>> m48; std::shared_ptr<Set<0>> m58; std::shared_ptr<Set<0>> m68;)
CAPTURES(K1bdf128_2, std::weak_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18;)
CAPTURES(K1be0928_25, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18; std::shared_ptr<Set<5>> m28; std::shared_ptr<Set<5>> m38;)
CAPTURES(K1be0dd0_10, std::shared_ptr<Set<10>> m8; std::weak_ptr<Set<0>> m18;)
CAPTURES(K1be3050_0, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<0>> m20;)
CAPTURES(K1be3050_2, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<10>> m20;)
CAPTURES(K1be3f88_2, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; int m28;)
CAPTURES(K1be8c58_2, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; int m28;)
CAPTURES(K1befb58_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1befba0_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1bf0438_2, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; int m28;)
CAPTURES(K1bf9ec8_2, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; int m28;)
CAPTURES(K1bf9fa0_5, One<long> m8; std::shared_ptr<Set<0>> m10; One<long> m20; One<long> m28; One<int> m30;)
CAPTURES(K1bfd510_29, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<10>> m28; std::shared_ptr<Set<10>> m38;)
CAPTURES(K1bfd510_5, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38;)
CAPTURES(K1bfddb0_1, One<long> m8; One<long> m10; One<long> m18;)
CAPTURES(K1bfddf8_1, One<long> m8; One<long> m10; One<long> m18;)
CAPTURES(K1bfde78_5, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38;)
CAPTURES(K1c01a68_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1c01ab0_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1c08358_2, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; int m28;)
CAPTURES(K1c08a50_10, char _8[0x8]; std::shared_ptr<Set<10>> m10; std::shared_ptr<Set<0>> m20; long m30; long m38; int m40;)
CAPTURES(K1c08a98_2, char _8[0x8]; std::shared_ptr<Set<10>> m10; long m20; long m28;)
CAPTURES(K1c0a1f0_5, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38;)
CAPTURES(K1c0a5d8_5, long m8; std::weak_ptr<Set<0>> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<0>> m30; std::shared_ptr<Set<0>> m40;)
CAPTURES(K1c0c520_11, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<13>> m18; std::shared_ptr<Set<13>> m28; std::shared_ptr<Set<13>> m38;)
CAPTURES(K1c0c520_5, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38;)
CAPTURES(K1c126e0_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1c12728_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<long> m20;)
CAPTURES(K1c12cb8_5, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; std::shared_ptr<Set<0>> m38;)
CAPTURES(K1c226b0_0, long m8; std::shared_ptr<Set<0>> m10; std::shared_ptr<Set<0>> m20; long m30;)
CAPTURES(K1c226b0_1, long m8; std::shared_ptr<Set<0>> m10; std::shared_ptr<Set<5>> m20; long m30;)
CAPTURES(K1c22b60_0, long m8; bool m10; std::shared_ptr<Set<0>> m18;)
CAPTURES(K1c240e0_3, long m8; std::shared_ptr<Set<13>> m10;)
CAPTURES(K1c272f0_0, long m8; std::weak_ptr<Set<0>> m10; int m20;)
CAPTURES(K1c2ab40_0, long m8; std::shared_ptr<Set<0>> m10; int m20;)
CAPTURES(K1c2ecc8_5, std::shared_ptr<Set<0>> m8; One<long> m18; One<bool> m20;)
CAPTURES(K1c31900_1, std::function<void(Call<1>)> m10; long m40;)
CAPTURES(K1c31990_1, std::function<void(Call<1>)> m10; long m40;)
CAPTURES(K1c32168_2, std::shared_ptr<Set<10>> m8;)
CAPTURES(K1c321b0_2, std::shared_ptr<Set<10>> m8;)
CAPTURES(K1c329e8_4, long m8; std::shared_ptr<Set<0>> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<0>> m30;)
CAPTURES(K1c4c6f8_0, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; std::shared_ptr<Set<0>> m28;)
CAPTURES(K1c4c6f8_1, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; std::shared_ptr<Set<10>> m28;)
CAPTURES(K1c4c980_0, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; std::shared_ptr<Set<0>> m28;)
CAPTURES(K1c4f170_30, std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<10>> m28; int m38;)
}
// family 0x0807bd0 _ZNKSt3__110__function6__funcIN3per10K1bbdd20_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0807c10 _ZNKSt3__110__function6__funcIN3per10K1bbdd20_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x081b6a0 _ZNKSt3__110__function6__funcIN3per10K1bc1880_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x081b730 _ZNKSt3__110__function6__funcIN3per10K1bc1880_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0830d20 _ZNKSt3__110__function6__funcIN3per10K1bc29e8_4ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0830de0 _ZNKSt3__110__function6__funcIN3per10K1bc29e8_4ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0830f30 _ZNSt3__110__function6__funcIN3per10K1bc29e8_8ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0859860 _ZNKSt3__110__function6__funcIN3per10K1bc39d0_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08598a0 _ZNKSt3__110__function6__funcIN3per10K1bc39d0_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0888330 _ZNSt3__110__function6__funcIN3per11K1bc5018_10ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x08d3f30 _ZNSt3__110__function6__funcIN3per10K1bcb6d8_0ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x08d3f60 _ZNKSt3__110__function6__funcIN3per11K1bcb6d8_68ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08d4080 _ZNKSt3__110__function6__funcIN3per11K1bcb6d8_68ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x08f76c0 _ZNKSt3__110__function6__funcIN3per10K1bcc860_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08f7750 _ZNKSt3__110__function6__funcIN3per10K1bcc860_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x08f7810 _ZNSt3__110__function6__funcIN3per11K1bcc860_12ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x09029a0 _ZNKSt3__110__function6__funcIN3per11K1bda860_10ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0902a30 _ZNKSt3__110__function6__funcIN3per11K1bda860_10ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x091de20 _ZNKSt3__110__function6__funcIN3per10K1bdb200_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x091de60 _ZNKSt3__110__function6__funcIN3per10K1bdb200_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x095a360 _ZNKSt3__110__function6__funcIN3per10K1bdc9e8_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x095a3f0 _ZNKSt3__110__function6__funcIN3per10K1bdc9e8_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x095a500 _ZNSt3__110__function6__funcIN3per10K1bdc9e8_1ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0968aa0 _ZNSt3__110__function6__funcIN3per10K1bdd5d8_0ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0982bb0 _ZNSt3__110__function6__funcIN3per10K1bdf128_2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x098e140 _ZNKSt3__110__function6__funcIN3per11K1be0928_25ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x098e220 _ZNKSt3__110__function6__funcIN3per11K1be0928_25ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0992790 _ZNSt3__110__function6__funcIN3per11K1be0dd0_10ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x09b7f20 _ZNKSt3__110__function6__funcIN3per10K1be3050_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x09b7fb0 _ZNKSt3__110__function6__funcIN3per10K1be3050_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x09b8090 _ZNSt3__110__function6__funcIN3per10K1be3050_2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x09c28b0 _ZNKSt3__110__function6__funcIN3per10K1be3f88_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x09c2940 _ZNKSt3__110__function6__funcIN3per10K1be3f88_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0a090e0 _ZNKSt3__110__function6__funcIN3per10K1be8c58_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0a09170 _ZNKSt3__110__function6__funcIN3per10K1be8c58_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0a52060 _ZNKSt3__110__function6__funcIN3per10K1befba0_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0a520d0 _ZNKSt3__110__function6__funcIN3per10K1befba0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0a523a0 _ZNKSt3__110__function6__funcIN3per10K1befb58_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0a52410 _ZNKSt3__110__function6__funcIN3per10K1befb58_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0a598c0 _ZNKSt3__110__function6__funcIN3per10K1bf0438_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0a59950 _ZNKSt3__110__function6__funcIN3per10K1bf0438_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0af1dc0 _ZNKSt3__110__function6__funcIN3per10K1bf9ec8_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0af1e50 _ZNKSt3__110__function6__funcIN3per10K1bf9ec8_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0af2f20 _ZNKSt3__110__function6__funcIN3per10K1bf9fa0_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0af2fa0 _ZNKSt3__110__function6__funcIN3per10K1bf9fa0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0b2db00 _ZNKSt3__110__function6__funcIN3per10K1bfd510_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0b2dce0 _ZNSt3__110__function6__funcIN3per11K1bfd510_29ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0b387c0 _ZNKSt3__110__function6__funcIN3per10K1bfddf8_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0b38810 _ZNKSt3__110__function6__funcIN3per10K1bfddf8_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0b38960 _ZNKSt3__110__function6__funcIN3per10K1bfddb0_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0b389b0 _ZNKSt3__110__function6__funcIN3per10K1bfddb0_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0b39c00 _ZNKSt3__110__function6__funcIN3per10K1bfde78_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0b89310 _ZNKSt3__110__function6__funcIN3per10K1c01ab0_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0b89380 _ZNKSt3__110__function6__funcIN3per10K1c01ab0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0b89660 _ZNKSt3__110__function6__funcIN3per10K1c01a68_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0b896d0 _ZNKSt3__110__function6__funcIN3per10K1c01a68_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0c070f0 _ZNKSt3__110__function6__funcIN3per10K1c08358_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0c07180 _ZNKSt3__110__function6__funcIN3per10K1c08358_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0c0ba90 _ZNSt3__110__function6__funcIN3per10K1c08a98_2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0c0bf70 _ZNSt3__110__function6__funcIN3per11K1c08a50_10ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0c24f90 _ZNKSt3__110__function6__funcIN3per10K1c0a1f0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0c2a4f0 _ZNKSt3__110__function6__funcIN3per10K1c0a5d8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0c2a5d0 _ZNKSt3__110__function6__funcIN3per10K1c0a5d8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0c4ac90 _ZNKSt3__110__function6__funcIN3per10K1c0c520_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0c4ae70 _ZNSt3__110__function6__funcIN3per11K1c0c520_11ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0ca48d0 _ZNKSt3__110__function6__funcIN3per10K1c12728_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0ca4940 _ZNKSt3__110__function6__funcIN3per10K1c12728_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0ca4c10 _ZNKSt3__110__function6__funcIN3per10K1c126e0_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0ca4c80 _ZNKSt3__110__function6__funcIN3per10K1c126e0_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0cb2fb0 _ZNKSt3__110__function6__funcIN3per10K1c12cb8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0e01180 _ZNKSt3__110__function6__funcIN3per10K1c226b0_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0e01210 _ZNKSt3__110__function6__funcIN3per10K1c226b0_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0e01320 _ZNSt3__110__function6__funcIN3per10K1c226b0_1ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0e05840 _ZNKSt3__110__function6__funcIN3per10K1c22b60_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0e058b0 _ZNKSt3__110__function6__funcIN3per10K1c22b60_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0e1bc30 _ZNSt3__110__function6__funcIN3per10K1c240e0_3ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0e5a9e0 _ZNKSt3__110__function6__funcIN3per10K1c272f0_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0e5aa50 _ZNKSt3__110__function6__funcIN3per10K1c272f0_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0eecc10 _ZNKSt3__110__function6__funcIN3per10K1c2ab40_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0eecc80 _ZNKSt3__110__function6__funcIN3per10K1c2ab40_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0f609e0 _ZNKSt3__110__function6__funcIN3per10K1c2ecc8_5ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0f60a50 _ZNKSt3__110__function6__funcIN3per10K1c2ecc8_5ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0fb42c0 _ZNKSt3__110__function6__funcIN3per10K1c31900_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fb4360 _ZNKSt3__110__function6__funcIN3per10K1c31900_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0fb4cc0 _ZNKSt3__110__function6__funcIN3per10K1c31990_1ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fb4d60 _ZNKSt3__110__function6__funcIN3per10K1c31990_1ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0fc0230 _ZNKSt3__110__function6__funcIN3per10K1c321b0_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fc0290 _ZNKSt3__110__function6__funcIN3per10K1c321b0_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0fc4a90 _ZNKSt3__110__function6__funcIN3per10K1c32168_2ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fc4af0 _ZNKSt3__110__function6__funcIN3per10K1c32168_2ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0fc5840 _ZNKSt3__110__function6__funcIN3per10K1c329e8_4ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fc5900 _ZNKSt3__110__function6__funcIN3per10K1c329e8_4ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0fc5a80 _ZNSt3__110__function6__funcIN3per10K1c329e8_4ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x108f7d0 _ZNKSt3__110__function6__funcIN3per10K1c4c6f8_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x108f880 _ZNKSt3__110__function6__funcIN3per10K1c4c6f8_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x108fa00 _ZNSt3__110__function6__funcIN3per10K1c4c6f8_1ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x10a4550 _ZNKSt3__110__function6__funcIN3per10K1c4c980_0ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x10a4600 _ZNKSt3__110__function6__funcIN3per10K1c4c980_0ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x10ad9c0 _ZNSt3__110__function6__funcIN3per11K1c4f170_30ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
