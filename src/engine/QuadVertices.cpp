// build: lto GpuObject.cpp
// The layout of the vertices of a screen quad: two floats of position, two of texture coordinates.
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/GpuObjects.h"
#include "engine/QuadVertices.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x10799a0 _ZN6engine15QuadVertexStateD2Ev
USED QuadVertexState::~QuadVertexState() { finalize(); }

// 0x10799e0 _ZN6engine15QuadVertexState8finalizeEv
USED void QuadVertexState::finalize() {
    if (mInitialized) {
        deallocate(mState.getMemory());
        mState.finalize(Graphics::instance().mResources->mDevice);
        mInitialized = false;
    }
}

// 0x1079ad0 _ZN6engine15QuadVertexState10initializeEv
USED void QuadVertexState::initialize() {
    if (mInitialized) finalize();
    nn::gfx::VertexAttributeStateInfo attributes[2] = {};
    attributes[0].setDefault();
    attributes[0].mName = "a_Position";
    attributes[0].mOffset = 0;
    attributes[0].mFormat = 0x1705;
    attributes[0].mUnknown2 = 0;
    attributes[1].setDefault();
    attributes[1].mName = "a_UV";
    attributes[1].mOffset = 8;
    attributes[1].mFormat = 0x1705;
    attributes[1].mUnknown2 = 1;
    nn::gfx::VertexStateInfo info{};
    info.setDefault();
    nn::gfx::VertexBufferStateInfo buffer{};
    buffer.setDefault();
    buffer.mStride = 0x10;
    info.mAttributeCount = 2;
    info.mBufferCount = 1;
    info.mAttributes = attributes;
    info.mBuffers = &buffer;
    size_t size = nn::gfx::VertexState::getRequiredMemorySize(info);
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(2);
    void* memory = graphics.mHeap->alloc(size, 8);
    mState.setMemory(memory, size);
    mState.initialize(Graphics::instance().mResources->mDevice, info, nullptr);
    mInitialized = true;
}

// 0x107a420 _ZN6engine12VertexBufferD2Ev
// 0x107a430 _ZN6engine12VertexBufferD0Ev
// 0x107a3e0 _ZN6engine11IndexBufferD2Ev
// 0x107a3f0 _ZN6engine11IndexBufferD0Ev

// 0x1079dc0 _ZN6engine11QuadBuffers10initializeEv
USED void QuadBuffers::initialize() {
    int frames = Graphics::instance().mResources->mFrameCount;
    {
        GpuPtr<VertexBuffer> buffer(new (PlaceTag<0, 16>{}) VertexBuffer());
        mVertices = buffer;
    }
    {
        VertexBuffer* buffer = mVertices.mObject;
        struct Vertex { float x, y, u, v; };
        Vertex vertices[4] = {{-1, -1, 0, 0}, {-1, 1, 0, 1}, {1, 1, 1, 1}, {1, -1, 1, 0}};
        buffer->initialize(frames, 4, sizeof(vertices), "PFX_Vertex", vertices);
    }
    {
        GpuPtr<IndexBuffer> buffer(new (PlaceTag<0, 16>{}) IndexBuffer());
        mIndices = buffer;
    }
    {
        IndexBuffer* buffer = mIndices.mObject;
        int indices[6] = {0, 3, 1, 1, 3, 2};
        buffer->initialize(frames, 8, sizeof(indices), "PFX_Index", indices);
    }
}

}  // namespace engine
