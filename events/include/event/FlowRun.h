#pragma once
#include <evfl/Flowchart.h>
#include <memory>
#include <unordered_set>
#include "game/Tasks.h"

// A flow (.bfevfl) while it runs. All names here are guesses; the library's part is evfl::FlowchartContext.
namespace event {

struct FlowUserDataOwner {
    virtual ~FlowUserDataOwner();
    void* _08;
};
class FlowUserData : public FlowUserDataOwner, public evfl::MetaDataPack {};

class FlowRun : public std::enable_shared_from_this<FlowRun> {
public:
    void skip();         // 0x10911b0
    int nodeCount() const { return mContext.GetNodeCount(); }
    bool finishTasks();  // 0x1091570

    std::shared_ptr<void> mFile;                             // 0x010
    evfl::FlowchartContext mContext;                         // 0x020
    char _0b8[0x50];
    std::shared_ptr<FlowUserData> mUserData;                 // 0x108
    char _118[0x70];
    std::unordered_set<std::shared_ptr<ActionTask>> mTasks;  // 0x188
    char _1b0[8];
    bool mIsSkipped;                                         // 0x1b8
    void* _1c0;
};
static_assert(offsetof(FlowRun, mUserData) == 0x108 && offsetof(FlowRun, mIsSkipped) == 0x1b8 && sizeof(FlowRun) == 0x1c8, "offset");

// Starts the flow and returns a task that ends with it.
std::shared_ptr<SkippableUpdateTask> runFlow(FlowRun* run, TaskManager& tasks, const std::shared_ptr<FlowUserData>& data);  // 0x1090b10

}  // namespace event
