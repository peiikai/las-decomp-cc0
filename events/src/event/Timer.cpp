// The clock of a timed game.
#include "event/Handlers.h"
#include "game/Hud.h"
#include "game/World.h"

namespace {

// The clock has moved in.
bool isTimerIn(const std::shared_ptr<HudScreen>&) {
    LockedScreen<TimerScreen> timer = ScreenManager::instance().find<TimerScreen>();
    if (!timer) return false;
    return timer.get()->mCountIn->isAtEnd();
}

}  // namespace

namespace event {

// 0x080b6f0 _ZN5event12StartTimerUIERKNS_9ActionArgE
// 0x080be40 _ZNSt3__110__function6__funcIZN5event12StartTimerUIERKNS2_9ActionArgEE3$_0NS_9allocatorIS6_EEFbvEEclEv
// 0x0ead920 _ZN13ScreenManager4findI11TimerScreenEE12LockedScreenIT_Ev
// 0x080bbb0 _ZNSt3__110__function6__funcIZN5event12StartTimerUIERKNS2_9ActionArgEE3$_1NS_9allocatorIS6_EEFvvEEclEv
ActionResult StartTimerUI(const ActionArg&) {
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    if (!hud) return nullptr;
    hud.get()->showTimer(0, 0, 0);
    hud.get()->playTimerIn();
    return World::instance().mTasks.wait(
        [] {
            LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
            if (!hud) return true;
            return isTimerIn(hud.get());
        },
        [] {
            LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
            if (hud) hud.get()->startTimer();
        },
        false, TaskOptions());
}

namespace timer {

// 0x07f3c30 _ZN5event5timer4WaitERKNS_9ActionArgE
ActionResult Wait(const ActionArg& arg) { return waitSeconds(arg.params().getFloat("time")); }

}  // namespace timer
}  // namespace event
