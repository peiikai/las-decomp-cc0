#pragma once
#include <functional>
#include <memory>
#include <unordered_map>
#include "event/EventArgs.h"

namespace event {

// What the clips of a timeline know about it (class and member names are guesses).
struct Timeline;
struct TimelineState;

// Tells which clip of which running timeline.
class ClipHandle {
public:
    ClipHandle() : mState(nullptr), mClip(nullptr) {}
    ClipHandle(const std::shared_ptr<Timeline>& timeline, TimelineState* state, const Clip* clip)
        : mTimeline(timeline), mState(state), mClip(clip) {}
    ClipHandle(const ClipHandle&) = default;
    ClipHandle(ClipHandle&& other) : mTimeline(std::move(other.mTimeline)), mState(other.mState), mClip(other.mClip) {
        other.mState = nullptr;
        other.mClip = nullptr;
    }
    ClipHandle& operator=(ClipHandle&& other) {
        mTimeline = std::move(other.mTimeline);
        mState = other.mState;
        mClip = other.mClip;
        other.mState = nullptr;
        other.mClip = nullptr;
        return *this;
    }
    void reset();  // 0x10a4c70
    bool operator==(const ClipHandle& other) const { return mClip == other.mClip; }

    std::shared_ptr<Timeline> mTimeline;  // 0x00
    TimelineState* mState;                // 0x10
    const Clip* mClip;                    // 0x18
};

// A clip that is playing, and what is done with it in each frame.
struct RunningClip {
    RunningClip() {}
    RunningClip(const ClipHandle& handle, const std::function<void(float)>& onUpdate) : mHandle(handle), mOnUpdate(onUpdate) {}
    ~RunningClip() {}
    RunningClip& operator=(RunningClip&& other) {
        mHandle = std::move(other.mHandle);
        mOnUpdate = std::move(other.mOnUpdate);
        return *this;
    }
    RunningClip& clear() {
        mHandle.reset();
        mOnUpdate = nullptr;
        return *this;
    }
    ClipHandle mHandle;                    // 0x00
    std::function<void(float)> mOnUpdate;  // 0x20
};

struct ClipHash {
    size_t operator()(const ClipHandle& handle) const { return std::hash<const void*>()(handle.mClip); }
};

// A timeline and how far it is.
struct RunningTimeline {
    std::shared_ptr<Timeline> timeline() const {
        if (mTimeline && mState) return mTimeline;
        return nullptr;
    }
    std::shared_ptr<Timeline> mTimeline;  // 0x00
    TimelineState* mState;                // 0x10
};

// Runs a flow or a timeline (class and member names are guesses).
class FlowRunner : public std::enable_shared_from_this<FlowRunner> {
public:
    // Handles the start or the end of the clip `arg`; `onUpdate` gets the seconds since the start in between.
    void runClip(const ActionArg& arg, const std::function<void()>& onEnter, const std::function<void(float)>& onUpdate,
                 const std::function<void()>& onLeave);  // 0x10a6e60

    std::shared_ptr<Timeline> timeline() const { return mRunning.timeline(); }
    RunningTimeline running() const { return mRunning; }

    RunningTimeline mRunning;  // 0x010
    char _028[0xe8];
    std::unordered_map<ClipHandle, RunningClip, ClipHash> mClips;  // 0x110
};

inline std::shared_ptr<FlowRunner> ActionArg::runner() const { return (*context()->mRunner)->shared_from_this(); }
// Seen inlined in the handlers of timeline clips: the runner is read after the functions are made.
inline void runClip(const std::shared_ptr<FlowRunner>& runner, const ActionArg& arg, const std::function<void()>& onEnter,
                    const std::function<void(float)>& onUpdate, const std::function<void()>& onLeave) {
    runner->runClip(arg, onEnter, onUpdate, onLeave);
}

}  // namespace event
