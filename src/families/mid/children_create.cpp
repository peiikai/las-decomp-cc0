// Makes an object as the child of another one. Written by tools/gen_children.py; the code is in actor/Kid.h.
// build: lto
#include "actor/std.h"

// The classes whose functions call the release of the pointer instead of having it inside.
namespace per { template <int N> struct Kid; }
#define KEEP_RELEASE(N) template <> __attribute__((noinline)) inline shared_ptr<per::Kid<N>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
namespace std { inline namespace __1 {
KEEP_RELEASE(106)
KEEP_RELEASE(108)
KEEP_RELEASE(109)
KEEP_RELEASE(111)
KEEP_RELEASE(112)
KEEP_RELEASE(113)
KEEP_RELEASE(116)
}}
#include "actor/Kid.h"

namespace per {
// family 0x003c710 _ZN3per9createKidINS_3KidILi1EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x02f1920
// also 0x02f1eb0
// also 0x0ae8460
// also 0x0b38be0
// also 0x0cd2ef0
// also 0x0e1e1a0
template void useCreate<Kid<1>>(Node*, const Name&);
// family 0x0992aa0 _ZN3per9createKidINS_3KidILi2EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0a66b60
// also 0x0cbf460
template void useCreate<Kid<2>>(Node*, const Name&);
// family 0x0a62ce0 _ZN3per9createKidINS_3KidILi3EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0adcca0
template void useCreate<Kid<3>>(Node*, const Name&);
// family 0x0b0a470 _ZN3per9createKidINS_3KidILi4EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0b0d280
template void useCreate<Kid<4>>(Node*, const Name&);
// family 0x0d47100 _ZN3per9createKidINS_3KidILi5EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<5>>(Node*, const Name&);
// family 0x0a1c5e0 _ZN3per9createKidINS_3KidILi6EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<6>>(Node*, const Name&);
// family 0x09437a0 _ZN3per9createKidINS_3KidILi7EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<7>>(Node*, const Name&);
// family 0x0a26b20 _ZN3per9createKidINS_3KidILi8EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<8>>(Node*, const Name&);
// family 0x0a54c00 _ZN3per9createKidINS_3KidILi9EEEJbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0ca7660
template void useCreate<Kid<9>, bool>(Node*, const Name&, bool const&);
// family 0x0d7a150 _ZN3per9createKidINS_3KidILi10EEEJbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<10>, bool>(Node*, const Name&, bool const&);
// family 0x0bcfc20 _ZN3per9createKidINS_3KidILi11EEEJbffffEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<11>, bool, float, float, float, float>(Node*, const Name&, bool const&, float const&, float const&, float const&, float const&);
// family 0x03930e0 _ZN3per9createKidINS_3KidILi12EEEJfEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<12>, float>(Node*, const Name&, float const&);
// family 0x08cd810 _ZN3per9createKidINS_3KidILi13EEEJffEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<13>, float, float>(Node*, const Name&, float const&, float const&);
// family 0x0c83e60 _ZN3per9createKidINS_3KidILi14EEEJiEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<14>, int>(Node*, const Name&, int const&);
// family 0x0c2bc20 _ZN3per9createKidINS_3KidILi15EEEJiNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<15>, int, More<0>>(Node*, const Name&, int const&, More<0> const&);
// family 0x0206e00 _ZN3per9createKidINS_3KidILi16EEEJPvNS_4MoreILi0EEENS4_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0399010
// also 0x0678470
// also 0x0c22980
template void useCreate<Kid<16>, void*, More<0>, More<1>>(Node*, const Name&, void*const&, More<0> const&, More<1> const&);
// family 0x0345280 _ZN3per9createKidINS_3KidILi17EEEJPvNS_4MoreILi0EEENS4_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<17>, void*, More<0>, More<1>>(Node*, const Name&, void*const&, More<0> const&, More<1> const&);
// family 0x02c6840 _ZN3per9createKidINS_3KidILi18EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0557b80
// also 0x06ec340
// also 0x0c53670
// also 0x0c5c2c0
// also 0x0cf6330
template void useCreate<Kid<18>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0935c50 _ZN3per9createKidINS_3KidILi19EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<19>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0d4af50 _ZN3per9createKidINS_3KidILi20EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<20>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x04c6000 _ZN3per9createKidINS_3KidILi21EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<21>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0bf4d10 _ZN3per9createKidINS_3KidILi22EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<22>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0885d50 _ZN3per9createKidINS_3KidILi23EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<23>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x06ebdb0 _ZN3per9createKidINS_3KidILi24EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<24>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0144100 _ZN3per9createKidINS_3KidILi25EEEJNS_4MoreILi0EEEfbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0d4dfd0
template void useCreate<Kid<25>, More<0>, float, bool>(Node*, const Name&, More<0> const&, float const&, bool const&);
// family 0x02ebe40 _ZN3per9createKidINS_3KidILi26EEEJNS_4MoreILi0EEEfbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<26>, More<0>, float, bool>(Node*, const Name&, More<0> const&, float const&, bool const&);
// family 0x0260880 _ZN3per9createKidINS_3KidILi27EEEJNS_4MoreILi0EEEffEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0965dd0
// also 0x0b634c0
template void useCreate<Kid<27>, More<0>, float, float>(Node*, const Name&, More<0> const&, float const&, float const&);
// family 0x01c2600 _ZN3per9createKidINS_3KidILi28EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x030f410
// also 0x04604b0
// also 0x05f7ee0
// also 0x0608770
// also 0x067ab30
// also 0x0710d50
template void useCreate<Kid<28>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x067ba70 _ZN3per9createKidINS_3KidILi29EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0b30a10
template void useCreate<Kid<29>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x01c2ba0 _ZN3per9createKidINS_3KidILi30EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0747910
template void useCreate<Kid<30>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x0bc0680 _ZN3per9createKidINS_3KidILi31EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0c4faa0
template void useCreate<Kid<31>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x04941e0 _ZN3per9createKidINS_3KidILi32EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<32>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x0d1a790 _ZN3per9createKidINS_3KidILi33EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<33>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x0a8b1c0 _ZN3per9createKidINS_3KidILi34EEEJNS_4MoreILi0EEENS3_ILi1EEEbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<34>, More<0>, More<1>, bool>(Node*, const Name&, More<0> const&, More<1> const&, bool const&);
// family 0x01a0940 _ZN3per9createKidINS_3KidILi35EEEJNS_4MoreILi0EEENS3_ILi1EEEbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<35>, More<0>, More<1>, bool>(Node*, const Name&, More<0> const&, More<1> const&, bool const&);
// family 0x00618c0 _ZN3per9createKidINS_3KidILi36EEEJNS_4MoreILi0EEENS3_ILi1EEEbbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x032c450
template void useCreate<Kid<36>, More<0>, More<1>, bool, bool>(Node*, const Name&, More<0> const&, More<1> const&, bool const&, bool const&);
// family 0x0ad0960 _ZN3per9createKidINS_3KidILi37EEEJNS_4MoreILi0EEENS3_ILi1EEEbbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<37>, More<0>, More<1>, bool, bool>(Node*, const Name&, More<0> const&, More<1> const&, bool const&, bool const&);
// family 0x0171480 _ZN3per9createKidINS_3KidILi38EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0224040
// also 0x0b6c7e0
// also 0x0c83860
template void useCreate<Kid<38>, More<0>, More<1>, More<2>>(Node*, const Name&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0d606d0 _ZN3per9createKidINS_3KidILi39EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<39>, More<0>, More<1>, More<2>>(Node*, const Name&, More<0> const&, More<1> const&, More<2> const&);
// family 0x007c390 _ZN3per9createKidINS_3KidILi40EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0b4a0b0
template void useCreate<Kid<40>, More<0>, More<1>, More<2>, bool>(Node*, const Name&, More<0> const&, More<1> const&, More<2> const&, bool const&);
// family 0x0a20990 _ZN3per9createKidINS_3KidILi41EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEbbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0c982d0
template void useCreate<Kid<41>, More<0>, More<1>, More<2>, bool, bool>(Node*, const Name&, More<0> const&, More<1> const&, More<2> const&, bool const&, bool const&);
// family 0x00b75e0 _ZN3per9createKidINS_3KidILi102EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0c6dcb0
template void useCreate<Kid<102>>(Node*, const Name&);
// family 0x063fa00 _ZN3per9createKidINS_3KidILi103EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<103>>(Node*, const Name&);
// family 0x09cb790 _ZN3per9createKidINS_3KidILi104EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<104>>(Node*, const Name&);
// family 0x0a6a5b0 _ZN3per9createKidINS_3KidILi105EEEJEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<105>>(Node*, const Name&);
// family 0x0d78320 _ZN3per9createKidINS_3KidILi106EEEJbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<106>, bool>(Node*, const Name&, bool const&);
// family 0x0a4be10 _ZN3per9createKidINS_3KidILi107EEEJbfffEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<107>, bool, float, float, float>(Node*, const Name&, bool const&, float const&, float const&, float const&);
// family 0x0aa78a0 _ZN3per9createKidINS_3KidILi108EEEJbffffEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<108>, bool, float, float, float, float>(Node*, const Name&, bool const&, float const&, float const&, float const&, float const&);
// family 0x0b39410 _ZN3per9createKidINS_3KidILi109EEEJfEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<109>, float>(Node*, const Name&, float const&);
// family 0x0c7fef0 _ZN3per9createKidINS_3KidILi110EEEJiEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<110>, int>(Node*, const Name&, int const&);
// family 0x048fb40 _ZN3per9createKidINS_3KidILi111EEEJiNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<111>, int, More<0>>(Node*, const Name&, int const&, More<0> const&);
// family 0x0a39520 _ZN3per9createKidINS_3KidILi112EEEJPvEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x0a3b660
template void useCreate<Kid<112>, void*>(Node*, const Name&, void*const&);
// family 0x095cb70 _ZN3per9createKidINS_3KidILi113EEEJPvbNS_4MoreILi0EEENS4_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<113>, void*, bool, More<0>, More<1>>(Node*, const Name&, void*const&, bool const&, More<0> const&, More<1> const&);
// family 0x00b8bb0 _ZN3per9createKidINS_3KidILi114EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x00b94b0
template void useCreate<Kid<114>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0711ca0 _ZN3per9createKidINS_3KidILi115EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x093e080
template void useCreate<Kid<115>, More<0>>(Node*, const Name&, More<0> const&);
// family 0x0ade850 _ZN3per9createKidINS_3KidILi116EEEJNS_4MoreILi0EEEbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<116>, More<0>, bool>(Node*, const Name&, More<0> const&, bool const&);
// family 0x006c6b0 _ZN3per9createKidINS_3KidILi117EEEJNS_4MoreILi0EEEfbbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<117>, More<0>, float, bool, bool>(Node*, const Name&, More<0> const&, float const&, bool const&, bool const&);
// family 0x0747370 _ZN3per9createKidINS_3KidILi118EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// also 0x07c0830
template void useCreate<Kid<118>, More<0>, More<1>>(Node*, const Name&, More<0> const&, More<1> const&);
// family 0x005c780 _ZN3per9createKidINS_3KidILi119EEEJNS_4MoreILi0EEENS3_ILi1EEEbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<119>, More<0>, More<1>, bool>(Node*, const Name&, More<0> const&, More<1> const&, bool const&);
// family 0x0c3d4a0 _ZN3per9createKidINS_3KidILi120EEEJNS_4MoreILi0EEENS3_ILi1EEEbbEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<120>, More<0>, More<1>, bool, bool>(Node*, const Name&, More<0> const&, More<1> const&, bool const&, bool const&);
// family 0x0d4da20 _ZN3per9createKidINS_3KidILi121EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<121>, More<0>, More<1>, More<2>>(Node*, const Name&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0290430 _ZN3per9createKidINS_3KidILi127EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
template void useCreate<Kid<127>, More<0>>(Node*, const Name&, More<0> const&);
}
// not matching yet: 39c1b0
// not matching yet: b54660
// not matching yet: c417d0
// not matching yet: c84350
// not matching yet: d476a0
