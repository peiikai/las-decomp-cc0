// build: lto
// Functions that are called when a bone of a model has been placed: the model's list of them, and the parts of an actor that ask for them. Names are guesses.
#include "engine/SceneModel.h"
#define KEEP __attribute__((used))

namespace engine {
static void removeSignal(BoneSignal* signal) { EngineDelete()(signal); }                          // 0x103c650

KEEP int SceneModel::connect(int bone, BoneSignal::Slot slot) {
    if (bone < 0 || bone >= mResource->mData->mSkeleton->getBoneCount()) return 0;
    mResource->mData->mSkeleton->mCallback = &mBoneCallback;
    int id;
    auto found = mBoneSignals.find(bone);
    if (found == mBoneSignals.end()) {
        std::unique_ptr<BoneSignal, void (*)(BoneSignal*)> signal(new (HeapTag{}) BoneSignal, &removeSignal);
        id = mBoneSignals.emplace(bone, std::move(signal)).first->second->mState.mSignal->connect(slot);
    } else id = found->second->mState.mSignal->connect(slot);
    auto first = mBoneSignals.begin();
    mResource->mData->mSkeleton->setCallbackBone(first->first);
    return id;
}
}

namespace per {
using Slot = engine::BoneSignal::Slot;
struct Boned { char _0[0x148]; engine::SceneModel* mModel; };
struct ModelPart {
    int connect(const char* bone, Slot slot);
    int connect(int bone, Slot slot);
    bool disconnect(int bone, int id);
    char _0[0x58];
    std::weak_ptr<Boned> mModel;                                                          // 0x58
};
KEEP int ModelPart::connect(const char* bone, Slot slot) {
    int result = 0;
    if (auto model = mModel.lock()) result = model->mModel->connect(bone, slot);
    return result;
}
KEEP int ModelPart::connect(int bone, Slot slot) {
    int result = 0;
    if (auto model = mModel.lock()) result = model->mModel->connect(bone, slot);
    return result;
}
KEEP bool ModelPart::disconnect(int bone, int id) {
    bool result = false;
    if (auto model = mModel.lock()) result = model->mModel->disconnect(bone, id);
    return result;
}
}
// family 0x103c270 _ZN6engine10SceneModel7connectEiNSt3__18functionIFvRKNS_9BoneEventEEEE
// family 0x104a000 _ZN3per9ModelPart7connectEPKcNSt3__18functionIFvRKN6engine9BoneEventEEEE
// family 0x104a190 _ZN3per9ModelPart7connectEiNSt3__18functionIFvRKN6engine9BoneEventEEEE
// family 0x104a400 _ZN3per9ModelPart10disconnectEii
