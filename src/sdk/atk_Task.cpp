// nn::atk::detail: a piece of work and the lists in which it waits. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Task.h"
namespace nn { namespace atk { namespace detail {
namespace { class ScopedLock { public: explicit ScopedLock(os::MutexType& m) : mutex(m) { os::LockMutex(&mutex); } ~ScopedLock() { os::UnlockMutex(&mutex); } os::MutexType& mutex; }; }
// 0x1108dd0 _ZN2nn3atk6detail4TaskC2Ev
Task::Task() : status(Status_Free), id(0) { event.Signal(); }
// The class has a pure virtual function, so its deleting destructor 0x1108e40 is a trap; the game's trap word is not the one that clang writes.
Task::~Task() {}
// 0x1108e50 _ZN2nn3atk6detail11TaskManager11GetInstanceEv
TaskManager& TaskManager::GetInstance() { static TaskManager instance; return instance; }
// 0x1108f70 _ZN2nn3atk6detail11TaskManager10AppendTaskEPNS1_4TaskENS2_8PriorityE
void TaskManager::AppendTask(Task* task, Priority priority) {
    task->event.Clear(); task->status = Task::Status_Append;
    { ScopedLock guard(lock.mutex); list[priority].push_back(*task); }
    os::TrySendMessageQueue(&queue.queue, 0);
}
inline Task* TaskManager::GetNextTask(Priority priority, bool isRemove) {
    ScopedLock guard(lock.mutex);
    if (list[priority].empty()) return nullptr;
    Task& task = *list[priority].begin(); if (isRemove) list[priority].erase(list[priority].begin());
    return &task;
}
// 0x1108ff0 _ZN2nn3atk6detail11TaskManager7PopTaskEv
Task* TaskManager::PopTask() {
    ScopedLock guard(lock.mutex);
    if (Task* task = GetNextTask(Priority_High, true)) return task;
    if (Task* task = GetNextTask(Priority_Middle, true)) return task;
    return GetNextTask(Priority_Low, true);
}
// 0x11090b0 _ZN2nn3atk6detail11TaskManager11GetNextTaskEv
Task* TaskManager::GetNextTask() {
    Task* task = GetNextTask(Priority_High, false);
    if (task == nullptr) task = GetNextTask(Priority_Middle, false);
    if (task == nullptr) task = GetNextTask(Priority_Low, false);
    return task;
}
// 0x11091b0 _ZN2nn3atk6detail11TaskManager10CancelTaskEj
void TaskManager::CancelTask(u32 id) { CancelTaskById(id); }
// 0x11091c0 _ZN2nn3atk6detail11TaskManager14CancelTaskByIdEj
void TaskManager::CancelTaskById(u32 id) {
    ScopedLock guard(lock.mutex);
    for (int i = 0; i < Priority_Count; ++i) for (TaskList::iterator it = list[i].begin(); it != list[i].end();) {
        TaskList::iterator current = it++;
        if (current->GetId() == id) { list[i].erase(current); current->Cancel(); }
    }
}
} } }
