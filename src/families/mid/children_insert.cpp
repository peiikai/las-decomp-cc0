// Makes an object and puts it in front of a child of another one, or below one without children. Written by tools/gen_children.py; the code is in actor/Kid.h.
// build: lto
#include "actor/std.h"

// The classes whose functions call the release of the pointer instead of having it inside.
namespace per { template <int N> struct Kid; }
#define KEEP_RELEASE(N) template <> __attribute__((noinline)) inline shared_ptr<per::Kid<N>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
namespace std { inline namespace __1 {
KEEP_RELEASE(123)
KEEP_RELEASE(126)
}}
#include "actor/Kid.h"

namespace per {
// family 0x0ad9050 _ZN3per9insertKidINS_3KidILi52EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_I6ObjectEEDpRKT0_
template void useInsert<Kid<52>>(Node*, const Name&, const std::shared_ptr<Object>&);
// family 0x0392d40 _ZN3per9insertKidINS_3KidILi53EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS6_I6ObjectEEDpRKT0_
template void useInsert<Kid<53>, More<0>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&);
// family 0x0493d10 _ZN3per9insertKidINS_3KidILi54EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS7_I6ObjectEEDpRKT0_
// also 0x08cd470
// also 0x0c2ac20
template void useInsert<Kid<54>, More<0>, More<1>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&);
// family 0x0b30670 _ZN3per9insertKidINS_3KidILi55EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS7_I6ObjectEEDpRKT0_
template void useInsert<Kid<55>, More<0>, More<1>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&);
// family 0x01a0590 _ZN3per9insertKidINS_3KidILi56EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS8_I6ObjectEEDpRKT0_
// also 0x0c834b0
template void useInsert<Kid<56>, More<0>, More<1>, More<2>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&);
// family 0x02dea30 _ZN3per9insertKidINS_3KidILi57EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS8_I6ObjectEEDpRKT0_
template void useInsert<Kid<57>, More<0>, More<1>, More<2>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0060af0 _ZN3per9insertKidINS_3KidILi58EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEENS3_ILi3EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS9_I6ObjectEEDpRKT0_
// also 0x007ba40
// also 0x032b4e0
// also 0x0a4b5f0
// also 0x0b49c30
template void useInsert<Kid<58>, More<0>, More<1>, More<2>, More<3>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&, More<3> const&);
// family 0x006c1a0 _ZN3per9insertKidINS_3KidILi59EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEENS3_ILi3EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS9_I6ObjectEEDpRKT0_
// also 0x0acf7d0
template void useInsert<Kid<59>, More<0>, More<1>, More<2>, More<3>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&, More<3> const&);
// family 0x0a20390 _ZN3per9insertKidINS_3KidILi60EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEENS3_ILi3EEENS3_ILi4EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNSA_I6ObjectEEDpRKT0_
// also 0x0bcda40
// also 0x0c97090
template void useInsert<Kid<60>, More<0>, More<1>, More<2>, More<3>, More<4>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&, More<3> const&, More<4> const&);
// family 0x07bdfb0 _ZN3per9insertKidINS_3KidILi122EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS7_I6ObjectEEDpRKT0_
template void useInsert<Kid<122>, More<0>, More<1>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&);
// family 0x0ad8870 _ZN3per9insertKidINS_3KidILi123EEEJNS_4MoreILi0EEENS3_ILi1EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS7_I6ObjectEEDpRKT0_
template void useInsert<Kid<123>, More<0>, More<1>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&);
// family 0x005baa0 _ZN3per9insertKidINS_3KidILi124EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS8_I6ObjectEEDpRKT0_
template void useInsert<Kid<124>, More<0>, More<1>, More<2>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0a8ae10 _ZN3per9insertKidINS_3KidILi125EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS8_I6ObjectEEDpRKT0_
template void useInsert<Kid<125>, More<0>, More<1>, More<2>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0aa7090 _ZN3per9insertKidINS_3KidILi126EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEENS3_ILi3EEENS3_ILi4EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNSA_I6ObjectEEDpRKT0_
template void useInsert<Kid<126>, More<0>, More<1>, More<2>, More<3>, More<4>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&, More<3> const&, More<4> const&);
// family 0x038f320 _ZN3per9insertKidINS_3KidILi128EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS8_I6ObjectEEDpRKT0_
template void useInsert<Kid<128>, More<0>, More<1>, More<2>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0143880 _ZN3per9insertKidINS_3KidILi129EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS8_I6ObjectEEDpRKT0_
// also 0x0d3f840
template void useInsert<Kid<129>, More<0>, More<1>, More<2>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&);
// family 0x0d42630 _ZN3per9insertKidINS_3KidILi130EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_I6ObjectEEDpRKT0_
template void useInsert<Kid<130>>(Node*, const Name&, const std::shared_ptr<Object>&);
// family 0x0d42290 _ZN3per9insertKidINS_3KidILi131EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS6_I6ObjectEEDpRKT0_
// also 0x0d79db0
template void useInsert<Kid<131>, More<0>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&);
// family 0x0c3c110 _ZN3per9insertKidINS_3KidILi132EEEJNS_4MoreILi0EEENS3_ILi1EEENS3_ILi2EEENS3_ILi3EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS9_I6ObjectEEDpRKT0_
template void useInsert<Kid<132>, More<0>, More<1>, More<2>, More<3>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&, More<1> const&, More<2> const&, More<3> const&);
}
// not matching yet: 25fe90
// not matching yet: 9636e0
// not matching yet: b53a70
// not matching yet: b5eb00
// not matching yet: a53b40
// not matching yet: ca63f0
// not matching yet: bb9670
// not matching yet: c4e230
