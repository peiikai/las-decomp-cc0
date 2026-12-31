#pragma once
// A model that is drawn many times. InstancedModels.h has a shorter version of these classes; do not include both.
#include "engine/SceneModel.h"
#include "engine/UniformBlock.h"
#include "lib/vec.h"

namespace engine {

// What the shaders read of one instance (name is ours).
struct InstanceMatrix { VMatrix mMatrix; uint8_t mUnknown40[0x10]; };
class InstanceBlock : public UniformBlock {
public:
    int mUnknown8;
    int mCount;                         // +0x0c
    InstanceMatrix mInstances[512];     // +0x10
};
struct ModelInstance {                  // size 0x30
    float32x4_t mPosition, mRotation, mScale;
};

// A model that is drawn many times in one call; vtable 0x1c34eb8, size 0x3c0. (name is ours)
class InstancedModel : public SceneModel {
public:
    virtual ~InstancedModel();
    virtual void draw(RenderView& view);        // 0xfe40f0
    int getInstanceCount() const { return mInstances.size(); }

    int mDrawnCount;                    // +0x394
    std::vector<ModelInstance> mInstances;
    InstanceBlock* mBlock;              // +0x3b0
};

}  // namespace engine
