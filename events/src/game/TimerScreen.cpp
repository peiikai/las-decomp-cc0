// The clock of a timed game, as the rest of the game uses it.
#include "game/Hud.h"

static inline ScreenManager& screens() { return ScreenManager::instance(); }

// 0x0ead450 _ZN9HudScreen11playTimerInEv
// 0x0eadf60 _Z10screenCastI11TimerScreenENSt3__110shared_ptrIT_EERKNS2_I6ScreenEE
// 0x0eade50 _ZZN9HudScreen11playTimerInEvENK3$_0clEv
void HudScreen::playTimerIn() {
    LockedScreen<TimerScreen> timer = screens().find<TimerScreen>();
    if (timer) {
        timer.get()->setTime(0, 0, 0);
        timer.get()->mState.change(4);
        return;
    }
    auto opening = screens().open(TimerScreen::KIND);
    whenEnded(opening, [opening] {
        std::shared_ptr<TimerScreen> timer = screenCast<TimerScreen>(opening->screen());
        timer->setTime(0, 0, 0);
        timer->mState.change(4);
    });
}

// 0x0eae020 _ZN9HudScreen10startTimerEv
void HudScreen::startTimer() {
    LockedScreen<TimerScreen> timer = screens().find<TimerScreen>();
    if (timer) timer.get()->mState.change(5);
}

// 0x0eae110 _ZN9HudScreen9showTimerEiii
void HudScreen::showTimer(int minutes, int seconds, int hundredths) {
    LockedScreen<TimerScreen> timer = screens().find<TimerScreen>();
    if (timer) timer.get()->setTime(minutes, seconds, hundredths);
}
