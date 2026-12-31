// "EventFlags" event system: story flags (by name) and per-level flags (by index).
#include "event/EventArgs.h"
#include "game/Flags.h"

namespace event {

// 0x07e1320 _ZN5event7SetFlagEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void SetFlag(ActionResult* out, const ActionArg& arg) {
    ore::StringView symbol;
    evfl::getString(&symbol, arg.params(), "symbol");
    gEventFlags.set(symbol, arg.params().getBool("value"));
    finishImmediately(out);
}

// 0x07e13c0 _ZN5event9CheckFlagERKNS_8QueryArgE
int CheckFlag(const QueryArg& arg) {
    ore::StringView symbol;
    evfl::getString(&symbol, arg.params(), "symbol");
    return gEventFlags.check(symbol);
}

// 0x07e1420 _ZN5event12SetLevelFlagEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void SetLevelFlag(ActionResult* out, const ActionArg& arg) {
    int index = arg.params().getInt("index");
    gLevelFlags.set(index, arg.params().getBool("value"));
    finishImmediately(out);
}

}  // namespace event
