// "RapidflowGame" event system: the rapids ride and its time attack.
#include "game/Hud.h"
#include "game/GameSession.h"
#include "event/Handlers.h"

namespace event {

// 0x080b630 _ZN5event13SetGameConfigERKNS_9ActionArgE
ActionResult SetGameConfig(const ActionArg& arg) {
    int mode = arg.params().getInt("mode");
    GameSession::instance().mMode = mode;
    return {};
}

// 0x080c180 _ZN5event11StartGameUIERKNS_9ActionArgE
ActionResult StartGameUI(const ActionArg&) {
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    return {};
}

}  // namespace event
