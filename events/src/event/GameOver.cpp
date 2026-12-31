// "GameOverUI" event system: the screens at the end of a game, with a choice.
#include "event/Handlers.h"
#include "game/Hud.h"
#include "game/LoadManager.h"
#include "game/World.h"

namespace event {

struct GameOverScreen : Screen {
    static const int KIND = 0x11;
    class Type : public ScreenType {};
    void start();  // 0x0ea35d0

    char _008[0x228];
    int mResult;  // 0x230, -1 until the player has chosen
};

// 0x07ebc50 _ZNSt3__110__function6__funcIZN5event16showResultScreenEiE3$_3NS_9allocatorIS3_EEFvvEEclEv
// 0x07ebde0 _ZZN5event16showResultScreenEiENK3$_2clEv
// 0x07ec460 _ZNSt3__110__function6__funcIZZN5event16showResultScreenEiENK3$_2clEvEUlvE0_NS_9allocatorIS4_EEFvvEEclEv
// 0x07ec600 _ZNSt3__110__function6__funcIZZN5event16showResultScreenEiENK3$_2clEvEUlvE_NS_9allocatorIS4_EEFbvEEclEv
// 0x07ec080 _ZN13ScreenManager4findIN5event14GameOverScreenEEE12LockedScreenIT_Ev
// 0x07ec340 _ZN12LockedScreenIN5event14GameOverScreenEED2Ev
// 0x07ec390 _ZN12LockedScreenIN5event14GameOverScreenEED0Ev
// 0x07ec2e0 _ZNSt3__110shared_ptrIN5event14GameOverScreenEED2Ev
// 0x07eb110 _ZN5event16showResultScreenEi
ActionResult showResultScreen(int kind) {
    auto shown = waitFor(ScreenManager::instance().open(kind), [] {});
    ActionResult result = runAfter(shown, []() -> ActionResult {
        TaskManager& tasks = World::instance().mTasks;
        LockedScreen<GameOverScreen> screen = ScreenManager::instance().find<GameOverScreen>();
        if (!screen) return nullptr;
        return tasks.wait(
            [] {
                LockedScreen<GameOverScreen> screen = ScreenManager::instance().find<GameOverScreen>();
                if (!screen || LoadManager::instance().isIdle()) return true;
                return screen.get()->mResult != -1;
            },
            [] {
                LockedScreen<GameOverScreen> screen = ScreenManager::instance().find<GameOverScreen>();
                if (screen) screen.get()->start();
            },
            false, TaskOptions());
    }, [] { return std::shared_ptr<ActionTask>(); });
    whenEnded(LoadManager::instance().current(), [] { ScreenManager::instance().close(GameOverScreen::KIND); });
    return result;
}

namespace game_over_ui {

// 0x07ec830 _ZN5event12game_over_ui9GetResultEv
int GetResult() {
    LockedScreen<GameOverScreen> screen = ScreenManager::instance().find<GameOverScreen>();
    if (!screen) return 0;
    if (screen.get()->mResult == -1) return 0;
    return screen.get()->mResult != 0;
}

}  // namespace game_over_ui

// The rooms cleared in a chamber dungeon (names are guesses).
struct PanelResultScreen : Screen {
    static const int KIND = 3;
    class Type : public ScreenType {};
    void start();  // 0x0f2e040

    char _008[0x1e5];
    uint8_t mState;  // 0x1ed, 4 at the end
};

namespace panel_result_ui {

// 0x07ed4a0 _ZNSt3__110__function6__funcIZN5event15panel_result_ui4ShowERKNS2_9ActionArgEE3$_7NS_9allocatorIS7_EEFvvEEclEv
// 0x07ed630 _ZZN5event15panel_result_ui4ShowERKNS_9ActionArgEENK3$_6clEv
// 0x07edcb0 _ZNSt3__110__function6__funcIZZN5event15panel_result_ui4ShowERKNS2_9ActionArgEENK3$_6clEvEUlvE0_NS_9allocatorIS8_EEFvvEEclEv
// 0x07ede50 _ZNSt3__110__function6__funcIZZN5event15panel_result_ui4ShowERKNS2_9ActionArgEENK3$_6clEvEUlvE_NS_9allocatorIS8_EEFbvEEclEv
// 0x07ed8d0 _ZN13ScreenManager4findIN5event17PanelResultScreenEEE12LockedScreenIT_Ev
// 0x07edb90 _ZN12LockedScreenIN5event17PanelResultScreenEED2Ev
// 0x07edbe0 _ZN12LockedScreenIN5event17PanelResultScreenEED0Ev
// 0x07edb30 _ZNSt3__110shared_ptrIN5event17PanelResultScreenEED2Ev
// 0x07ec960 _ZN5event15panel_result_ui4ShowERKNS_9ActionArgE
ActionResult Show(const ActionArg&) {
    auto shown = waitFor(ScreenManager::instance().open(PanelResultScreen::KIND), [] {});
    ActionResult result = runAfter(shown, []() -> ActionResult {
        TaskManager& tasks = World::instance().mTasks;
        LockedScreen<PanelResultScreen> screen = ScreenManager::instance().find<PanelResultScreen>();
        if (!screen) return nullptr;
        return tasks.wait(
            [] {
                if (LoadManager::instance().isIdle()) return true;
                return ScreenManager::instance().find<PanelResultScreen>().get()->mState == 4;
            },
            [] {
                LockedScreen<PanelResultScreen> screen = ScreenManager::instance().find<PanelResultScreen>();
                screen.get()->start();
            },
            false, TaskOptions());
    }, [] { return std::shared_ptr<ActionTask>(); });
    whenEnded(LoadManager::instance().current(), [] { ScreenManager::instance().close(PanelResultScreen::KIND); });
    return result;
}

}  // namespace panel_result_ui

}  // namespace event
