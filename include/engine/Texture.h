#pragma once
// Pictures on the GPU. Everything but nn::gfx is named by us, and the names of the two nn::gfx classes are guesses too.
#include <stdint.h>
#include <memory>
#include <vector>

namespace nn { namespace gfx {
class ViewportScissorStateInfo;
class SamplerInfo;
class TextureImpl {     // size 0x48; it is really the state of viewport and scissor
public:
    void initialize(void* device, const ViewportScissorStateInfo& info) noexcept;      // 0x1146cc0
    TextureImpl() noexcept;     // 0x1146c90
    ~TextureImpl() noexcept;    // 0x1146cb0
    void finalize(void* device) noexcept;   // 0x1146e50
    uint64_t mData[9];
};
class TextureViewImpl {     // size 0x78; it is really a sampler
public:
    void initialize(void* device, const SamplerInfo& info) noexcept;       // 0x1144fe0
    TextureViewImpl() noexcept;     // 0x1144fa0
    ~TextureViewImpl() noexcept;    // 0x1144fd0
    void finalize(void* device) noexcept;   // 0x1145090
    uint64_t mData[15];
};
}}  // namespace nn::gfx

namespace engine {

struct Texture {        // size 0x50
    Texture();
    ~Texture() noexcept;        // 0xfe25f0
    void finalize() noexcept;
    nn::gfx::TextureImpl mImpl;
    bool mInitialized;
};

struct TextureView {    // size 0x88
    TextureView();
    ~TextureView() { finalize(); }
    void finalize() noexcept;   // 0xfe1000
    nn::gfx::TextureViewImpl mImpl;
    int64_t mSlot;          // +0x78
    bool mInitialized;
};

class RenderTargetView;
using RenderTargetViewPtr = std::unique_ptr<RenderTargetView, void (*)(RenderTargetView*)>;

// A picture that is drawn into and read back later.
class RenderTexture {   // vtable 0x1c4a400, size 0x70
public:
    void initialize(int frames, int width, int height, int format, int maxWidth, int maxHeight) noexcept;      // 0x1079350
    virtual ~RenderTexture();
    void resize(int index, int width, int height);      // 0x1079760
    std::vector<RenderTargetViewPtr> mViews;    // +0x08
    Texture mTexture;       // +0x20
};

class ScreenColor;      // colour of the size of the screen
class ScreenTarget;     // vtable 0x1c46e80, size 0x268
}  // namespace engine
