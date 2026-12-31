// Set-up of NpcDanpei (npc_setup.h).
// build: lto ../lib/types.cpp
#include "npc_setup.h"

namespace field {
TEXT(52, "Npc", "NpcDanpei")
// family 0x09858f0 _ZN5field3NpcILi52ENS_4NoneEE5setUpEv
template struct Npc<52>;
}
