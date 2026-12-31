// build: lto GpuObject.cpp
// Takes the graphics system down.
#include "engine/AssetLoader.h"
#include "engine/EffectPasses.h"
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/NewBuffer.h"

#define USED __attribute__((used))      // called from other files

namespace nn { namespace vi {
class Display; class Layer;
void DestroyLayer(Layer* layer) noexcept;
void CloseDisplay(Display* display) noexcept;
void Finalize() noexcept;
}}

namespace engine {

template <> __attribute__((noinline)) GpuPtr<QueryBuffer>::~GpuPtr() { if (mObject) mObject->release(); }

// OPEN 0x1017270 _ZN6engine17GraphicsResourcesD2Ev: lost with __release_shared 1000 6
USED GraphicsResources::~GraphicsResources() { finalize(); }

inline void destroyViewport(ViewportState* viewport) {
    viewport->~ViewportState();
    deallocate(viewport);
}

inline void closeDevice(GraphicsResources* resources) noexcept { resources->closeDevice(); }

// 0x10175b0 _ZN6engine17GraphicsResources8finalizeEv
USED void GraphicsResources::finalize() noexcept {
    if (!mInitialized) return;
    mTimes = static_cast<const GpuPtr<QueryBuffer>&>(GpuPtr<QueryBuffer>());
    mScreenEvent.finalize();
    removeDrawCalls();
    mPassStates.finalize();
    destroyViewport(mViewports[cMode_Docked]);
    destroyViewport(mViewports[cMode_Handheld]);
    clearCommandLists();
    // Objects can hold others, so this is done a few times.
    RenderJobs::instance().run();
    GpuObjects::instance().collect(true);
    RenderJobs::instance().run();
    GpuObjects::instance().collect(true);
    RenderJobs::instance().run();
    GpuObjects::instance().collect(true);
    RenderJobs::instance().run();
    GpuObjects::instance().collect(true);
    engine::closeDevice(this);
    closeDisplay();
    mInitialized = false;
}

// 0x1017bb0 _ZN6engine17GraphicsResources17clearCommandListsEv
__attribute__((used, noinline)) void GraphicsResources::clearCommandLists() { mCommandLists.clear(); }

// 0x1017c30 _ZN6engine17GraphicsResources12closeDisplayEv
__attribute__((used, noinline)) void GraphicsResources::closeDisplay() {
    nn::vi::DestroyLayer(static_cast<nn::vi::Layer*>(mLayer));
    nn::vi::CloseDisplay(static_cast<nn::vi::Display*>(mDisplay));
    nn::vi::Finalize();
}

}  // namespace engine
