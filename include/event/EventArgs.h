#pragma once
#include <memory>
#include <new>
#include "event/ParamAccessor.h"

namespace event {

struct QueryContext;   // the event's parameter table is embedded at +0x28
struct ActionContext;  // starts with the event's parameter table

// Passed to every query handler; the handler's result selects the branch of a switch event.
struct QueryArg {
    evfl::ParamAccessor params() const {
        return evfl::ParamAccessor(reinterpret_cast<const evfl::ResParams*>(reinterpret_cast<const char*>(mContext) + 0x28));
    }
    const QueryContext* mContext;
};

struct ActionArg {
    evfl::ParamAccessor params() const { return evfl::ParamAccessor(reinterpret_cast<const evfl::ResParams*>(mContext)); }
    const ActionContext* mContext;
};

// An action that takes time returns a task the flow waits for; the others return nothing and the flow goes on.
class ActionTask;
using ActionResult = std::shared_ptr<ActionTask>;
inline void finishImmediately(ActionResult* out) { new (out) ActionResult(); }

}  // namespace event
