// build: lto
// Gives an actor of PhysX another shape. Names are ours.
#include "engine/ShapeGeometry.h"

using namespace physx;

namespace engine {
// 0x10c4310 _ZN6engine8addShapeEPNSt3__110shared_ptrINS_12PhysicsShapeEEERNS_12PhysicsActorERKNS_13ShapeGeometryERKNS_15PhysicsMaterialERKN5physx7PxFlagsIhEE
__attribute__((used)) void addShape(std::shared_ptr<PhysicsShape>* __restrict place, PhysicsActor& actor, const ShapeGeometry& geometry, const PhysicsMaterial& material,
                                    const PxShapeFlags& flags) noexcept {
    PxRigidActor* own = *actor.mActor;
    if (!own) {
        new (place) std::shared_ptr<PhysicsShape>();
        return;
    }
    PxShape* shape = own->createShape(geometry.get(), *material.mMaterial, flags);
    new (place) std::shared_ptr<PhysicsShape>(new (gPhysicsHeap.Allocate(sizeof(PhysicsShape), 16)) PhysicsShape(shape), DeletePhysics());
    actor.readShapes();
}
}  // namespace engine
