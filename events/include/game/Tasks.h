#pragma once
#include <atomic>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <unordered_set>
#include "engine/Signal.h"
#include "event/EventArgs.h"

// Functions that are called later, one queue for each thread.
class LaterQueue {
public:
    LaterQueue();   // 0x0fd3490
    ~LaterQueue();  // 0x0fd3600
    static LaterQueue& instance() {
        static thread_local LaterQueue sInstance;
        return sInstance;
    }
    static void add(const std::function<void()>& function);  // 0x003cc80, uses instance() itself

    char _000[0x100];  // size unknown
};

// Reports its end once. Whoever connects after that is told so by the result 0.
class EndSignal : public engine::Signal<void()> {
public:
    EndSignal() : engine::Signal<void()>(cMode_Once) {}
    unsigned connect(const Slot& slot) override;  // 0x00b1730
};

// Work that goes on for several frames. An event action hands its task to the flow, which waits for it.
class Waitable {
public:
    virtual ~Waitable() {}
    virtual engine::SignalBase<void()>::State& ended() = 0;
    virtual bool isDone() = 0;
};
class Skippable {
public:
    virtual ~Skippable() {}
    virtual void skip() = 0;
    virtual bool isSkipped() = 0;
};

// Calls the function at the end of the work, or soon if there is nothing left to wait for.
inline void whenEnded(const std::shared_ptr<Waitable>& work, std::function<void()> function) {
    if (work) {
        if (!work->ended().mSignal->connect(function)) LaterQueue::instance().add(function);
    } else {
        LaterQueue::instance().add(function);
    }
}

namespace event {

class ActionTask : public virtual Waitable, public virtual Skippable {};

class UpdateTask : public virtual Waitable {
public:
    virtual void update() = 0;
};

class SkippableUpdateTask : public virtual UpdateTask, public virtual ActionTask {};  // The class exists, its name is a guess.

// Goes on until a function says that it is done. Another one is called when the player skips it.
class FunctionTask : public SkippableUpdateTask {
public:
    FunctionTask(const std::function<bool()>& isDone, const std::function<void()>& onSkip)
        : mIsDone(isDone), mOnSkip(onSkip), mIsSkipped(false) {}
    ~FunctionTask() override {}
    engine::SignalBase<void()>::State& ended() override { return mDone.mState; }
    bool isDone() override { return !mDone.isUsed(); }
    void update() override {
        std::lock_guard<std::mutex> lock(mMutex);
        if (isDone()) return;
        if (!mIsDone()) return;
        mIsDone = nullptr;
        mOnSkip = nullptr;
        engine::Signal<void()>& done = mDone;
        done.emit();
    }
    void skip() override {
        std::lock_guard<std::mutex> lock(mMutex);
        if (isDone()) return;
        if (isSkipped()) return;
        mIsSkipped = true;
        mOnSkip();
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    std::function<bool()> mIsDone;  // 0x10
    std::function<void()> mOnSkip;  // 0x40
    EndSignal mDone;                // 0x70
    std::atomic<bool> mIsSkipped;   // 0xc8
    std::mutex mMutex;              // 0xd0
};

// Lets the flow wait for work that is updated by somebody else and has no way to be skipped, with a function for that.
class WaitUpdateTask : public virtual UpdateTask, public virtual ActionTask {
public:
    WaitUpdateTask(const std::shared_ptr<UpdateTask>& work, const std::function<void()>& onSkip)
        : mWork(work), mOnSkip(onSkip), mIsSkipped(false) {}
    ~WaitUpdateTask() override {}
    engine::SignalBase<void()>::State& ended() override { return mWork->ended(); }
    bool isDone() override { return mWork->isDone(); }
    void update() override { mWork->update(); }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
        mOnSkip();
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    std::shared_ptr<UpdateTask> mWork;  // 0x08
    std::function<void()> mOnSkip;      // 0x20
    std::atomic<bool> mIsSkipped;       // 0x50
};
std::shared_ptr<WaitUpdateTask> waitFor(const std::shared_ptr<UpdateTask>& work, const std::function<void()>& onSkip);  // 0x00f7760

// Waits for something that has no way to be skipped, with a function for that.
class WaitTask : public ActionTask {
public:
    WaitTask(const std::shared_ptr<Waitable>& work, const std::function<void()>& onSkip)
        : mWork(work), mOnSkip(onSkip), mIsSkipped(false) {}
    ~WaitTask() override {}
    engine::SignalBase<void()>::State& ended() override { return mWork->ended(); }
    bool isDone() override { return mWork->isDone(); }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
        mOnSkip();
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    std::shared_ptr<Waitable> mWork;  // 0x08
    std::function<void()> mOnSkip;    // 0x20
    std::atomic<bool> mIsSkipped;     // 0x50
};
std::shared_ptr<ActionTask> waitFor(const std::shared_ptr<Waitable>& work, const std::function<void()>& onSkip);  // 0x07e57a0

// One task after another. Each step makes the next task; none ends the sequence.
class StepTask final : public ActionTask, public std::enable_shared_from_this<StepTask> {
public:
    using Step = std::function<std::shared_ptr<ActionTask>()>;
    explicit StepTask(Step step) : mIsSkipped(false) { add(step); }
    template <class End>
    StepTask(Step step, End end) : mIsSkipped(false) { add(step, end); }
    void add(Step step) { mSteps.push_back(std::move(step)); }
    template <class End>
    void add(Step step, End end) {
        mSteps.push_back(std::move(step));
        mSteps.push_back(end);
    }
    void start(const std::shared_ptr<ActionTask>& first) {
        mCurrent = first;
        auto self = shared_from_this();
        whenEnded(first, [self] { self->next(); });
    }
    void setCurrent(std::shared_ptr<ActionTask> task) { mCurrent = std::move(task); }
    void next() {
        if (mSteps.empty() || mIsSkipped) {
            finish();
            return;
        }
        Step step = mSteps.front();
        mSteps.pop_front();
        setCurrent(step());
        if (!mCurrent) {
            finish();
            return;
        }
        auto self = shared_from_this();
        whenEnded(mCurrent, [self] { self->next(); });
    }
    void finish() {
        mSteps.clear();
        mCurrent.reset();
        engine::Signal<void()>& done = mDone;
        done.emit();
    }

    engine::SignalBase<void()>::State& ended() override { return mDone.mState; }
    bool isDone() override { return !mDone.isUsed(); }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
        if (mCurrent) mCurrent->skip();
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    std::deque<Step> mSteps;               // 0x18
    std::shared_ptr<ActionTask> mCurrent;  // 0x48
    EndSignal mDone;                       // 0x58
    std::atomic<bool> mIsSkipped;          // 0xb0
};

// Runs `step` after `first`; the handlers pass a second step that makes no task. Every use has its own copy of all this,
// because the types of the functions are local to the caller.
template <class End>
std::shared_ptr<ActionTask> runAfter(const std::shared_ptr<ActionTask>& first, const StepTask::Step& step, End end) {
    auto task = std::make_shared<StepTask>(step, end);
    task->start(first);
    return task;
}

inline std::shared_ptr<ActionTask> runAfter(const std::shared_ptr<ActionTask>& first, StepTask::Step step) {
    auto task = std::make_shared<StepTask>(step);
    task->start(first);
    return task;
}

}  // namespace event

class TaskOwner;  // unknown

// What a task was added with.
struct TaskOptions {
    std::shared_ptr<TaskOwner> mOwner;  // always empty in the callers seen so far
    ore::StringView mName;         // for example "GameStateFactory::Create()"
};

// Calls all tasks once per frame, the ones with the lowest order first. What others ask for in the meantime waits until all
// were called.
class TaskManager {
public:
    struct Task {
        TaskOptions mOptions;                     // 0x00
        std::shared_ptr<event::UpdateTask> mTask;  // 0x20
    };
    using Tasks = std::multimap<int, Task>;

    std::shared_ptr<event::FunctionTask> wait(const std::function<bool()>& isDone, const std::function<void()>& onEnd,
                                              int order, const TaskOptions& options);  // 0x00b03a0, in its own file
    bool add(const std::shared_ptr<event::UpdateTask>& task, int order, const TaskOptions& options);  // 0x0fcffd0
    void remove(const std::shared_ptr<event::UpdateTask>& task);                                      // 0x0fd17b0
    void clear();                                                                                     // 0x0fd1dc0
    void update();                                                                                    // 0x0fd2080

private:
    struct Command {
        enum Kind { cKind_Add, cKind_Remove, cKind_Clear, cKind_SetOrder };
        Kind mKind;
        Task mTask;
        int mOrder;
    };

    Tasks::iterator find(const std::shared_ptr<event::UpdateTask>& task);  // 0x0fd1b00
    static void tell(engine::Signal<void(const Task&)>& signal, const Task& task) { signal.emit(task); }
    void insert(int order, const Task& task) {
        mTasks.emplace(order, task);
        tell(mAdded, task);
    }
    void applyRemove(const Task& task);          // 0x0fd2c00
    void applyClear();                           // 0x0fd2c60
    void applyOrder(int order, const Task& task);  // 0x0fd2cd0

    Tasks mTasks;                                    // 0x000
    std::deque<Command> mCommands;                   // 0x018
    std::unordered_set<event::UpdateTask*> mKnown;   // 0x048
    std::recursive_mutex mMutex;                     // 0x070
    int mUpdateCount;                                // 0x090
    engine::Signal<void(const Task&)> mAdded;        // 0x098
    engine::Signal<void(const Task&)> mRemoved;      // 0x0f0
    bool mIsApplying;                                // 0x148
};
static_assert(sizeof(TaskManager) == 0x150, "size");
