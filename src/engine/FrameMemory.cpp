// build: lto GpuObject.cpp MemoryPool.cpp
// Memory for the corners of simple shapes, written anew in every frame.
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/NewBuffer.h"
#include "engine/PrimitiveRenderer.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

extern std::mutex sFrameMemoryMutex;    // 0x1c35438

__attribute__((always_inline)) inline GpuObject::GpuObject() : mReferences(0) {
    GpuObjects::instance().mNewObjects.push_back(GpuPtr<GpuObject>(this));
}

// 0x0fe90c0 _ZN6engine11FrameMemoryC2Ev
USED FrameMemory::FrameMemory() { reset(); }

// 0x0fe9240 _ZN6engine11FrameMemoryD2Ev
// 0x0fe9360 _ZN6engine11FrameMemoryD0Ev
USED FrameMemory::~FrameMemory() {
    void* device = Graphics::instance().mResources->mDevice;
    mBuffer.finalize(device);
    reset();
}

// 0x0fe93b0 _ZN6engine11FrameMemory7destroyEv
void FrameMemory::destroy() {
    std::lock_guard<std::mutex> lock(sFrameMemoryMutex);
    GraphicsResources* resources = Graphics::instance().mResources;
    freeBuffer(resources->mMemory[GraphicsResources::cMemory_ConstantBuffer], mOffset);
    this->~FrameMemory();
    deallocate(this);
}

inline size_t getAlignment(void* device, const FrameMemoryInfo& info) {
    nn::gfx::BufferInfo buffer{};
    buffer.setDefault();
    buffer.mUsage = info.mUsage;
    return nn::gfx::Buffer::getAlignment(device, buffer);
}
inline size_t getAlignedSize(void* device, const FrameMemoryInfo& info) {
    size_t alignment = getAlignment(device, info);
    return (info.mSize + alignment - 1) & -alignment;
}

// 0x0fe8fa0 _ZN6engine11FrameMemory10initializeEPvRKNS_15FrameMemoryInfoEPNS_10MemoryPoolEl
__attribute__((used, noinline)) void FrameMemory::initialize(void* device, const FrameMemoryInfo& info, MemoryPool* pool, ptrdiff_t offset) {
    mAlignment = getAlignment(device, info);
    mSize = (info.mSize + mAlignment - 1) & -mAlignment;
    mFrameCount = info.mFrames;
    mTotalSize = getAlignedSize(device, info) * static_cast<uint32_t>(info.mFrames);
    nn::gfx::BufferInfo buffer{};
    buffer.setDefault();
    buffer.mUsage = info.mUsage;
    buffer.mSize = mTotalSize;
    mBuffer.initialize(device, buffer, pool, offset, mTotalSize);
    nn::gfx::setName(&mBuffer, "GpuBuffer");
    mOffset = offset;
    mInitialized = true;
}

// 0x0fe8e50 _ZN6engine14newFrameMemoryEPNS_6GpuPtrINS_11FrameMemoryEEERNS_10GpuObjectsE
__attribute__((noinline)) void newFrameMemory(GpuPtr<FrameMemory>* out, GpuObjects& objects) {
    std::lock_guard<std::mutex> lock(objects.mMutex);
    new (out) GpuPtr<FrameMemory>(new (PlaceTag<0, 16>{}) FrameMemory());
}

// The result of a function that may still fail.
struct NewFrameMemory {
    explicit NewFrameMemory(FrameMemory* object) : mObject(object) {}
    ~NewFrameMemory() { if (mObject) mObject->release(); }
    FrameMemory* mObject;
};

// 0x0fe8c10 _ZN6engine17createFrameMemoryEPNS_6GpuPtrINS_11FrameMemoryEEEmmi
USED void createFrameMemory(GpuPtr<FrameMemory>* out, size_t size, size_t frames, int usage) {
    std::lock_guard<std::mutex> lock(sFrameMemoryMutex);
    FrameMemoryInfo info;
    info.mFrames = frames;
    info.mSize = size;
    info.mUsage = usage;
    GraphicsResources* resources = Graphics::instance().mResources;
    void* device = resources->mDevice;
    size_t total = getAlignedSize(device, info) * static_cast<uint32_t>(frames);
    ptrdiff_t offset = resources->mMemory[GraphicsResources::cMemory_ConstantBuffer].allocate(total, getAlignment(device, info));
    newFrameMemory(out, GpuObjects::instance());
    NewFrameMemory made(out->mObject);
    made.mObject->initialize(resources->mDevice, info, &resources->mMemory[GraphicsResources::cMemory_ConstantBuffer], offset);
    made.mObject = nullptr;
}

}  // namespace engine
