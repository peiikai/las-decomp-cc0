#pragma once
// What the graphics system sets up once per game. All names are ours.
#include <arm_neon.h>
#include <stddef.h>
#include <stdint.h>
#include <functional>
#include <memory>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <vector>
#include "engine/GraphicsStates.h"

#include "engine/CommandBuffer.h"
#include "engine/UniformBlock.h"

namespace nn { namespace os {
void FinalizeMutex(void* mutex) noexcept;
struct LightEventType { uint8_t mData[0xc]; };
void ClearLightEvent(LightEventType* event);
void WaitLightEvent(LightEventType* event);
}}

namespace nn { namespace gfx { void wait(Fence* fence, long nanoseconds) noexcept; }}   // 0x11474a0, Fence::Sync

namespace engine {

// Hands out parts of a block of GPU memory.
struct MemoryAllocator {        // size 0x68
    MemoryAllocator() noexcept;     // 0x11487b0
    ~MemoryAllocator() { nn::os::FinalizeMutex(&mData[3]); }
    ptrdiff_t allocate(size_t size, size_t alignment) noexcept;     // 0x1148880
    void free(ptrdiff_t offset) noexcept;                           // 0x1148900
    uint64_t mData[13];             // with a mutex of the system at +0x18
};
struct MemoryPool {             // size 0x1d0
    ~MemoryPool();                  // 0xfe0c20
    ptrdiff_t allocate(size_t size, size_t alignment) noexcept {
        std::lock_guard<std::mutex> lock(mMutex);
        return mAllocator.allocate(size, alignment);
    }
    void free(ptrdiff_t offset) {
        std::lock_guard<std::mutex> lock(mMutex);
        mAllocator.free(offset);
    }
    struct Pool {
        Pool() noexcept;            // 0x1140590
        ~Pool() noexcept;           // 0x11405b0
        uint8_t mData[0x120];
    };
    Pool mPool;
    MemoryAllocator mAllocator;     // +0x120
    void* mUnknown188 = nullptr;
    void* mUnknown190 = nullptr;
    uint64_t mUnknown198;
    void* mUnknown1a0 = nullptr;
    std::mutex mMutex;              // +0x1a8
    bool mInitialized = false;      // +0x1c8
};

// Hands out places in a table of descriptors.
struct DescriptorAllocator {    // size 0x58
    DescriptorAllocator() noexcept;     // 0x1148920
    void free(int index) noexcept;      // 0x1148a30
    uint64_t mData[11];
};
struct DescriptorPool {         // size 0x138
    ~DescriptorPool();              // 0x10240f0
    void free(int index) noexcept {
        std::lock_guard<std::mutex> lock(mMutex);
        mAllocator.free(index);
    }
    struct Pool {
        Pool() noexcept;            // 0x11402e0
        uint64_t mData[8];
    };
    int mReserved = 0, mCount = 0;
    Pool mPool;
    DescriptorAllocator mAllocator;     // +0x48
    void* mDevice = nullptr;            // +0xa0
    void* mHeap = nullptr;              // +0xa8
    bool mInitialized = false;          // +0xb0
    std::mutex mUnknownb8[3];
    std::mutex mMutex;                  // +0x118
};

// A command buffer and its memory.
struct CommandList : GpuObject {        // vtable 0x1c34d28, size 0x138
    CommandList() {}
    ~CommandList() noexcept { finalize(); }
    const char* getName() const { return "GfxCommandBuffer"; }
    void destroy();
    void initialize(void* device, const nn::gfx::CommandBufferInfo& info, struct MemoryPool* pool, size_t size, size_t controlSize, BaseHeap* heap);
    void finalize();
    void reset() {
        if (!mInitialized) return;
        mCommands.reset();
        mCommands.addCommandMemory(mPool, mOffset, mSize);
        mCommands.addControlMemory(mControl, mControlSize);
    }
    void begin() { if (mInitialized) mCommands.begin(); }
    void end() { if (mInitialized) mCommands.end(); }
    void setDescriptorPool(const DescriptorPool& pool) { if (mInitialized) nn::gfx::setDescriptorPool(&mCommands, &pool.mPool); }
    void invalidate(int what) { if (mInitialized) nn::gfx::invalidate(&mCommands, what); }
    void flushMemory(int access) { if (mInitialized) nn::gfx::flushMemory(&mCommands, access); }

    nn::gfx::CommandBuffer mCommands;   // +0x10
    ptrdiff_t mOffset = 0;              // +0xf8: memory for the commands
    size_t mSize = 0;
    void* mControl = nullptr;           // +0x108
    size_t mControlSize = 0;
    void* mDevice = nullptr;
    MemoryPool* mPool = nullptr;        // +0x120
    BaseHeap* mHeap = nullptr;
    bool mInitialized = false;                  // +0x130
};

// Memory that is given out from front to back and taken back all at once.
struct FrameHeap {              // size 0x28
    FrameHeap() : mSize(0), mBegin(nullptr), mCurrent(nullptr) {}
    void set(std::shared_ptr<uint8_t> memory, int size) {
        mMemory = memory;
        mBegin = mMemory.get();
        mSize = size;
        mCurrent = mBegin;
    }
    void reset() { set(mMemory, mSize); }
    int mSize;
    std::shared_ptr<uint8_t> mMemory;   // +0x08
    uint8_t* mBegin;                    // +0x18
    uint8_t* mCurrent;                  // +0x20
};

// The pictures the screen shows in turn.
struct ScanBuffers {            // size 0x650
    void acquire(int* index, int frame) { *index = -1; nn::gfx::acquire(mSwapChain, index, mSemaphores, mFences, frame); }
    nn::gfx::Texture* get(int index) const { return mTextures[index]; }
    // Both wait for a second at most.
    void waitForDrawing(int frame) { nn::gfx::wait(&mDrawFences[frame], 1000000000); }
    void waitForPicture(int frame) { nn::gfx::wait(&mFences[frame], 1000000000); }
    nn::gfx::SwapChain mSwapChain;
    void* mViews = nullptr;             // +0x628
    nn::gfx::Texture** mTextures = nullptr;         // +0x630
    nn::gfx::Fence* mFences = nullptr;              // +0x638: per frame
    nn::gfx::Fence* mDrawFences = nullptr;          // +0x640: per frame, reached when the GPU is done
    nn::gfx::Semaphore* mSemaphores = nullptr;      // +0x648: per frame
};

// A window the game draws to, and the list of them. What we know of their classes.
class Window {
public:
    virtual void unknown00();
    virtual void unknown01();
    virtual void unknown02();
    virtual void unknown03();
    virtual void unknown04();
    virtual void unknown05();
    virtual void unknown06();
    virtual void unknown07();
    virtual void unknown08();
    virtual void unknown09();
    virtual void unknown0a();
    virtual void unknown0b();
    virtual void unknown0c();
    virtual void unknown0d();
    virtual void unknown0e();
    virtual void unknown0f();
    virtual void unknown10();
    virtual void resize(size_t width, size_t height);       // vtable +0x88
};
class WindowList {
public:
    virtual void unknown00();
    virtual void unknown01();
    virtual void unknown02();
    virtual void unknown03();
    virtual void unknown04();
    virtual void unknown05();
    virtual void unknown06();
    virtual void unknown07();
    virtual void unknown08();
    virtual void unknown09();
    virtual void unknown0a();
    virtual void unknown0b();
    virtual void unknown0c();
    virtual std::weak_ptr<Window> get(int i);               // vtable +0x68
    virtual int getCount() const;
};

// A thread with a priority and a stack of its own, and what makes the threads of a pool.
struct WorkThread {             // size 0x10
    WorkThread(int priority, size_t stackSize, const std::function<void()>& function);     // 0x81b0
    ~WorkThread();
    void* mThread;
    void* mStack;
};
using MakeThread = std::function<WorkThread(int index, const std::function<void()>& function)>;

// The members of these are in CallList.h and WorkQueue.h.
struct DrawCallsStorage {       // size 0xf8
    explicit DrawCallsStorage(MakeThread make);      // 0x1016880
    ~DrawCallsStorage();                                    // 0x1016c00
    uint64_t mData[31];
};
struct SetupCallsStorage {
    explicit SetupCallsStorage(MakeThread make);     // 0x1016a00
    ~SetupCallsStorage();                                   // 0x1016bc0
    uint64_t mData[31];
};
struct ThreadPoolStorage {      // size 0x78
    ThreadPoolStorage(int threads, MakeThread make);     // 0x8700
    ~ThreadPoolStorage();                                       // 0x7b80
    uint64_t mData[15];
};
// Something found by a name.
struct NamedObjects {           // size 0x48
    struct Map {
        ~Map();                 // 0xfe1150
        uint64_t mData[5];
    };
    NamedObjects();             // 0xfe1100
    Map mObjects;
    std::recursive_mutex mMutex;    // +0x28
};

class ScreenThread {
public:
    virtual ~ScreenThread();
};

// Numbers the GPU counts.
struct QueryBuffer : GpuBuffer {        // vtable 0x1c46ce8
    QueryBuffer() {}
    ~QueryBuffer() { finalize(); }
    void finalize() {}
    const char* getName() const { return "QueryBuffer"; }
    void destroy();
};

// Gives a block of the heap back.
struct HeapDeleter {
    void operator()(uint8_t* p) const;
    struct GraphicsResources* mResources;
};
// Tells when the screen has shown a picture.
struct ScreenEvent {            // size 0x50
    void initialize(struct GraphicsResources* resources);      // 0x10411a0
    void finalize() noexcept;                                           // 0x1041150
    ~ScreenEvent() { finalize(); }
    void wait() {
        if (!mInitialized) return;
        nn::os::ClearLightEvent(&mShown);
        nn::os::WaitLightEvent(&mShown);
    }
    volatile bool mStop = false;
    bool mInitialized = false;
    uint8_t mUnknown2[0x36];
    nn::os::LightEventType mShown;      // +0x38
    int mUnknown44 = 0;
    std::unique_ptr<class ScreenThread> mThread;        // +0x48
};
// The sizes a game asks for.
struct GraphicsConfig {
    int mWidth, mHeight;
    bool mHasColor, mHasDepth;  // +0x08
    uint8_t mUnknownA[6];
    struct { int mSize, mUnknown4; } mMemory[6];    // +0x10: commands, render targets, constants, shaders, data, others
    int mSlots[3];              // +0x40
    int mFrameCount;            // +0x4c
    int mScanBufferCount;       // +0x50
    int mScanBufferFormat;      // +0x54
    size_t mCommandSize;        // +0x58
    size_t mControlSize;        // +0x60
    size_t mHeapSize;           // +0x68: memory for one frame
    int mScratchSize;           // +0x70
    uint8_t mUnknown74[4];
    int mColorFormat;           // +0x78
    int mDepthFormat;           // +0x7c
    int mDebug;                 // +0x80
};

struct GraphicsResources {      // size 0x8640
    GraphicsResources();            // 0x1015980
    ~GraphicsResources();           // 0x1017270
    // Something to be done later, found again by its number.
    struct Callback {           // size 0x40
        int mId;
        bool mUnknown4;
        std::function<void()> mFunction;        // +0x10
    };
    void removeCallback(int id);    // 0x10212c0
    struct FrameCallback {      // size 0x40
        __attribute__((noinline)) FrameCallback(const FrameCallback& other) : mId(other.mId), mFunction(other.mFunction) {}   // 0x101d3e0
        int mId;
        std::function<void()> mFunction;        // +0x10
    };

    void initialize(const GraphicsConfig& config, void* device, class BaseHeap* heap) noexcept;     // 0x1019590
    void finalize() noexcept;       // 0x10175b0
    void clearCommandLists();       // 0x1017bb0
    void closeDevice();             // 0x1017c60
    void closeDisplay();            // 0x1017c30
    void openDisplay() noexcept;                                       // 0x1019c00
    void initializeDevice(const GraphicsConfig& config);       // 0x1019c30
    void createCommandLists(const GraphicsConfig& config);              // 0x1019d90
    void setScratchSize(int size);                             // 0x1019f20
    void addDrawCalls();            // 0x1019f90
    void removeDrawCalls();         // 0x1017b40
    void drawFrame(class GraphicsFrame* frame);                     // part of 0x101c2d0
    void setUpFrame(class CommandBuffer* commands);                 // part of 0x101a5c0

    nn::TimeSpan recordFrame(class GraphicsFrame* frame);           // 0x101de40: how long it waited for the screen
    void advanceFrame();                                            // 0x101f8f0
    void resizeScratch(int frame) noexcept;                         // 0x101f800
    inline void setScratch(nn::gfx::CommandBuffer* commands, int frame) noexcept;
    inline void writeTime(int frame, size_t offset);

    // The names of the blocks are in the game.
    enum Memory { cMemory_CommandBuffer, cMemory_RenderTarget, cMemory_ConstantBuffer, cMemory_Shader, cMemory_Data, cMemory_Others };
    enum Slots { cSlots_Buffer, cSlots_Texture, cSlots_Sampler };
    enum Mode { cMode_Handheld, cMode_Docked };
    void setMode(int mode, std::weak_ptr<WindowList> windows);          // 0x1023720
    void setDisplaySize(int width, int height);                         // 0x10238c0
    void setScale(int scale, std::weak_ptr<WindowList> windows);        // 0x1023ce0

    void* mDevice = nullptr;        // +0x0000, nn::gfx::Device
    void* mDisplay = nullptr;       // nn::vi::Display
    void* mLayer = nullptr;         // +0x0010
    struct Device {
        Device() noexcept;          // 0x11484a0
        ~Device() noexcept;         // 0x11484c0
        uint8_t mData[0x3018];
    };
    struct Queue {
        Queue() noexcept;           // 0x11449f0
        ~Queue() noexcept;          // 0x1144a10
        uint8_t mData[0x2028];
    };
    alignas(8) Device mOwnDevice;   // +0x0018: used when none is given
    alignas(8) Queue mQueue;        // +0x3030
    alignas(8) ScanBuffers mScreen; // +0x5058
    int mMode = 0;                  // +0x56a8
    struct ViewportState* mViewports[2];     // +0x56b0: in each mode
    PassStates mPassStates;         // +0x56c0
    int mScreenWidth = 0, mScreenHeight = 0;    // +0x6e28: size of the screen's own pictures
    int mWidth = 1920, mHeight = 1080;          // +0x6e30: size of the screen
    struct { int mWidth, mHeight; } mRenderSize[2] = {{1280, 720}, {1920, 1080}};     // +0x6e38: in each mode
    int mScale[2] = {10, 0};        // +0x6e48: how much smaller than full height, in steps of 36 lines
    int mFrameCount = 0;            // +0x6e50: frames in flight
    int mScanBufferCount = 0;       // +0x6e54
    int mScanBuffer = 0;            // +0x6e58: picture of the screen that comes next
    int mFrame = 0;                 // +0x6e5c: which of them is being drawn
    int mLastFrame = 1;             // +0x6e60: the one drawn before
    int mDrawnFrames = 0;           // +0x6e64: since the start
    bool mInitialized = false;      // +0x6e68
    MemoryPool mMemory[6];          // +0x6e70
    DescriptorPool mSlots[6];       // +0x7950
    NamedObjects mUnknown80a0;
    CommandList* getCommandList(int frame) const { return mCommandLists[frame].mObject; }
    std::vector<GpuPtr<CommandList>> mCommandLists;     // +0x80e8: per frame
    void setDefaultColor(class ColorTarget* target) { mDefaultColor = target; }
    void setDefaultDepth(class DepthTarget* target) { mDefaultDepth = target; }
    class ColorTarget* mDefaultColor = nullptr;         // +0x8100: they give the formats
    class DepthTarget* mDefaultDepth = nullptr;         // +0x8108
    float32x4_t mClearColor = {0.3f, 0.3f, 0.3f, 1.0f}; // +0x8110
    nn::gfx::MemoryRange* mScratch = nullptr;   // +0x8120: per frame, part of the block for render targets
    unsigned mScratchSize = 0;                  // +0x8128: size it should have
    int mUnknown812c = 1;
    int mUnknown8130 = 0;
    FrameHeap mFrameHeap;           // +0x8138
    class BaseHeap* mHeap = nullptr;    // +0x8160: for the memory above
    ScreenEvent mScreenEvent;       // +0x8168
    GpuPtr<struct QueryBuffer> mTimes;  // +0x81b8: the GPU writes there when a frame starts and ends
    nn::TimeSpan mGpuTime{};        // +0x81c0: of the last frame
    int mNextSetupCall = 0;         // +0x81c8
    DrawCallsStorage mDrawCalls;    // +0x81d0
    SetupCallsStorage mSetupCalls;  // +0x82c8
    int mNextCallback = 0;          // +0x83c0
    std::vector<Callback> mCallbacks;       // +0x83c8
    ThreadPoolStorage mUnknown83e0;
    std::vector<void*> mUnknown8458;
    std::recursive_mutex mCallbackMutex;    // +0x8470
    ThreadPoolStorage mUnknown8490;
    ThreadPoolStorage mUnknown8508;
    std::vector<FrameCallback> mFrameCallbacks;     // +0x8580
    std::unordered_map<uint64_t, void*> mUnknown8598;
    std::mutex mUnknown85c0;
    std::mutex mTextureMutex;               // +0x85e0
    std::mutex mResizableMutex;             // +0x8600
    std::mutex mCubeMapMutex;               // +0x8620
};

}  // namespace engine
