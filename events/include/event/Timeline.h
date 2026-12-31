#pragma once
#include <functional>
#include <memory>
#include "game/Tasks.h"
#include "util/StringView.h"

// Placeholder names: the timelines (event/tl/*.bfevfl) that events play.
namespace event {

// Something that is being loaded. It hands out a class by value when it is done (which one is a guess).
class LoadTask : public virtual Waitable {
public:
    virtual std::shared_ptr<void> result() = 0;
};
// The class exists, its name is a guess.
class SkippableLoadTask : public virtual LoadTask, public virtual ActionTask {};

// Lets the flow wait for it, as WaitUpdateTask does for work.
class WaitLoadTask : public SkippableLoadTask {
public:
    WaitLoadTask(const std::shared_ptr<LoadTask>& work, const std::function<void()>& onSkip)
        : mWork(work), mOnSkip(onSkip), mIsSkipped(false) {}
    ~WaitLoadTask() override {}
    engine::SignalBase<void()>::State& ended() override { return mWork->ended(); }
    bool isDone() override { return mWork->isDone(); }
    std::shared_ptr<void> result() override { return mWork->result(); }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
        mOnSkip();
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    std::shared_ptr<LoadTask> mWork;  // 0x08
    std::function<void()> mOnSkip;    // 0x20
    std::atomic<bool> mIsSkipped;     // 0x50
};
std::shared_ptr<SkippableLoadTask> waitFor(const std::shared_ptr<LoadTask>& work, const std::function<void()>& onSkip);  // 0x0801120

class ResourceTask : public virtual LoadTask {};
class TimelineResource : public virtual ResourceTask {};
class TimelineLoading : public LoadTask {};

struct TimelineHandle {
    // What is left to wait for.
    std::shared_ptr<LoadTask> work() const {
        if (mLoading) return mLoading;
        return mResource;
    }

    std::shared_ptr<class TimelineFile> file() const;  // 0x003d9f0, waits for it

    std::shared_ptr<TimelineLoading> mLoading;    // 0x00, only while it loads
    std::shared_ptr<TimelineResource> mResource;  // 0x10
};
TimelineHandle loadTimeline(const ore::StringView& filename);  // 0x0801060

// Plays it, together with a sound if there is one.
std::shared_ptr<ActionTask> playTimeline(const TimelineHandle& timeline, const ore::StringView& sound, float rate, float volume);  // 0x0802420

}  // namespace event
