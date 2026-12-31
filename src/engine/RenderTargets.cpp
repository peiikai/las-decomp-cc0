// build: lto GraphicsResources.cpp GpuTexture.cpp TextureDescription.cpp TextureSlots.cpp GpuObject.cpp
// Targets that are drawn into, and the functions that make them.
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// Targets come from another part of the heap than the textures behind them.
template <class T> T* newTarget() {
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(1);
    return new (graphics.mHeap->alloc(sizeof(T), 8)) T();
}

inline void createResizable(GpuPtr<ResizableTexture>* out, const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) {
    createResizableTexture(out, Graphics::instance().mResources, info, maxWidth, maxHeight);
}
inline void createResizable(GpuPtr<ResizableTexture>* out, const NvnTextureDescription& description, size_t maxWidth, size_t maxHeight) {
    createResizableTexture(out, Graphics::instance().mResources, description, maxWidth, maxHeight);
}

template <class T> T* cast(GpuPtr<GpuTexture> texture) {
    const TypeInfo* type = T::type();
    return texture.mObject && texture->isKindOf(type) ? static_cast<T*>(texture.mObject) : nullptr;
}

inline void* ColorTarget::getDevice() { return Graphics::instance().mResources->mDevice; }

// 0x1022a80 _ZN6engine17createColorTargetERKN2nn3gfx11TextureInfoE
USED ColorTarget* createColorTarget(const nn::gfx::TextureInfo& info) {
    ColorTarget* target = newTarget<ColorTarget>();
    if (target) target->initialize(info);
    return target;
}

// 0x1022a20 _ZN6engine17createColorTargetEiii
USED ColorTarget* createColorTarget(int width, int height, int format) {
    nn::gfx::TextureInfo info;
    info.setDefault();
    info.mUsage = 0x20;
    info.mFormat = format;
    info.mWidth = width;
    info.mHeight = height;
    return createColorTarget(info);
}

inline NvnTextureDescription describeScreenColor(int width, int height) {
    NvnTextureDescription description;
    description.setDefault();
    description.setWidth(width);
    description.setHeight(height);
    description.mFormat = 0xb06;
    description.mBuilder.setFormat(0xb06);
    description.mBuilder.setTarget(1);
    nvn::setTextureFlags(&description.mBuilder, 6);
    return description;
}

// 0x1022be0 _ZN6engine17createScreenColorEiimm
USED ScreenColor* createScreenColor(int width, int height, size_t maxWidth, size_t maxHeight) {
    NvnTextureDescription description = describeScreenColor(width, height);
    ScreenColor* target = newTarget<ScreenColor>();
    if (target) target->initialize(description, maxWidth, maxHeight);
    return target;
}

// 0x10230d0 _ZN6engine17createDepthTargetERKN2nn3gfx11TextureInfoE
USED DepthTarget* createDepthTarget(const nn::gfx::TextureInfo& info) {
    DepthTarget* target = newTarget<DepthTarget>();
    if (target) target->initialize(info);
    return target;
}

// 0x1023070 _ZN6engine17createDepthTargetEiii
USED DepthTarget* createDepthTarget(int width, int height, int format) {
    nn::gfx::TextureInfo info;
    info.setDefault();
    info.mUsage = 0x20;
    info.mFormat = format;
    info.mWidth = width;
    info.mHeight = height;
    return createDepthTarget(info);
}

// Written out where it is needed in the game (0x1004140 and others).
USED ScreenTarget* createScreenTarget() { return newTarget<ScreenTarget>(); }

// 0x1024720 _ZN6engine11ColorTargetD2Ev
// 0x10248d0 _ZN6engine11ColorTargetD0Ev
ColorTarget::~ColorTarget() { finalizeViews(); }

// 0x1024900 _ZN6engine11ColorTarget10initializeERKN2nn3gfx11TextureInfoE
USED void ColorTarget::initialize(const nn::gfx::TextureInfo& info) noexcept {
    nn::gfx::TextureInfo copy = info;
    copy.mUsage = info.mUsage | nn::gfx::cUsage_ColorTarget;
    {
        Returned<GpuPtr<GpuTexture>> texture([&](GpuPtr<GpuTexture>* out) {
            createTexture(out, Graphics::instance().mResources, copy);
        });
        mTexture = texture.value;
    }
    mCount = mTexture->mViewCount;
    createViews();
}

// 0x1024b10 _ZN6engine11ColorTarget11createViewsEv
USED void ColorTarget::createViews() {
    void* device = getDevice();
    {
        nn::gfx::ColorTargetViewInfo info;
        info.setDefault();
        if (mCount > 1) {
            info.mDimension = nn::gfx::cDimension_2DArray;
            info.mLength = mTexture->mArrayLength;
        } else {
            info.mDimension = nn::gfx::cDimension_2D;
            info.mLength = 1;
        }
        info.mFirst = 0;
        info.mFormat = mTexture->mFormat;
        info.mTexture = mTexture->mTexture;
        mViews[0].initialize(device, info);
    }
    if (mCount > 1) {
        for (int i = 1; i < mCount; i++) {
            nn::gfx::ColorTargetViewInfo info;
            info.setDefault();
            info.mDimension = nn::gfx::cDimension_2D;
            info.mFirst = i - 1;
            info.mLength = 1;
            info.mFormat = mTexture->mFormat;
            info.mTexture = mTexture->mTexture;
            mViews[i].initialize(device, info);
        }
    }
}

// 0x1024d10 _ZN6engine11DepthTargetD2Ev
// 0x1024dc0 _ZN6engine11DepthTargetD0Ev
DepthTarget::~DepthTarget() { finalizeViews(); }

// 0x1024df0 _ZN6engine11DepthTarget13finalizeViewsEv
USED void DepthTarget::finalizeViews() noexcept {
    void* device = ColorTarget::getDevice();
    for (int i = 0; i < mCount; i++) mViews[i].finalize(device);
}

// 0x1024f10 _ZN6engine11DepthTarget10initializeERKN2nn3gfx11TextureInfoE
USED void DepthTarget::initialize(const nn::gfx::TextureInfo& info) noexcept {
    nn::gfx::TextureInfo copy = info;
    copy.mUsage = info.mUsage | nn::gfx::cUsage_DepthTarget;
    {
        Returned<GpuPtr<GpuTexture>> texture([&](GpuPtr<GpuTexture>* out) {
            createTexture(out, Graphics::instance().mResources, copy);
        });
        mTexture = texture.value;
    }
    mCount = info.mArrayLength > 1 ? info.mArrayLength + 1 : 1;
    createViews();
}

// 0x1025130 _ZN6engine11DepthTarget11createViewsEv
USED void DepthTarget::createViews() {
    void* device = ColorTarget::getDevice();
    {
        nn::gfx::DepthStencilViewInfo info;
        info.setDefault();
        if (mCount > 1) {
            info.mDimension = nn::gfx::cDimension_2DArray;
            info.mLength = mTexture->mArrayLength;
        } else {
            info.mDimension = nn::gfx::cDimension_2D;
            info.mLength = 1;
        }
        info.mFirst = 0;
        info.mTexture = mTexture->mTexture;
        mViews[0].initialize(device, info);
    }
    if (mCount > 1) {
        for (int i = 1; i < mCount; i++) {
            nn::gfx::DepthStencilViewInfo info;
            info.setDefault();
            info.mDimension = nn::gfx::cDimension_2D;
            info.mFirst = i - 1;
            info.mLength = 1;
            info.mTexture = mTexture->mTexture;
            mViews[i].initialize(device, info);
        }
    }
}

// 0x1026c70 _ZN6engine11ScreenColorD2Ev
// 0x1026c80 _ZN6engine11ScreenColorD0Ev
ScreenColor::~ScreenColor() {}

// 0x1026cb0 _ZN6engine11ScreenColor10initializeERKN2nn3gfx11TextureInfoEmm
USED void ScreenColor::initialize(const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) noexcept {
    mMaxWidth = maxWidth;
    mMaxHeight = maxHeight;
    nn::gfx::TextureInfo copy = info;
    copy.mUsage = info.mUsage | nn::gfx::cUsage_ColorTarget;
    Returned<GpuPtr<ResizableTexture>> texture([&](GpuPtr<ResizableTexture>* out) {
        createResizable(out, copy, mMaxWidth, mMaxHeight);
    });
    mTexture = GpuPtr<GpuTexture>(texture.value);
    mCount = texture.value->mViewCount;
    createViews();
}

inline void ScreenColor::initialize(const NvnTextureDescription& description, size_t maxWidth, size_t maxHeight) noexcept {
    mMaxWidth = maxWidth;
    mMaxHeight = maxHeight;
    Returned<GpuPtr<ResizableTexture>> texture([&](GpuPtr<ResizableTexture>* out) {
        createResizable(out, description, mMaxWidth, mMaxHeight);
    });
    mTexture = GpuPtr<GpuTexture>(texture.value);
    mCount = texture.value->mViewCount;
    createViews();
}

// 0x1026ee0 _ZN6engine11ScreenColor6resizeEmm
USED void ScreenColor::resize(size_t width, size_t height) noexcept {
    if (ResizableTexture* texture = cast<ResizableTexture>(mTexture)) {
        if (mMaxWidth < width) width = mMaxWidth;
        if (mMaxHeight < height) height = mMaxHeight;
        texture->resize(width, height);
    }
}

// 0x10270a0 _ZN6engine12ScreenTargetD2Ev
// 0x10270b0 _ZN6engine12ScreenTargetD0Ev
ScreenTarget::~ScreenTarget() {}

// 0x10270e0 _ZN6engine12ScreenTarget10initializeERKN2nn3gfx11TextureInfoEmm
USED void ScreenTarget::initialize(const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) noexcept {
    mMaxWidth = maxWidth;
    mMaxHeight = maxHeight;
    nn::gfx::TextureInfo copy = info;
    copy.mUsage = info.mUsage | nn::gfx::cUsage_DepthTarget;
    Returned<GpuPtr<ResizableTexture>> texture([&](GpuPtr<ResizableTexture>* out) {
        createResizable(out, copy, mMaxWidth, mMaxHeight);
    });
    mTexture = GpuPtr<GpuTexture>(texture.value);
    mCount = texture.value->mViewCount;
    createViews();
}

// 0x1027310 _ZN6engine12ScreenTarget6resizeEmm
USED void ScreenTarget::resize(size_t width, size_t height) noexcept {
    if (ResizableTexture* texture = cast<ResizableTexture>(mTexture)) {
        if (mMaxWidth < width) width = mMaxWidth;
        if (mMaxHeight < height) height = mMaxHeight;
        texture->resize(width, height);
    }
}

// Type information.
// 0x10246d0 _ZNK6engine11ColorTarget8isKindOfEPK8TypeInfo
// 0x1024700 _ZNK6engine11ColorTarget7getTypeEv
// 0x10240a0 _ZN6engine11ColorTarget4typeEv
// 0x1024cc0 _ZNK6engine11DepthTarget8isKindOfEPK8TypeInfo
// 0x1024cf0 _ZNK6engine11DepthTarget7getTypeEv
// 0x1024000 _ZN6engine11DepthTarget4typeEv
// 0x1026c00 _ZNK6engine11ScreenColor8isKindOfEPK8TypeInfo
// 0x1026c50 _ZNK6engine11ScreenColor7getTypeEv
// 0x1023f10 _ZN6engine11ScreenColor4typeEv
// 0x1027030 _ZNK6engine12ScreenTarget8isKindOfEPK8TypeInfo
// 0x1027080 _ZNK6engine12ScreenTarget7getTypeEv
// 0x1023f60 _ZN6engine12ScreenTarget4typeEv
// 0x1024050 _ZNK11DerivedTypeIN6engine11ColorTargetEE11derivesFromEPK8TypeInfo
// 0x1023fb0 _ZNK11DerivedTypeIN6engine11DepthTargetEE11derivesFromEPK8TypeInfo

}  // namespace engine
