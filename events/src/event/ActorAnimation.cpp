// flags: -g
// What an actor does for the flows: its own animations.
#include "event/DoneTask.h"
#include "event/EventActor.h"

namespace event {

// 0x00f3bb0 _ZN5event10EventActor13playAnimationERKN3ore10StringViewEf
// 0x00f3c40 _ZNKSt3__18functionIFNS_10shared_ptrIN5event10ActionTaskEEERKN3ore10StringViewEfEEclES8_f
ActionResult EventActor::playAnimation(const ore::StringView& name, float blendTime) {
    if (!mPlayAnimation) return std::shared_ptr<DoneTask>(&gDoneTask, KeepTask());
    _50a = true;
    return mPlayAnimation(name, blendTime);
}

}  // namespace event
