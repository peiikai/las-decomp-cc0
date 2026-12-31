// build: lto
// How strongly a joint of PhysX holds. Names are ours, those of PhysX are from its headers.
#include "engine/SceneBody.h"

#define USED __attribute__((used))

namespace physx {
class PxConstraint : public PxBase {
public:
    virtual PxScene* getScene() const = 0;                          // 0x30
    virtual void getActors(PxRigidActor*& actor0, PxRigidActor*& actor1) const = 0;
    virtual void setActors(PxRigidActor* actor0, PxRigidActor* actor1) = 0;
    virtual void markDirty() = 0;
    virtual void setFlags(uint16_t flags) = 0;                      // 0x50
    virtual uint16_t getFlags() const = 0;
    virtual void setFlag(int flag, bool value) = 0;
    virtual void getForce(PxVec3& linear, PxVec3& angular) const = 0;       // 0x68
};
class PxJoint : public PxBase {
public:
    virtual void unknown30() = 0;
    virtual void unknown38() = 0;
    virtual void unknown40() = 0;
    virtual void unknown48() = 0;
    virtual void unknown50() = 0;
    virtual void unknown58() = 0;
    virtual void unknown60() = 0;
    virtual void unknown68() = 0;
    virtual void unknown70() = 0;
    virtual void unknown78() = 0;
    virtual void unknown80() = 0;
    virtual void unknown88() = 0;
    virtual void unknown90() = 0;
    virtual void unknown98() = 0;
    virtual void unknowna0() = 0;
    virtual void unknowna8() = 0;
    virtual void unknownb0() = 0;
    virtual void unknownb8() = 0;
    virtual void unknownc0() = 0;
    virtual void unknownc8() = 0;
    virtual PxConstraint* getConstraint() const = 0;                // 0xd0
};
}  // namespace physx

namespace engine {
class Joint {
public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual physx::PxJoint* getJoint() const = 0;                   // +0x18
    void getForce(Vector3f& linear, Vector3f& angular) const;
};
inline Vector3f fromPhysX(const physx::PxVec3& v) { return Vector3f(v.x, v.y, v.z); }
inline void readForce(const physx::PxJoint& joint, Vector3f& linear, Vector3f& angular) noexcept {
    physx::PxVec3 force, torque;
    joint.getConstraint()->getForce(force, torque);
    linear = fromPhysX(force);
    angular = fromPhysX(torque);
}
// 0x10c0eb0 _ZNK6engine5Joint8getForceERN2nn4util8Vector3fES4_
USED void Joint::getForce(Vector3f& linear, Vector3f& angular) const { readForce(*getJoint(), linear, angular); }
}  // namespace engine
