// build: lto
// Names are ours.
#include "engine/MaterialAnimation.h"

namespace engine {

inline nn::g3d::MaterialAnimObj* MaterialAnimation::createObject(const Model* model) const {
    nn::g3d::MaterialAnimObj* object = new (PlaceTag<0, 8>{}) nn::g3d::MaterialAnimObj;
    nn::g3d::MaterialAnimObj::InitializeArgument argument;
    argument.setMaxMaterialCount(model->getObject()->mResource->mMaterialCount);
    argument.reserve(mResource);
    argument.calculateMemorySize();
    size_t size = argument.mMemorySize;
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(2);
    void* memory = graphics.mHeap->alloc(size, 8);
    object->initialize(argument, memory, size);
    object->setResource(mResource);
    if (!object->bind(model->getObject())) {
        destroy(object);
        object = nullptr;
    }
    return object;
}

inline MaterialAnimation::MaterialAnimation(AnimationFile file, const Model* model) : Animation(file), mObject(nullptr) {
    mObject = createObject(model);
}

// 0x0fe5e00 _ZN6engine17MaterialAnimationD2Ev
// 0x0fe5f30 _ZN6engine17MaterialAnimationD0Ev
__attribute__((used)) MaterialAnimation::~MaterialAnimation() { destroy(mObject); }

// 0x0fe7170 _ZN6engine17MaterialAnimation4makeERKNS_13AnimationFileEPKNS_5ModelE
__attribute__((noinline)) std::shared_ptr<MaterialAnimation> MaterialAnimation::make(const AnimationFile& file, const Model* model) {
    return std::shared_ptr<MaterialAnimation>(new (PlaceTag<0, 8>{}) MaterialAnimation(file, model), AnimationDelete());
}

// Only here to keep the function local, as in the game.
__attribute__((used)) void makeMaterialAnimation(std::shared_ptr<MaterialAnimation>& out, const AnimationFile& file, const Model* model) {
    out = MaterialAnimation::make(file, model);
    out = MaterialAnimation::make(file, model);
}

}  // namespace engine
