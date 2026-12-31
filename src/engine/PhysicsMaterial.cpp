// build: lto
// The engine's own object around a material of PhysX, in the memory of the physics.
#include "engine/Heap.h"
#include "engine/SceneBody.h"

using namespace physx;

namespace engine {
// 0x10c64b0 _ZN6engine12makeMaterialEPNSt3__110shared_ptrINS_15PhysicsMaterialEEERKPN5physx10PxMaterialE
__attribute__((used)) void makeMaterial(std::shared_ptr<PhysicsMaterial>* __restrict place, PxMaterial* const& material) {
    new (place) std::shared_ptr<PhysicsMaterial>(new (gPhysicsHeap.Allocate(sizeof(PhysicsMaterial), 16)) PhysicsMaterial(material), DeletePhysics());
}
}  // namespace engine
