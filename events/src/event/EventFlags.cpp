// "EventFlags" event system: story flags (by name) and per-level flags (by index).
#include "event/EventArgs.h"
#include "game/GameState.h"

namespace event {

// 0x07e1320 _ZN5event7SetFlagERKNS_9ActionArgE
ActionResult SetFlag(const ActionArg& arg) {
    ore::StringView symbol = arg.params().getString("symbol");
    gGameData.mEventFlags.set(symbol, arg.params().getBool("value"));
    return {};
}

// 0x07e13c0 _ZN5event9CheckFlagERKNS_8QueryArgE
int CheckFlag(const QueryArg& arg) {
    ore::StringView symbol = arg.params().getString("symbol");
    return gGameData.mEventFlags.check(symbol);
}

// 0x07e1420 _ZN5event12SetLevelFlagERKNS_9ActionArgE
ActionResult SetLevelFlag(const ActionArg& arg) {
    int index = arg.params().getInt("index");
    gGameData.mLevelFlags.set(index, arg.params().getBool("value"));
    return {};
}

// 0x07e14c0 _ZN5event14CheckLevelFlagERKNS_8QueryArgE
int CheckLevelFlag(const QueryArg& arg) { return gGameData.mLevelFlags.check(arg.params().getInt("index")); }

}  // namespace event
