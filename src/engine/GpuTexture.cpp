// build: lto TextureDescription.cpp TextureSlots.cpp GpuObject.cpp
// Textures made by the engine itself.
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

inline GpuObject::GpuObject() : mReferences(0) {
    GpuObjects::instance().mNewObjects.push_back(GpuPtr<GpuObject>(this));
}

// 0x103e210 _ZN6engine10GpuTextureC2Ev
USED GpuTexture::GpuTexture() {}

struct TextureFile {
    uint8_t mUnknown[0x60];
    const uint8_t* mName;       // +0x60: length in two bytes, then the characters
};

// 0x103e4a0 _ZNK6engine10GpuTexture7getNameEv
const char* GpuTexture::getName() const {
    return mFile ? reinterpret_cast<const char*>(mFile->mName + 2) : "Texture";
}
const char* CubeMapTexture::getName() const {
    return mFile ? reinterpret_cast<const char*>(mFile->mName + 2) : "CubeMapTexture";
}
const char* ResizableTexture::getName() const { return "ResizableTexture"; }

// 0x103e4c0 _ZN6engine10GpuTexture7destroyEv
void GpuTexture::destroy() {
    std::lock_guard<std::mutex> lock(Graphics::instance().mResources->mTextureMutex);
    this->~GpuTexture();
    deallocate(this);
}

// 0x1021ff0 _ZNK6engine10GpuTexture17getArrayDimensionEPN2nn3gfx15TextureViewInfoE
void GpuTexture::getArrayDimension(nn::gfx::TextureViewInfo* info) const noexcept { info->mDimension = nn::gfx::cDimension_2DArray; }
void ResizableTexture::getArrayDimension(nn::gfx::TextureViewInfo* info) const noexcept { info->mDimension = nn::gfx::cDimension_2DArray; }
void CubeMapTexture::getArrayDimension(nn::gfx::TextureViewInfo* info) const noexcept { info->mDimension = nn::gfx::cDimension_Cube; }

template <class T> inline void createObject(T*& object) { object = new (PlaceTag<1, 16>{}) T(); }
template <class T> inline void destroyObject(T*& object) {
    T* p = object;
    p->~T();
    deallocate(p);
    object = nullptr;
}

// 0x103e5d0 _ZN6engine10GpuTexture8finalizeEv
USED void GpuTexture::finalize() noexcept {
    if (!mInitialized) return;
    Graphics& graphics = Graphics::instance();
    if (mFile) {
        for (uint32_t i = 1; i < mViewCount; i++) {
            sTextureSlots.release(mViews[i]);
            mViews[i]->finalize(Graphics::instance().mResources->mDevice);
            destroyObject(mViews[i]);
        }
        mTexture = nullptr;         // the file owns it and its first view
        mViews[0] = nullptr;
        mFileOwner.reset();
        mFile = nullptr;
    } else {
        void* device = graphics.mResources->mDevice;
        for (uint32_t i = 0; i < mViewCount; i++) {
            sTextureSlots.release(mViews[i]);
            mViews[i]->finalize(device);
        }
        mTexture->finalize(device);
        for (uint32_t i = 0; i < mViewCount; i++) destroyObject(mViews[i]);
        destroyObject(mTexture);
        static_cast<MemoryPool*>(mPool)->free(mPoolOffset);
        mPool = nullptr;
        mPoolOffset = -1;
    }
    mInitialized = false;
}

// 0x103ebf0 _ZN6engine10GpuTexture10initializeEPNS_18TextureDescriptionEmm
USED void GpuTexture::initialize(TextureDescription* description, size_t size, size_t alignment) noexcept {
    MemoryPool* pool = &Graphics::instance().mResources->mMemory[GraphicsResources::cMemory_RenderTarget];
    mPool = pool;
    mPoolOffset = pool->allocate(size, alignment);
    mPoolSize = size;
    mWidth = description->getWidth();
    mHeight = description->getHeight();
    mArrayLength = description->getArrayLength();
    mFormat = description->getFormat();
    mViewCount = description->getArrayLength() > 1 ? description->getArrayLength() + 1 : 1;
    createObject(mTexture);
    for (uint32_t i = 0; i < mViewCount; i++) createObject(mViews[i]);
    createObjects(Graphics::instance().mResources->mDevice, description);
}

// 0x103f010 _ZN6engine10GpuTexture13createObjectsEPvPNS_18TextureDescriptionE
USED void GpuTexture::createObjects(void* device, TextureDescription* description) {
    if (description->isKindOf(GfxTextureDescription::type())) {
        mTexture->initialize(device, static_cast<GfxTextureDescription*>(description)->mInfo, mPool, mPoolOffset, mPoolSize);
    } else if (description->isKindOf(NvnTextureDescription::type())) {
        mTexture->initialize(device, &static_cast<NvnTextureDescription*>(description)->mBuilder, mPool, mPoolOffset, mPoolSize);
    }
    {
        nn::gfx::TextureViewInfo info;
        info.setDefault();
        if (mViewCount > 1) {
            getArrayDimension(&info);
            info.mLength = description->getArrayLength();
        } else {
            info.mDimension = nn::gfx::cDimension_2D;
            info.mLength = 1;
        }
        info.mFirst = 0;
        info.mFormat = description->getFormat();
        info.mTexture = mTexture;
        mViews[0]->initialize(device, info);
        mSlots[0] = acquireSlot(mViews[0]);
    }
    if (mViewCount <= 1) return;
    for (uint32_t i = 1; i < mViewCount; i++) {
        nn::gfx::TextureViewInfo info;
        info.setDefault();
        info.mDimension = nn::gfx::cDimension_2D;
        info.mFirst = i - 1;
        info.mLength = 1;
        info.mFormat = description->getFormat();
        info.mTexture = mTexture;
        mViews[i]->initialize(device, info);
        mSlots[i] = acquireSlot(mViews[i]);
    }
}

inline void ResizableTexture::finalizeObjects(void* device) noexcept {
    for (uint32_t i = 0; i < mViewCount; i++) {
        sTextureSlots.release(mViews[i]);
        mViews[i]->finalize(device);
    }
    mTexture->finalize(device);
}

// 0x1027460 _ZN6engine16ResizableTexture6resizeEmm
USED void ResizableTexture::resize(size_t width, size_t height) {
    if (mFile) return;
    if (mWidth == width && mHeight == height) return;
    void* device = Graphics::instance().mResources->mDevice;
    finalizeObjects(device);
    if (mMaxWidth < width) width = mMaxWidth;
    if (mMaxHeight < height) height = mMaxHeight;
    mDescription->setWidth(width);
    mDescription->setHeight(height);
    mWidth = width;
    mHeight = height;
    createObjects(device, mDescription);
}

// Type information and destruction, from the header.
// 0x103e3c0 _ZN6engine10GpuTextureD2Ev
// 0x103e430 _ZN6engine10GpuTextureD0Ev
// 0x1022790 _ZNK6engine10GpuTexture8isKindOfEPK8TypeInfo
// 0x10227c0 _ZNK6engine10GpuTexture7getTypeEv
// 0x1022050 _ZN6engine10GpuTexture4typeEv

// Defined in TextureDescription.cpp.
// 0x103f400 _ZNK11DerivedTypeIN6engine18TextureDescriptionEE11derivesFromEPK8TypeInfo

}  // namespace engine
