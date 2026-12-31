// The part of the "Game" event system that saves.
#include "event/Handlers.h"
#include "game/World.h"

namespace event {

// 0x07ff9c0 _ZN5event15RequestAutoSaveERKNS_9ActionArgE
ActionResult RequestAutoSave(const ActionArg&) {
    std::shared_ptr<PostEffects> level = World::instance().mScene->findPostEffects();
    if (!level) return nullptr;
    level->mAutoSave.request(2, false);
    return nullptr;
}

// 0x07ffb10 _ZN5event27RequestAutoSaveCaptureFirstERKNS_9ActionArgE
ActionResult RequestAutoSaveCaptureFirst(const ActionArg&) {
    std::shared_ptr<PostEffects> level = World::instance().mScene->findPostEffects();
    if (!level) return nullptr;
    level->mAutoSave.requestCaptureFirst(2);
    return nullptr;
}

}  // namespace event
