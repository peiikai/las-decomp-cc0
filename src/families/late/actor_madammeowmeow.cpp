// Set-up of NpcMadamMeowMeow (actor_setup.h).
// build: lto ../lib/types.cpp
#include "actor_setup.h"

namespace field {
TEXT(64, "Npc", "NpcMadamMeowMeow")
// family 0x09db200 _ZN5field5ActorILi64ENS_4NoneEE5setUpEv
template struct Actor<64>;
}
