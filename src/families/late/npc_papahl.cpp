// Set-up of NpcPapahl (npc_setup.h).
// build: lto ../lib/types.cpp
#include "npc_setup.h"

namespace field {
TEXT(51, "Npc", "NpcPapahl")
// family 0x0a09df0 _ZN5field3NpcILi51ENS_3TwoEE5setUpEv
template struct Npc<51, Two>;
}
