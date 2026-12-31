// Keeps the objects of the graphics side that are counted. Names are ours.
#pragma once
#include <list>
#include <mutex>
#include "engine/Heap.h"
#include "engine/UniformBlock.h"

// A place in the graphics heap for an object of one group.
template <int Group, int Alignment> struct PlaceTag {};
template <int Group, int Alignment> inline void* operator new(size_t size, PlaceTag<Group, Alignment>) {
    engine::Graphics& graphics = engine::Graphics::instance();
    graphics.mHeap->setGroup(Group);
    return graphics.mHeap->alloc(size, Alignment);
}
template <int Group, int Alignment> inline void operator delete(void* p, PlaceTag<Group, Alignment>) noexcept {
    operator delete(p, engine::HeapTag{});
}

namespace engine {

// Keeps every object of the graphics side that is counted.
class GpuObjects : public ManagedSingleton<GpuObjects> {        // size 0x88, instance at 0x1cc6f68
public:
    // Nobody but the list has the object any more; it is destroyed after some more rounds.
    struct Unused {
        GpuPtr<GpuObject> mObject;
        int mRounds;            // +0x08
    };

    GpuObjects() noexcept;       // 0xfe2970
    ~GpuObjects();      // 0xfe2a10
    void collect(bool wait);    // 0xfe2b90: destroys what nobody uses
    std::list<GpuPtr<GpuObject>> mObjects;
    std::list<GpuPtr<GpuObject>> mNewObjects;   // +0x18: made since the last time
    std::list<Unused> mUnused;                  // +0x30
    std::mutex mCollecting;                     // +0x48
    std::mutex mMutex;                          // +0x68: while objects are made
};
static_assert(sizeof(GpuObjects) == 0x88, "");
template <> GpuObjects::Pointer ManagedSingleton<GpuObjects>::sInstance;

}
