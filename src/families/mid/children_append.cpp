// Makes an object and appends it to the children of another one. Written by tools/gen_children.py; the code is in actor/Kid.h.
// build: lto
#include "actor/std.h"

// The classes whose functions call the release of the pointer instead of having it inside.
namespace per { template <int N> struct Kid; }
#define KEEP_RELEASE(N) template <> __attribute__((noinline)) inline shared_ptr<per::Kid<N>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
namespace std { inline namespace __1 {
KEEP_RELEASE(101)
}}
#include "actor/Kid.h"

namespace per {
// family 0x01c1540 _ZN3per9appendKidINS_3KidILi42EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x0302e90
// also 0x0460200
// also 0x05f7c30
// also 0x06084c0
// also 0x067a880
// also 0x06ebb00
// also 0x0710aa0
template void useAppend<Kid<42>>(Node*, const Name&);
// family 0x07470c0 _ZN3per9appendKidINS_3KidILi43EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x0a69f40
// also 0x0c7f880
// also 0x0d3fbf0
// also 0x0d4a9f0
template void useAppend<Kid<43>>(Node*, const Name&);
// family 0x04bf410 _ZN3per9appendKidINS_3KidILi44EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x063c1f0
// also 0x092aed0
// also 0x0a62a30
// also 0x0c7f5d0
template void useAppend<Kid<44>>(Node*, const Name&);
// family 0x0b09b50 _ZN3per9appendKidINS_3KidILi45EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x0b09e00
// also 0x0c7f320
// also 0x0d60420
template void useAppend<Kid<45>>(Node*, const Name&);
// family 0x02dd990 _ZN3per9appendKidINS_3KidILi46EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x02ddc40
// also 0x067b7c0
// also 0x0943110
template void useAppend<Kid<46>>(Node*, const Name&);
// family 0x00b7080 _ZN3per9appendKidINS_3KidILi47EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x00b9200
// also 0x09cb290
template void useAppend<Kid<47>>(Node*, const Name&);
// family 0x0992290 _ZN3per9appendKidINS_3KidILi48EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x0cbedf0
template void useAppend<Kid<48>>(Node*, const Name&);
// family 0x00b7330 _ZN3per9appendKidINS_3KidILi49EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x0c6d640
template void useAppend<Kid<49>>(Node*, const Name&);
// family 0x0a26620 _ZN3per9appendKidINS_3KidILi50EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Kid<50>>(Node*, const Name&);
// family 0x0d1a4e0 _ZN3per9appendKidINS_3KidILi51EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Kid<51>>(Node*, const Name&);
// family 0x033e7e0 _ZN3per9appendKidINS_3KidILi100EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x0746e10
// also 0x0a1c0e0
// also 0x0c409a0
template void useAppend<Kid<100>>(Node*, const Name&);
// family 0x048f900 _ZN3per9appendKidINS_3KidILi101EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
// also 0x095c8d0
// also 0x0a38ed0
// also 0x0a3b170
template void useAppend<Kid<101>>(Node*, const Name&);
}
// not matching yet: 1c1290
// not matching yet: 290170
// not matching yet: 7119e0
// not matching yet: 885aa0
// not matching yet: 93ddc0
// not matching yet: a668b0
// not matching yet: bf4a50
