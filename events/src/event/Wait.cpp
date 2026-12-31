// Waiting for some time.
#include "event/DoneTask.h"
#include "event/Handlers.h"
#include "game/Camera.h"
#include "game/World.h"

namespace event {

// 0x07f3c90 _ZN5event11waitSecondsEf
ActionResult waitSeconds(float seconds) {
    TaskManager& tasks = World::instance().mTasks;
    if (seconds <= 0) return std::shared_ptr<DoneTask>(&gDoneTask, KeepTask());
    auto task = std::make_shared<TimeTask>(seconds);
    tasks.add(task, false, TaskOptions());
    return task;
}

}  // namespace event
