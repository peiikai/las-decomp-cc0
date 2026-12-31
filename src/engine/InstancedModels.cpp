// build: lto
// level: O3
// The instanced models that several users share.
#include "engine/InstancedModels.h"

#include <algorithm>

namespace engine {

// A pointer that does not own the model; it only gives enable_shared_from_this something to hold on to.
struct KeepModel {
    void operator()(InstancedModel*) const {}
};

// 0x0fe37c0 _ZNSt3__110shared_ptrIN6engine14InstancedModelEEC2IS2_NS1_9KeepModelEEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS7_PS2_EE5valueENS3_5__natEE4typeE

// 0x0fe3670 _ZN6engine10shareModelEPNSt3__110shared_ptrINS_14InstancedModelEEEPNS_15InstancedModelsEPS2_
__attribute__((used)) void shareModel(std::shared_ptr<InstancedModel>* out, InstancedModels* models, InstancedModel* model) {
    new (out) std::shared_ptr<InstancedModel>(model, [models](InstancedModel* p) { models->release(p); });
}

// 0x0fe3940 _ZN6engine15InstancedModels7releaseEPNS_14InstancedModelE
__attribute__((used)) void InstancedModels::release(InstancedModel* model) {
    std::lock_guard<std::mutex> lock(mMutex);
    auto it = std::find_if(mEntries.begin(), mEntries.end(), [=](const Entry& entry) { return entry.mInstance == model; });
    if (it == mEntries.end()) return;
    if (--it->mUsers != 0) return;
    {
        std::shared_ptr<InstancedModel> shared(it->mInstance, KeepModel());
        if (auto listener = it->mListener.lock()) listener->onDelete(shared);
    }
    mEntries.erase(it);
    model->~InstancedModel();
    deallocate(model);
}

}  // namespace engine
