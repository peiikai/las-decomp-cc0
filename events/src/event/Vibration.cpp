// "Vibration" event system.
#include "event/Handlers.h"
#include "game/Vibration.h"

namespace event {

// 0x0809640 _ZN5event13PlayVibrationERKNS_9ActionArgE
ActionResult PlayVibration(const ActionArg& arg) {
    int id = arg.params().getInt("id");
    float pan = arg.params().getFloat("pan");
    VibrationManager::instance();
    playVibration(id, pan < 0.0f ? 0.0f : pan);
    return {};
}

// 0x0809760 _ZN5event16StopAllVibrationERKNS_9ActionArgE
ActionResult StopAllVibration(const ActionArg&) {
    VibrationManager& manager = VibrationManager::instance();
    stopVibrations(manager.mPlayers.data(), manager.mPlayers.data() + manager.mPlayers.size());
    return {};
}

}  // namespace event
