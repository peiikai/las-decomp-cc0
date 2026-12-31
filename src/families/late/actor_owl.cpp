// Set-up of NpcOwl (actor_setup.h).
// build: lto ../lib/types.cpp
#include "actor_setup.h"

namespace field {
TEXT(65, "Npc", "NpcOwl")
// family 0x0a06590 _ZN5field5ActorILi65ENS_4NoneEE5setUpEv
template struct Actor<65>;
}
