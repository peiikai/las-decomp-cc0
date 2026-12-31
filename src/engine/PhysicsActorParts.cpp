// build: lto
// An actor of PhysX with what the engine keeps for it: made, its shapes read, destroyed. Names are ours.
#include "engine/SceneBody.h"

using namespace physx;

namespace engine {
inline std::shared_ptr<PhysicsShape> getShapeOf(const PxShape* shape) {
    PhysicsShape* found = shape ? static_cast<PhysicsShape*>(shape->userData) : nullptr;
    if (found) return found->shared_from_this();
    return std::shared_ptr<PhysicsShape>();
}
// 0x10c27f0 _ZN6engine12PhysicsActorC2EPN5physx12PxRigidActorE
__attribute__((used)) PhysicsActor::PhysicsActor(PxRigidActor* actor) : mActor(new (gPhysicsHeap.Allocate(sizeof(ActorHolder), 16)) ActorHolder(actor)) {
    mLink = std::shared_ptr<ActorLink>(new (gPhysicsHeap.Allocate(sizeof(ActorLink), 16)) ActorLink, DeletePhysics());
    mLink->mActor = this;
    actor->userData = mLink.get();
    readShapes();
}
// 0x10c2e30 _ZN6engine12PhysicsActor10readShapesEv
__attribute__((used, noinline)) void PhysicsActor::readShapes() noexcept {
    PxShape* shapes[64];
    mShapes.mCount = 0;
    unsigned count = (*mActor)->getShapes(shapes, 64);
    for (size_t i = 0; i < count; i++) {
        if (i >= 64) continue;
        mShapes.mShapes[i] = getShapeOf(shapes[i]);
        mShapes.mCount++;
    }
}
// 0x10c3f40 _ZN6engine12PhysicsActorD2Ev
__attribute__((used)) PhysicsActor::~PhysicsActor() {}
}  // namespace engine
