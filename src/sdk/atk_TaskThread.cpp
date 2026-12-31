// nn::atk::detail::TaskThread: the thread that does the tasks. The name comes from a string of the game.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Task.h"
namespace nn { namespace atk { namespace detail {
inline void TaskThread::Destroy() {
    if (!isCreated) return;
    isFinished = true; TaskManager::GetInstance().CancelWaitTask(); thread.WaitForExit(); thread.Release(); isCreated = false;
}
// 0x1109500 _ZN2nn3atk6detail10TaskThread6CreateEiPvmiii
bool TaskThread::Create(int priority, void* stack, size_t stackSize, int idealCore, int coreMask, int kind) {
    if (isCreated) Destroy();
    isFinished = false;
    fnd::Thread::RunArgsBase args;
    args.name = "nn::atk::detail::TaskThread";
    args.stack = stack;
    args.stackSize = stackSize;
    args.idealCore = idealCore;
    args.coreMask = coreMask;
    args.priorityKind = kind;
    args.priority = priority;
    args.param = nullptr;
    args.handler = this;
    if (!thread.Run(args)) return false;
    priorityKind = kind; isCreated = true; return true;
}
// 0x1109650 _ZN2nn3atk6detail10TaskThread11GetInstanceEv
TaskThread& TaskThread::GetInstance() { static TaskThread instance; return instance; }
} } }
