#pragma once
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

#include "engine/Heap.h"

namespace engine {

class ModelFile;

// One model of a loaded file; empty after a move. (name is ours)
struct ModelRef {               // size 0x18
    ModelRef() {}
    ModelRef(const ModelRef&) = default;
    ModelRef(ModelRef&& other) : mFile(std::move(other.mFile)), mResource(other.mResource) { other.mResource = nullptr; }
    ModelRef& operator=(const ModelRef&) = default;
    ModelRef& operator=(ModelRef&& other) {
        mFile = std::move(other.mFile);
        mResource = other.mResource;
        other.mResource = nullptr;
        return *this;
    }

    std::shared_ptr<ModelFile> mFile;
    const void* mResource = nullptr;
};

// The class below all models of a scene. Only what is needed here. (name is ours)
class SceneModel : public std::enable_shared_from_this<SceneModel> {
public:
    virtual bool unknown0(const void* type) const;
    virtual const void* unknown1() const;
    virtual ~SceneModel();
};

// A model that is drawn many times in one call; vtable 0x1c34eb8, size 0x3c0. (name is ours)
class InstancedModel : public SceneModel {
public:
    virtual ~InstancedModel();
};

// Told when a shared model is made and before it is deleted. (name is ours)
class InstancedModelListener {
public:
    virtual ~InstancedModelListener();
    virtual void onCreate(std::shared_ptr<SceneModel> model);
    virtual void onDelete(std::shared_ptr<SceneModel> model);
};

// The instanced models by model and flags; a model is deleted with its last user.
// Graphics::finalize() clears the instance at 0x1cc6f78. (name is ours)
class InstancedModels : public ManagedSingleton<InstancedModels> {      // size 0x38
public:
    struct Entry {              // size 0x40
        ModelRef mModel;
        int mFlags[2];
        InstancedModel* mInstance;
        int mUsers;
        std::weak_ptr<InstancedModelListener> mListener;
    };

    void release(InstancedModel* model);                              // 0xfe3940

    std::vector<Entry> mEntries;
    std::mutex mMutex;          // +0x18
};

// *out = a pointer that calls release() at the end; out is not constructed before.
void shareModel(std::shared_ptr<InstancedModel>* out, InstancedModels* models, InstancedModel* model);      // 0xfe3670

}  // namespace engine
