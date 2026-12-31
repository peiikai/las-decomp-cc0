#pragma once
// The large passes of a frame. The passes are named after the names they carry in the game's data; members are ours.
#include <functional>
#include <memory>
#include <vector>
#include "engine/RenderPass.h"
#include "engine/Texture.h"
#include "engine/UniformBlock.h"

namespace engine {

class ScreenShader;
using ScreenShaderPtr = std::unique_ptr<ScreenShader, void (*)(ScreenShader*)>;

// Sorts the lights into the tiles of the screen they reach.
class LightCullingPass : public RenderPass {    // vtable 0x1c462a0, size 0xd8
public:
    LightCullingPass() noexcept;
    virtual ~LightCullingPass();
    DERIVED_TYPE(LightCullingPass, RenderPass)
    void resize(int, int width, int height);
    void render(RenderContext& context);

    LightListBlock mLights;         // +0x70
    int mWidth = 1280, mHeight = 720;   // +0xb0
    float mUnknownB8 = 0.785398185f;    // a quarter of pi
    int mCountX = 1, mCountY = 1;   // +0xbc: tiles
    int mTileSize = 1;              // +0xc4
    ScreenShaderPtr mShader{nullptr, nullptr};  // +0xc8
};

// The pictures that post processing works on, for one screen.
struct PostProcessTargets {     // size 0x30
    PostProcessTargets(int width, int height);  // 0x1008a90
    ~PostProcessTargets();      // 0x1007410
    std::vector<std::unique_ptr<ScreenColor, void (*)(ScreenColor*)>> mColors;          // the picture twice, then half size
    std::vector<std::unique_ptr<ScreenTarget, void (*)(ScreenTarget*)>> mTargets;        // +0x18: half size and quarter size
};

// Runs the effects of engine/PostProcess.h.
class PostProcessPass : public RenderPass {     // vtable 0x1c46348, size 0x88
public:
    PostProcessPass() noexcept;
    virtual ~PostProcessPass();
    DERIVED_TYPE(PostProcessPass, RenderPass)
    void resize(int index, int width, int height);
    void render(RenderContext& context);
    void finalize() noexcept;

    std::vector<Owned<PostProcessTargets>> mTargets;    // +0x70
};

class ShadowMapPass : public RenderPass {   // vtable 0x1c46398, size 0x8b0
public:
    ShadowMapPass() noexcept;
    virtual ~ShadowMapPass();
    DERIVED_TYPE(ShadowMapPass, RenderPass)
    void render(RenderContext& context);

    uint8_t mUnknown70[0x1c0];
    ViewBlock mView;                // +0x230
    uint8_t mUnknown6a0[0x80];
    std::shared_ptr<class ShadowTarget> mTarget;        // +0x720, a guess
    std::shared_ptr<class ShadowSource> mSource;        // +0x730, a guess
    TextureView mColorView, mDepthView;     // +0x740
    Texture mTexture;               // +0x850
    bool mUnknown8a0 = false;
};

// The world mirrored at the water surface.
class WaterReflectionPass : public RenderPass {     // vtable 0x1c46510, size 0x8d0
public:
    struct Targets {        // size 0x220
        Targets() noexcept;
        ~Targets();
        void initialize(uint32_t width, uint32_t height);       // 0x100cd10
        std::unique_ptr<ScreenColor, void (*)(ScreenColor*)> mColor{nullptr, nullptr};
        std::unique_ptr<ScreenTarget, void (*)(ScreenTarget*)> mTarget{nullptr, nullptr};
        TextureView mView0, mView1;     // +0x20
        Texture mTexture;               // +0x130
        void* mUnknown180=nullptr;
        void* mUnknown188 = nullptr;
        TextureView mView2;             // +0x190
        bool mUnknown218 = false;
    };
    WaterReflectionPass() noexcept;
    virtual ~WaterReflectionPass();
    DERIVED_TYPE(WaterReflectionPass, RenderPass)
    void render(RenderContext& context);

    Targets mTargets;               // +0x70
    ViewBlock mView;                // +0x290
    GlobalBlock mGlobal;            // +0x700
};

// Copies the picture out of the graphics memory.
class CapturePass : public RenderPass {     // vtable 0x1c46078, size 0x170
public:
    CapturePass() noexcept;
    virtual ~CapturePass();
    DERIVED_TYPE(CapturePass, RenderPass)
    void render(RenderContext& context);

    std::shared_ptr<class CaptureTarget> mTarget;       // +0x70, a guess
    std::function<void(CapturePass*)> mCallback;    // +0x80, the signature is a guess
    void* mUnknownB0 = nullptr;
    int mUnknownB8 = 0, mUnknownBC = 2;
    struct Progress {       // name is ours
        Progress() { mUnknown8 = -1; mUnknown0 = -1.0f; mUnknown4 = 0; }    // the last one is set first
        float mUnknown0;
        int mUnknown4, mUnknown8;
    } mProgress;                    // +0xc0
    std::unique_ptr<class CaptureBuffer, void (*)(class CaptureBuffer*)> mBuffer{nullptr, nullptr};
    TextureView mTextureView;           // +0xe0
    bool mUnknown168 = false;
};

}  // namespace engine
