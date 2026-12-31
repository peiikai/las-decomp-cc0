// build: lto PhysicsActor.cpp
// Bodies of PhysX in the scene: what they do with their actor and its shapes.
#include "engine/SceneBody.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
// OPEN 0x10bbbd0 _ZNK6engine9SceneBody9getFilterEj: two registers of zeros the other way round (3 words)
USED PxFilterData SceneBody::getFilter(unsigned shape) const noexcept {
    const PhysicsActor* actor = getActor().get();
    if (shape < actor->getShapeCount()) return actor->getShape(shape)->mShape->getSimulationFilterData();
    return PxFilterData{0, 0, 0, 0x80000000 | !isEnabled()};
}
// 0x10bba60 _ZN6engine9SceneBody9setFilterEjPKj
USED void SceneBody::setFilter(unsigned shape, const uint32_t* words) {
    PhysicsActor* actor = getActor().get();
    if (shape >= actor->getShapeCount()) return;
    actor->setFilter(shape, PxFilterData{words[0], words[1], words[2], 0x80000000 | !isEnabled()});
}
// 0x10bbee0 _ZNK6engine9SceneBody11getMaterialEjj
USED PhysicsMaterial SceneBody::getMaterial(unsigned shape, unsigned index) const noexcept {
    return getActor()->getShape(shape)->getMaterial(index);
}
// 0x10bc040 _ZN6engine9SceneBody9readActorEv
USED void SceneBody::readActor() {
    DynamicActor* actor = castActor<DynamicActor>(mActor.get());
    if (!actor || actor->mIsKinematic) return;
    mIsReading = true;
    Pose pose = actor->getPose();
    NodeTransform transform;
    transform.mPosition = pose.mPosition;
    transform.mRotation = pose.mRotation;
    __builtin_memcpy(transform.mScale, mScale, sizeof(mScale));
    setTransform(transform);
    mIsReading = false;
}
// 0x10bd870 _ZNK6engine9SceneBody13getUnknown518Ev
USED const void* SceneBody::getUnknown518() const { return &getActor()->mOnContact3.mState; }
// 0x10bd660 _ZN6engine9SceneBody10setGravityEb
USED void SceneBody::setGravity(bool isOn) noexcept {
    if (DynamicActor* actor = castActor<DynamicActor>(mActor).get()) actor->mDynamic->setActorFlag(PxActor::eDISABLE_GRAVITY, !isOn);
}
// 0x10bd500 _ZN6engine9SceneBody12setKinematicEb
USED void SceneBody::setKinematic(bool isKinematic) noexcept {
    if (DynamicActor* actor = castActor<DynamicActor>(mActor).get()) actor->setKinematic(isKinematic);
}
// 0x10bc920 _ZN6engine9SceneBody10leaveSceneEv
USED bool SceneBody::leaveScene() {
    if (!mGroup) {
        if (mActor->isInScene()) {
            std::shared_ptr<PhysicsScene> scene = mScene.lock();
            if (!scene) return false;
            scene->remove(mActor.get());
            SignalBase<void(std::shared_ptr<PhysicsActor>)>& calls = mOnLeave;
            calls.emit(mActor);
        }
        return true;
    }
    std::shared_ptr<PhysicsGroup> group = mGroup->mGroup;
    group->remove(getActor());
    return true;
}
// 0x10bd000 _ZN6engine9SceneBody6listenEv
USED void SceneBody::listen() {
    std::shared_ptr<PhysicsScene> scene = mScene.lock();
    if (scene && mStepCall == 0) {
        const StepCall call = [this](StepArgs&) { afterStep(); };
        mStepCall = scene->mStepCalls->add(call);
    }
}
}  // namespace engine
