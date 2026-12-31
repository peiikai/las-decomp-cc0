// build: lto PhysicsActor.cpp
// Bodies of the scene that a character controller of PhysX moves: filters, shapes and materials.
#include <new>
#include "engine/CharacterBody.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
// true: it was another one
inline bool changeFilter(const std::shared_ptr<PhysicsShape>& shape, uint32_t word0, uint32_t word1, uint32_t word2, uint32_t word3) noexcept {
    PxFilterData old = shape->getFilter();
    if (word0 == old.word0 && word1 == old.word1 && word3 == old.word3 && word2 == old.word2) return false;
    shape->mShape->setSimulationFilterData(PxFilterData{word0, word1, word2, word3});
    shape->mShape->setQueryFilterData(PxFilterData{word0, word1, word2, word3});
    return true;
}
// 0x10b5bf0 _ZN6engine13CharacterBody9setFilterEjPKj
USED void CharacterBody::setFilter(unsigned shape, const uint32_t* words) {
    [this, shape](uint32_t word0, uint32_t word1, uint32_t word2, uint32_t word3) noexcept {
        mData->mFilter.word0 = word0;
        mData->mFilter.word1 = word1;
        mData->mFilter.word2 = word2;
        mData->mFilter.word3 = word3;
        if (changeFilter(getActor()->getShape(shape), word0, word1, word2, word3)) mActor->mController->invalidateCache();
    }(words[0], words[1], words[2], 0x80000000 | !isEnabled());
}
// 0x10b5d70 _ZNK6engine13CharacterBody9getFilterEj
USED PxFilterData CharacterBody::getFilter(unsigned shape) const { return getActor()->getShape(shape)->getQueryFilter(); }
// 0x10b5e10 _ZN6engine13CharacterBody10setEnabledEb
// 0x10b66c0 _ZThn328_N6engine13CharacterBody10setEnabledEb
USED void CharacterBody::setEnabled(bool isEnabled) {
    if (mIsEnabled == isEnabled) return;
    mIsEnabled = isEnabled;
    updateFilters();
}
// 0x10b5e40 _ZNK6engine13CharacterBody8getShapeEj
USED const std::shared_ptr<PhysicsShape>& CharacterBody::getShape(unsigned shape) const { return getActor()->getShape(shape); }
// 0x10b5ed0 _ZNK6engine13CharacterBody11getMaterialEjj
// 0x10b6790 _ZThn328_NK6engine13CharacterBody11getMaterialEjj
USED PhysicsMaterial CharacterBody::getMaterial(unsigned shape, unsigned index) const { return getActor()->getShape(shape)->getMaterial(index); }
// 0x10b68a0 _ZN6engine13CharacterBody13updateFiltersEv
USED void CharacterBody::updateFilters() noexcept {
    mData->mFilter.word3 = 0x80000000 | ((mFlags & 0x40000017) == 0x17 ? !isEnabled() : true);
    getActor()->forEachShape([this](const std::shared_ptr<PhysicsShape>& shape) noexcept {
        PxFilterData old = shape->getFilter();
        PxFilterData data = {old.word0, old.word1, old.word2, mData->mFilter.word3};
        shape->mShape->setSimulationFilterData(PxFilterData(data));
        shape->mShape->setQueryFilterData(PxFilterData(data));
    });
    mActor->mController->invalidateCache();
}
// 0x10b5720 _ZN6engine13CharacterBody10leaveSceneEv
USED void CharacterBody::leaveScene() {
    if (getActor()->isInScene()) {
        std::shared_ptr<PhysicsScene> scene = mScene.lock();
        if (!scene) return;
        scene->remove(getActor());
    }
    updateFilters();
}
// OPEN 0x10b7330 _ZN6engine13CharacterBody11setPositionERKN2nn4util8Vector3fE: the position stays in x1 in the game, copied to x8 here
USED void CharacterBody::setPosition(const Vector3f& position) {
    if (!getActor()->isInScene()) return;
    mData->mController->setPosition(PxExtendedVec3{position.GetX(), position.GetY(), position.GetZ()});
    mGravity = Vector3f::ConstantZero;
    mVelocity = Vector3f::ConstantZero;
}
void CharacterBody::updateActor() {}
USED void makeCharacterBody(CharacterBody* body) { new (body) CharacterBody; }
}  // namespace engine
