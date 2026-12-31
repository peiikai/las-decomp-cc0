// build: lto GpuBuffer.cpp
// flags: -g
// level: O3
// The end of a frame: waits for the GPU, does the work left for the game's thread and goes on to the other frame.
#include "engine/WorkQueue.h"
#include "engine/GraphicsResources.h"

#define USED __attribute__((used))      // called from other files

namespace nn { namespace gfx {
struct TimestampBuffer { uint64_t mValue, mCounter; };
long getValue(const TimestampBuffer* buffer) noexcept;          // 0x113e5f0
TimeSpan getDuration(long start, long end) noexcept;            // 0x113e600
}}  // namespace nn::gfx

namespace engine {

static inline void updateGpuTime(GraphicsResources* self) {
    if (self->mDrawnFrames < 2) return;
    const nn::gfx::TimestampBuffer* times = self->mTimes->map<nn::gfx::TimestampBuffer>(self->mFrame);
    long start = nn::gfx::getValue(&times[0]);
    self->mGpuTime = nn::gfx::getDuration(start, nn::gfx::getValue(&times[1]));
    self->mTimes->unmapUnchanged();
}

// 0x0fda550 _ZNSt3__16vectorINS_6futureIvEENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
USED void use(std::vector<std::future<void>>& waits, std::future<void>& wait) { waits.push_back(std::move(wait)); }

// 0x101f8f0 _ZN6engine17GraphicsResources12advanceFrameEv
// 0x1020230 _ZN6engine10ThreadPool7enqueueIZNS_17GraphicsResources12advanceFrameEvE3$_0EENSt3__16futureIvEEOT_
USED void GraphicsResources::advanceFrame() {
    int drawn = mDrawnFrames;
    int& last = mLastFrame;
    if (drawn >= 1) mScreen.waitForDrawing(last);
    {
        std::vector<std::future<void>> waits;
        {
            std::lock_guard<std::recursive_mutex> lock(mCallbackMutex);
            std::vector<Callback> callbacks = mCallbacks;
            for (Callback callback : callbacks) {
                if (!callback.mUnknown4) {
                    std::future<void> wait = reinterpret_cast<ThreadPool&>(mUnknown83e0).enqueue([callback] { callback.mFunction(); });
                    waits.push_back(std::move(wait));
                }
            }
            for (Callback callback : callbacks) {
                if (callback.mUnknown4) callback.mFunction();
            }
        }
        for (std::future<void>& wait : waits) wait.get();
    }
    mScreen.waitForPicture(mFrame);
    mScreenEvent.wait();
    last = mFrame;
    mFrame = 1 - mFrame;
    updateGpuTime(this);
    mDrawnFrames++;
}

}  // namespace engine
