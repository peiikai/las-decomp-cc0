#pragma once
// How the kinds of buffers are made. All names are ours.
#include "engine/GpuObjects.h"

namespace engine {

void freeBuffer(struct MemoryPool& pool, ptrdiff_t offset) noexcept;     // MemoryPool.cpp

size_t getBufferAlignment(void* device, int usage);        // MemoryPool.cpp
void writeBuffer(GpuBuffer* buffer, int frame, const void* data, size_t size);

// The result of a function that may still fail.
struct NewBuffer {
    explicit NewBuffer(GpuBuffer* object) : mObject(object) {}
    ~NewBuffer() { if (mObject) mObject->release(); }
    GpuBuffer* mObject;
};
template <class T> __attribute__((always_inline)) inline T* newBuffer(GpuPtr<GpuBuffer>* out, GpuObjects& objects) {
    std::lock_guard<std::mutex> lock(objects.mMutex);
    T* object = new (PlaceTag<0, 16>{}) T();
    new (out) GpuPtr<GpuBuffer>(object);
    return object;
}
template <class T> __attribute__((always_inline)) inline void createBuffer(GpuPtr<GpuBuffer>* out, std::mutex& mutex, int usage, int size, int frames, const char* name) {
    std::lock_guard<std::mutex> lock(mutex);
    newBuffer<T>(out, GpuObjects::instance());
    NewBuffer buffer(out->mObject);
    buffer.mObject->initialize(usage, size, frames, name);
    buffer.mObject = nullptr;
}

}  // namespace engine
