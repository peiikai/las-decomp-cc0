// build: lto GpuObject.cpp
// The kinds of buffers. Each is made and destroyed under its own lock.
#include "engine/GraphicsResources.h"
#include "engine/NewBuffer.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

extern std::mutex sUniformMutex;        // 0x1c348d0
extern std::mutex sStorageMutex;        // 0x1c47b58
extern std::mutex sMeshVertexMutex;     // 0x1c47ba8
extern std::mutex sQueryMutex;          // 0x1c46cb8

struct UniformBuffer : GpuBuffer {      // vtable 0x1c34900
    UniformBuffer() {}
    ~UniformBuffer() { finalize(); }
    void finalize() {}
    void destroy();
};
struct StorageBuffer : GpuBuffer {      // vtable 0x1c47b88
    StorageBuffer() {}
    ~StorageBuffer() { finalize(); }
    void finalize() {}
    const char* getName() const { return "UnorderedAccessBuffer"; }
    void destroy();
};

// The vertices that a mesh of the game writes itself.
struct MeshVertexBuffer : GpuBuffer {   // vtable 0x1c47bd8, size 0x98
    MeshVertexBuffer() {}
    __attribute__((used)) ~MeshVertexBuffer() { finalize(); }
    void finalize() {}
    void destroy();
    char _68[0x30];
};

// 0x0fd7da0 _ZN6engine13UniformBufferD2Ev
// 0x0fd7db0 _ZN6engine13UniformBufferD0Ev
// 0x103fe50 _ZN6engine13StorageBufferD2Ev
// 0x103fe60 _ZN6engine13StorageBufferD0Ev
// 0x103fe90 _ZNK6engine13StorageBuffer7getNameEv
// 0x1024610 _ZN6engine11QueryBufferD2Ev
// 0x1024620 _ZN6engine11QueryBufferD0Ev
// 0x1024650 _ZNK6engine11QueryBuffer7getNameEv

// 0x0fd7df0 _ZN6engine13UniformBuffer7destroyEv
void UniformBuffer::destroy() {
    std::lock_guard<std::mutex> lock(sUniformMutex);
    this->~UniformBuffer();
    deallocate(this);
}
// 0x103fea0 _ZN6engine13StorageBuffer7destroyEv
void StorageBuffer::destroy() {
    std::lock_guard<std::mutex> lock(sStorageMutex);
    this->~StorageBuffer();
    deallocate(this);
}

// 0x0fd7b60 _ZN6engine19createUniformBufferEPNS_6GpuPtrINS_9GpuBufferEEEiiPKc
USED void createUniformBuffer(GpuPtr<GpuBuffer>* out, int size, int frames, const char* name) {
    std::lock_guard<std::mutex> lock(sUniformMutex);
    NewBuffer buffer(newBuffer<UniformBuffer>(out, GpuObjects::instance()));
    buffer.mObject->initialize(0x10, size, frames, name);
    buffer.mObject = nullptr;
}

// 0x103fc10 _ZN6engine20createUniformBuffer2EPNS_6GpuPtrINS_9GpuBufferEEEiiPKc
USED void createUniformBuffer2(GpuPtr<GpuBuffer>* out, int size, int frames, const char* name) {
    createBuffer<StorageBuffer>(out, sStorageMutex, 0x40, size, frames, name);
}

// 0x103ff00 _ZN6engine16MeshVertexBufferD2Ev
// 0x103ff10 _ZN6engine16MeshVertexBufferD0Ev

// 0x103ff40 _ZN6engine16MeshVertexBuffer7destroyEv
USED void MeshVertexBuffer::destroy() {
    std::lock_guard<std::mutex> lock(sMeshVertexMutex);
    this->~MeshVertexBuffer();
    deallocate(this);
}
// 0x1024670 _ZN6engine18destroyQueryBufferEPNS_11QueryBufferE
USED void destroyQueryBuffer(QueryBuffer* buffer) {
    std::lock_guard<std::mutex> lock(sQueryMutex);
    buffer->~QueryBuffer();
    deallocate(buffer);
}
// 0x1024660 _ZN6engine11QueryBuffer7destroyEv
void QueryBuffer::destroy() { destroyQueryBuffer(this); }

// 0x10244b0 _ZN6engine14newQueryBufferEPNS_6GpuPtrINS_11QueryBufferEEERNS_10GpuObjectsE
USED void newQueryBuffer(GpuPtr<QueryBuffer>* out, GpuObjects& objects) {
    std::lock_guard<std::mutex> lock(objects.mMutex);
    new (out) GpuPtr<QueryBuffer>(new (PlaceTag<0, 16>{}) QueryBuffer());
}
struct NewQueryBuffer {
    explicit NewQueryBuffer(QueryBuffer* object) : mObject(object) {}
    ~NewQueryBuffer() { if (!mDone) reinterpret_cast<GpuPtr<QueryBuffer>*>(&mObject)->~GpuPtr(); }
    QueryBuffer* mObject;
    bool mDone = false;
};
// 0x1016c40 _ZN6engine6GpuPtrINS_11QueryBufferEED2Ev
// 0x10243b0 _ZN6engine17createQueryBufferEPNS_6GpuPtrINS_11QueryBufferEEEi
USED void createQueryBuffer(GpuPtr<QueryBuffer>* out, int frames) {
    std::lock_guard<std::mutex> lock(sQueryMutex);
    newQueryBuffer(out, GpuObjects::instance());
    NewQueryBuffer buffer(out->mObject);
    buffer.mObject->initialize(0x800, 0x20, frames, "QueryBuffer");
    buffer.mDone = true;
}

}  // namespace engine
