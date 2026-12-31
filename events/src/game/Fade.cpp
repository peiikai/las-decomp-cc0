// Covers the screen with a color, for the rest of the game.
#include "game/Fade.h"

// 0x0f8c020 _Z9startFade12FadeParamRefi
void startFade(FadeParamRef param, int state) {
    LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
    if (screen) screen.get()->start(param, state);
}

// 0x0f8c2f0 _Z11fadeInAgainv
bool fadeInAgain() {
    LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
    if (!screen) return false;
    return screen.get()->fadeInAgain();
}

// 0x0f8c520 _Z8isFadingv
bool isFading() {
    LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
    if (!screen) return false;
    return !screen.get()->isDone();
}

// 0x0f8c6a0 _Z15isScreenCoveredv
bool isScreenCovered() {
    LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
    if (!screen) return false;
    return screen.get()->isCovering();
}
