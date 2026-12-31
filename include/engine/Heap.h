#pragma once
// Heaps of the graphics side. All names are ours except nn::mem and nv, which are imports.
#include <stdint.h>
#include <memory>

namespace nn { namespace mem {

struct AllocatorHash { int32_t mCount; size_t mSize; uint64_t mHash; };     // members are guesses

class StandardAllocator {
public:
    StandardAllocator() noexcept;
    ~StandardAllocator() { if (mInitialized) Finalize(); }
    void Initialize(void* memory, size_t size) noexcept;
    void Finalize() noexcept;
    void* Allocate(size_t size, size_t alignment) noexcept;
    void* Reallocate(void* p, size_t size) noexcept;
    void Free(void* p) noexcept;
    size_t GetAllocatableSize() const noexcept;
    size_t GetTotalFreeSize() const noexcept;
    AllocatorHash Hash() const noexcept;
    void Dump() const noexcept;

private:
    bool mInitialized;
    uintptr_t mStorage[8];
};

}}  // namespace nn::mem

namespace engine {

// Records every allocation, with the group that was set when it was made.
struct HeapTracker {
    void onAlloc(void* p, size_t size, uint16_t group, const char* file, int line);     // 0x107b000
    void onFree(void* p);                                                               // 0x107b5d0
};

// What the graphics know of their heap: here nothing promises not to throw (name is ours).
class BaseHeap {
public:
    virtual ~BaseHeap() {}
    virtual void* alloc(size_t size) = 0;
    virtual void* alloc(size_t size, const char* file, int line) = 0;
    virtual void* alloc(size_t size, int alignment) = 0;
    virtual void* alloc(size_t size, int alignment, const char* file, int line) = 0;
    virtual void free(void* p) = 0;
    virtual void setGroup(uint16_t group) = 0;
    virtual size_t getSize() const = 0;
    virtual size_t getAllocatableSize() const = 0;
    virtual size_t getFreeSize() const = 0;
    virtual uint16_t getGroup() const = 0;
};

class Heap : public BaseHeap {      // vtable 0x1c45690, size 0x70
public:
    Heap() {}
    virtual ~Heap();
    virtual void* alloc(size_t size) noexcept;
    virtual void* alloc(size_t size, const char* file, int line) noexcept;
    virtual void* alloc(size_t size, int alignment) noexcept;
    virtual void* alloc(size_t size, int alignment, const char* file, int line) noexcept;
    virtual void free(void* p) noexcept;
    virtual void setGroup(uint16_t group);
    virtual size_t getSize() const;
    virtual size_t getAllocatableSize() const;
    virtual size_t getFreeSize() const;
    virtual uint16_t getGroup() const;

    void initialize(void* memory, uint32_t size) {
        mMemory = memory;
        mSize = size;
        mAllocator.Initialize(memory, size);
    }
    void track(void* p, size_t size, const char* file, int line);

    nn::mem::StandardAllocator mAllocator;      // +0x08
    void* mMemory;                              // +0x50
    uint32_t mSize;                             // +0x58
    uint16_t mGroup;                            // +0x5c: which part of the engine is allocating
    std::weak_ptr<HeapTracker> mTracker;        // +0x60
};

// Created on first use. The pointer is kept together with the function that destroys it.
template <class T>
struct ManagedSingleton {
    using Pointer = std::unique_ptr<T, void (*)(T*)>;
    static void remove(T* p) { delete p; }
    static void destroy(T* p) { remove(p); }
    static T& instance() {
        if (!sInstance) sInstance = Pointer(new T(), &destroy);
        return *sInstance;
    }
    __attribute__((noinline)) static void clear() { sInstance.reset(); }
    static Pointer sInstance;
};

struct GraphicsResources;

// The graphics system. It owns the heap that all engine objects of the graphics side come from.
class Graphics : public ManagedSingleton<Graphics> {      // size 0xc8, instance at 0x1cc8b30
public:
    void initialize(void* memory, const struct GraphicsConfig& config);     // 0xfedb00
    void createShared();                            // 0xfee3b0
    void destroyShared();                           // 0xfeede0
    void createPrimitives(class PrimitiveRenderer** out) noexcept;   // 0xfee620
    static void destroyPrimitives(class PrimitiveRenderer** out) noexcept;   // 0xfeeda0
    void finalize();        // 0xfee8b0

    BaseHeap* mHeap;            // +0x00
    GraphicsResources* mResources;  // +0x08
    class ScreenColor* mColor;      // +0x10: the targets everything is drawn to at first
    class ScreenTarget* mDepth;     // +0x18
    class AssetLoader* mLoaders[3]; // +0x20
    ptrdiff_t mShapesOffset;        // +0x38: of the shapes in the memory for constants
    void* mShapesMemory;            // +0x40
    class PrimitiveShapes* mShapes; // +0x48
    class PrimitiveRenderer* mPrimitives; // +0x50
    Heap mOwnHeap;              // +0x58
};

// Memory of the NVN driver.
class DriverMemory : public ManagedSingleton<DriverMemory> {      // size 0xf0, instance at 0x1cc8b50
public:
    DriverMemory() : mMemory(nullptr) {}
    void initialize(void* memory);
    void finalize();
    Heap& getGraphics() { return mGraphics; }
    Heap& getDevtools() { return mDevtools; }

    uintptr_t mUnknown;
    Heap mGraphics;             // +0x08
    Heap mDevtools;             // +0x78
    void* mMemory;              // +0xe8
};

template <> Graphics::Pointer ManagedSingleton<Graphics>::sInstance;
template <> DriverMemory::Pointer ManagedSingleton<DriverMemory>::sInstance;

void deallocateFrom(Heap* heap, void* p);       // the current heap when null
void deallocate(void* p);

// new (HeapTag{}) T(...) creates an object in the graphics heap, and frees the memory again when the constructor throws.
struct HeapTag {};

struct EngineDelete {
    template <class T> void operator()(T* p) const noexcept { p->~T(); deallocate(p); }
};
template <class T> using Owned = std::unique_ptr<T, EngineDelete>;

// A class returned by a free function: the function gets the address of the result as first parameter (see
// docs/MATCHING.md).
template <class T> struct Returned {
    template <class F> explicit Returned(F call) { call(&value); }
    ~Returned() { value.~T(); }
    union { T value; };
};

}  // namespace engine

inline void* operator new(size_t size, engine::HeapTag) {
    engine::Graphics& graphics = engine::Graphics::instance();
    graphics.mHeap->setGroup(0);
    return graphics.mHeap->alloc(size, 8);
}
void operator delete(void* p, engine::HeapTag) noexcept;    // 0xff11b0

