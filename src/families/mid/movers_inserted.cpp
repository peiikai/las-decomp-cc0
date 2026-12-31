// Creating the component that 0x104d610 constructs and putting it in front of another child; here its constructor stands in the function
// (parts_inserted.cpp has the one that calls it). Names are guesses.
// build: lto
#include "actor/SkeletonMover.h"

namespace per {
// family 0x0142660 _ZN3per10insertPartINS_5MoverILi121EEEJNS_6SourceENSt3__18weak_ptrI6ObjectEEEEENS4_10shared_ptrIT_EEP4NodeRK4NameRKNS8_INS9_6BeforeEEEDpRKT0_
template void useInsertPart<Mover<121>>(Node*, const Name&, const std::shared_ptr<BeforeOf<121>>&, const Source&, const std::weak_ptr<Object>&);
// family 0x0178340 _ZN3per10insertPartINS_5MoverILi122EEEJNS_6SourceENSt3__18weak_ptrI6ObjectEEEEENS4_10shared_ptrIT_EEP4NodeRK4NameRKNS8_INS9_6BeforeEEEDpRKT0_
template void useInsertPart<Mover<122>>(Node*, const Name&, const std::shared_ptr<BeforeOf<122>>&, const Source&, const std::weak_ptr<Object>&);
}
