#pragma once
#include <functional>
#include <memory>
#include <new>
#include "event/ParamAccessor.h"

namespace event {

struct QueryContext;   // the event's parameter table is embedded at +0x28
class FlowPlayer;

// The running flow, reached through the context of an action.
struct Flow {
    std::shared_ptr<struct FlowOwner> lockOwner() const;  // 0x108c140
};
struct FlowOwner {
    char _000[0x1c0];
    FlowPlayer* mPlayer;  // 0x1c0
};

// A clip of a timeline: an action with a duration.
struct Clip {
    int _00;
    float mDuration;  // 0x04, seconds
};
class FlowRunner;

// Starts with the event's parameter table. The library calls it evfl::ActionArg (include/evfl/Action.h); mRunner is its action_user_data.
struct ActionContext {
    enum Trigger : uint8_t { cTrigger_Normal, cTrigger_Enter, cTrigger_Leave, cTrigger_Oneshot };

    char _00[0x20];
    FlowRunner* const* mRunner;                // 0x20, the first member of something not known yet
    const Flow* mFlow;                         // 0x28
    char _30[8];
    const Clip* mClip;                         // 0x38
    char _40[4];
    int mTrigger;                              // 0x44, a Trigger
};

// Passed to every query handler; the handler's result selects the branch of a switch event.
struct QueryArg {
    evfl::ParamReader params() const {
        return evfl::ParamReader(reinterpret_cast<const char*>(mContext) + 0x28);
    }
    const QueryContext* mContext;
};

class ClipHandle;
struct ActionArg {
    ClipHandle clip() const;  // 0x1088740, empty when the action is not a clip
    ActionContext::Trigger trigger() const { return static_cast<ActionContext::Trigger>(context()->mTrigger); }
    inline std::shared_ptr<FlowRunner> runner() const;

    evfl::ParamReader params() const { return evfl::ParamReader(mContext); }
    const ActionContext* context() const { return static_cast<const ActionContext*>(mContext); }
    const void* mContext;
};

// An action that takes time returns a task the flow waits for; the others return nothing and the flow goes on.
class ActionTask;
using ActionResult = std::shared_ptr<ActionTask>;
ActionResult waitSeconds(float seconds);  // 0x07f3c90

// What a system's resolver returns for a handler name; empty when the system has no such handler.
using QueryHandler = std::function<int(const QueryArg&)>;
using ActionHandler = std::function<ActionResult(const ActionArg&)>;

}  // namespace event
