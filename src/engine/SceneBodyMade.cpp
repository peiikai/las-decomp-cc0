// build: lto
// A body of the scene when it is made, and what it calls when its actor comes and goes.
#include "engine/SceneBody.h"

#define USED __attribute__((used))

namespace engine {
// 0x10b9b20 _ZN6engine9SceneBodyC2ERKNS_8NodeArgsERKNSt3__18weak_ptrINS_12PhysicsSceneEEE
USED SceneBody::SceneBody(const NodeArgs& args, const std::weak_ptr<PhysicsScene>& scene) : SceneNode(args), mScene(scene) {}
// 0x10ba080 _ZN6engine6SignalIFvNSt3__110shared_ptrINS_12PhysicsActorEEEEE4emitES4_
}  // namespace engine
