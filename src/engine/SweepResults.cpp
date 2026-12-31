// build: lto
// What a shape or a ray touched on its way: the results of PhysX with the shapes of the engine. Names are ours, those of PhysX are from its headers.
#include "engine/SceneQuery.h"

#define USED __attribute__((used))

namespace engine {
// 0x10c2400 _ZN6engine12SweepResultsC2ERKNS_9SweepRoomE
USED SweepResults::SweepResults(const SweepRoom& room) : PxHitBuffer(room.mHits, room.mCount) {
    mBuffer = this;
    mHits = reinterpret_cast<SweepHit*>(reinterpret_cast<char*>(room.mHits) + room.mCount * sizeof(physx::PxSweepHit));
    for (unsigned i = 0; i < room.mCount; i++) new (&mHits[i]) SweepHit(&mBuffer->touches[i]);
}
// 0x10c2540 _ZN6engine12SweepResults5clearEv
USED void SweepResults::clear() {
    for (unsigned i = 0; i < mBuffer->nbTouches; i++) mHits[i].clear();
    mBuffer->nbTouches = 0;
    mBuffer->hasBlock = false;
}
inline std::shared_ptr<PhysicsShape> getShapeOf(const physx::PxShape* shape) {
    PhysicsShape* found = shape ? static_cast<PhysicsShape*>(shape->userData) : nullptr;
    if (found) return found->shared_from_this();
    return std::shared_ptr<PhysicsShape>();
}
// 0x10c2200 _ZN6engine8SweepHit8getShapeEv
USED const std::shared_ptr<PhysicsShape>& SweepHit::getShape() noexcept {
    if (!(mFlags & 4)) {
        mFlags |= 4;
        mShape = getShapeOf(mHit->shape);
    }
    return mShape;
}
// 0x10c2080 _ZN6engine10RayResults7refreshEv
USED void RayResults::refresh() {
    clear();
    for (unsigned i = 0; i < mBuffer->maxNbTouches; i++) mHits[i].update();
}
}  // namespace engine
