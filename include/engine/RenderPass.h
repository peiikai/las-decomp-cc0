#pragma once
// The passes that make up a frame. A pass is a node in a tree: it either draws the objects queued in it or runs its children.
// Class names of passes with a fixed name follow the pass names in the game's data ("Base3DPass"); the rest are ours.
#include <stdint.h>
#include <algorithm>
#include <vector>
#include "actor/TypeInfo.h"
#include "engine/FixedString.h"
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/RenderTargets.h"
#include "engine/Texture.h"
#include "engine/UniformBlock.h"

namespace nn { namespace util {
struct __attribute__((visibility("default"))) Color4u8 {
    uint8_t r, g, b, a;
    static const Color4u8 ConstantCyan;
};
}}  // namespace nn::util

namespace nn { namespace gfx {
class CommandBuffer;
class ViewportScissorState;
void setRenderTargets(CommandBuffer* commands, int count, const ColorTargetView* const* colors, const DepthStencilView* depth) noexcept;    // 0x113ee90
void setViewportScissorState(CommandBuffer* commands, const ViewportScissorState* state) noexcept;   // 0x113ef90
// Clears the whole target; mode 1: depth only.
void clearDepthStencil(CommandBuffer* commands, const DepthStencilView* view, float depth, int stencil, int mode, const void* range) noexcept;      // 0x113f9e0
void clearColor(CommandBuffer* commands, const ColorTargetView* view, const void* range, float r, float g, float b, float a) noexcept;      // 0x113f7a0
void flushMemory(CommandBuffer* commands, int access) noexcept;       // 0x113fb20

struct SubresourceData {
    void setDefault() noexcept;          // 0x113e250
    short mipLevel;
    int arrayIndex;
};
struct Subresource : SubresourceData {
    Subresource() : SubresourceData() { setDefault(); }
};
struct CopyRegionData { int u, v, w, width, height, depth; SubresourceData subresource; int arrayLength; };
struct CopyRegion : CopyRegionData {    // size 0x24
    CopyRegion() : CopyRegionData() { setDefault(); }
    void setDefault() noexcept;          // 0x113e260
};
void copyTexture(CommandBuffer* commands, Texture* to, const Subresource& toPlace, int u, int v, int w, Texture* from,
                 const CopyRegion& region);         // 0x113f0a0
// The same with a change of size.
void blitTexture(CommandBuffer* commands, Texture* to, const CopyRegion& toRegion, Texture* from, const CopyRegion& fromRegion, int filter) noexcept;   // 0x113f5f0
}}  // namespace nn::gfx

namespace engine {
class UniformBlock;

using Color = nn::util::Color4u8;

struct Camera;

// State of the frame that is being recorded.
class RenderContext {
public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void setBlendState(const BlendState* state);
    virtual void setDepthStencilState(const DepthStencilState* state);
    virtual void setRasterizerState(const RasterizerState* state);

    template <PassStateKind Kind> void setPassState() {
        const PassState& s = Graphics::instance().mResources->mPassStates[Kind];
        setBlendState(&s.mBlend);
        setDepthStencilState(&s.mDepthStencil);
        setRasterizerState(&s.mRasterizer);
    }
    void setColorAndDepthTarget() noexcept;
    void setTargets(ColorTarget* color, DepthTarget* depth) {
        mColorTarget = color;
        mDepthTarget = depth;
        setColorAndDepthTarget();
    }
    void setWaterSurface(DepthTarget* depth, const TextureView* sampler) { mSurfaceDepth = depth; mSurfaceSampler = sampler; }
    void setUnderWater(ColorTarget* color, DepthTarget* depth, const TextureView* colorSampler, const TextureView* depthSampler) {
        mUnderWaterColor = color;
        mUnderWaterDepth = depth;
        mUnderWaterColorSampler = colorSampler;
        mUnderWaterDepthSampler = depthSampler;
    }
    void replaceTargets(ColorTarget* color, DepthTarget* depth) {
        mColorTarget = color;
        mDepthTarget = depth;
    }
    void setSurfaceDepthOnly() { nn::gfx::setRenderTargets(mCommands, 0, nullptr, mSurfaceDepth->view()); }
    void setDepthTargetOnly() { nn::gfx::setRenderTargets(mCommands, 0, nullptr, mDepthTarget->view()); }

    nn::gfx::CommandBuffer* mCommands;      // +0x08
    uint8_t mUnknown10[0x88];
    const DepthStencilState* mDepthStencilState;          // +0x98: the current one
    uint8_t mUnknowna0[8];
    const Camera* mCamera;                  // +0xa8
    uint8_t mUnknownb0[0x10];
    const UniformBlock* mView;              // +0xc0
    uint8_t mUnknownc8[0x58];
    DepthTarget* mSurfaceDepth;             // +0x120: depth of the water surface
    const TextureView* mSurfaceSampler;     // +0x128
    ColorTarget* mUnderWaterColor;          // +0x130
    DepthTarget* mUnderWaterDepth;          // +0x138
    const TextureView* mUnderWaterColorSampler;     // +0x140
    const TextureView* mUnderWaterDepthSampler;     // +0x148
    uint8_t mUnknown150[0x10];
    ColorTarget* mSource;                   // +0x160: the picture so far
    ColorTarget* mOutput;                   // +0x168
    ColorTarget* mBright;                   // +0x170: what bloom starts from
    ColorTarget* mDepth;                    // +0x178, the first members are the same as in a colour target
    DepthTarget* mSceneDepth;               // +0x180
    uint8_t mPassId;                        // +0x188
    int mScreen;                            // +0x18c
    uint8_t mUnknown190[8];
    std::weak_ptr<class WaterSurfaces> mWater;      // +0x198
    ColorTarget* mColorTarget;              // +0x1a8
    DepthTarget* mDepthTarget;              // +0x1b0
    const nn::gfx::ViewportScissorState* mViewport;     // +0x1b8
    int mColorIndex;                        // +0x1c0
    uint8_t mUnknown1c4[0x1c];
    int mWidth;                             // +0x1e0
};
// The water that can be seen. Only this function is known.
class WaterSurfaces {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual int getCount() const;       // vtable +0x50
};

// Something that can be queued in passes.
class Drawable {
public:
    virtual ~Drawable();
    virtual void draw(RenderContext& context);

    uint64_t mPassMask;     // +0x08: one bit per pass
    uint64_t mSortKey;      // +0x10
};

class RenderPass {      // vtable 0x1c45d58, size 0x70
public:
    RenderPass() : RenderPass(0xff, "RenderPass") {}
    // 0xffc460; there is a copy for other files too
    __attribute__((used)) RenderPass(uint8_t id, const char* name)
        : mId(id), mEnabled(true), mName(name), mColor(Color::ConstantCyan) {}
    ROOT_TYPE(RenderPass)
    virtual ~RenderPass();
    virtual uint8_t getId() const { return mId; }
    virtual void resize(int, int width, int height);
    virtual void queue(Drawable* drawable);
    virtual void render(RenderContext& context);

    void draw(RenderContext& context) {
        context.mPassId = mId;
        render(context);
    }
    bool isEnabled() const { return mEnabled; }
    RenderPass* getChild(int i) const { return mChildren[i].get(); }
    void setName(const char* name) noexcept;
    RenderPass* find(uint8_t id) const;
    void clearChildren() noexcept;
    void clearQueue();
    void sortQueue() noexcept;

protected:
    // Creates a child pass in the graphics heap.
    template <class T> static void make(Owned<T>* out, const Color& color) {
        Graphics& graphics = Graphics::instance();
        graphics.mHeap->setGroup(0);
        new (out) Owned<T>(new (graphics.mHeap->alloc(sizeof(T), 8)) T(color));
    }
    template <class T> static void make(Owned<T>* out, int id, const char* name, const Color& color) {
        Graphics& graphics = Graphics::instance();
        graphics.mHeap->setGroup(0);
        new (out) Owned<T>(new (graphics.mHeap->alloc(sizeof(T), 8)) T(id, name, color));
    }
    template <class T> void addNew(const Color& color) {
        Returned<Owned<T>> pass([&](Owned<T>* out) { make<T>(out, color); });
        add(std::move(pass.value));
    }
    template <class T> void addNew(int id, const char* name, const Color& color) {
        Returned<Owned<T>> pass([&](Owned<T>* out) { make<T>(out, id, name, color); });
        add(std::move(pass.value));
    }
    // The same without a function of its own for the creation.
    template <class T> void emplace(int id, const char* name, const Color& color) {
        Graphics& graphics = Graphics::instance();
        graphics.mHeap->setGroup(0);
        add(Owned<RenderPass>(new (graphics.mHeap->alloc(sizeof(T), 8)) T(id, name, color)));
    }
    void add(Owned<RenderPass> pass) {
        if (std::find(mChildren.begin(), mChildren.end(), pass) == mChildren.end()) mChildren.push_back(std::move(pass));
    }
    void drawQueue(RenderContext& context) {
        context.mPassId = mId;
        for (Drawable* d : mQueue) d->draw(context);
    }

    uint8_t mId;                                    // +0x08: 0xff for none
    bool mEnabled;                                  // +0x09
    FixedString<32> mName;                          // +0x10
    Color mColor;                                   // +0x38: marks the pass in the profiler
    std::vector<Owned<RenderPass>> mChildren;       // +0x40
    std::vector<Drawable*> mQueue;                  // +0x58
};

// A pass that only draws its queue, with one fixed state.
#define SIMPLE_PASS(Class) \
    class Class : public RenderPass { \
    public: \
        explicit Class(const Color& color); \
        DERIVED_TYPE(Class, RenderPass) \
        void render(RenderContext& context); \
    };
// The same with an id and name chosen by the user of the class.
#define NAMED_PASS(Class) \
    class Class : public RenderPass { \
    public: \
        Class(int id, const char* name, const Color& color); \
        DERIVED_TYPE(Class, RenderPass) \
        void render(RenderContext& context); \
    };

NAMED_PASS(OpacityPass)             // vtable 0x1c45f88
NAMED_PASS(ZPrePass)                // vtable 0x1c45e98
NAMED_PASS(TranslucentPass)         // vtable 0x1c45e48
SIMPLE_PASS(DecalReceiveZPrePass)   // vtable 0x1c46028
SIMPLE_PASS(OpacityZPrePass)        // vtable 0x1c45fd8
SIMPLE_PASS(DecalPass)              // vtable 0x1c45f38
SIMPLE_PASS(FrontIgnorePass)        // vtable 0x1c45ee8
SIMPLE_PASS(AddPass)                // vtable 0x1c45df8

class Base3DPass : public RenderPass {      // vtable 0x1c45da8
public:
    Base3DPass() noexcept;
    DERIVED_TYPE(Base3DPass, RenderPass)
    void createChildren();
};

// Children of Front3DPass. They have the ids and names of the Base3D passes, but states of their own.
SIMPLE_PASS(Front3DOpacityPass)         // vtable 0x1c46250
NAMED_PASS(Front3DZPrePass)             // vtable 0x1c46200
SIMPLE_PASS(Front3DTranslucentPass)     // vtable 0x1c461b0
SIMPLE_PASS(Front3DAddPass)             // vtable 0x1c46160

// Models drawn over the user interface, into a texture of their own.
class Front3DPass : public RenderPass {     // vtable 0x1c46110
public:
    Front3DPass() noexcept;
    virtual ~Front3DPass();
    DERIVED_TYPE(Front3DPass, RenderPass)
    void resize(int, int width, int height);
    void render(RenderContext& context);
    void createChildren();

    std::unique_ptr<ScreenTarget, void (*)(ScreenTarget*)> mTarget;     // +0x70
};

SIMPLE_PASS(UnderWaterWriteSurfaceDepthPass)    // vtable 0x1c464c0
SIMPLE_PASS(UnderWaterAddPass)                  // vtable 0x1c46470

// Colour and depth of what is under the water surface, names are ours.
struct UnderWaterTargets {      // size 0x2b0
    UnderWaterTargets() noexcept;     // 0x100b0b0
    ~UnderWaterTargets();       // 0x100bd50
    void initialize(uint32_t width, uint32_t height);     // 0x100b130
    std::unique_ptr<ScreenTarget, void (*)(ScreenTarget*)> mSurface{nullptr, nullptr};
    std::unique_ptr<ScreenColor, void (*)(ScreenColor*)> mColor{nullptr, nullptr};      // +0x10
    std::unique_ptr<ScreenTarget, void (*)(ScreenTarget*)> mDepth{nullptr, nullptr};    // +0x20
    TextureView mSurfaceSampler, mColorSampler, mDepthSampler;      // +0x30
    Texture mViewport;                  // +0x1c8
    ColorTarget* mOldColor = nullptr;   // +0x218
    DepthTarget* mOldDepth = nullptr;   // +0x220
    TextureView mSampler3;              // +0x228
};
// What lies under a water surface; drawn before the surface so that it can be bent.
class UnderWaterPass : public RenderPass {      // vtable 0x1c46420
public:
    UnderWaterPass() noexcept;
    virtual ~UnderWaterPass();
    DERIVED_TYPE(UnderWaterPass, RenderPass)
    void createChildren(uint32_t width, uint32_t height);
    void render(RenderContext& context);

    UnderWaterTargets mTargets;     // +0x70
    ViewBlock mView;                // +0x320
};

}  // namespace engine
