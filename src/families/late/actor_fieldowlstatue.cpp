// Set-up of ObjFieldOwlStatue (actor_setup.h).
// build: lto ../lib/types.cpp
#include "actor_setup.h"

namespace field {
TEXT(62, "Obj", "ObjFieldOwlStatue")
// family 0x0b4fd10 _ZN5field5ActorILi62ENS_4NoneEE5setUpEv
template struct Actor<62>;
}
