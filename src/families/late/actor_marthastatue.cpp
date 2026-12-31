// Set-up of ObjMarthaStatue (actor_setup.h).
// build: lto ../lib/types.cpp
#include "actor_setup.h"

// ---- one number for each function
namespace field {
TEXT(63, "Obj", "ObjMarthaStatue")
// family 0x0c08020 _ZN5field5ActorILi63ENS_4NoneEE5setUpEv
template struct Actor<63>;
}
