// Set-up of NpcRabbit (npc_setup.h).
// build: lto ../lib/types.cpp
#include "npc_setup.h"

namespace field {
TEXT(50, "Npc", "NpcRabbit")
// family 0x0a174f0 _ZN5field3NpcILi50ENS_4NoneEE5setUpEv
template struct Npc<50>;
}
