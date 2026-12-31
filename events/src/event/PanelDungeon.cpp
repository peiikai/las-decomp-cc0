// "PanelDungeon" event system: chamber dungeons and amiibo.
#include "game/PanelDungeon.h"
#include "event/FlowPlayer.h"
#include "event/Handlers.h"
#include "game/AudioSystem.h"
#include "game/GameState.h"
#include "game/Hud.h"
#include "game/LoadManager.h"
#include "game/Retry.h"
#include "game/TaskQueue.h"
#include "game/World.h"

namespace event {

// 0x07f24f0 _ZN5event18CheckPanelAddStoneERKNS_8QueryArgE
int CheckPanelAddStone(const QueryArg& arg) {
    int index = arg.params().getInt("index");
    PanelDungeonManager::instance();
    return canAddStone(index);
}

// 0x07ee5d0 _ZN5event6RetireERKNS_9ActionArgE
ActionResult Retire(const ActionArg& arg) {
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    PanelDungeonManager& manager = PanelDungeonManager::instance();
    if (!manager._15e2) manager.mIsActive = true;
    player->requestJump("PanelEdit", "PanelEdit", nn::util::Vector3f::ConstantZero);
    return {};
}

static void requestAdventure(FlowPlayer* player) {
    ore::StringView level = "PanelAdventure";
    ore::StringView locator = PanelDungeonManager::instance().mMap.startLocator();
    if (player != nullptr) player->requestJump(level, locator, nn::util::Vector3f::ConstantZero);
}

// The life after a retry depends on the number of hearts.
static void restoreRetryLife() {
    PlayerData& player = gGameData.mSave;
    int life = player.maxLife();
    int16_t limit;
    if (life > 0x37) limit = 0x28;
    else if (life > 0x27) limit = 0x1c;
    else if (life > 0x17) limit = 0x14;
    else limit = 0xc;
    player->mLife = std::min(limit, player.maxLife());
}

// 0x07ee040 _ZN5event11RetryCommonERKNS_9ActionArgE
ActionResult RetryCommon(const ActionArg& arg) {
    restartPanelDungeon(&PanelDungeonManager::instance());
    PanelDungeonManager::instance().mRetryReason = 1;
    RetryState::instance();
    gIsRetry = true;
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    requestAdventure(player);
    restoreRetryLife();
    return {};
}

// 0x07ee2f0 _ZN5event14RetryTimeLimitERKNS_9ActionArgE
ActionResult RetryTimeLimit(const ActionArg& arg) {
    PanelDungeonManager::instance()._18a8 = false;
    PanelDungeonManager::instance().mRetryReason = 2;
    RetryState::instance();
    gIsRetry = true;
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    requestAdventure(player);
    restoreRetryLife();
    return {};
}

static bool isReceived(PanelDungeonInfo info) { return gGameData.mPanelSave->mReceived[info.mIndex]; }

// The first dungeon that has not been received yet, or -1.
static int findNewDungeon() {
    const auto& infos = PanelDungeonManager::instance().mInfos;
    for (int i = 0; i < infos.size(); i++)
        if (!isReceived(infos[i])) return i;
    return -1;
}

// 0x07e7eb0 _ZN13ScreenManager4findI13MessageScreenEE12LockedScreenIT_Ev
// 0x07ef7e0 _ZNSt3__110__function6__funcIZN5event19ShowAmiiboReceiveUiERKNS2_9ActionArgEE3$_3NS_9allocatorIS6_EEFvvEEclEv
// 0x07ef970 _ZZN5event19ShowAmiiboReceiveUiERKNS_9ActionArgEENK3$_2clEv
// 0x07efdb0 _ZNSt3__110__function6__funcIZZN5event19ShowAmiiboReceiveUiERKNS2_9ActionArgEENK3$_2clEvEUlvE0_NS_9allocatorIS7_EEFvvEEclEv
// 0x07eff60 _ZNSt3__110__function6__funcIZZN5event19ShowAmiiboReceiveUiERKNS2_9ActionArgEENK3$_2clEvEUlvE_NS_9allocatorIS7_EEFbvEEclEv
// 0x07eeca0 _ZN5event19ShowAmiiboReceiveUiERKNS_9ActionArgE
ActionResult ShowAmiiboReceiveUi(const ActionArg&) {
    auto shown = waitFor(ScreenManager::instance().open(MessageScreen::KIND), [] {});
    ActionResult result = runAfter(shown, []() -> ActionResult {
        TaskManager& tasks = World::instance().mTasks;
        LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
        if (!screen) return nullptr;
        int index = findNewDungeon();
        screen.get()->setup(index, 0);
        return tasks.wait(
            [] {
                if (LoadManager::instance().isIdle()) return true;
                LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
                if (!screen) return true;
                return !screen.get()->mIsOpen;
            },
            [] {
                LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
                if (screen) screen.get()->start();
            },
            false, TaskOptions());
    }, [] { return std::shared_ptr<ActionTask>(); });
    whenEnded(LoadManager::instance().current(), [] { ScreenManager::instance().close(MessageScreen::KIND); });
    return result;
}

// 0x07f0ca0 _ZNSt3__110__function6__funcIZN5event16ShowAmiiboGiftUiERKNS2_9ActionArgEE3$_7NS_9allocatorIS6_EEFvvEEclEv
// 0x07f0e30 _ZZN5event16ShowAmiiboGiftUiERKNS_9ActionArgEENK3$_6clEv
// 0x07f1190 _ZNSt3__110__function6__funcIZZN5event16ShowAmiiboGiftUiERKNS2_9ActionArgEENK3$_6clEvEUlvE0_NS_9allocatorIS7_EEFvvEEclEv
// 0x07f1340 _ZNSt3__110__function6__funcIZZN5event16ShowAmiiboGiftUiERKNS2_9ActionArgEENK3$_6clEvEUlvE_NS_9allocatorIS7_EEFbvEEclEv
// 0x07f0160 _ZN5event16ShowAmiiboGiftUiERKNS_9ActionArgE
ActionResult ShowAmiiboGiftUi(const ActionArg&) {
    auto shown = waitFor(ScreenManager::instance().open(MessageScreen::KIND), [] {});
    ActionResult result = runAfter(shown, []() -> ActionResult {
        TaskManager& tasks = World::instance().mTasks;
        LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
        if (!screen) return nullptr;
        screen.get()->setup(0, 2);
        return tasks.wait(
            [] {
                if (LoadManager::instance().isIdle()) return true;
                LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
                if (!screen) return true;
                return !screen.get()->mIsOpen;
            },
            [] {
                LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
                if (screen) screen.get()->start();
            },
            false, TaskOptions());
    }, [] { return std::shared_ptr<ActionTask>(); });
    whenEnded(LoadManager::instance().current(), [] { ScreenManager::instance().close(MessageScreen::KIND); });
    return result;
}

// 0x07ee700 _ZN5event15ShowPanelMenuUiERKNS_9ActionArgE
ActionResult ShowPanelMenuUi(const ActionArg& arg) {
    bool mode = arg.params().getBool("mode");
    PanelDungeonManager::instance()._15e2 = !mode;
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    player->requestJump("PanelEdit", "PanelEdit", nn::util::Vector3f::ConstantZero);
    MusicPlayer& music = AudioSystem::instance().mMusic;
    if (music.isKindActive(AudioTrack::ZONE)) music.stopKind(AudioTrack::ZONE, 30);
    return nullptr;
}

// 0x07ee9d0 _ZN5event12ShowAmiiboUiERKNS_9ActionArgE
ActionResult ShowAmiiboUi(const ActionArg& arg) {
    bool mode = arg.params().getBool("mode");
    PanelDungeonManager& manager = PanelDungeonManager::instance();
    manager._15e2 = 2;
    manager._15e3 = !mode;
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    player->requestJump("PanelEdit", "PanelEdit", nn::util::Vector3f::ConstantZero);
    MusicPlayer& music = AudioSystem::instance().mMusic;
    if (music.isKindActive(AudioTrack::ZONE)) music.stopKind(AudioTrack::ZONE, 30);
    return nullptr;
}

// 0x07f1a40 _ZNSt3__110__function6__funcIZN5event12ShowRetireUiERKNS2_9ActionArgEE3$_8NS_9allocatorIS6_EEFviEEclEOi
// 0x07f1930 _ZNSt3__110__function6__funcIZN5event12ShowRetireUiERKNS2_9ActionArgEE3$_9NS_9allocatorIS6_EEFbvEEclEv
// 0x07f1540 _ZN5event12ShowRetireUiERKNS_9ActionArgE
ActionResult ShowRetireUi(const ActionArg&) {
    PanelDungeonManager::instance().mRetireResult = -1;
    ore::StringView accept = "UI:AdvRetryToPzl";
    if (PanelDungeonManager::instance()._15e2 == 1) accept = "UI:AdvRetryToList";
    showChoice(accept, "UI:AdvRetryCancel", true, [](int result) { PanelDungeonManager::instance().mRetireResult = result; });
    return World::instance().mTasks.wait([] { return PanelDungeonManager::instance().mRetireResult != -1; }, [] {}, false,
                                         TaskOptions());
}

// 0x07f2260 _ZNSt3__110__function6__funcIZN5event19ShowPanelTutorialUiERKNS2_9ActionArgEE4$_11NS_9allocatorIS6_EEFbvEEclEv
// 0x07f20c0 _ZN12LockedScreenI14TutorialScreenED2Ev
// 0x07f2110 _ZN12LockedScreenI14TutorialScreenED0Ev
// 0x07f2060 _ZNSt3__110shared_ptrI14TutorialScreenED2Ev
// 0x07f1ae0 _ZN5event19ShowPanelTutorialUiERKNS_9ActionArgE
ActionResult ShowPanelTutorialUi(const ActionArg& arg) {
    LockedScreen<TutorialScreen> screen = ScreenManager::instance().find<TutorialScreen>();
    if (!screen) return nullptr;
    int id = arg.params().getInt("id");
    if (!screen.get()->show(id)) return nullptr;
    return World::instance().mTasks.wait(
        [] {
            if (LoadManager::instance().isIdle()) return true;
            LockedScreen<TutorialScreen> screen = ScreenManager::instance().find<TutorialScreen>();
            if (!screen) return true;
            return !screen.get()->mIsOpen;
        },
        [] {}, false, TaskOptions());
}

// 0x07f23e0 _ZN5event17CheckRetireResultERKNS_8QueryArgE
int CheckRetireResult(const QueryArg&) {
    int result = PanelDungeonManager::instance().mRetireResult;
    if (result == -1) return 0;
    TaskQueue::instance().request(0x27);
    return result != 0;
}

}  // namespace event
