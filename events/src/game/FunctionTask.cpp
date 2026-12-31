// The task that goes on until a function says that it is done.
#include "game/Tasks.h"

namespace {

// The game makes it as a class of its own that adds nothing. The name is a guess.
class NewFunctionTask final : public event::FunctionTask {
public:
    using event::FunctionTask::FunctionTask;
};

}  // namespace

// 0x00b03a0 _ZN11TaskManager4waitERKNSt3__18functionIFbvEEERKNS1_IFvvEEEiRK11TaskOptions
std::shared_ptr<event::FunctionTask> TaskManager::wait(const std::function<bool()>& isDone, const std::function<void()>& onSkip,
                                                       int order, const TaskOptions& options) {
    auto task = std::make_shared<NewFunctionTask>(isDone, onSkip);
    add(task, order, options);
    return task;
}

// 0x00b0550 _ZN5event12FunctionTaskC2ERKNSt3__18functionIFbvEEERKNS2_IFvvEEE
// 0x00b07c0 _ZN5event12FunctionTask5endedEv
// 0x00b07d0 _ZN5event12FunctionTask6isDoneEv
// 0x00b07f0 _ZN5event12FunctionTask6updateEv
// 0x00b0900 _ZN5event12FunctionTask4skipEv
// 0x00b09c0 _ZN5event12FunctionTask9isSkippedEv
// 0x00b0a30 _ZTv0_n32_N5event12FunctionTask4skipEv
// 0x00b0a40 _ZTv0_n40_N5event12FunctionTask9isSkippedEv
// 0x00b0a60 _ZN5event12FunctionTaskD2Ev
// 0x00b0780 _ZN12_GLOBAL__N_115NewFunctionTaskD1Ev
// 0x00b0790 _ZN12_GLOBAL__N_115NewFunctionTaskD0Ev
// 0x00b09d0 _ZTv0_n24_N12_GLOBAL__N_115NewFunctionTaskD1Ev
// 0x00b09f0 _ZTv0_n24_N12_GLOBAL__N_115NewFunctionTaskD0Ev
// 0x00b2580 _ZNSt3__120__shared_ptr_emplaceIN12_GLOBAL__N_115NewFunctionTaskENS_9allocatorIS2_EEED2Ev
// 0x00b25c0 _ZNSt3__120__shared_ptr_emplaceIN12_GLOBAL__N_115NewFunctionTaskENS_9allocatorIS2_EEED0Ev
