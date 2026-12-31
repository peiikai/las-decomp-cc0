// build: lto
// The graphics heap with its optional allocation tracker, and the memory of the graphics driver.
#include "engine/Heap.h"

namespace nv {
void SetGraphicsAllocator(void* (*alloc)(size_t, size_t, void*), void (*free)(void*, void*), void* (*realloc)(void*, size_t, void*), void* user);
void SetGraphicsDevtoolsAllocator(void* (*alloc)(size_t, size_t, void*), void (*free)(void*, void*), void* (*realloc)(void*, size_t, void*), void* user);
void InitializeGraphics(void* memory, size_t size);
void FinalizeGraphics();
}  // namespace nv

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0ff1830 _ZN6engine4HeapD2Ev
USED Heap::~Heap() {}

// 0x0ff18b0 _ZN6engine4Heap5allocEm
USED void* Heap::alloc(size_t size) noexcept { return mAllocator.Allocate(size, 4); }

// 0x0ff18c0 _ZN6engine4Heap5allocEmPKci
USED void* Heap::alloc(size_t size, const char* file, int line) noexcept {
    void* p = alloc(size);
    track(p, size, file, line);
    return p;
}

// 0x0ff1930 _ZN6engine4Heap5allocEmi
USED void* Heap::alloc(size_t size, int alignment) noexcept { return mAllocator.Allocate(size, alignment); }

// 0x0ff1940 _ZN6engine4Heap5allocEmiPKci
USED void* Heap::alloc(size_t size, int alignment, const char* file, int line) noexcept {
    void* p = alloc(size, alignment);
    track(p, size, file, line);
    return p;
}

// 0x0ff19b0 _ZN6engine4Heap4freeEPv
USED void Heap::free(void* p) noexcept {
    mAllocator.Free(p);
    if (auto tracker = mTracker.lock()) tracker->onFree(p);
}

// 0x0ff1a60 _ZN6engine4Heap8setGroupEt
USED void Heap::setGroup(uint16_t group) { mGroup = group; }

// 0x0ff1a70 _ZNK6engine4Heap7getSizeEv
USED size_t Heap::getSize() const { return mSize; }

// 0x0ff1a80 _ZNK6engine4Heap18getAllocatableSizeEv
USED size_t Heap::getAllocatableSize() const { return mAllocator.GetAllocatableSize(); }

// 0x0ff1a90 _ZNK6engine4Heap11getFreeSizeEv
USED size_t Heap::getFreeSize() const { return mAllocator.GetTotalFreeSize(); }

// 0x0ff1aa0 _ZNK6engine4Heap8getGroupEv
USED uint16_t Heap::getGroup() const { return mGroup; }

// 0x0ff1b10 _ZN6engine4Heap5trackEPvmPKci
USED void Heap::track(void* p, size_t size, const char* file, int line) {
    if (!p) return;
    auto tracker = mTracker.lock();
    if (tracker) tracker->onAlloc(p, size, mGroup, file, line);
}

// 0x0ff1020 _ZN6engine14deallocateFromEPNS_4HeapEPv
__attribute__((always_inline)) USED void deallocateFrom(Heap* heap, void* p) {
    Graphics::instance();
    if (heap) heap->free(p);
    else Graphics::instance().mHeap->free(p);
}

// 0x0fee220 _ZN6engine10deallocateEPv
USED void deallocate(void* p) { deallocateFrom(nullptr, p); }

void loadShaderPrograms();      // 0xfef0f0

// 0x0fef040 _ZN6engine18initializeGraphicsEv
USED void initializeGraphics() {
    Graphics::instance();
    loadShaderPrograms();
}

// 0x0fee860 _ZN6engine16finalizeGraphicsEv
USED void finalizeGraphics() {
    Graphics::sInstance->finalize();
    Graphics::sInstance.reset();
}

// 0x0ff1200 _ZN6engineL13allocGraphicsEmmPv
static void* allocGraphics(size_t size, size_t alignment, void*) noexcept { return DriverMemory::instance().getGraphics().alloc(size, alignment); }
// 0x0ff1320 _ZN6engineL12freeGraphicsEPvS0_
static void freeGraphics(void* p, void*) noexcept { DriverMemory::instance().getGraphics().free(p); }
// 0x0ff13f0 _ZN6engineL15reallocGraphicsEPvmS0_
static void* reallocGraphics(void* p, size_t size, void*) noexcept { return DriverMemory::instance().mGraphics.mAllocator.Reallocate(p, static_cast<int>(size)); }
// 0x0ff14c0 _ZN6engineL13allocDevtoolsEmmPv
static void* allocDevtools(size_t size, size_t alignment, void*) noexcept { return DriverMemory::instance().getDevtools().alloc(size, alignment); }
// 0x0ff1590 _ZN6engineL12freeDevtoolsEPvS0_
static void freeDevtools(void* p, void*) noexcept { DriverMemory::instance().getDevtools().free(p); }
// 0x0ff1660 _ZN6engineL15reallocDevtoolsEPvmS0_
static void* reallocDevtools(void* p, size_t size, void*) noexcept { return DriverMemory::instance().mDevtools.mAllocator.Reallocate(p, static_cast<int>(size)); }

// 0x0ff1730 _ZN6engine12DriverMemory10initializeEPv
USED void DriverMemory::initialize(void* memory) {
    if (mMemory) return;
    mMemory = memory;
    char* p = static_cast<char*>(memory);
    mGraphics.initialize(p, 0x4000000);
    p += 0x4000000;
    mDevtools.initialize(p, 0x800000);
    p += 0x800000;
    nv::SetGraphicsAllocator(allocGraphics, freeGraphics, reallocGraphics, nullptr);
    nv::SetGraphicsDevtoolsAllocator(allocDevtools, freeDevtools, reallocDevtools, nullptr);
    nv::InitializeGraphics(p, 0x800000);
}

// 0x0ff17f0 _ZN6engine12DriverMemory8finalizeEv
USED void DriverMemory::finalize() {
    nv::FinalizeGraphics();
    mGraphics.mAllocator.Dump();
    mGraphics.mAllocator.Finalize();
    mDevtools.mAllocator.Finalize();
}

// 0x0fed860 _ZN6engine22initializeDriverMemoryEPv
USED void initializeDriverMemory(void* memory) noexcept { DriverMemory::instance().initialize(memory); }

// 0x0fed9c0 _ZN6engine19destroyDriverMemoryEv
USED void destroyDriverMemory() {
    DriverMemory::sInstance->finalize();
    DriverMemory::sInstance.reset();
}

// 0x0fed920 _ZN6engine20finalizeDriverMemoryEv
USED void finalizeDriverMemory() noexcept {
    DriverMemory::instance();
    destroyDriverMemory();
}

// Instances of the templates in Heap.h.
// 0x0fedaf0 _ZN6engine16ManagedSingletonINS_8GraphicsEE7destroyEPS1_
// 0x0fee830 _ZN6engine16ManagedSingletonINS_8GraphicsEE6removeEPS1_
// 0x0ff12d0 _ZN6engine16ManagedSingletonINS_12DriverMemoryEE7destroyEPS1_
// 0x0ff12e0 _ZN6engine16ManagedSingletonINS_12DriverMemoryEE6removeEPS1_

}  // namespace engine

// 0x0ff11b0 _ZdlPvN6engine7HeapTagE
__attribute__((used)) void operator delete(void* p, engine::HeapTag) noexcept { engine::deallocate(p); }
