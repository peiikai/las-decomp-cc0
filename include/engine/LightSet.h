#pragma once
// The lights of a scene as a block of shader constants (vtable 0x1c45c58, "LightSet"). Names other than that are ours.
#include "engine/Signal.h"
#include "engine/UniformBlock.h"

namespace engine {

struct Light {      // size 0x9c
    // What the shaders see.
    struct Data {
        int mKind, mUsed;
        float mUnknown08, mUnknown0c;
        float mUnknown10[8];
        float mUnknown30[5];
        float mUnknown44, mUnknown48, mUnknown4c;
        float mUnknown50[5];
        float mUnknown64, mUnknown68, mUnknown6c;
        float mUnknown70, mUnknown74, mUnknown78, mUnknown7c;
        float mRange, mCosInner, mCosOuter, mUnknown8c;
    };
    Light() {}
    ~Light() {}
    void reset();
    Data mData;
    unsigned mIndex = -1;       // +0x90: place in the block, or -1
    int mUnknown94 = 8;
    float mUnknown98 = 1.0f;
};

class LightSetBlock : public UniformBlock {
public:
    UNIFORM_BLOCK(LightSetBlock)
    void initialize(int frames);    // 0xffbe70

    static constexpr int cCount = 32;
    struct Data {       // size 0x1438
        Data();                     // 0xfface0
        void reset() noexcept;      // 0xfe4e90
        Light mLights[cCount];
        int mCount;                 // +0x1380
        Signal<void(Light*)> mAdded, mRemoved;      // +0x1388, unsure which is which
    };
    bool mInitialized = false;      // +0x08
    Data mData;                     // +0x10
    UNIFORM_BLOCK_MEMBERS           // +0x1448
};

}  // namespace engine
