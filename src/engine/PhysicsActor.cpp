// What the bodies of the scene do with an actor of PhysX and its shapes. All of it is inlined in SceneBody.cpp.
#include "engine/SceneBody.h"

using namespace physx;

namespace engine {
const Vector3f& SceneNode::getPosition() noexcept {
    if (mIsOld) updateTransform();
    return mPosition;
}
const Quaternion& SceneNode::getRotation() noexcept {
    if (mIsOld) updateTransform();
    return mRotation;
}
void PhysicsActor::setOwner(std::shared_ptr<SceneNode> owner) { rememberOwner(owner); }
void PhysicsActor::setFilter(unsigned shape, const PxFilterData& data) noexcept {
    const std::shared_ptr<PhysicsShape>& target = getShape(shape);
    target->mShape->setSimulationFilterData(PxFilterData(data));
    target->mShape->setQueryFilterData(PxFilterData(data));
}
PhysicsMaterial PhysicsShape::getMaterial(unsigned index) const noexcept {
    if (index < 32) {
        PxMaterial* materials[32];
        if (mShape->getMaterials(materials, index + 1) >= index) return PhysicsMaterial(materials[index]);
    }
    return PhysicsMaterial();
}
static inline PxTransform toPhysX(const Vector3f& position, const Quaternion& rotation) {
    PxVec3 p{position.GetX(), position.GetY(), position.GetZ()};
    PxQuat q{rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]};
    PxTransform pose;
    pose.q = q;
    pose.p = p;
    return pose;
}
void PhysicsActor::setPose(const Vector3f& position, const Quaternion& rotation) noexcept {
    PxRigidActor* actor = *mActor;
    if (!actor) return;
    PxTransform pose = toPhysX(position, rotation);
    actor->setGlobalPose(pose);
}
void DynamicActor::setTarget(const Vector3f& position, const Quaternion& rotation) noexcept {
    PxTransform pose = toPhysX(position, rotation);
    mDynamic->setKinematicTarget(pose);
}
Pose PhysicsActor::getPose() const noexcept {
    Pose result;
    if (PxRigidActor* actor = *mActor) {
        PxTransform pose = actor->getGlobalPose();
        result.mPosition = Vector3f(pose.p.x, pose.p.y, pose.p.z);
        result.mRotation.mValue = Vector3f::Lanes{pose.q.x, pose.q.y, pose.q.z, pose.q.w};
    } else {
        result.mPosition = Vector3f::ConstantZero;
        result.mRotation = Quaternion::ConstantIdentity;
    }
    return result;
}
__attribute__((noinline)) void PhysicsGroup::remove(const std::shared_ptr<PhysicsActor>& actor) {
    if (PxActor* body = (*actor->mActor)->is<PxActor>()) {
        mAggregate->removeActor(*body);
        actor->mHasScene = false;
    }
}
}  // namespace engine
