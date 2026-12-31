// Tests of PhysX whether a form or a limit can be used (its own isValid()).
#include "engine/ShapeGeometry.h"

namespace physx {
// 0x10c0220 _ZNK5physx13PxBoxGeometry7isValidEv
bool PxBoxGeometry::isValid() const noexcept {
    if (mType != PxGeometryType::eBOX) return false;
    if (!PxIsFinite(halfExtents.x) || !PxIsFinite(halfExtents.y) || !PxIsFinite(halfExtents.z)) return false;
    if (halfExtents.x <= 0.0f || halfExtents.y <= 0.0f || halfExtents.z <= 0.0f) return false;
    return true;
}
// 0x10c0300 _ZNK5physx17PxCapsuleGeometry7isValidEv
bool PxCapsuleGeometry::isValid() const noexcept {
    if (mType != PxGeometryType::eCAPSULE) return false;
    if (!PxIsFinite(radius) || !PxIsFinite(halfHeight)) return false;
    if (radius <= 0.0f || halfHeight <= 0.0f) return false;
    return true;
}
class PxJointLimitParameters {
public:
    bool isValid() const;
    float restitution, bounceThreshold, stiffness, damping, contactDistance;
};
// 0x10c0f60 _ZNK5physx22PxJointLimitParameters7isValidEv
bool PxJointLimitParameters::isValid() const {
    return PxIsFinite(restitution) && restitution >= 0 && restitution <= 1 && PxIsFinite(stiffness) && stiffness >= 0 && PxIsFinite(damping) && damping >= 0
        && PxIsFinite(bounceThreshold) && bounceThreshold >= 0 && PxIsFinite(contactDistance) && contactDistance >= 0;
}
}  // namespace physx
