#pragma once
// Textures made by the engine itself and the targets that are drawn into. "ResizableTexture" and "CubeMapTexture" are the
// names the game's data gives; every other name is ours, those of the nn::gfx types included.
#include <stddef.h>
#include <stdint.h>
#include <list>
#include <memory>
#include <mutex>
#include "actor/TypeInfo.h"
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/UniformBlock.h"

namespace nn { namespace gfx {

struct TextureInfoData {
    int mUnknown0[3];
    int mFormat;            // +0x0c
    int mUsage;             // +0x10
    int mWidth;             // +0x14
    int mHeight;            // +0x18
    int mDepth;             // +0x1c
    int mArrayLength;       // +0x20
    int mUnknown24[7];
};
struct TextureInfo : TextureInfoData {        // size 0x40
    TextureInfo() : TextureInfoData() {}
    void setDefault() noexcept;         // 0x113e1b0
};
enum TextureUsage { cUsage_ColorTarget = 0x80, cUsage_DepthTarget = 0x100 };
enum ViewDimension : uint8_t { cDimension_2D = 1, cDimension_Cube = 3, cDimension_2DArray = 5 };

class Texture {             // size 0xd8
public:
    Texture() noexcept;         // 0x11476f0
    ~Texture() noexcept;        // 0x1147730
    void initialize(void* device, const TextureInfo& info, void* pool, ptrdiff_t offset, size_t size) noexcept;    // 0x1147740
    void initialize(void* device, const void* builder, void* pool, ptrdiff_t offset, size_t size) noexcept;    // 0x1147810
    void finalize(void* device) noexcept;       // 0x1147900
    uint64_t mData[27];
};

struct TextureViewInfoData {
    uint8_t mDimension;
    int mFormat;
    int mUnknown8[6];
    int mFirst;             // +0x20
    int mLength;            // +0x24
    int64_t mUnknown28;
    const Texture* mTexture;    // +0x30
    int64_t mUnknown38;
};
struct TextureViewInfo : TextureViewInfoData {    // size 0x40
    TextureViewInfo() : TextureViewInfoData() {}
    void setDefault() noexcept;         // 0x113e1e0
};
class TextureView {         // size 0x48
public:
    TextureView() noexcept;     // 0x1147940
    ~TextureView() noexcept;    // 0x1147960
    void initialize(void* device, const TextureViewInfo& info) noexcept;    // 0x1147970
    void finalize(void* device) noexcept;       // 0x1147ab0
    uint64_t mData[8];
    int* mSlot;             // +0x40: its place in the pool of descriptors
};

struct ColorTargetViewInfoData {
    uint8_t mDimension;
    int mFormat;
    int mFirst;             // +0x08
    int mLength;
    int64_t mUnknown10;
    const Texture* mTexture;    // +0x18
    int64_t mUnknown20[2];
};
struct ColorTargetViewInfo : ColorTargetViewInfoData {    // size 0x30
    ColorTargetViewInfo() : ColorTargetViewInfoData() {}
    void setDefault() noexcept;         // 0x113e210
};
class ColorTargetView {     // size 0x48
public:
    ColorTargetView() noexcept;     // 0x1147ac0
    ~ColorTargetView() noexcept;    // 0x1147ae0
    void initialize(void* device, const ColorTargetViewInfo& info) noexcept;    // 0x1147af0
    void finalize(void* device) noexcept;       // 0x1147bd0
    uint64_t mData[9];
};

struct DepthStencilViewInfoData {
    uint8_t mDimension;
    int mUnknown4;
    int mFirst;             // +0x08
    int mLength;
    int64_t mUnknown10;
    const Texture* mTexture;    // +0x18
    int64_t mUnknown20[2];
};
struct DepthStencilViewInfo : DepthStencilViewInfoData {   // size 0x30
    DepthStencilViewInfo() : DepthStencilViewInfoData() {}
    void setDefault() noexcept;         // 0x113e230
};
class DepthStencilView {    // size 0x48
public:
    DepthStencilView() noexcept;    // 0x1147be0
    ~DepthStencilView() noexcept;   // 0x1147c00
    void initialize(void* device, const DepthStencilViewInfo& info) noexcept;   // 0x1147c10
    void finalize(void* device) noexcept;       // 0x1147cd0
    uint64_t mData[9];
};

size_t calculateTextureSize(void* device, const TextureInfo& info) noexcept;        // 0x1147640
size_t calculateTextureAlignment(void* device, const TextureInfo& info) noexcept;   // 0x1147590

}}  // namespace nn::gfx

namespace nvn {
struct Device;
// The driver's own description of a texture.
class TextureBuilder {      // size 0xa0
public:
    TextureBuilder() noexcept;      // 0x1147ce0
    void setDefaults() noexcept;    // 0x1147d10
    void setWidth(int width) noexcept;      // 0x1148290
    void setHeight(int height) noexcept;    // 0x1148360
    void setFormat(int format) noexcept;    // 0x11480f0
    void setUsage(int usage) noexcept;      // 0x11481d0
    void setTarget(int target) noexcept;    // 0x11483a0
    int mUnknown0[34];
    int mArrayLength;       // +0x88
    int mUnknown8c[2];
    int mWidth;             // +0x94
    int mHeight;            // +0x98
    int mUnknown9c;
};
extern void (*setTextureDevice)(TextureBuilder* builder, Device* device);   // 0x1cd7890
extern void (*setTextureFlags)(TextureBuilder* builder, int flags);         // 0x1cd78a0
}  // namespace nvn

namespace engine {

size_t calculateTextureSize(void* device, const nvn::TextureBuilder& builder) noexcept;        // 0x11476a0
size_t calculateTextureAlignment(void* device, const nvn::TextureBuilder& builder) noexcept;   // 0x11475f0

// How a texture is to be made; either in the terms of nn::gfx or in those of the driver.
class TextureDescription {
public:
    ROOT_TYPE(TextureDescription)
    virtual void setDefault() = 0;
    virtual void setWidth(int width) = 0;
    virtual void setHeight(int height) = 0;
    virtual void setFormat(int format) = 0;
    virtual void setUsage(int usage) = 0;
    virtual int getArrayLength() const = 0;
    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;
    virtual int getFormat() const = 0;
    virtual size_t calculateSize() const = 0;
    virtual size_t calculateAlignment() const = 0;
    virtual ~TextureDescription() {}
};

class GfxTextureDescription : public TextureDescription {   // vtable 0x1c47a58, size 0x48
public:
    GfxTextureDescription() {}
    explicit GfxTextureDescription(const nn::gfx::TextureInfo& info) { static_cast<nn::gfx::TextureInfoData&>(mInfo) = info; }
    DERIVED_TYPE(GfxTextureDescription, TextureDescription)
    void setDefault();
    void setWidth(int width);
    void setHeight(int height);
    void setFormat(int format);
    void setUsage(int usage);
    int getArrayLength() const;
    int getWidth() const;
    int getHeight() const;
    int getFormat() const;
    size_t calculateSize() const;
    size_t calculateAlignment() const;
    ~GfxTextureDescription() {}
    nn::gfx::TextureInfo mInfo;
};

class NvnTextureDescription : public TextureDescription {   // vtable 0x1c47ae0, size 0xb0
public:
    NvnTextureDescription();
    NvnTextureDescription(const NvnTextureDescription& other);
    DERIVED_TYPE(NvnTextureDescription, TextureDescription)
    void setDefault();
    void setWidth(int width);
    void setHeight(int height);
    void setFormat(int format);
    void setUsage(int usage);
    int getArrayLength() const;
    int getWidth() const;
    int getHeight() const;
    int getFormat() const;
    size_t calculateSize() const;
    size_t calculateAlignment() const;
    ~NvnTextureDescription() {}
    void setDevice();
    nvn::TextureBuilder mBuilder;
    int mFormat = 0;        // +0xa8
};

inline NvnTextureDescription::NvnTextureDescription() {
    mBuilder.setDefaults();
    setDevice();
}
inline void NvnTextureDescription::setDevice() {
    nvn::Device* device = *static_cast<nvn::Device**>(Graphics::instance().mResources->mDevice);
    nvn::setTextureDevice(&mBuilder, device);
}
inline NvnTextureDescription::NvnTextureDescription(const NvnTextureDescription& other)
    : mBuilder(other.mBuilder), mFormat(other.mFormat) { setDevice(); }

// Gives texture views their places in the table of descriptors.
struct TextureSlots {
    void release(nn::gfx::TextureView* view) noexcept;      // 0x10dd2b0
};
extern TextureSlots sTextureSlots;
int64_t acquireSlot(nn::gfx::TextureView* view);            // 0x107a730

struct TextureFile;         // a texture that was loaded

// A texture with the views that shaders read it through: one for the whole and one for each element of an array.
class GpuTexture : public GpuObject {   // vtable 0x1c479f8, size 0xe0
public:
    static constexpr int cMaxViews = 8;

    GpuTexture();                       // 0x103e210
    virtual ~GpuTexture() { finalize(); }
    const char* getName() const;
    void destroy();
    ROOT_TYPE(GpuTexture)
    virtual void getArrayDimension(nn::gfx::TextureViewInfo* info) const noexcept;

    void finalize() noexcept;           // 0x103e5d0
    void initialize(const nn::gfx::TextureInfo& info) noexcept;
    void initialize(TextureDescription* description, size_t size, size_t alignment) noexcept;     // 0x103ebf0
    void createObjects(void* device, TextureDescription* description);      // 0x103f010

    nn::gfx::Texture* mTexture = nullptr;               // +0x10
    nn::gfx::TextureView* mViews[cMaxViews] = {};       // +0x18
    int64_t mSlots[cMaxViews] = {-1, -1, -1, -1, -1, -1, -1, -1};   // +0x58: places in the pool of descriptors
    void* mPool = nullptr;                              // +0x98
    ptrdiff_t mPoolOffset = -1;                         // +0xa0
    size_t mPoolSize = 0;                               // +0xa8
    bool mInitialized = false;                          // +0xb0
    uint32_t mViewCount = 0;                            // +0xb4
    int mWidth = 0;                                     // +0xb8
    int mHeight = 0;                                    // +0xbc
    int mArrayLength = 0;                               // +0xc0
    int mFormat = 0;                                    // +0xc4
    std::shared_ptr<void> mFileOwner;                   // +0xc8
    TextureFile* mFile = nullptr;                       // +0xd8
};

class ResizableTexture : public GpuTexture {    // vtable 0x1c46ba8, size 0x1f0
public:
    ResizableTexture() {}
    ~ResizableTexture() {}
    const char* getName() const;
    DERIVED_TYPE(ResizableTexture, GpuTexture)
    void getArrayDimension(nn::gfx::TextureViewInfo* info) const noexcept;
    using GpuTexture::initialize;
    void initialize(const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) noexcept;
    void initialize(const NvnTextureDescription& other, size_t maxWidth, size_t maxHeight) noexcept;
    void resize(size_t width, size_t height);       // 0x1027460
    void finalizeObjects(void* device) noexcept;

    size_t mMaxWidth = 0;                   // +0xe0
    size_t mMaxHeight = 0;                  // +0xe8
    GfxTextureDescription mGfx;             // +0xf0
    NvnTextureDescription mNvn;             // +0x138
    TextureDescription* mDescription = nullptr;     // +0x1e8: the one of the two that is used
};

class CubeMapTexture : public GpuTexture {      // vtable 0x1c46c08, size 0xe0
public:
    CubeMapTexture() {}
    ~CubeMapTexture() {}
    const char* getName() const;
    void getArrayDimension(nn::gfx::TextureViewInfo* info) const noexcept;
};

struct GraphicsResources;
void createTexture(GpuPtr<GpuTexture>* out, GraphicsResources* resources, const nn::gfx::TextureInfo& info);    // 0x1021630
void createResizableTexture(GpuPtr<ResizableTexture>* out, GraphicsResources* resources, const nn::gfx::TextureInfo& info,
                            size_t maxWidth, size_t maxHeight);     // 0x1021970
void createResizableTexture(GpuPtr<ResizableTexture>* out, GraphicsResources* resources, const NvnTextureDescription& description,
                            size_t maxWidth, size_t maxHeight);     // 0x10220a0

// What is drawn into: a texture with one view for the whole and one for each element of an array.
class ColorTarget {         // vtable 0x1c46d18, size 0x258
public:
    ColorTarget() : mCount(1) {}
    ROOT_TYPE(ColorTarget)
    virtual ~ColorTarget();
    void initialize(const nn::gfx::TextureInfo& info) noexcept;     // 0x1024900
    void createViews();         // 0x1024b10
    void finalizeViews() noexcept {
        void* device = getDevice();
        for (int i = 0; i < mCount; i++) mViews[i].finalize(device);
    }
    static void* getDevice();
    const nn::gfx::ColorTargetView* view(int i = 0) const { return &mViews[i]; }

    GpuPtr<GpuTexture> mTexture;            // +0x08
    nn::gfx::ColorTargetView mViews[8];     // +0x10
    int mCount;                             // +0x250
};
class DepthTarget {         // vtable 0x1c46d48, size 0x258
public:
    DepthTarget() : mCount(1) {}
    ROOT_TYPE(DepthTarget)
    virtual ~DepthTarget();
    void initialize(const nn::gfx::TextureInfo& info) noexcept;     // 0x1024f10
    void createViews();         // 0x1025130
    void finalizeViews() noexcept;      // 0x1024df0
    const nn::gfx::DepthStencilView* view(int i = 0) const { return &mViews[i]; }

    GpuPtr<GpuTexture> mTexture;            // +0x08
    nn::gfx::DepthStencilView mViews[8];    // +0x10
    int mCount;                             // +0x250
};

// The same with a texture that can change its size up to a limit.
class ScreenColor : public ColorTarget {    // vtable 0x1c46e50, size 0x268
public:
    ScreenColor() : mMaxWidth(0), mMaxHeight(0) {}
    DERIVED_TYPE(ScreenColor, ColorTarget)
    ~ScreenColor();
    void initialize(const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) noexcept;      // 0x1026cb0
    void initialize(const NvnTextureDescription& description, size_t maxWidth, size_t maxHeight) noexcept;
    void resize(size_t width, size_t height) noexcept;      // 0x1026ee0
    size_t mMaxWidth = 0;   // +0x258
    size_t mMaxHeight = 0;  // +0x260
};
class ScreenTarget : public DepthTarget {   // vtable 0x1c46e80, size 0x268
public:
    ScreenTarget() {}
    DERIVED_TYPE(ScreenTarget, DepthTarget)
    ~ScreenTarget();
    void initialize(const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) noexcept;      // 0x10270e0
    void resize(size_t width, size_t height) noexcept;      // 0x1027310
    size_t mMaxWidth;       // +0x258
    size_t mMaxHeight;      // +0x260
};

}  // namespace engine
