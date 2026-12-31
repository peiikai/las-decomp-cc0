// build: lto
// Joints of PhysX between two actors. Names are ours except those of PhysX.
#include "engine/SceneBody.h"

#define USED __attribute__((used))
using namespace physx;

namespace physx {
class PxRevoluteJoint;
class PxPrismaticJoint;
PxRevoluteJoint* PxRevoluteJointCreate(PxPhysics& physics, PxRigidActor* actor0, const PxTransform& frame0, PxRigidActor* actor1, const PxTransform& frame1);
PxPrismaticJoint* PxPrismaticJointCreate(PxPhysics& physics, PxRigidActor* actor0, const PxTransform& frame0, PxRigidActor* actor1, const PxTransform& frame1);
}  // namespace physx

namespace engine {
struct Frame {                          // place and turn, seen from one of the two actors
    Vector3f mPosition;
    Quaternion mRotation;
    PxTransform get() const {
        Vector3f position = mPosition;
        Quaternion rotation = mRotation;
        PxVec3 p{position.GetX(), position.GetY(), position.GetZ()};
        PxQuat q{rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]};
        PxTransform pose;
        pose.q = q;
        pose.p = p;
        return pose;
    }
};
class RevoluteJoint {
public:
    RevoluteJoint(PxPhysics& physics, PxRigidActor* first, const Frame& firstFrame, PxRigidActor* second, const Frame& secondFrame);
    void set(PxRevoluteJoint* const& joint);        // 0x10c9810
};
class PrismaticJoint {
public:
    PrismaticJoint(PxPhysics& physics, PxRigidActor* first, const Frame& firstFrame, PxRigidActor* second, const Frame& secondFrame);
    void set(PxPrismaticJoint* const& joint);           // 0x10c9a00
};
// 0x10c9780 _ZN6engine13RevoluteJointC2ERN5physx9PxPhysicsEPNS1_12PxRigidActorERKNS_5FrameES5_S8_
USED RevoluteJoint::RevoluteJoint(PxPhysics& physics, PxRigidActor* first, const Frame& firstFrame, PxRigidActor* second, const Frame& secondFrame) {
    set(PxRevoluteJointCreate(physics, first, firstFrame.get(), second, secondFrame.get()));
}
// 0x10c9970 _ZN6engine14PrismaticJointC2ERN5physx9PxPhysicsEPNS1_12PxRigidActorERKNS_5FrameES5_S8_
USED PrismaticJoint::PrismaticJoint(PxPhysics& physics, PxRigidActor* first, const Frame& firstFrame, PxRigidActor* second, const Frame& secondFrame) {
    set(PxPrismaticJointCreate(physics, first, firstFrame.get(), second, secondFrame.get()));
}
}  // namespace engine
