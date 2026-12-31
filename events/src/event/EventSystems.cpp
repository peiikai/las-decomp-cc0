// The event systems of the game: which function runs for each action and query name of a flow.
// Handlers that are only a few lines long are written here; the others are in the file named after their system.
#include "event/EventSystem.h"
#include "event/Handlers.h"
#include "game/Flags.h"
#include "game/GameSession.h"
#include "game/GameState.h"
#include "game/PanelDungeon.h"

namespace event {

void forbidLaunchApplet();            // 0x08009a0
void unforbidLaunchApplet();          // 0x0800ac0
void playTurtleBgmFromHalfway();       // 0x00b2de0
extern int gForbidLaunchAppletCount;  // 0x1cb22c0

// 0x081a6e0 _ZN5event22resolveEventFlagsQueryERKN3ore10StringViewE
QueryHandler resolveEventFlagsQuery(const ore::StringView& name) {
    if (name == "CheckFlag") return [](const QueryArg& arg) { return CheckFlag(arg); };  // functor 0x1bc1760
    if (name == "CheckLevelFlag") return [](const QueryArg& arg) { return CheckLevelFlag(arg); };  // functor 0x1bc17a8
    return {};
}

// 0x081a900 _ZN5event23resolveEventFlagsActionERKN3ore10StringViewE
ActionHandler resolveEventFlagsAction(const ore::StringView& name) {
    if (name == "SetFlag") return [](const ActionArg& arg) { return SetFlag(arg); };  // functor 0x1bc1838
    if (name == "SetLevelFlag") return [](const ActionArg& arg) { return SetLevelFlag(arg); };  // functor 0x1bc17f0
    return {};
}

// 0x0819880 _ZN5event21resolveInventoryQueryERKN3ore10StringViewE
QueryHandler resolveInventoryQuery(const ore::StringView& name) {
    if (name == "HasItem") return [](const QueryArg& arg) { return HasItem(arg); };  // functor 0x1bc1328
    if (name == "HasAllInstruments") return [](const QueryArg& arg) { return HasAllInstruments(arg); };  // functor 0x1bc1208
    if (name == "HasPrize") return [](const QueryArg& arg) { return HasPrize(arg); };  // functor 0x1bc1250
    if (name == "EquipItem") return [](const QueryArg& arg) { return EquipItem(arg); };  // functor 0x1bc1298
    if (name == "HasBottle") return [](const QueryArg& arg) { return HasBottle(arg); };  // functor 0x1bc12e0
    return {};
}

// 0x0819d00 _ZN5event22resolveInventoryActionERKN3ore10StringViewE
ActionHandler resolveInventoryAction(const ore::StringView& name) {
    if (name == "AddItem") return [](const ActionArg& arg) { return AddItem(arg); };  // functor 0x1bc1688
    if (name == "AddItemByKey") return [](const ActionArg& arg) { return AddItemByKey(arg); };  // functor 0x1bc1370
    if (name == "AddPrizeByKey") return [](const ActionArg& arg) { return AddPrizeByKey(arg); };  // functor 0x1bc13b8
    if (name == "RemoveItem") return [](const ActionArg& arg) { return RemoveItem(arg); };  // functor 0x1bc1400
    if (name == "DecrementBomb") return [](const ActionArg& arg) { return DecrementBomb(arg); };  // functor 0x1bc1448
    if (name == "DecrementArrow") return [](const ActionArg& arg) { return DecrementArrow(arg); };  // functor 0x1bc1490
    if (name == "DecrementPowder") return [](const ActionArg& arg) { return DecrementPowder(arg); };  // functor 0x1bc14d8
    if (name == "DecrementSmallKey") return [](const ActionArg& arg) { return DecrementSmallKey(arg); };  // functor 0x1bc1520
    if (name == "SetWarashibeItem") return [](const ActionArg& arg) { return SetWarashibeItem(arg); };  // functor 0x1bc1568
    if (name == "AddSecretShell") return [](const ActionArg& arg) { return AddSecretShell(arg); };  // functor 0x1bc15b0
    if (name == "AddGoldenLeaf") return [](const ActionArg& arg) { return AddGoldenLeaf(arg); };  // functor 0x1bc15f8
    if (name == "AddBottle") return [](const ActionArg& arg) { return AddBottle(arg); };  // functor 0x1bc1640
    return {};
}

// 0x0819340 _ZN5event19resolveDialogActionERKN3ore10StringViewE
ActionHandler resolveDialogAction(const ore::StringView& name) {
    if (name == "Show") return [](const ActionArg& arg) { return dialog::Show(arg); };  // functor 0x1bc1130
    if (name == "ShowTL") return [](const ActionArg& arg) { return dialog::ShowTL(arg); };  // functor 0x1bc10e8
    if (name == "ShowKeep") return [](const ActionArg& arg) { return dialog::ShowKeep(arg); };  // functor 0x1bc0fc8
    if (name == "ShowSystemDialog") return [](const ActionArg& arg) { return dialog::ShowSystemDialog(arg); };  // functor 0x1bc1010
    if (name == "ShowItemGetMessage") return [](const ActionArg& arg) { return dialog::ShowItemGetMessage(arg); };  // functor 0x1bc1058
    if (name == "ShowInstrumentMessage") return [](const ActionArg&) { return dialog::ShowInstrumentMessage(gGameData.mCurrentDungeon); };  // functor 0x1bc10a0
    return {};
}

// 0x0819120 _ZN5event18resolveDialogQueryERKN3ore10StringViewE
QueryHandler resolveDialogQuery(const ore::StringView& name) {
    if (name == "GetLastResult") return [](const QueryArg& arg) { return dialog::GetLastResult(arg); };  // functor 0x1bc0f38
    if (name == "GetLastResult4") return [](const QueryArg& arg) { return dialog::GetLastResult4(arg); };  // functor 0x1bc0f80
    return {};
}

// 0x0818f00 _ZN5event19resolveWarpUIActionERKN3ore10StringViewE
ActionHandler resolveWarpUIAction(const ore::StringView& name) {
    if (name == "Show") return [](const ActionArg& arg) { return warp_ui::Show(arg); };  // functor 0x1bc0e60
    if (name == "JumpToSelectedLocation") return [](const ActionArg& arg) { return warp_ui::JumpToSelectedLocation(arg); };  // functor 0x1bc0e18
    return {};
}

// 0x0818ad0 _ZN5event23resolveGameOverUIActionERKN3ore10StringViewE
ActionHandler resolveGameOverUIAction(const ore::StringView& name) {
    if (name == "Show") return [](const ActionArg&) { return showResultScreen(0x11); };  // functor 0x1bc0cf8
    if (name == "ShowPanel") return [](const ActionArg&) { return showResultScreen(0x12); };  // functor 0x1bc0c68
    if (name == "ShowTimeOver") return [](const ActionArg&) { return showResultScreen(0x13); };  // functor 0x1bc0cb0
    return {};
}

// 0x0817f70 _ZN5event16resolveHudActionERKN3ore10StringViewE
ActionHandler resolveHudAction(const ore::StringView& name) {
    if (name == "ShowRupee") return [](const ActionArg& arg) { return ShowRupee(arg); };  // functor 0x1bc0830
    if (name == "WaitRupeeCount") return [](const ActionArg& arg) { return WaitRupeeCount(arg); };  // functor 0x1bc0878
    if (name == "SetHeartUpdateEnable") return [](const ActionArg& arg) { return SetHeartUpdateEnable(arg); };  // functor 0x1bc08c0
    if (name == "PlayCraneInAnim") return [](const ActionArg& arg) { return PlayCraneInAnim(arg); };  // functor 0x1bc0908
    if (name == "PlayCraneOutAnim") return [](const ActionArg& arg) { return PlayCraneOutAnim(arg); };  // functor 0x1bc0950
    if (name == "PlayInAnim") return [](const ActionArg& arg) { return PlayInAnim(arg); };  // functor 0x1bc0998
    if (name == "PlayOutAnim") return [](const ActionArg& arg) { return PlayOutAnim(arg); };  // functor 0x1bc09e0
    if (name == "SetOpenMenuEnable") return [](const ActionArg& arg) { return SetOpenMenuEnable(arg); };  // functor 0x1bc0a28
    return {};
}

// 0x0816f30 _ZN5event19resolveCameraActionERKN3ore10StringViewE
ActionHandler resolveCameraAction(const ore::StringView& name) {
    if (name == "Activate") return [](const ActionArg& arg) { return Activate(arg); };  // functor 0x1bc0200
    if (name == "Reset") return [](const ActionArg& arg) { return Reset(arg); };  // functor 0x1bc0680
    if (name == "Shake") return [](const ActionArg& arg) { return Shake(arg); };  // functor 0x1bc0638
    if (name == "Quake") return [](const ActionArg& arg) { return Quake(arg); };  // functor 0x1bc05a8
    if (name == "FocusCameraReset") return [](const ActionArg& arg) { return FocusCameraReset(arg); };  // functor 0x1bc0248
    if (name == "ApplyPreset") return [](const ActionArg& arg) { return ApplyPreset(arg); };  // functor 0x1bc0290
    if (name == "SetLookAtOffsetAdditional") return [](const ActionArg& arg) { return SetLookAtOffsetAdditional(arg); };  // functor 0x1bc02d8
    if (name == "SetFixedCamera") return [](const ActionArg& arg) { return SetFixedCamera(arg); };  // functor 0x1bc0320
    if (name == "SetFixedCameraWithChase") return [](const ActionArg& arg) { return SetFixedCameraWithChase(arg); };  // functor 0x1bc0368
    if (name == "SetFocusedCamera") return [](const ActionArg& arg) { return SetFocusedCamera(arg); };  // functor 0x1bc03b0
    if (name == "ShakeTL") return [](const ActionArg& arg) { return ShakeTL(arg); };  // functor 0x1bc05f0
    if (name == "QuakeTL") return [](const ActionArg& arg) { return QuakeTL(arg); };  // functor 0x1bc0560
    if (name == "LookAt2ActorsCenterAsTalker") return [](const ActionArg& arg) { return LookAt2ActorsCenterAsTalker(arg); };  // functor 0x1bc03f8
    if (name == "LookAt3ActorsCenterAsTalker") return [](const ActionArg& arg) { return LookAt3ActorsCenterAsTalker(arg); };  // functor 0x1bc0440
    if (name == "WaitZeldaScroll") return [](const ActionArg& arg) { return WaitZeldaScroll(arg); };  // functor 0x1bc0488
    if (name == "SetTonemapExposure") return [](const ActionArg& arg) { return SetTonemapExposure(arg); };  // functor 0x1bc04d0
    if (name == "SetTonemapExposureTL") return [](const ActionArg& arg) { return SetTonemapExposureTL(arg); };  // functor 0x1bc0518
    return {};
}

// 0x08168b0 _ZN5event24resolveEnvironmentActionERKN3ore10StringViewE
ActionHandler resolveEnvironmentAction(const ore::StringView& name) {
    if (name == "ChangeEnvironment") return [](const ActionArg& arg) { return ChangeEnvironment(arg); };  // functor 0x1bbff78
    if (name == "ChangeEnvironmentNonWait") return [](const ActionArg& arg) { return ChangeEnvironmentNonWait(arg); };  // functor 0x1bbffc0
    if (name == "SetLookAtEnvironmentNonWait") return [](const ActionArg& arg) { return SetLookAtEnvironmentNonWait(arg); };  // functor 0x1bc0008
    if (name == "StashSaveDepthOfField") return [](const ActionArg& arg) { return StashSaveDepthOfField(arg); };  // functor 0x1bc0050
    if (name == "StashPopDepthOfField") return [](const ActionArg& arg) { return StashPopDepthOfField(arg); };  // functor 0x1bc0098
    if (name == "StashSaveIntensity") return [](const ActionArg& arg) { return StashSaveIntensity(arg); };  // functor 0x1bc00e0
    if (name == "StashPopIntensity") return [](const ActionArg& arg) { return StashPopIntensity(arg); };  // functor 0x1bc0128
    return {};
}

// 0x0814dc0 _ZN5event22resolveVibrationActionERKN3ore10StringViewE
ActionHandler resolveVibrationAction(const ore::StringView& name) {
    if (name == "PlayVibration") return [](const ActionArg& arg) { return PlayVibration(arg); };  // functor 0x1bbf558
    if (name == "StopAllVibration") return [](const ActionArg& arg) { return StopAllVibration(arg); };  // functor 0x1bbf5a0
    return {};
}

// 0x0813ec0 _ZN5event23resolveGameControlQueryERKN3ore10StringViewE
QueryHandler resolveGameControlQuery(const ore::StringView& name) {
    if (name == "CompareCurrentLevelTime") return [](const QueryArg& arg) { return CompareCurrentLevelTime(arg); };  // functor 0x1bbf000
    if (name == "ComparePreviousLevelTime") return [](const QueryArg& arg) { return ComparePreviousLevelTime(arg); };  // functor 0x1bbf048
    return {};
}

// 0x08140e0 _ZN5event24resolveGameControlActionERKN3ore10StringViewE
ActionHandler resolveGameControlAction(const ore::StringView& name) {
    if (name == "RequestLevelJump") return [](const ActionArg& arg) { return RequestLevelJump(arg); };  // functor 0x1bbf090
    if (name == "RequestLevelJumpInCurrentLevel") return [](const ActionArg& arg) { return RequestLevelJumpInCurrentLevel(arg); };  // functor 0x1bbf0d8
    if (name == "RequestWarp") return [](const ActionArg& arg) { return RequestWarp(arg); };  // functor 0x1bbf120
    if (name == "RequestRestartWarp") return [](const ActionArg& arg) { return RequestRestartWarp(arg); };  // functor 0x1bbf168
    if (name == "Save") return [](const ActionArg&) -> ActionResult { return {}; };  // functor 0x1bbf480
    if (name == "SaveForGameClear") return [](const ActionArg& arg) { return SaveForGameClear(arg); };  // functor 0x1bbf1b0
    if (name == "Retry") return [](const ActionArg& arg) { return Retry(arg); };  // functor 0x1bbf438
    if (name == "Quit") return [](const ActionArg& arg) { return Quit(arg); };  // functor 0x1bbf3f0
    if (name == "GoToEnding") return [](const ActionArg& arg) { return GoToEnding(arg); };  // functor 0x1bbf1f8
    if (name == "RequestAutoSave") return [](const ActionArg& arg) { return RequestAutoSave(arg); };  // functor 0x1bbf240
    if (name == "RequestAutoSaveCaptureFirst") return [](const ActionArg& arg) { return RequestAutoSaveCaptureFirst(arg); };  // functor 0x1bbf288
    if (name == "LoadZone") return [](const ActionArg& arg) { return LoadZone(arg); };  // functor 0x1bbf2d0
    if (name == "OverwriteZone") return [](const ActionArg& arg) { return OverwriteZone(arg); };  // functor 0x1bbf318
    if (name == "ForbidLaunchApplet") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbf360
        forbidLaunchApplet();
        return {};
    };
    if (name == "UnforbidLaunchApplet") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbf3a8
        int count = gForbidLaunchAppletCount - 1;
        if (count > 0) gForbidLaunchAppletCount = count;
        else if (count == 0) unforbidLaunchApplet();
        return {};
    };
    return {};
}

// 0x0813690 _ZN5event23resolveFlowControlQueryERKN3ore10StringViewE
QueryHandler resolveFlowControlQuery(const ore::StringView& name) {
    if (name == "Branch") return [](const QueryArg& arg) { return Branch(arg); };  // functor 0x1bbee08
    if (name == "Random") return [](const QueryArg& arg) { return Random(arg); };  // functor 0x1bbedc0
    if (name == "CompareInt") return [](const QueryArg& arg) { return CompareInt(arg); };  // functor 0x1bbece8
    if (name == "CompareFloat") return [](const QueryArg& arg) { return CompareFloat(arg); };  // functor 0x1bbed30
    if (name == "CompareString") return [](const QueryArg& arg) { return CompareString(arg); };  // functor 0x1bbed78
    return {};
}

// 0x0813b20 _ZN5event24resolveFlowControlActionERKN3ore10StringViewE
ActionHandler resolveFlowControlAction(const ore::StringView& name) {
    if (name == "SetReturnValue") return [](const ActionArg& arg) { return SetReturnValue(arg); };  // functor 0x1bbee50
    if (name == "PreloadTimeline") return [](const ActionArg& arg) { return PreloadTimeline(arg); };  // functor 0x1bbee98
    if (name == "InvokeTimeline") return [](const ActionArg& arg) { return InvokeTimeline(arg); };  // functor 0x1bbeee0
    if (name == "InvokeStreamSyncTimeline") return [](const ActionArg& arg) { return InvokeStreamSyncTimeline(arg); };  // functor 0x1bbef28
    return {};
}

// 0x08133b0 _ZN5event17resolveFadeActionERKN3ore10StringViewE
ActionHandler resolveFadeAction(const ore::StringView& name) {
    if (name == "StartParam") return [](const ActionArg& arg) { return StartParam(arg); };  // functor 0x1bbeb80
    if (name == "StartPreset") return [](const ActionArg& arg) { return StartPreset(arg); };  // functor 0x1bbebc8
    if (name == "StartParamTL") return [](const ActionArg& arg) { return StartParamTL(arg); };  // functor 0x1bbec10
    return {};
}

// 0x08125a0 _ZN5event25resolveRapidflowGameQueryERKN3ore10StringViewE
QueryHandler resolveRapidflowGameQuery(const ore::StringView& name) {
    if (name == "GetGameResult") return [](const QueryArg&) { return int(GameSession::instance().mResult); };  // functor 0x1bbe7d8
    if (name == "GetTimeAttackResult") return [](const QueryArg&) { return getTimeAttackResult(GameSession::instance().mTimeAttack); };  // functor 0x1bbe820
    if (name == "IsNewRecrod") return [](const QueryArg&) { return int(GameSession::instance().mIsNewRecord); };  // functor 0x1bbe868
    if (name == "IsPlaying") return [](const QueryArg&) {  // functor 0x1bbe8b0
        uint8_t state = GameSession::instance().mState;
        return int(state != 0 && state != 4);
    };
    if (name == "GetGameMode") return [](const QueryArg&) { return GameSession::instance().mMode == 2 ? 2 : 1; };  // functor 0x1bbe8f8
    return {};
}

// 0x0812c50 _ZN5event26resolveRapidflowGameActionERKN3ore10StringViewE
ActionHandler resolveRapidflowGameAction(const ore::StringView& name) {
    if (name == "SetGameConfig") return [](const ActionArg& arg) { return SetGameConfig(arg); };  // functor 0x1bbe940
    if (name == "StartGame") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbe988
        GameSession::instance().start();
        return {};
    };
    if (name == "EndGame") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbeaa8
        GameSession::instance().end();
        return {};
    };
    if (name == "CancelGame") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbe9d0
        GameSession::instance().cancel();
        return {};
    };
    if (name == "StartTimerUI") return [](const ActionArg& arg) { return StartTimerUI(arg); };  // functor 0x1bbea18
    if (name == "StartGameUI") return [](const ActionArg& arg) { return StartGameUI(arg); };  // functor 0x1bbea60
    return {};
}

// Only used below, where it is inlined.
static int CheckCanReceiveDungeon(const QueryArg&) {
    const auto& infos = PanelDungeonManager::instance().mInfos;
    for (unsigned i = 0; i < infos.size(); ++i) {
        if (!gGameData.mPanelSave->mReceived[infos[i].mIndex]) return 1;
    }
    return 0;
}

// 0x0811280 _ZN5event24resolvePanelDungeonQueryERKN3ore10StringViewE
QueryHandler resolvePanelDungeonQuery(const ore::StringView& name) {
    if (name == "CheckPanelDungeon") return [](const QueryArg&) { return int(PanelDungeonManager::instance().mIsActive != 0); };  // functor 0x1bbe238
    if (name == "CheckCanReceiveDungeon") return [](const QueryArg& arg) { return CheckCanReceiveDungeon(arg); };  // functor 0x1bbe280
    if (name == "CheckSpecialAmiiboGift") return [](const QueryArg&) {  // functor 0x1bbe2c8
        PanelDungeonManager::instance();
        return int(isSpecialAmiiboGift());
    };
    if (name == "CheckCompleteAmiiboGift") return [](const QueryArg&) {  // functor 0x1bbe310
        PanelDungeonManager::instance();
        if (gGameData.mPanelSave->mAmiiboGiftCount < 5) return 0;
        return int(gGameData.mPanelFlags.check(32));
    };
    if (name == "ResultAmiiboGift") return [](const QueryArg&) {  // functor 0x1bbe358
        PanelDungeonManager::instance();
        return getAmiiboGiftResult();
    };
    if (name == "CheckRetryReason") return [](const QueryArg&) { return int(PanelDungeonManager::instance().mRetryReason); };  // functor 0x1bbe3a0
    if (name == "CheckRetireResult") return [](const QueryArg& arg) { return CheckRetireResult(arg); };  // functor 0x1bbe3e8
    if (name == "CheckPanelAddStone") return [](const QueryArg& arg) { return CheckPanelAddStone(arg); };  // functor 0x1bbe430
    return {};
}

// 0x0811cb0 _ZN5event25resolvePanelDungeonActionERKN3ore10StringViewE
ActionHandler resolvePanelDungeonAction(const ore::StringView& name) {
    if (name == "RetryCommon") return [](const ActionArg& arg) { return RetryCommon(arg); };  // functor 0x1bbe478
    if (name == "RetryTimeLimit") return [](const ActionArg& arg) { return RetryTimeLimit(arg); };  // functor 0x1bbe4c0
    if (name == "Retire") return [](const ActionArg& arg) { return Retire(arg); };  // functor 0x1bbe700
    if (name == "EndAdventure") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbe508
        endAdventure(&PanelDungeonManager::instance());
        return {};
    };
    if (name == "ShowPanelMenuUi") return [](const ActionArg& arg) { return ShowPanelMenuUi(arg); };  // functor 0x1bbe550
    if (name == "ShowAmiiboUi") return [](const ActionArg& arg) { return ShowAmiiboUi(arg); };  // functor 0x1bbe598
    if (name == "ShowAmiiboReceiveUi") return [](const ActionArg& arg) { return ShowAmiiboReceiveUi(arg); };  // functor 0x1bbe5e0
    if (name == "ShowAmiiboGiftUi") return [](const ActionArg& arg) { return ShowAmiiboGiftUi(arg); };  // functor 0x1bbe628
    if (name == "ShowRetireUi") return [](const ActionArg& arg) { return ShowRetireUi(arg); };  // functor 0x1bbe670
    if (name == "ShowPanelTutorialUi") return [](const ActionArg& arg) { return ShowPanelTutorialUi(arg); };  // functor 0x1bbe6b8
    return {};
}


static QueryHandler resolveWarpUIQuery(const ore::StringView& name) {
    if (name == "GetResult") return [](const QueryArg&) { return warp_ui::GetResult(); };  // functor 0x1bc0dd0
    return {};
}

static QueryHandler resolveGameOverUIQuery(const ore::StringView& name) {
    if (name == "GetResult") return [](const QueryArg&) { return game_over_ui::GetResult(); };  // functor 0x1bc0c20
    return {};
}

static QueryHandler resolvePanelResultUIQuery(const ore::StringView& name) {
    if (name == "CheckNewReward") return [](const QueryArg&) {  // functor 0x1bc0b00
        PanelDungeonManager::instance();
        return int(hasNewPanelReward());
    };
    return {};
}

static ActionHandler resolvePanelResultUIAction(const ore::StringView& name) {
    if (name == "Show") return [](const ActionArg& arg) { return panel_result_ui::Show(arg); };  // functor 0x1bc0b48
    return {};
}

static ActionHandler resolveTimerAction(const ore::StringView& name) {
    if (name == "Wait") return [](const ActionArg& arg) { return timer::Wait(arg); };  // functor 0x1bc0758
    return {};
}

static ActionHandler resolveAudioAction(const ore::StringView& name) {
    if (name == "PlayOneshotSystemSE") return [](const ActionArg& arg) { return audio::PlayOneshotSystemSE(arg); };  // functor 0x1bbf678
    if (name == "PlayJingle") return [](const ActionArg& arg) { return audio::PlayJingle(arg); };  // functor 0x1bbf6c0
    if (name == "PlayJingleNotWait") return [](const ActionArg& arg) { return audio::PlayJingleNotWait(arg); };  // functor 0x1bbf708
    if (name == "PlayJingleTimeWait") return [](const ActionArg& arg) { return audio::PlayJingleTimeWait(arg); };  // functor 0x1bbf750
    if (name == "PlayBGM") return [](const ActionArg& arg) { return audio::PlayBGM(arg); };  // functor 0x1bbfea0
    if (name == "StopAllBGM") return [](const ActionArg& arg) { return audio::StopAllBGM(arg); };  // functor 0x1bbf798
    if (name == "StopBGM") return [](const ActionArg& arg) { return audio::StopBGM(arg); };  // functor 0x1bbfe58
    if (name == "Prepare") return [](const ActionArg& arg) { return audio::Prepare(arg); };  // functor 0x1bbfe10
    if (name == "PlayZoneBGM") return [](const ActionArg& arg) { return audio::PlayZoneBGM(arg); };  // functor 0x1bbf7e0
    if (name == "SetBGMVolume") return [](const ActionArg& arg) { return audio::SetBGMVolume(arg); };  // functor 0x1bbf828
    if (name == "SetBGMPitch") return [](const ActionArg& arg) { return audio::SetBGMPitch(arg); };  // functor 0x1bbf870
    if (name == "SetBGMTrackVolume") return [](const ActionArg& arg) { return audio::SetBGMTrackVolume(arg); };  // functor 0x1bbf8b8
    if (name == "OnGameOver") return [](const ActionArg& arg) { return audio::OnGameOver(arg); };  // functor 0x1bbf900
    if (name == "PlayZoneBaseAmbience") return [](const ActionArg& arg) { return audio::PlayZoneBaseAmbience(arg); };  // functor 0x1bbf948
    if (name == "StopZoneBaseAmbience") return [](const ActionArg& arg) { return audio::StopZoneBaseAmbience(arg); };  // functor 0x1bbf990
    if (name == "PlayZoneAudio") return [](const ActionArg& arg) { return audio::PlayZoneAudio(arg); };  // functor 0x1bbf9d8
    if (name == "StopZoneAudio") return [](const ActionArg& arg) { return audio::StopZoneAudio(arg); };  // functor 0x1bbfa20
    if (name == "WaitSamplePosition") return [](const ActionArg& arg) { return audio::WaitSamplePosition(arg); };  // functor 0x1bbfa68
    if (name == "WaitForEndPlayBgm") return [](const ActionArg& arg) { return audio::WaitForEndPlayBgm(arg); };  // functor 0x1bbfab0
    if (name == "PlayAndWaitMusicalInstrument") return [](const ActionArg& arg) { return audio::PlayAndWaitMusicalInstrument(arg); };  // functor 0x1bbfaf8
    if (name == "SetSeVolume") return [](const ActionArg& arg) { return audio::SetSeVolume(arg); };  // functor 0x1bbfb40
    if (name == "PlayBaseAmbienceSe") return [](const ActionArg& arg) { return audio::PlayBaseAmbienceSe(arg); };  // functor 0x1bbfb88
    if (name == "TurtleBgmHalfwayPlay") return [](const ActionArg&) -> ActionResult {  // functor 0x1bbfbd0
        playTurtleBgmFromHalfway();
        return {};
    };
    if (name == "StopSE") return [](const ActionArg& arg) { return audio::StopSE(arg); };  // functor 0x1bbfdc8
    if (name == "SetMountainDelayEffect") return [](const ActionArg& arg) { return audio::SetMountainDelayEffect(arg); };  // functor 0x1bbfc18
    if (name == "ClearDelayEffect") return [](const ActionArg& arg) { return audio::ClearDelayEffect(arg); };  // functor 0x1bbfc60
    if (name == "StopOtherThanSystemSE") return [](const ActionArg& arg) { return audio::StopOtherThanSystemSE(arg); };  // functor 0x1bbfca8
    if (name == "StopZoneBgm") return [](const ActionArg& arg) { return audio::StopZoneBgm(arg); };  // functor 0x1bbfcf0
    if (name == "StopWindAmbienceSE") return [](const ActionArg& arg) { return audio::StopWindAmbienceSE(arg); };  // functor 0x1bbfd38
    if (name == "CancelStopWindAmbienceSE") return [](const ActionArg& arg) { return audio::CancelStopWindAmbienceSE(arg); };  // functor 0x1bbfd80
    return {};
}

// Used by registerSystem:
// 0x0810ae0 _ZNSt3__18functionIFNS0_IFNS_10shared_ptrIN5event10ActionTaskEEERKNS2_9ActionArgEEEEPKN3ore10StringViewEEE4swapERSF_
// 0x0810c20 _ZNSt3__18functionIFNS0_IFiRKN5event8QueryArgEEEEPKN3ore10StringViewEEE4swapERSC_
// 0x080e910 _ZN5event18registerEventFlagsEPNSt3__113unordered_mapIN4evfl7ActorIdENS2_13ActorHandlersENS3_4HashENS3_5EqualENS0_9allocatorINS0_4pairIKS3_S4_EEEEEERKN3ore10StringViewE
void registerEventFlags(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveEventFlagsAction(*n); },  // functor 0x1bc16d0
                   [](const ore::StringView* n) { return resolveEventFlagsQuery(*n); });  // functor 0x1bc1718
}

static void registerInventory(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveInventoryAction(*n); },  // functor 0x1bc1178
                   [](const ore::StringView* n) { return resolveInventoryQuery(*n); });  // functor 0x1bc11c0
}

// 0x080e9f0 _ZN5event14registerDialogEPNSt3__113unordered_mapIN4evfl7ActorIdENS2_13ActorHandlersENS3_4HashENS3_5EqualENS0_9allocatorINS0_4pairIKS3_S4_EEEEEERKN3ore10StringViewE
void registerDialog(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveDialogAction(*n); },  // functor 0x1bc0ea8
                   [](const ore::StringView* n) { return resolveDialogQuery(*n); });  // functor 0x1bc0ef0
}

static void registerWarpUI(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveWarpUIAction(*n); },  // functor 0x1bc0d40
                   [](const ore::StringView* n) { return resolveWarpUIQuery(*n); });  // functor 0x1bc0d88
}

static void registerGameOverUI(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveGameOverUIAction(*n); },  // functor 0x1bc0b90
                   [](const ore::StringView* n) { return resolveGameOverUIQuery(*n); });  // functor 0x1bc0bd8
}

static void registerPanelResultUI(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolvePanelResultUIAction(*n); },  // functor 0x1bc0a70
                   [](const ore::StringView* n) { return resolvePanelResultUIQuery(*n); });  // functor 0x1bc0ab8
}

static void registerHud(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveHudAction(*n); },  // functor 0x1bc07a0
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bc07e8
}

static void registerTimer(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveTimerAction(*n); },  // functor 0x1bc06c8
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bc0710
}

static void registerCamera(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveCameraAction(*n); },  // functor 0x1bc0170
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bc01b8
}

static void registerEnvironment(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveEnvironmentAction(*n); },  // functor 0x1bbfee8
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bbff30
}

static void registerAudio(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveAudioAction(*n); },  // functor 0x1bbf5e8
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bbf630
}

static void registerVibration(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveVibrationAction(*n); },  // functor 0x1bbf4c8
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bbf510
}

static void registerGameControl(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveGameControlAction(*n); },  // functor 0x1bbef70
                   [](const ore::StringView* n) { return resolveGameControlQuery(*n); });  // functor 0x1bbefb8
}

static void registerFlowControl(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveFlowControlAction(*n); },  // functor 0x1bbec58
                   [](const ore::StringView* n) { return resolveFlowControlQuery(*n); });  // functor 0x1bbeca0
}

static void registerFade(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveFadeAction(*n); },  // functor 0x1bbeaf0
                   [](const ore::StringView*) { return QueryHandler(); });  // functor 0x1bbeb38
}

static void registerRapidflowGame(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveRapidflowGameAction(*n); },  // functor 0x1bbe748
                   [](const ore::StringView* n) { return resolveRapidflowGameQuery(*n); });  // functor 0x1bbe790
}

// 0x080ead0 _ZN5event20registerPanelDungeonEPNSt3__113unordered_mapIN4evfl7ActorIdENS2_13ActorHandlersENS3_4HashENS3_5EqualENS0_9allocatorINS0_4pairIKS3_S4_EEEEEERKN3ore10StringViewE
void registerPanelDungeon(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolvePanelDungeonAction(*n); },  // functor 0x1bbe1a8
                   [](const ore::StringView* n) { return resolvePanelDungeonQuery(*n); });  // functor 0x1bbe1f0
}

void registerPlayer(EventPlayer* player);       // 0x080ebb0, in EventActors.cpp
bool hasCompanion(const EventPlayer* player);   // 0x080ed90
void registerCompanion(EventPlayer* player);    // 0x080f160

// 0x080cbd0 _ZN5event11EventPlayerD2Ev
// 0x080cdb0 _ZNSt3__14pairIKN4evfl7ActorIdENS1_13ActorHandlersEED2Ev
EventPlayer::~EventPlayer() {}

// 0x080db00 _ZN5event11EventPlayer15registerSystemsEv
void EventPlayer::registerSystems() {
    evfl::addActor(&mBindings, "EventFlags", {}, nullptr);
    evfl::addActor(&mBindings, "Inventory", {}, nullptr);
    evfl::addActor(&mBindings, "Dialog", {}, nullptr);
    evfl::addActor(&mBindings, "WarpUI", {}, nullptr);
    evfl::addActor(&mBindings, "GameOverUI", {}, nullptr);
    evfl::addActor(&mBindings, "PanelResultUI", {}, nullptr);
    evfl::addActor(&mBindings, "Hud", {}, nullptr);
    evfl::addActor(&mBindings, "Timer", {}, nullptr);
    evfl::addActor(&mBindings, "Camera", {}, nullptr);
    evfl::addActor(&mBindings, "Environment", {}, nullptr);
    evfl::addActor(&mBindings, "Audio", {}, nullptr);
    evfl::addActor(&mBindings, "Vibration", {}, nullptr);
    evfl::addActor(&mBindings, "GameControl", {}, nullptr);
    evfl::addActor(&mBindings, "FlowControl", {}, nullptr);
    evfl::addActor(&mBindings, "Fade", {}, nullptr);
    evfl::addActor(&mBindings, "RapidflowGame", {}, nullptr);
    evfl::addActor(&mBindings, "PanelDungeon", {}, nullptr);

    registerEventFlags(&mBindings, "EventFlags");
    registerInventory(&mBindings, "Inventory");
    registerDialog(&mBindings, "Dialog");
    registerWarpUI(&mBindings, "WarpUI");
    registerGameOverUI(&mBindings, "GameOverUI");
    registerPanelResultUI(&mBindings, "PanelResultUI");
    registerHud(&mBindings, "Hud");
    registerTimer(&mBindings, "Timer");
    registerCamera(&mBindings, "Camera");
    registerEnvironment(&mBindings, "Environment");
    registerAudio(&mBindings, "Audio");
    registerVibration(&mBindings, "Vibration");
    registerGameControl(&mBindings, "GameControl");
    registerFlowControl(&mBindings, "FlowControl");
    registerFade(&mBindings, "Fade");
    registerRapidflowGame(&mBindings, "RapidflowGame");
    registerPanelDungeon(&mBindings, "PanelDungeon");

    registerPlayer(this);
    if (hasCompanion(this)) registerCompanion(this);
}

}  // namespace event
