// build: lto
// The form of a shape of PhysX, whatever it is. Names are ours.
#include "engine/ShapeGeometry.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
// 0x10c0410 _ZN6engine14ConvexGeometryC2ERKS0_
// 0x10c0510 _ZN6engine12MeshGeometryC2ERKS0_
// 0x10c50d0 _ZNK6engine12PhysicsShape11getGeometryINS_13PlaneGeometryEEET_v
template <class T> inline void putForm(char* room, const PhysicsShape& shape) noexcept {
    const T found = shape.getGeometry<T>();
    new (room) T(found);
}
// 0x10c4ca0 _ZN6engine11AnyGeometryC2ERKNSt3__110shared_ptrINS_12PhysicsShapeEEE
USED AnyGeometry::AnyGeometry(const std::shared_ptr<PhysicsShape>& shape) noexcept {
    switch (uint8_t(shape->mShape->getGeometryType())) {
    case PxGeometryType::eSPHERE: putForm<SphereGeometry>(mRoom, *shape); break;
    case PxGeometryType::ePLANE: putForm<PlaneGeometry>(mRoom, *shape); break;
    case PxGeometryType::eCAPSULE: putForm<CapsuleGeometry>(mRoom, *shape); break;
    case PxGeometryType::eBOX: putForm<BoxGeometry>(mRoom, *shape); break;
    case PxGeometryType::eCONVEXMESH: putForm<ConvexGeometry>(mRoom, *shape); break;
    case PxGeometryType::eTRIANGLEMESH: putForm<MeshGeometry>(mRoom, *shape); break;
    }
}
inline PxTransform toPhysX(const Vector3f& position, const Quaternion& rotation) {
    PxTransform result;
    result.q = PxQuat(rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]);
    result.p = PxVec3{position.mValue[0], position.mValue[1], position.mValue[2]};
    return result;
}
// A capsule of PhysX lies along x, one of the game stands: a quarter turn about z.
inline void setPoseOf(PxShape& shape, const Place& place) {
    const int type = shape.getGeometryType();
    PxTransform pose = toPhysX(place.getPosition(), place.getRotation());
    if (type == PxGeometryType::eCAPSULE) {
        static const PxQuat cStanding(0, 0, 0.70710677f, 0.70710677f);
        pose.q = pose.q * cStanding;
    }
    shape.setLocalPose(pose);
}
// 0x10c5260 _ZN6engine12setShapePoseERN5physx7PxShapeERKNS_5PlaceE
USED void setShapePose(PxShape& shape, const Place& place) noexcept { setPoseOf(shape, place); }
// 0x10c03b0 _ZN6engine14ConvexGeometryC2EPKN5physx7PxShapeE
// 0x10c51a0 _ZNK6engine12PhysicsShape11getGeometryINS_14ConvexGeometryEEET_v
USED void readConvex(ConvexGeometry* place, const PhysicsShape& shape) { new (place) ConvexGeometry(shape.getGeometry<ConvexGeometry>()); }
USED void readConvexOther(ConvexGeometry* place, const PhysicsShape& shape) { *place = shape.getGeometry<ConvexGeometry>(); }
USED void readConvexAgain(ConvexGeometry* place, const PxShape* shape) { new (place) ConvexGeometry(shape); }
}  // namespace engine
