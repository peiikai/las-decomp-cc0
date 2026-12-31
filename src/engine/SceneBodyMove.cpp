// build: lto PhysicsActor.cpp
// Bodies of PhysX in the scene: moving the actor along, and telling its shapes again whether the body is on.
#include <new>
#include "engine/SceneBody.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
inline void StaticActor::touch() {
    if (PxRigidActor* actor = *mActor) actor->setGlobalPose(actor->getGlobalPose());
}
// OPEN 0x10bc4b0 _ZN6engine9SceneBody13updateFiltersEv: the flag word is made in two steps in the game, one release and the last landing pads stand elsewhere (73 words)
USED void SceneBody::updateFilters() noexcept {
    bool isOn = isEnabled();
    const PhysicsActor* actor = getActor().get();
    for (size_t i = 0; i < actor->getShapeCount(); i++) {
        const std::shared_ptr<PhysicsShape>& shape = actor->getShape(i);
        PxFilterData old = shape->mShape->getSimulationFilterData();
        PxFilterData data = {old.word0, old.word1, old.word2, 0x80000000 | !isOn};
        shape->mShape->setSimulationFilterData(PxFilterData(data));
        shape->mShape->setQueryFilterData(PxFilterData(data));
    }
    if (std::shared_ptr<StaticActor> target = castActor<StaticActor>(mActor)) target->touch();
}
// 0x10bbe00 _ZNK6engine9SceneBody8getShapeEj
// 0x10bc3c0 _ZThn328_NK6engine9SceneBody8getShapeEj
USED const std::shared_ptr<PhysicsShape>& SceneBody::getShape(unsigned shape) const { return getActor()->getShape(shape); }

// 0x10bbd20 _ZN6engine9SceneBody10setEnabledEb
// 0x10bc2d0 _ZThn328_N6engine9SceneBody10setEnabledEb
USED void SceneBody::setEnabled(bool isEnabled) {
    if (mIsEnabled == isEnabled) return;
    mIsEnabled = isEnabled;
    updateFilters();
    if (mIsEnabled) onEnabled();
    else onDisabled();
}
// OPEN 0x10bb340 _ZN6engine9SceneBody11updateActorEv: the address of the position stays in a register in the game
USED void SceneBody::updateActor() noexcept {
    if (!mActor->isInScene()) {
        mActor->setPose(getPosition(), getRotation());
    }
    updateMoving();
}
// OPEN 0x10bafa0 _ZN6engine9SceneBody9moveActorEv: as updateActor
USED void SceneBody::moveActor() noexcept {
    DynamicActor* actor = castActor<DynamicActor>(mActor.get());
    if (actor && actor->mIsKinematic && actor->isInScene()) {
        const NodeTransform& transform = getTransform();
        actor->setTarget(transform.mPosition, transform.mRotation);
    }
    else {
        mActor->setPose(getPosition(), getRotation());
    }
}
// 0x10bb980 _ZN6engine9SceneBody10setFiltersEPKj
// 0x10bc1f0 _ZThn328_N6engine9SceneBody10setFiltersEPKj
USED void SceneBody::setFilters(const uint32_t* words) {
    const PhysicsActor& actor = *getActor();
    for (size_t i = 0; i < actor.getShapeCount(); i++) setFilter(i, words);
}
// 0x10bbd80 _ZNK6engine9SceneBody13getShapeCountEv
// 0x10bc340 _ZThn328_NK6engine9SceneBody13getShapeCountEv
USED unsigned SceneBody::getShapeCount() const { return getActor()->getShapeCount(); }
USED void makeSceneBody(SceneBody* body) { new (body) SceneBody; }
}  // namespace engine
