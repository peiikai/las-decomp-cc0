// level: O3
// flags: -g
// Calls the tasks of the game once per frame.
#include "game/Tasks.h"

// Calls a function at the end of the block.
class Finally {
public:
    explicit Finally(std::function<void()> function) : mFunction(std::move(function)) {}
    ~Finally() { mFunction(); }

private:
    std::function<void()> mFunction;
};

// 0x0fcffd0 _ZN11TaskManager3addERKNSt3__110shared_ptrIN5event10UpdateTaskEEEiRK11TaskOptions
bool TaskManager::add(const std::shared_ptr<event::UpdateTask>& task, int order, const TaskOptions& options) {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    if (!task || mKnown.count(task.get()) || task->isDone()) return false;
    mKnown.insert(task.get());
    if (mIsApplying || mUpdateCount > 0) {
        Command command;
        command.mKind = Command::cKind_Add;
        command.mTask.mTask = task;
        command.mTask.mOptions = options;
        command.mOrder = order;
        mCommands.push_back(std::move(command));
    } else {
        Task entry;
        entry.mTask = task;
        entry.mOptions = options;
        insert(order, entry);
    }
    return true;
}

// 0x0fd0790 _ZNSt3__112__hash_tableIPN5event10UpdateTaskENS_4hashIS3_EENS_8equal_toIS3_EENS_9allocatorIS3_EEE4findIS3_EENS_15__hash_iteratorIPNS_11__hash_nodeIS3_PvEEEERKT_
// 0x0fd08c0 _ZNSt3__15dequeIN11TaskManager7CommandENS_9allocatorIS2_EEE9push_backEOS2_
// 0x0fd1520 _ZNSt3__112__hash_tableIPN5event10UpdateTaskENS_4hashIS3_EENS_8equal_toIS3_EENS_9allocatorIS3_EEE8__rehashEm
// 0x0fd1fb0 _ZNSt3__112__hash_tableIPN5event10UpdateTaskENS_4hashIS3_EENS_8equal_toIS3_EENS_9allocatorIS3_EEE5clearEv

// 0x0fd17b0 _ZN11TaskManager6removeERKNSt3__110shared_ptrIN5event10UpdateTaskEEE
void TaskManager::remove(const std::shared_ptr<event::UpdateTask>& task) {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    if (!task || !mKnown.count(task.get())) return;
    mKnown.erase(task.get());
    if (mIsApplying || mUpdateCount > 0) {
        Command command;
        command.mKind = Command::cKind_Remove;
        command.mTask.mTask = task;
        command.mOrder = 0;
        mCommands.push_back(std::move(command));
    } else {
        auto it = find(task);
        if (it != mTasks.end()) {
            tell(mRemoved, it->second);
            mTasks.erase(it);
        }
    }
}

// 0x0fd1b00 _ZN11TaskManager4findERKNSt3__110shared_ptrIN5event10UpdateTaskEEE
TaskManager::Tasks::iterator TaskManager::find(const std::shared_ptr<event::UpdateTask>& task) {
    return std::find_if(mTasks.begin(), mTasks.end(), [&task](std::pair<int, Task> entry) { return entry.second.mTask == task; });
}

// 0x0fd1c80 _ZNSt3__16__treeINS_12__value_typeIiN11TaskManager4TaskEEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE5eraseENS_21__tree_const_iteratorIS4_PNS_11__tree_nodeIS4_PvEElEE

// 0x0fd1dc0 _ZN11TaskManager5clearEv
void TaskManager::clear() {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    mKnown.clear();
    if (mIsApplying || mUpdateCount > 0) {
        Command command;
        command.mKind = Command::cKind_Clear;
        command.mOrder = 0;
        command.mTask.mTask = nullptr;
        mCommands.push_back(std::move(command));
    } else {
        auto it = mTasks.begin(), end = mTasks.end();
        engine::Signal<void(const Task&)>& removed = mRemoved;
        while (it != end) {
            removed.emit(it->second);
            it = mTasks.erase(it);
        }
    }
}

// 0x0fd26a0 _ZNSt3__110__function6__funcIZN11TaskManager6updateEvE3$_1NS_9allocatorIS3_EEFvvEEclEv
// 0x0fd2fd0 _ZNSt3__110__function6__funcIZZN11TaskManager6updateEvENK3$_1clEvEUlvE_NS_9allocatorIS4_EEFvvEEclEv
// 0x0fd2080 _ZN11TaskManager6updateEv
void TaskManager::update() {
    {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        ++mUpdateCount;
    }
    Finally end([this] {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        if (--mUpdateCount > 0) return;
        mIsApplying = true;
        Finally end([this] { mIsApplying = false; });
        while (!mCommands.empty()) {
            Command command = mCommands.front();
            mCommands.pop_front();
            switch (command.mKind) {
            case Command::cKind_Add:
                insert(command.mOrder, command.mTask);
                break;
            case Command::cKind_Remove:
                applyRemove(command.mTask);
                break;
            case Command::cKind_Clear:
                applyClear();
                break;
            case Command::cKind_SetOrder:
                applyOrder(command.mOrder, command.mTask);
                break;
            }
        }
    });
    for (auto it = mTasks.begin(); it != mTasks.end();) {
        std::shared_ptr<event::UpdateTask> task = it->second.mTask;
        if (!task->isDone()) {
            task->update();
            if (!task->isDone()) {
                ++it;
                continue;
            }
        }
        Task entry = it->second;
        it = mTasks.erase(it);
        mKnown.erase(task.get());
        tell(mRemoved, entry);
    }
}

// 0x0fd2c00 _ZN11TaskManager11applyRemoveERKNS_4TaskE
void TaskManager::applyRemove(const Task& task) {
    auto it = find(task.mTask);
    if (it == mTasks.end()) return;
    tell(mRemoved, it->second);
    mTasks.erase(it);
}

// 0x0fd2c60 _ZN11TaskManager10applyClearEv
void TaskManager::applyClear() {
    for (auto it = mTasks.begin(); it != mTasks.end();) {
        tell(mRemoved, it->second);
        it = mTasks.erase(it);
    }
}

// 0x0fd2cd0 _ZN11TaskManager10applyOrderEiRKNS_4TaskE
void TaskManager::applyOrder(int order, const Task& task) {
    auto it = find(task.mTask);
    if (it == mTasks.end()) return;
    Task entry = it->second;
    mTasks.erase(it);
    mTasks.emplace(order, entry);
}
