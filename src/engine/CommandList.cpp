// build: lto GpuObject.cpp MemoryPool.cpp
// How the command lists are made and destroyed.
#include "engine/CommandBuffer.h"
#include "engine/EffectPasses.h"
#include "engine/GraphicsResources.h"
#include "engine/NewBuffer.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

extern std::mutex sCommandListMutex;    // 0x1c34cf8

__attribute__((always_inline)) inline GpuObject::GpuObject() : mReferences(0) {
    GpuObjects::instance().mNewObjects.push_back(GpuPtr<GpuObject>(this));
}

// Memory of a heap, or of the heap of the graphics side.
template <int Group> inline void* allocate(BaseHeap* heap, size_t size, int alignment) {
    Graphics& graphics = Graphics::instance();
    if (heap) {
        heap->setGroup(Group);
        return heap->alloc(size, alignment);
    }
    graphics.mHeap->setGroup(Group);
    return graphics.mHeap->alloc(size, alignment);
}

inline void CommandList::initialize(void* device, const nn::gfx::CommandBufferInfo& info, MemoryPool* pool, size_t size, size_t controlSize, BaseHeap* heap) {
    if (mInitialized) return;
    mDevice = device;
    mPool = pool;
    mHeap = heap ? heap : Graphics::instance().mHeap;
    mCommands.initialize(device, info);
    size_t alignment = nn::gfx::CommandBuffer::getMemoryAlignment(device);
    mOffset = pool->allocate(size, alignment);
    mSize = size;
    alignment = nn::gfx::CommandBuffer::getControlAlignment(device);
    mControl = allocate<2>(mHeap, controlSize, alignment);
    mControlSize = controlSize;
    mInitialized = true;
}
inline void CommandList::finalize() {
    if (!mInitialized) return;
    mCommands.finalize(mDevice);
    freeBuffer(*mPool, mOffset);
    deallocateFrom(static_cast<Heap*>(mHeap), mControl);
    mInitialized = false;
}
// 0x0fe0a40 _ZN6engine11CommandListD2Ev
// 0x0fe0af0 _ZN6engine11CommandListD0Ev
// 0x0fe0bb0 _ZNK6engine11CommandList7getNameEv

// 0x0fe0bc0 _ZN6engine11CommandList7destroyEv
void CommandList::destroy() {
    std::lock_guard<std::mutex> lock(sCommandListMutex);
    this->~CommandList();
    deallocate(this);
}

__attribute__((always_inline)) inline CommandList* newCommandList(GpuPtr<CommandList>* out, GpuObjects& objects) {
    std::lock_guard<std::mutex> lock(objects.mMutex);
    new (out) GpuPtr<CommandList>(new (PlaceTag<0, 16>{}) CommandList());
    return out->mObject;
}
struct NewCommandList {
    explicit NewCommandList(CommandList* object) : mObject(object) {}
    ~NewCommandList() { if (mObject) mObject->release(); }
    CommandList* mObject;
};
// 0x0fe02a0 _ZN6engine17createCommandListEPNS_6GpuPtrINS_11CommandListEEERKN2nn3gfx17CommandBufferInfoEmm
USED void createCommandList(GpuPtr<CommandList>* out, const nn::gfx::CommandBufferInfo& info, size_t size, size_t controlSize) {
    std::lock_guard<std::mutex> lock(sCommandListMutex);
    newCommandList(out, GpuObjects::instance());
    NewCommandList list(out->mObject);
    void* device = Graphics::instance().mResources->mDevice;
    MemoryPool* pool = &Graphics::instance().mResources->mMemory[GraphicsResources::cMemory_CommandBuffer];
    list.mObject->initialize(device, info, pool, size, controlSize, Graphics::instance().mHeap);
    list.mObject = nullptr;
}

// 0x0005b90 _ZNSt3__16vectorIN6engine6GpuPtrINS1_11CommandListEEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// 0x1019d90 _ZN6engine17GraphicsResources18createCommandListsERKNS_14GraphicsConfigE
USED void GraphicsResources::createCommandLists(const GraphicsConfig& config) {
    for (int i = 0; i < mFrameCount; i++) {
        nn::gfx::CommandBufferInfo info{};
        info.setDefault();
        info.mQueues = 7;
        info.mUnknown3 = 0;
        info.mOneTime = false;
        Returned<GpuPtr<CommandList>> list([&](GpuPtr<CommandList>* p) { createCommandList(p, info, config.mCommandSize, config.mControlSize); });
        list.value->reset();
        mCommandLists.push_back(std::move(list.value));
    }
}

// 0x1021590 _ZN6engine23createCommandListOneUseEPNS_6GpuPtrINS_11CommandListEEEmm
USED void createCommandListOneUse(GpuPtr<CommandList>* out, size_t size, size_t controlSize) {
    nn::gfx::CommandBufferInfo info{};
    info.setDefault();
    info.mQueues = 7;
    info.mUnknown3 = 0;
    info.mOneTime = true;
    createCommandList(out, info, size, controlSize);
    out->mObject->reset();
}


// The base of the parts of the game that are seen from one camera; everything else in it is not known.
class SceneView {
public:
    virtual void initialize(int frames, int width, int height);     // 0x10252d0
    uint8_t mUnknown8[0x548];
};
inline void initializeState(ViewportState* state, const nn::gfx::ViewportScissorStateInfo& info) noexcept {
    if (state->mInitialized) return;
    state->mImpl.initialize(Graphics::instance().mResources->mDevice, info);
    state->mInitialized = true;
}

// A view with command lists and a viewport of its own.
class RecordedView : public SceneView {
public:
    void initialize(int frames, int width, int height);
    std::vector<GpuPtr<CommandList>> mCommandLists;     // +0x550: per frame
    uint64_t mUnknown568;
    ViewportState mViewport;                            // +0x570
    int mWidth, mHeight;                                // +0x5c0
};

// 0x0005860 _ZN6engine12RecordedView10initializeEiii
USED void RecordedView::initialize(int frames, int width, int height) {
    SceneView::initialize(frames, width, height);
    if (!mCommandLists.empty()) return;
    mWidth = width;
    mHeight = height;
    ScreenViewportData viewport{};
    viewport.set(width, height);
    initializeState(&mViewport, viewport.state);
    for (int i = 0; i < frames; i++) {
        Graphics::instance();
        Returned<GpuPtr<CommandList>> list([&](GpuPtr<CommandList>* p) { createCommandListOneUse(p, 0x400000, 0x80000); });
        mCommandLists.push_back(std::move(list.value));
    }
}

}  // namespace engine
