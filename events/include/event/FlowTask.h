#pragma once
#include <memory>
#include "event/EventSystem.h"
#include "event/FlowRun.h"
#include "event/TimelinePlayer.h"

// Placeholder names: how an event flow (a .bfevfl file) is run by other code.
namespace event {

struct FlowChart;
// A flow inside its file.
struct FlowRef {
    std::shared_ptr<TimelineData> mFile;  // 0x00
    const FlowChart* mFlow;               // 0x10
};

// All flows of a file, like TimelineRange.
class FlowRange {
public:
    class Iterator {
    public:
        FlowRef operator*() const noexcept { return mGet(mIndex); }
        Iterator& operator+=(ptrdiff_t count) {
            mIndex += count;
            return *this;
        }
        friend Iterator operator+(Iterator it, ptrdiff_t count) { return it += count; }

    private:
        ptrdiff_t mIndex;                        // 0x00
        std::function<FlowRef(ptrdiff_t)> mGet;  // 0x10
    };

    Iterator begin() const { return mBegin; }
    FlowRef front() const { return *(mBegin + 0); }  // 0x080d000

private:
    Iterator mBegin;  // 0x00
    Iterator mEnd;    // 0x40
};
FlowRange listFlows(const TimelineData* data);  // 0x10a7fc0

std::shared_ptr<FlowRun> prepareFlow(const FlowRef& flow, const ore::StringView& entryPoint);  // 0x10925c0
void connectActors(evfl::ActorBindings* bindings, const std::shared_ptr<FlowRun>& run);        // 0x1089340

void registerDialog(evfl::ActorBindings* bindings, const ore::StringView& name);  // 0x080e9f0

}  // namespace event
