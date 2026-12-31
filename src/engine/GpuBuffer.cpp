// build: lto GpuObject.cpp MemoryPool.cpp
// Buffers of the graphics side, with one copy for each frame in flight.
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"
#include "engine/NewBuffer.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

extern std::mutex sBufferMutex;         // 0x1c34c70

__attribute__((always_inline)) inline GpuObject::GpuObject() : mReferences(0) {
    GpuObjects::instance().mNewObjects.push_back(GpuPtr<GpuObject>(this));
}

struct BufferDelete { void operator()(void* p) const { deallocate(p); } };
inline void ObjectStorage::allocate(size_t size) {
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(0);
    std::shared_ptr<char> memory(static_cast<char*>(graphics.mHeap->alloc(size, 8)), BufferDelete());
    mMemory = memory;
    mSize = size;
    mBegin = mNext = mMemory.get();
}

void GpuBuffer::unmapUnchanged() {
    if (mMapped < 0) return;
    mBuffers[mMapped].unmap();
    mMapped = -1;
}

// 0x0fdfc10 _ZNSt3__120__shared_ptr_pointerIPcN6engine12BufferDeleteENS_9allocatorIcEEED0Ev
// 0x0fdfc40 _ZNSt3__120__shared_ptr_pointerIPcN6engine12BufferDeleteENS_9allocatorIcEEE16__on_zero_sharedEv
// 0x0fdfc60 _ZNSt3__120__shared_ptr_pointerIPcN6engine12BufferDeleteENS_9allocatorIcEEE21__on_zero_shared_weakEv
// 0x0fe00c0 _ZN6engine13ObjectStorageD2Ev

// 0x0fe0120 _ZN6engine9GpuBufferC2Ev
__attribute__((used, always_inline)) GpuBuffer::GpuBuffer() : mFrameCount(0), mSize(0), mBuffers(nullptr), mOffsets(nullptr), mAlignment(0), mMapped(-1), mInitialized(false) {}

// 0x0fdfc70 _ZN6engine9GpuBufferD2Ev
// 0x0fdfeb0 _ZN6engine9GpuBufferD0Ev
__attribute__((used, always_inline)) GpuBuffer::~GpuBuffer() {
    GraphicsResources* resources = Graphics::instance().mResources;
    void* device = resources->mDevice;
    for (int i = 0; i < mFrameCount; i++) {
        mBuffers[i].finalize(device);
        freeBuffer(resources->mMemory[GraphicsResources::cMemory_ConstantBuffer], mOffsets[i]);
    }
}

// 0x0fe0060 _ZN6engine9GpuBuffer7destroyEv
void GpuBuffer::destroy() {
    std::lock_guard<std::mutex> lock(sBufferMutex);
    this->~GpuBuffer();
    deallocate(this);
}

// 0x0fdf7f0 _ZN6engine9GpuBuffer10initializeEiiiPKc
USED void GpuBuffer::initialize(int usage, int size, int frames, const char* name) {
    if (mInitialized) return;
    mFrameCount = frames;
    mSize = size;
    mName = name;
    mStorage.allocate(frames * (sizeof(nn::gfx::Buffer) + sizeof(ptrdiff_t)));
    mBuffers = mStorage.take<nn::gfx::Buffer>(mFrameCount);
    mOffsets = mStorage.take<ptrdiff_t>(mFrameCount);
    for (int i = 0; i < mFrameCount; i++) new (&mBuffers[i]) nn::gfx::Buffer();
    GraphicsResources* resources = Graphics::instance().mResources;
    void* device = resources->mDevice;
    nn::gfx::BufferInfo info{};
    info.setDefault();
    info.mSize = mSize;
    info.mUsage = usage;
    mAlignment = nn::gfx::Buffer::getAlignment(device, info);
    for (int i = 0; i < mFrameCount; i++) {
        mOffsets[i] = resources->mMemory[GraphicsResources::cMemory_ConstantBuffer].allocate(info.mSize, mAlignment);
        ptrdiff_t offset = mOffsets[i];
        mBuffers[i].initialize(device, info, &resources->mMemory[GraphicsResources::cMemory_ConstantBuffer], offset, info.mSize);
        nn::gfx::setName(&mBuffers[i], name);
    }
    mInitialized = true;
}

// 0x107a230 _ZN6engine9GpuBuffer10initializeEjijPKcPKv
USED void GpuBuffer::initialize(uint32_t frames, int usage, uint32_t size, const char* name, const void* data) {
    initialize(usage, size, frames, name);
    for (uint32_t i = 0; i < frames; i++) {
        writeBuffer(this, i, data, size);
    }
}

// 0x0fdf470 _ZN6engine12createBufferEPNS_6GpuPtrINS_9GpuBufferEEEiiiPKc
USED void createBuffer(GpuPtr<GpuBuffer>* out, int usage, int size, int frames, const char* name) {
    createBuffer<GpuBuffer>(out, sBufferMutex, usage, size, frames, name);
}

}  // namespace engine
