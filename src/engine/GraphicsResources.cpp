// build: lto GpuTexture.cpp TextureDescription.cpp TextureSlots.cpp GpuObject.cpp
// Creation of textures. The class behind it, GraphicsResources, owns the memory and the pools of the graphics side.
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

inline void GpuTexture::initialize(const nn::gfx::TextureInfo& info) noexcept {
    if (mInitialized) return;
    GfxTextureDescription description(info);
    TextureDescription* d = &description;
    initialize(d, d->calculateSize(), d->calculateAlignment());
    mInitialized = true;
}

inline void ResizableTexture::initialize(const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) noexcept {
    if (mInitialized) return;
    mGfx.mInfo = info;
    mDescription = &mGfx;
    GfxTextureDescription description(info);
    mMaxWidth = maxWidth;
    mMaxHeight = maxHeight;
    TextureDescription* d = &description;
    d->setWidth(maxWidth);
    d->setHeight(maxHeight);
    initialize(mDescription, d->calculateSize(), d->calculateAlignment());
    mInitialized = true;
}

inline void ResizableTexture::initialize(const NvnTextureDescription& other, size_t maxWidth, size_t maxHeight) noexcept {
    if (mInitialized) return;
    mNvn.mBuilder = other.mBuilder;
    mNvn.mFormat = other.mFormat;
    mDescription = &mNvn;
    NvnTextureDescription description(other);
    mMaxWidth = maxWidth;
    mMaxHeight = maxHeight;
    TextureDescription* d = &description;
    d->setWidth(maxWidth);
    d->setHeight(maxHeight);
    initialize(mDescription, d->calculateSize(), d->calculateAlignment());
    mInitialized = true;
}

template <class T> void newTexture(GpuPtr<T>* out, GpuObjects& objects) {
    std::lock_guard<std::mutex> lock(objects.mMutex);
    new (out) GpuPtr<T>(new (PlaceTag<0, 16>{}) T());
}

// 0x1021630 _ZN6engine13createTextureEPNS_6GpuPtrINS_10GpuTextureEEEPNS_17GraphicsResourcesERKN2nn3gfx11TextureInfoE
USED void createTexture(GpuPtr<GpuTexture>* out, GraphicsResources* resources, const nn::gfx::TextureInfo& info) {
    std::lock_guard<std::mutex> lock(resources->mTextureMutex);
    Returned<GpuPtr<GpuTexture>> texture([&](GpuPtr<GpuTexture>* p) { newTexture(p, GpuObjects::instance()); });
    GpuTexture* t = texture.value.mObject;
    if (!t) {
        new (out) GpuPtr<GpuTexture>();
        return;
    }
    t->initialize(info);
    new (out) GpuPtr<GpuTexture>(t);
}

// 0x1021b60 _ZN6engine10newTextureINS_16ResizableTextureEEEvPNS_6GpuPtrIT_EERNS_10GpuObjectsE
template USED void newTexture(GpuPtr<ResizableTexture>* out, GpuObjects& objects);
// 0x10225a0 _ZN6engine10newTextureINS_14CubeMapTextureEEEvPNS_6GpuPtrIT_EERNS_10GpuObjectsE
template USED void newTexture(GpuPtr<CubeMapTexture>* out, GpuObjects& objects);

// 0x1021970 _ZN6engine22createResizableTextureEPNS_6GpuPtrINS_16ResizableTextureEEEPNS_17GraphicsResourcesERKN2nn3gfx11TextureInfoEmm
USED void createResizableTexture(GpuPtr<ResizableTexture>* out, GraphicsResources* resources, const nn::gfx::TextureInfo& info,
                                 size_t maxWidth, size_t maxHeight) {
    std::lock_guard<std::mutex> lock(resources->mResizableMutex);
    Returned<GpuPtr<ResizableTexture>> texture([&](GpuPtr<ResizableTexture>* p) { newTexture(p, GpuObjects::instance()); });
    ResizableTexture* t = texture.value.mObject;
    if (!t) {
        new (out) GpuPtr<ResizableTexture>();
        return;
    }
    t->initialize(info, maxWidth, maxHeight);
    new (out) GpuPtr<ResizableTexture>(t);
}

// 0x10220a0 _ZN6engine22createResizableTextureEPNS_6GpuPtrINS_16ResizableTextureEEEPNS_17GraphicsResourcesERKNS_21NvnTextureDescriptionEmm
USED void createResizableTexture(GpuPtr<ResizableTexture>* out, GraphicsResources* resources, const NvnTextureDescription& other,
                                 size_t maxWidth, size_t maxHeight) {
    std::lock_guard<std::mutex> lock(resources->mResizableMutex);
    Returned<GpuPtr<ResizableTexture>> texture([&](GpuPtr<ResizableTexture>* p) { newTexture(p, GpuObjects::instance()); });
    ResizableTexture* t = texture.value.mObject;
    if (!t) {
        new (out) GpuPtr<ResizableTexture>();
        return;
    }
    t->initialize(other, maxWidth, maxHeight);
    new (out) GpuPtr<ResizableTexture>(t);
}

// 0x1022360 _ZN6engine20createCubeMapTextureEPNS_6GpuPtrINS_14CubeMapTextureEEEPNS_17GraphicsResourcesERKN2nn3gfx11TextureInfoE
USED void createCubeMapTexture(GpuPtr<CubeMapTexture>* out, GraphicsResources* resources, const nn::gfx::TextureInfo& info) {
    std::lock_guard<std::mutex> lock(resources->mCubeMapMutex);
    Returned<GpuPtr<CubeMapTexture>> texture([&](GpuPtr<CubeMapTexture>* p) { newTexture(p, GpuObjects::instance()); });
    CubeMapTexture* t = texture.value.mObject;
    if (!t) {
        new (out) GpuPtr<CubeMapTexture>();
        return;
    }
    t->initialize(info);
    new (out) GpuPtr<CubeMapTexture>(t);
}

// Defined in GpuTexture.cpp, TextureDescription.cpp and the headers.
// 0x1022770 _ZNK6engine14CubeMapTexture7getNameEv
// 0x1021ef0 _ZNK6engine16ResizableTexture7getNameEv
// 0x10227e0 _ZNK6engine14CubeMapTexture17getArrayDimensionEPN2nn3gfx15TextureViewInfoE
// 0x1021e10 _ZN6engine16ResizableTextureD2Ev
// 0x1021e80 _ZN6engine16ResizableTextureD0Ev
// 0x1022700 _ZN6engine14CubeMapTextureD0Ev
// 0x1021f00 _ZNK6engine16ResizableTexture8isKindOfEPK8TypeInfo
// 0x1021f90 _ZNK6engine16ResizableTexture7getTypeEv
// 0x1022000 _ZNK11DerivedTypeIN6engine10GpuTextureEE11derivesFromEPK8TypeInfo
// 0x103f950 _ZN6engine21GfxTextureDescription10setDefaultEv
// 0x103f960 _ZN6engine21GfxTextureDescription8setWidthEi
// 0x103f970 _ZN6engine21GfxTextureDescription9setHeightEi
// 0x103f980 _ZN6engine21GfxTextureDescription9setFormatEi
// 0x103f990 _ZN6engine21GfxTextureDescription8setUsageEi
// 0x103f9a0 _ZNK6engine21GfxTextureDescription14getArrayLengthEv
// 0x103f9b0 _ZNK6engine21GfxTextureDescription8getWidthEv
// 0x103f9c0 _ZNK6engine21GfxTextureDescription9getHeightEv
// 0x103f9d0 _ZNK6engine21GfxTextureDescription9getFormatEv
// 0x103f490 _ZNK6engine21GfxTextureDescription13calculateSizeEv
// 0x103f570 _ZNK6engine21GfxTextureDescription18calculateAlignmentEv
// 0x103fb40 _ZN6engine21NvnTextureDescription10setDefaultEv
// 0x103fb50 _ZN6engine21NvnTextureDescription8setWidthEi
// 0x103fb60 _ZN6engine21NvnTextureDescription9setHeightEi
// 0x103fb70 _ZN6engine21NvnTextureDescription9setFormatEi
// 0x103fba0 _ZN6engine21NvnTextureDescription8setUsageEi
// 0x103fbb0 _ZNK6engine21NvnTextureDescription14getArrayLengthEv
// 0x103fbc0 _ZNK6engine21NvnTextureDescription8getWidthEv
// 0x103fbd0 _ZNK6engine21NvnTextureDescription9getHeightEv
// 0x103fbe0 _ZNK6engine21NvnTextureDescription9getFormatEv
// 0x103f650 _ZNK6engine21NvnTextureDescription13calculateSizeEv
// 0x103f730 _ZNK6engine21NvnTextureDescription18calculateAlignmentEv
// 0x103f810 _ZNK6engine21GfxTextureDescription8isKindOfEPK8TypeInfo
// 0x103f8f0 _ZNK6engine21GfxTextureDescription7getTypeEv
// 0x103f9e0 _ZN6engine21GfxTextureDescriptionD2Ev
// 0x103f9f0 _ZN6engine21GfxTextureDescriptionD0Ev
// 0x103fa00 _ZNK6engine21NvnTextureDescription8isKindOfEPK8TypeInfo
// 0x103fae0 _ZNK6engine21NvnTextureDescription7getTypeEv
// 0x103fbf0 _ZN6engine21NvnTextureDescriptionD2Ev
// 0x103fc00 _ZN6engine21NvnTextureDescriptionD0Ev

}
