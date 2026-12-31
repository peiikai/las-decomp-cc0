// build: lto Heap.cpp MemoryPool.cpp PrimitiveMeshes.cpp
// Starts the graphics side of the engine.
#include "engine/AssetLoader.h"
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"
#include "engine/NewBuffer.h"
#include "engine/PrimitiveRenderer.h"
#include "engine/ScreenShaders.h"
#include "engine/ScreenTextures.h"

extern void (*nvnDeviceSetUnknown)(void* device, int value);      // 0x1cd7490

namespace engine {

inline void setUnknown(void* device, int value) { nvnDeviceSetUnknown(device, value); }
template <class T> inline void destroyObject(T* object) { object->~T(); deallocate(object); }
inline void* getDevice() noexcept { return Graphics::instance().mResources->mDevice; }
// Destroying an object may leave work behind that lets go of others.
__attribute__((always_inline)) inline void collectObjects() {
    RenderJobs::instance().run();
    GpuObjects::instance().collect(true);
}
class Unknown6f78;      // instance at 0x1cc6f78
extern int sFreeSamplers[0x1800];       // 0x1cc8f58
void initializeSomeConstants();         // 0x1032730

// 0x0fedb00 _ZN6engine8Graphics10initializeEPvRKNS_14GraphicsConfigE
__attribute__((used)) void Graphics::initialize(void* memory, const GraphicsConfig& config) {
    mOwnHeap.initialize(memory, 0x2ed80000);
    mHeap = &mOwnHeap;
    mResources = new (PlaceTag<0, 8>{}) GraphicsResources();
    mResources->initialize(config, nullptr, Graphics::instance().mHeap);
    uint32_t width = mResources->mWidth;
    uint32_t height = mResources->mHeight;
    if (config.mHasColor) {
        nn::gfx::TextureInfo info;
        info.setDefault();
        info.mWidth = config.mWidth;
        info.mHeight = config.mHeight;
        info.mUsage = 0x20;
        info.mFormat = config.mColorFormat;
        mColor = newScreenTarget<ScreenColor>(Graphics::instance(), info, width, height);
    } else {
        mColor = nullptr;
    }
    if (config.mHasDepth) {
        nn::gfx::TextureInfo info;
        info.setDefault();
        info.mWidth = config.mWidth;
        info.mHeight = config.mHeight;
        info.mUsage = 0x20;
        info.mFormat = config.mDepthFormat;
        mDepth = newScreenTarget<ScreenTarget>(Graphics::instance(), info, width, height);
    } else {
        mDepth = nullptr;
    }
    mResources->setDefaultColor(mColor);
    mResources->setDefaultDepth(mDepth);
    for (int i = 0; i < 0x1800; i++) sFreeSamplers[i] = i;
    mLoaders[0] = new ShaderLoader();
    mLoaders[1] = new TextureLoader();
    mLoaders[2] = new ModelLoader();
    AssetManager::instance().add(mLoaders[0]);
    AssetManager::instance().add(mLoaders[1]);
    AssetManager::instance().add(mLoaders[2]);
    createShared();
    createPrimitives(&mPrimitives);
    setUnknown(**reinterpret_cast<void***>(mResources), 1);
    initializeSomeConstants();
}

// 0x0fee3b0 _ZN6engine8Graphics12createSharedEv
__attribute__((used)) void Graphics::createShared() {
    void* device = mResources->mDevice;
    size_t bufferSize = PrimitiveShapes::getBufferSize(device);
    mShapesOffset = mResources->mMemory[GraphicsResources::cMemory_ConstantBuffer].allocate(bufferSize, getBufferAlignment(device, 0xc));
    size_t memorySize = PrimitiveShapes::getStateSize() + PrimitiveShapes::getShaderSize() + PrimitiveMeshes::getMemorySize();
    mShapesMemory = operator new(memorySize, PlaceTag<1, 8>{});
    mShapes = new (PlaceTag<1, 16>{}) PrimitiveShapes();
    mShapes->initialize(device, mShapesMemory, memorySize, bufferSize);
}

// 0x0fee620 _ZN6engine8Graphics16createPrimitivesEPPNS_17PrimitiveRendererE
__attribute__((used)) void Graphics::createPrimitives(PrimitiveRenderer** out) noexcept {
    PrimitiveInfo info;
    void* device = getDevice();
    *out = new (PlaceTag<0, 16>{}) PrimitiveRenderer();
    (*out)->initialize(device, info, mShapes);
    (*out)->setWidth(mResources->mScreenWidth);
    (*out)->setHeight(mResources->mScreenHeight);
}

// 0x0fee8b0 _ZN6engine8Graphics8finalizeEv
__attribute__((used)) void Graphics::finalize() {
    destroyPrimitives(&mPrimitives);
    destroyShared();
    destroyObject(mColor);
    destroyObject(mDepth);
    ScreenShaders::instance().clear();
    ManagedSingleton<Unknown6f78>::clear();
    collectObjects();
    collectObjects();
    collectObjects();
    collectObjects();
    AssetManager::instance().remove(mLoaders[0]->getId());
    AssetManager::instance().remove(mLoaders[1]->getId());
    AssetManager::instance().remove(mLoaders[2]->getId());
    for (int i = 0; i < 3; i++) {
        delete mLoaders[i];
        mLoaders[i] = nullptr;
    }
    destroyObject(mResources);
    mResources = nullptr;
    GpuObjects::clear();
    mHeap = nullptr;
    mOwnHeap.mAllocator.Finalize();
}

}  // namespace engine
