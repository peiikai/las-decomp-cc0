// Set-up of NpcGrandmaUlrira (npc_setup.h).
// build: lto ../lib/types.cpp
#include "npc_setup.h"

namespace field {
TEXT(55, "Npc", "NpcGrandmaUlrira")
// family 0x09c6900 _ZN5field3NpcILi55ENS_3TwoEE5setUpEv
template struct Npc<55, Two>;
}
