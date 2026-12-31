// build: lto
// Questions to the scene of PhysX: what a ray meets, what a moved form touches, what lies in a form. Names are ours.
#include "engine/SceneQuery.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
struct ReadLock {
    ReadLock(PxScene* scene) : mScene(scene) { mScene->lockRead(nullptr, 0); }
    ~ReadLock() { mScene->unlockRead(); }
    PxScene* mScene;
};
inline PxQueryFilterData toPhysX(const CollisionFilter& filter) {
    PxQueryFilterData result;
    const PxFilterData& words = reinterpret_cast<const PxFilterData&>(filter);
    result.data.word0 = words.word0;
    result.data.word1 = words.word1;
    result.data.word2 = words.word2;
    result.data.word3 = words.word3 | 0x80000000;
    if (result.data.word0 != 0) result.flags.mBits |= PxQueryFlag::ePREFILTER;
    return result;
}
// 0x10cd8e0 _ZNK6engine12PhysicsScene10castRayAnyERNS_9SingleHitINS_6RayHitEN5physx12PxRaycastHitEEERKN2nn4util8Vector3fESB_RKNS_15CollisionFilterEf
USED bool PhysicsScene::castRayAny(OneRay& hit, const Vector3f& from, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept {
    PxQueryFilterData data = toPhysX(filter);
    const PxQueryFlags flags(data.flags.mBits | PxQueryFlag::eANY_HIT);
    hit.clear();
    data.flags.mBits = flags.mBits;
    ReadLock lock(mScene->mScene);
    if (mScene->mScene->raycast(toPhysX(from), toPhysX(way), length, *hit.mBuffer, PxHitFlags(PxHitFlag::eDEFAULT), data, mScene->mFindsOne)) hit.mFlags |= 1;
    return hit.mFlags & 1;
}
// 0x10cda90 _ZNK6engine12PhysicsScene7castRayERNS_9SingleHitINS_6RayHitEN5physx12PxRaycastHitEEERKN2nn4util8Vector3fESB_RKNS_15CollisionFilterEf
USED bool PhysicsScene::castRay(OneRay& hit, const Vector3f& from, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept {
    const PxQueryFilterData data = toPhysX(filter);
    hit.clear();
    ReadLock lock(mScene->mScene);
    if (mScene->mScene->raycast(toPhysX(from), toPhysX(way), length, *hit.mBuffer, PxHitFlags(PxHitFlag::eDEFAULT), data, mScene->mFindsOne)) hit.mFlags |= 1;
    return hit.mFlags & 1;
}
// OPEN 0x10cdc30 _ZNK6engine12PhysicsScene7castRayERNS_10RayResultsERKN2nn4util8Vector3fES7_RKNS_15CollisionFilterEf: the hits are cleared in another order of blocks (40 words)
USED bool PhysicsScene::castRay(RayResults& results, const Vector3f& from, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept {
    const PxQueryFilterData data = toPhysX(filter);
    results.clear();
    ReadLock lock(mScene->mScene);
    mScene->mScene->raycast(toPhysX(from), toPhysX(way), length, *results.mBuffer, PxHitFlags(PxHitFlag::eDEFAULT | PxHitFlag::eMESH_MULTIPLE), data, mScene->mFindsAll);
    return results.mBuffer->nbTouches != 0;
}
// 0x10cde10 _ZNK6engine12PhysicsScene5sweepERNS_9SingleHitINS_8SweepHitEN5physx10PxSweepHitEEERKNS_13ShapeGeometryERKNS_4PoseERKN2nn4util8Vector3fERKNS_15CollisionFilterEf
USED bool PhysicsScene::sweep(OneSweep& hit, const ShapeGeometry& form, const Pose& pose, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept {
    const PxQueryFilterData data = toPhysX(filter);
    hit.clear();
    ReadLock lock(mScene->mScene);
    if (mScene->mScene->sweep(form.get(), toPhysX(pose), toPhysX(way), length, *hit.mBuffer, PxHitFlags(PxHitFlag::eDEFAULT), data, mScene->mFindsOne)) hit.mFlags |= 1;
    return hit.mFlags & 1;
}
// OPEN 0x10cdfe0 _ZNK6engine12PhysicsScene5sweepERNS_12SweepResultsERKNS_13ShapeGeometryERKNS_4PoseERKN2nn4util8Vector3fERKNS_15CollisionFilterEf: one jump more in ours after the last landing pad (5 words)
USED bool PhysicsScene::sweep(SweepResults& results, const ShapeGeometry& form, const Pose& pose, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept {
    const PxQueryFilterData data = toPhysX(filter);
    results.clear();
    ReadLock lock(mScene->mScene);
    mScene->mScene->sweep(form.get(), toPhysX(pose), toPhysX(way), length, *results.mBuffer, PxHitFlags(PxHitFlag::eDEFAULT), data, mScene->mFindsAll);
    return results.mBuffer->nbTouches != 0;
}
// 0x10ce170 _ZNK6engine12PhysicsScene7overlapERNS_9SingleHitINS_10OverlapHitEN5physx12PxOverlapHitEEERKNS_13ShapeGeometryERKNS_4PoseERKNS_15CollisionFilterE
USED bool PhysicsScene::overlap(OneOverlap& hit, const ShapeGeometry& form, const Pose& pose, const CollisionFilter& filter) const noexcept {
    PxQueryFilterData data = toPhysX(filter);
    data.flags.mBits |= PxQueryFlag::eANY_HIT | PxQueryFlag::eNO_BLOCK;
    hit.clear();
    ReadLock lock(mScene->mScene);
    if (mScene->mScene->overlap(form.get(), toPhysX(pose), *hit.mBuffer, data, mScene->mFindsOne)) hit.mFlags |= 1;
    return hit.mFlags & 1;
}
// OPEN 0x10ce310 _ZNK6engine12PhysicsScene7overlapERNS_14OverlapResultsERKNS_13ShapeGeometryERKNS_4PoseERKNS_15CollisionFilterE: the hits are cleared behind the function in the game (118 words)
USED bool PhysicsScene::overlap(OverlapResults& results, const ShapeGeometry& form, const Pose& pose, const CollisionFilter& filter) const noexcept {
    PxQueryFilterData data = toPhysX(filter);
    data.flags.mBits |= PxQueryFlag::eNO_BLOCK;
    results.clear();
    ReadLock lock(mScene->mScene);
    mScene->mScene->overlap(form.get(), toPhysX(pose), *results.mBuffer, data, mScene->mFindsAll);
    return results.mBuffer->nbTouches != 0;
}
}  // namespace engine
