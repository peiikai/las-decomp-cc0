// build: lto GpuObject.cpp GraphicsStates.cpp
// Sets up the graphics system.
#include "engine/EffectPasses.h"
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/ScreenTextures.h"

namespace nn { namespace oe { enum OperationMode { cMode }; OperationMode GetOperationMode(); }}

namespace engine {

inline void HeapDeleter::operator()(uint8_t* p) const { mResources->mHeap->free(p); }

// 0x1019d00 _ZNSt3__110shared_ptrIhEC2IhN6engine11HeapDeleterEEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS6_PhEE5valueENS1_5__natEE4typeE

void createQueryBuffer(GpuPtr<QueryBuffer>* out, int frames);       // 0x10243b0

inline void initializeState(ViewportState* state, const nn::gfx::ViewportScissorStateInfo& info) noexcept {
    if (state->mInitialized) return;
    state->mImpl.initialize(Graphics::instance().mResources->mDevice, info);
    state->mInitialized = true;
}

// What makes the threads of each pool.
// 0x1016860 _ZN6engineL14makeDrawThreadEiRKNSt3__18functionIFvvEEE
static WorkThread makeDrawThread(int, const std::function<void()>& function) { return WorkThread(0x1002, 0x10000, function); }
// 0x10169e0 _ZN6engineL15makeSetupThreadEiRKNSt3__18functionIFvvEEE
static WorkThread makeSetupThread(int, const std::function<void()>& function) { return WorkThread(0x1002, 0x10000, function); }
// 0x1016b60 _ZN6engineL11makeThread1EiRKNSt3__18functionIFvvEEE
static WorkThread makeThread1(int index, const std::function<void()>& function) { return WorkThread(0xc00 | ((index & 1) + 1), 0x10000, function); }
// 0x1016b80 _ZN6engineL11makeThread2EiRKNSt3__18functionIFvvEEE
static WorkThread makeThread2(int index, const std::function<void()>& function) { return WorkThread(0x600 | ((index & 1) + 1), 0x10000, function); }
// 0x1016ba0 _ZN6engineL11makeThread3EiRKNSt3__18functionIFvvEEE
static WorkThread makeThread3(int index, const std::function<void()>& function) { return WorkThread(0x1200 | ((index & 1) + 1), 0x10000, function); }

// 0x1015980 _ZN6engine17GraphicsResourcesC2Ev
__attribute__((used)) GraphicsResources::GraphicsResources()
    : mDrawCalls(makeDrawThread), mSetupCalls(makeSetupThread), mUnknown83e0(2, makeThread1),
      mUnknown8490(2, makeThread2), mUnknown8508(2, makeThread3) {}

// 0x1019590 _ZN6engine17GraphicsResources10initializeERKNS_14GraphicsConfigEPvPNS_8BaseHeapE
__attribute__((used)) void GraphicsResources::initialize(const GraphicsConfig& config, void* device, BaseHeap* heap) noexcept {
    if (mInitialized) return;
    mDevice = device ? device : &mOwnDevice;
    mHeap = heap;
    mScreenWidth = config.mWidth;
    mScreenHeight = config.mHeight;
    mFrameCount = config.mFrameCount;
    mScanBufferCount = config.mScanBufferCount;
    openDisplay();
    initializeDevice(config);
    size_t size = config.mHeapSize;
    mFrameHeap.set(std::shared_ptr<uint8_t>(static_cast<uint8_t*>(mHeap->alloc(size, 0x10)), HeapDeleter{this}), size);
    mScreenEvent.initialize(this);
    mInitialized = true;
    createCommandLists(config);
    setScratchSize(config.mScratchSize);

    {
        ScreenViewportData viewport{};
        viewport.set(1280, 720);
        mViewports[cMode_Handheld] = new (PlaceTag<0, 8>{}) ViewportState;
        initializeState(mViewports[cMode_Handheld], viewport.state);
        viewport.set(1920, 1080);
        mViewports[cMode_Docked] = new (PlaceTag<0, 8>{}) ViewportState;
        initializeState(mViewports[cMode_Docked], viewport.state);
    }
    mPassStates.initialize();
    addDrawCalls();
    mMode = nn::oe::GetOperationMode();
    Returned<GpuPtr<QueryBuffer>> times([&](GpuPtr<QueryBuffer>* p) { createQueryBuffer(p, mFrameCount); });
    mTimes = times.value;
}

}  // namespace engine
