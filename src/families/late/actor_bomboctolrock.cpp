// Set-up of ObjBombOctolRock (actor_setup.h).
// build: lto ../lib/types.cpp
#include "actor_setup.h"

namespace field {
TEXT(61, "Obj", "ObjBombOctolRock")
template <> struct Comp<61, None> : Any<61> {
    Comp(const NodeArg<Owner<61>>& node) : Any<61>(&node, Text<61>::modelName(), Name(nullptr, 0)) {}
    __attribute__((noinline)) virtual ~Comp() {}                    // stayed a function of its own in the game (0x0a92b50)
};
// family 0x0a91280 _ZN5field5ActorILi61ENS_4NoneEE5setUpEv
template struct Actor<61>;
}
