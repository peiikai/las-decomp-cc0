// Set-up of ObjClothBag (actor_setup.h).
// build: lto ../lib/types.cpp
#include "actor_setup.h"

namespace field {
TEXT(60, "Obj", "ObjClothBag")
template <> struct Comp<60, Two> : Any<60> {
    Comp(const NodeArg<Owner<60>>& node) : Any<60>(&node, Text<60>::modelName(), Name(nullptr, 0)) {}
    __attribute__((noinline)) virtual ~Comp() {}                    // stayed a function of its own in the game (0x0ac7bb0)
    Two mMore;
};
// family 0x0ac67d0 _ZN5field5ActorILi60ENS_3TwoEE5setUpEv
template struct Actor<60, Two>;
}
