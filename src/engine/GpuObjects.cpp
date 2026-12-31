// build: lto GpuObject.cpp
// The objects of the graphics side that are counted, and the list of them.
#include "engine/WorkQueue.h"
#include "engine/GpuObjects.h"
#include "engine/GraphicsResources.h"

#define USED __attribute__((used))      // called from other files

// Used in other files too, which is why it stays a function.
extern template void std::deque<std::function<void()>>::__add_back_capacity();

namespace engine {

// 0x0fe2970 _ZN6engine10GpuObjectsC2Ev
USED GpuObjects::GpuObjects() noexcept {
    mObjects.clear();
    mUnused.clear();
}

// 0x0fe2a10 _ZN6engine10GpuObjectsD2Ev
USED GpuObjects::~GpuObjects() {}

// 0x0fe29d0 _ZN6engine16ManagedSingletonINS_10GpuObjectsEE7destroyEPS1_
// 0x0fe29e0 _ZN6engine16ManagedSingletonINS_10GpuObjectsEE6removeEPS1_
template USED void ManagedSingleton<GpuObjects>::destroy(GpuObjects* p);

// 0x0fe2af0 _ZNSt3__110__list_impIN6engine6GpuPtrINS1_9GpuObjectEEENS_9allocatorIS4_EEE5clearEv
// 0x0fe2a50 _ZNSt3__110__list_impIN6engine10GpuObjects6UnusedENS_9allocatorIS3_EEE5clearEv

// The work is done by a thread of its own.
// 0x0fe2b90 _ZN6engine10GpuObjects7collectEb
// 0x0fe31e0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine10GpuObjects7collectEbE3$_0JEEENS_9allocatorIS5_EEFvvEEclEv
USED void GpuObjects::collect(bool wait) {
    ThreadPool& threads = reinterpret_cast<ThreadPool&>(Graphics::instance().mResources->mUnknown8508);
    std::future<void> done = threads.enqueue([this] {
        std::lock_guard<std::mutex> collecting(mCollecting);
        for (auto it = mUnused.begin(); it != mUnused.end();) {
            if (--it->mRounds <= 0) it = mUnused.erase(it);
            else ++it;
        }
        {
            std::lock_guard<std::mutex> lock(mMutex);
            mObjects.splice(mObjects.end(), mNewObjects);
        }
        for (auto it = mObjects.begin(); it != mObjects.end();) {
            if (it->mObject->getReferences() == 1) {
                mUnused.push_back(Unused{*it, 1});
                it = mObjects.erase(it);
            } else {
                ++it;
            }
        }
    });
    if (wait) done.get();
}

}  // namespace engine
