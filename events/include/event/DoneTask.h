#pragma once
#include <memory>
#include "game/Tasks.h"

namespace event {

// Another kind of task with work of its own in every frame. Seen only as a base of DoneTask; names are guesses.
class SecondUpdateTask : public virtual Waitable {
public:
    virtual void secondUpdate() = 0;
};
class BothUpdateTask : public virtual SecondUpdateTask, public virtual UpdateTask {};

// A task that is over from the start. There is one for the whole game, nobody deletes it. Names are guesses.
class DoneTask : public virtual BothUpdateTask, public virtual SkippableUpdateTask {
public:
    engine::SignalBase<void()>::State& ended() override;  // 0x0fcecd0
    bool isDone() override;                               // 0x0fcece0, always
    void secondUpdate() override;                         // 0x0fcecf0, nothing
    void update() override;                               // 0x0fced00, nothing
    void skip() override;                                 // 0x0fced10, nothing
    bool isSkipped() override;                            // 0x0fced20, never
};
extern DoneTask gDoneTask;  // 0x1cc6e40
struct KeepTask {
    void operator()(DoneTask*) const {}
};

}  // namespace event
