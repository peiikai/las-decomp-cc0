// A flow while it runs.
#include "event/FlowRun.h"

namespace event {

// 0x1090b10 _ZN5event7runFlowEPNS_7FlowRunER11TaskManagerRKNSt3__110shared_ptrINS_12FlowUserDataEEE
// 0x10911a0 _ZNSt3__110__function6__funcIZN5event7runFlowEPNS2_7FlowRunER11TaskManagerRKNS_10shared_ptrINS2_12FlowUserDataEEEE3$_1NS_9allocatorISC_EEFvvEEclEv
// 0x1091540 _ZNSt3__110__function6__funcIZN5event7runFlowEPNS2_7FlowRunER11TaskManagerRKNS_10shared_ptrINS2_12FlowUserDataEEEE3$_0NS_9allocatorISC_EEFbvEEclEv
std::shared_ptr<SkippableUpdateTask> runFlow(FlowRun* run, TaskManager& tasks, const std::shared_ptr<FlowUserData>& data) {
    std::shared_ptr<FlowRun> self = run->shared_from_this();
    run->mUserData = data;
    run->mContext.Start(data.get());
    return tasks.wait(
        [self] {
            if (self->mContext.IsActive()) return false;
            return self->finishTasks();
        },
        [self] { self->skip(); }, false, TaskOptions{nullptr, "FlowchartContext:Run()"});
}

// 0x10911b0 _ZN5event7FlowRun4skipEv
void FlowRun::skip() {
    if (mIsSkipped || nodeCount() == 0) return;
    mIsSkipped = true;
    mUserData.reset();
    mContext.Clear();
    for (std::shared_ptr<ActionTask> task : mTasks) task->skip();
}

// 0x1091570 _ZN5event7FlowRun11finishTasksEv
bool FlowRun::finishTasks() {
    while (!mTasks.empty()) {
        auto it = mTasks.begin();
        std::shared_ptr<ActionTask> task = *it;
        if (!task->isSkipped()) task->skip();
        if (!task->isDone()) return false;
        mTasks.erase(it);
    }
    return true;
}

}  // namespace event
