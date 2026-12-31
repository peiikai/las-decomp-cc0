#pragma once
// Passes that draw particle effects. The passes are named after the names they carry in the game's data; members are ours.
#include <list>
#include <memory>
#include <mutex>
#include <vector>
#include "engine/RenderPass.h"
#include "engine/Texture.h"
#include "engine/ViewParam.h"

// The effect library (names are ours).
namespace nn { namespace vfx {
struct Group {                  // size 0x9e8
    uint8_t mUnknown0[0x7a8];
    int64_t mColorTexture;      // +0x7a8: places in the pool of descriptors
    int64_t mDepthTexture;      // +0x7b0
    uint8_t mUnknown7b8[0x230];
};
class System {
public:
    void setColorTexture(int group, int64_t slot) { if (group < mGroupCount) mGroups[group].mColorTexture = slot; }
    void setDepthTexture(int group, int64_t slot) { if (group < mGroupCount) mGroups[group].mDepthTexture = slot; }

    void prepare() noexcept;                                                // 0x11a66a0
    void setView(int group, const engine::ViewParam* view);                 // 0x11a6250
    void select(int group, uint32_t handle, uint32_t path);                 // 0x11a6300
    void draw(int group, gfx::CommandBuffer* commands, uint32_t path, void* param);     // 0x11a6430

    void* mUnknown0;
    int mGroupCount;            // +0x08
    Group* mGroups;             // +0x10
};
}}  // namespace nn::vfx

namespace engine {

struct Effect {
    uint32_t mHandle;       // +0x00
    uint8_t mState;         // +0x04: bit 1: hidden
    uint32_t mKinds;        // +0x08: one bit per pass that draws it
};

// Passed on to our own functions when an effect is drawn.
struct EffectDrawParam { RenderContext* mContext; uint8_t mPass; int mGroup; };

// The effect library with everything it needs (name is ours). Mostly not looked at yet.
class EffectSystem : public ManagedSingleton<EffectSystem> {    // size 0x228, instance at 0x1ccef58
public:
    EffectSystem() noexcept;    // 0x107e190
    ~EffectSystem() noexcept;   // 0x107e2e0
    void drawOpaque(RenderContext& context, uint32_t kinds, int group);          // 0x1082400
    void drawTranslucent(RenderContext& context, uint32_t kinds, int group);     // 0x1082670

    void prepare() {
        std::lock_guard<std::mutex> lock(mMutex);
        if (!mPrepared) { mSystem->prepare(); mPrepared = true; }
    }
    void setView(const RenderContext& context, int group) {
        ViewParam view(*context.mCamera);
        mSystem->setView(group, &view);
    }
    void select(uint32_t kinds, int group, uint32_t path) {
        for (Effect& e : mEffects) if (!(e.mState & 2) && e.mKinds & kinds) mSystem->select(group, e.mHandle, path);
    }
    // Everything a pass needs: `kinds` picks the effects, `path` the part of them that is drawn, `pass` goes to our own functions.
    void drawAll(RenderContext& context, uint32_t kinds, int group, uint32_t path, int pass);
    bool isHidden() const { return mState & 2; }

    nn::vfx::System* mSystem;       // +0x00
    uint8_t mUnknown8[0x140];
    std::list<Effect> mEffects;     // +0x148
    std::vector<std::shared_ptr<ScreenColor>> mColors;      // +0x160: one per screen
    std::vector<std::shared_ptr<ScreenTarget>> mTargets;    // +0x178
    uint8_t mState;                 // +0x190
    uint8_t mUnknown191[0x6f];
    bool mPrepared;                 // +0x200
    std::mutex mMutex;              // +0x208
};
template <> EffectSystem::Pointer ManagedSingleton<EffectSystem>::sInstance;

class EffectOpaquePass : public RenderPass {        // vtable 0x1c4c0f8, size 0x70
public:
    EffectOpaquePass() noexcept;
    DERIVED_TYPE(EffectOpaquePass, RenderPass)
    void resize(int index, int width, int height);
    void render(RenderContext& context);
};
class EffectTranslucentPass : public RenderPass {   // vtable 0x1c4c148, size 0x70
public:
    EffectTranslucentPass() noexcept;
    DERIVED_TYPE(EffectTranslucentPass, RenderPass)
    void render(RenderContext& context);
};
class EffectStencilPass : public RenderPass {       // vtable 0x1c4c198, size 0x70
public:
    EffectStencilPass() noexcept;
    DERIVED_TYPE(EffectStencilPass, RenderPass)
    void render(RenderContext& context);
};
class EffectDepthPass : public RenderPass {         // vtable 0x1c4c270, size 0x70
public:
    EffectDepthPass() noexcept;
    DERIVED_TYPE(EffectDepthPass, RenderPass)
    void render(RenderContext& context);
};
class EffectFrontPass : public RenderPass {         // vtable 0x1c4c1e8, size 0x80
public:
    EffectFrontPass() noexcept;
    virtual ~EffectFrontPass();
    DERIVED_TYPE(EffectFrontPass, RenderPass)
    void resize(int, int width, int height);
    void initialize(uint32_t width, uint32_t height);       // 0x10856f0
    void render(RenderContext& context);
    std::shared_ptr<ScreenTarget> mTarget;      // +0x70
};
class EffectShadowPass : public RenderPass {        // vtable 0x1c4c2c0, size 0xd0
public:
    EffectShadowPass() noexcept;
    virtual ~EffectShadowPass();
    DERIVED_TYPE(EffectShadowPass, RenderPass)
    void render(RenderContext& context);
    void initialize();      // 0x1086e60
    std::weak_ptr<void> mUnknown70;
    Texture mTexture;       // +0x80
};

struct ViewportState {      // size 0x50
    ~ViewportState();       // 0xfe25f0
    const nn::gfx::ViewportScissorState* get() const { return reinterpret_cast<const nn::gfx::ViewportScissorState*>(&mImpl); }
    nn::gfx::TextureImpl mImpl;
    bool mInitialized = false;
};

// Draws effects into the picture of what is under water.
class EffectUnderWaterPass : public RenderPass {    // vtable 0x1c4c310, size 0xc0
public:
    EffectUnderWaterPass() noexcept : RenderPass(0xff, "RenderPass") {}
    virtual ~EffectUnderWaterPass();
    DERIVED_TYPE(EffectUnderWaterPass, RenderPass)
    void render(RenderContext& context);
    virtual void drawEffects(RenderContext& context) = 0;
    ViewportState mViewport;    // +0x70
};
class EffectUnderWaterOpaquePass : public EffectUnderWaterPass {        // vtable 0x1c4c368
public:
    EffectUnderWaterOpaquePass() noexcept;
    virtual ~EffectUnderWaterOpaquePass();
    DERIVED_TYPE(EffectUnderWaterOpaquePass, EffectUnderWaterPass)
    void drawEffects(RenderContext& context);
};
class EffectUnderWaterTranslucentPass : public EffectUnderWaterPass {   // vtable 0x1c4c3d8
public:
    EffectUnderWaterTranslucentPass() noexcept;
    virtual ~EffectUnderWaterTranslucentPass();
    DERIVED_TYPE(EffectUnderWaterTranslucentPass, EffectUnderWaterPass)
    void drawEffects(RenderContext& context);
};

}  // namespace engine
