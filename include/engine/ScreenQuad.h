#pragma once
// Drawing with one of the screen shaders: a quad over the whole target. All names are ours.
#include "engine/PostProcess.h"
#include "engine/QuadVertices.h"
#include "engine/RenderPass.h"
#include "engine/RenderTargets.h"
#include "engine/ScreenShaders.h"
#include "engine/ViewParam.h"

// The game has these inside every draw, though they are large.
#define INLINE __attribute__((always_inline)) inline

namespace nn { namespace gfx {
class ShaderCode;
struct VertexBufferState;
void setShader(const ShaderCode* code, CommandBuffer* commands) noexcept;    // 0x113c000
void invalidate(CommandBuffer* commands, int what) noexcept;         // 0x113fb50
void setTexture(CommandBuffer* commands, int slot, int stage, const int64_t* texture, const int64_t* sampler) noexcept;  // 0x113fdc0
void setVertexState(CommandBuffer* commands, const VertexBufferState* state) noexcept;       // 0x113edd0
void setVertexBuffer(CommandBuffer* commands, int index, const uint64_t* address, ptrdiff_t stride, size_t size) noexcept;     // 0x113ef40
void drawIndexed(CommandBuffer* commands, int topology, int format, const uint64_t* address, int count, int first) noexcept; // 0x113ea20
void getAddress(const Buffer* buffer, uint64_t* out) noexcept;       // 0x113e5b0
}}  // namespace nn::gfx

namespace engine {

// A shader as it lies in the archive.
struct ShaderProgram {
    enum Stage { cStage_Vertex = 0, cStage_Geometry = 3, cStage_Pixel = 4, cStage_Compute = 5 };
    // Where an input is in one of the stages, or -1.
    int slot(int input, int kind) const { return mSlots[6 * input + kind]; }
    const int* mSlots;
};
struct ShaderVariations {
    uint8_t mUnknown0[0x88];
    const uint8_t (*mCodes)[0x40];      // +0x88
    uint8_t mUnknown90[0x50];
    int mDefault;               // +0xe0
};
struct ShaderBinding {
    void* mUnknown0;
    ShaderVariations** mVariations;     // +0x08
    uint8_t mUnknown10[0x18];
    union {
        const nn::gfx::ShaderCode* mCode;       // +0x28: when chosen by hand
        const ShaderProgram* mProgram;
    };
    const nn::gfx::ShaderCode* code() const {
        if (mCode) return mCode;
        const ShaderVariations* v = *mVariations;
        return v->mDefault == -1 ? nullptr : reinterpret_cast<const nn::gfx::ShaderCode*>(&v->mCodes[v->mDefault]);
    }
};
class ScreenShader {
public:
    struct Entry { void* mUnknown0; ShaderBinding* mBinding; void* mUnknown10[2]; };    // size 0x20
    const ShaderBinding* binding() const { return mEntries[mCurrent].mBinding; }
    // 0x1028160: gives one block of constants to the shader
    void setBlock(nn::gfx::CommandBuffer* commands, int frame, const UniformBlock& block) const;
    void set(nn::gfx::CommandBuffer* commands) const { nn::gfx::setShader(binding()->code(), commands); }
    inline void setPointTexture(nn::gfx::CommandBuffer* commands, int slot, const GpuTexture* texture) const;
    // 0x10284c0: another way of doing it
    void setParam(nn::gfx::CommandBuffer* commands, int frame, UniformBlock& block) const;

    void* mUnknown0;
    void* mUnknown8;
    Entry mEntries[1];          // +0x10
    uint8_t mUnknown30[0x18];
    int mCurrent;               // +0x48
};

// A picture drawn by one pass and read by the next.
class RenderTargetView : public ColorTarget {};

using Sampler = TextureView;

struct QuadSamplers { TextureView mPoint, mLinear; };

// What every quad needs.
class ScreenQuad : public ManagedSingleton<ScreenQuad> {        // size 0x3c0, instance at 0x1cc8f08
public:
    ScreenQuad() noexcept;      // 0x10782f0
    ~ScreenQuad();              // 0x1078b20
    void initialize();          // 0x1078450
    static ScreenQuad& instance();
    static void setBlock(RenderContext& context, const ScreenShader* shader, UniformBlock& block) {
        block.update(context.mScreen);
        shader->setBlock(context.mCommands, context.mScreen, block);
    }
    INLINE void draw(RenderContext& context, const ScreenShader* shader) {
        setBlock(context, shader, mParam);
        nn::gfx::setVertexState(context.mCommands, reinterpret_cast<nn::gfx::VertexBufferState*>(&mVertexState));
        nn::gfx::CommandBuffer* commands = context.mCommands;
        int frame = context.mScreen;
        uint64_t vertices[2] = {};
        nn::gfx::getAddress(&mBuffers.mVertices.mObject->mBuffers[frame], vertices);
        nn::gfx::setVertexBuffer(commands, 0, vertices, 0x10, 0x40);
        uint64_t indices[2] = {};
        nn::gfx::getAddress(&mBuffers.mIndices.mObject->mBuffers[frame], indices);
        nn::gfx::drawIndexed(commands, 3, 2, indices, 6, 0);
    }

    DepthStencilState mNoDepth;         // always drawn
    DepthStencilState mStencilNotEqual; // +0x60: only where the stencil is not 2
    RasterizerState mRasterizer;        // +0xc0
    BlendState mOpaque;         // +0x138
    BlendState mTranslucent;    // +0x1b8
    QuadSamplers mSamplers;     // +0x238
    QuadVertexState mVertexState;       // +0x348
    QuadBuffers mBuffers;       // +0x370
    PFXQuadParamBlock mParam;   // +0x380
};
template <> ScreenQuad::Pointer ManagedSingleton<ScreenQuad>::sInstance;
INLINE ScreenQuad& ScreenQuad::instance() {
    if (!sInstance) ManagedSingleton<ScreenQuad>::instance().initialize();
    return *sInstance;
}

INLINE void drawScreenQuad(RenderContext& context, const ScreenShaderPtr& shader) { ScreenQuad::instance().draw(context, shader.get()); }

INLINE void beginScreenShader(RenderContext& context, nn::gfx::CommandBuffer* commands, const ScreenShaderPtr& shader) {
    nn::gfx::flushMemory(commands, 0x180);
    nn::gfx::invalidate(commands, 0x20);
    nn::gfx::setShader(shader->binding()->code(), commands);
}
// The same in another order.
INLINE void beginScreenShader2(RenderContext& context, nn::gfx::CommandBuffer* commands, const ScreenShaderPtr& shader) {
    nn::gfx::setShader(shader->binding()->code(), commands);
    nn::gfx::flushMemory(commands, 0x180);
    nn::gfx::invalidate(commands, 0x20);
}
INLINE void setScreenTarget(RenderContext& context, const RenderTexture& target, const nn::gfx::DepthStencilView* depth = nullptr) {
    const nn::gfx::ColorTargetView* views[] = {target.mViews.at(context.mScreen)->view()};
    nn::gfx::setRenderTargets(context.mCommands, 1, views, depth);
    nn::gfx::setViewportScissorState(context.mCommands, reinterpret_cast<const nn::gfx::ViewportScissorState*>(&target.mTexture));
}
INLINE void setScreenOutput(RenderContext& context) {
    const nn::gfx::ColorTargetView* views[] = {context.mOutput->view()};
    nn::gfx::setRenderTargets(context.mCommands, 1, views, nullptr);
    nn::gfx::setViewportScissorState(context.mCommands, context.mViewport);
}
INLINE void updateBlock(UniformBlock& block, int frame) noexcept { block.update(frame); }
INLINE void setScreenBlock(nn::gfx::CommandBuffer* commands, int frame, const ScreenShaderPtr& shader, UniformBlock& block) {
    block.update(frame);
    shader->setBlock(commands, frame, block);
}
INLINE void drawBlock(nn::gfx::CommandBuffer* commands, int frame, const ScreenShader* shader, UniformBlock& block) {
    block.update(frame);
    shader->setBlock(commands, frame, block);
}
INLINE void wait(RenderContext& context) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    nn::gfx::flushMemory(commands, 0x180);
    nn::gfx::invalidate(commands, 0x20);
}
INLINE void setScreenTexture(nn::gfx::CommandBuffer* commands, const ScreenShader* shader, int slot, const GpuTexture* texture, const Sampler& sampler) {
    const ShaderProgram* program = shader->binding()->mProgram;
    int i = slot;
    const int64_t *t = &texture->mSlots[0], *s = &sampler.mSlot;
    if (program->slot(i, 0) != -1) nn::gfx::setTexture(commands, program->slot(i, 0), ShaderProgram::cStage_Vertex, t, s);
    if (program->slot(i, 1) != -1) nn::gfx::setTexture(commands, program->slot(i, 1), ShaderProgram::cStage_Geometry, t, s);
    if (program->slot(i, 2) != -1) nn::gfx::setTexture(commands, program->slot(i, 2), ShaderProgram::cStage_Pixel, t, s);
    if (program->slot(i, 3) != -1) nn::gfx::setTexture(commands, program->slot(i, 3), ShaderProgram::cStage_Compute, t, s);
}

INLINE void setPointTexture(nn::gfx::CommandBuffer* commands, const ScreenShader* shader, int slot, const GpuTexture* texture) {
    setScreenTexture(commands, shader, slot, texture, ScreenQuad::instance().mSamplers.mPoint);
}
INLINE void ScreenShader::setPointTexture(nn::gfx::CommandBuffer* commands, int slot, const GpuTexture* texture) const {
    engine::setPointTexture(commands, this, slot, texture);
}
INLINE void setLinearTexture(nn::gfx::CommandBuffer* commands, const ScreenShader* shader, int slot, const GpuTexture* texture) {
    setScreenTexture(commands, shader, slot, texture, ScreenQuad::instance().mSamplers.mLinear);
}

INLINE GpuTexture* getTexture(const RenderTexture& source, int frame) noexcept { return source.mViews.at(frame)->mTexture.mObject; }
struct Rectangle { int x, y, width, height; };
void blit(nn::gfx::CommandBuffer* commands, nn::gfx::Texture* to, Rectangle toPart, nn::gfx::Texture* from, Rectangle fromPart, int filter = 1);     // Blit.cpp

// Runs a part of a draw that must not throw. How the game says this is not known.
template <class F> INLINE void guard(F f) noexcept { f(); }

// The shaders of depth of field need to know the camera.
INLINE void setCamera(PFXDoFParamBlock& param, const Camera* camera) { param.mCamera = reinterpret_cast<const ViewRange*>(camera); }
INLINE void setCamera(PFXTiltShiftParamBlock& param, const Camera* camera) {
    param.mNear = camera->mNear;
    param.mFar = camera->mFar;
}

}  // namespace engine

#undef INLINE
