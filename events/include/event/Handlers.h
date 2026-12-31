#pragma once
#include "event/EventArgs.h"

// Handlers of the event systems, by the name a flow uses. Each system has its own source file.
namespace event {

// EventFlags
int CheckFlag(const QueryArg& arg);
int CheckLevelFlag(const QueryArg& arg);
ActionResult SetLevelFlag(const ActionArg& arg);
ActionResult SetFlag(const ActionArg& arg);

// Inventory
int HasAllInstruments(const QueryArg& arg);
int HasPrize(const QueryArg& arg);
int EquipItem(const QueryArg& arg);
int HasBottle(const QueryArg& arg);
int HasItem(const QueryArg& arg);
ActionResult AddItemByKey(const ActionArg& arg);
ActionResult AddPrizeByKey(const ActionArg& arg);
ActionResult RemoveItem(const ActionArg& arg);
ActionResult DecrementBomb(const ActionArg& arg);
ActionResult DecrementArrow(const ActionArg& arg);
ActionResult DecrementPowder(const ActionArg& arg);
ActionResult DecrementSmallKey(const ActionArg& arg);
ActionResult SetWarashibeItem(const ActionArg& arg);
ActionResult AddSecretShell(const ActionArg& arg);
ActionResult AddGoldenLeaf(const ActionArg& arg);
ActionResult AddBottle(const ActionArg& arg);
ActionResult AddItem(const ActionArg& arg);

// Dialog
namespace dialog {
int GetLastResult(const QueryArg& arg);
int GetLastResult4(const QueryArg& arg);
ActionResult ShowKeep(const ActionArg& arg);
ActionResult ShowSystemDialog(const ActionArg& arg);
ActionResult ShowItemGetMessage(const ActionArg& arg);
ActionResult ShowInstrumentMessage(uint8_t dungeon);
ActionResult ShowTL(const ActionArg& arg);
ActionResult Show(const ActionArg& arg);
}  // namespace dialog

// WarpUI
namespace warp_ui {
int GetResult();  // the unused argument is removed by the linker
ActionResult JumpToSelectedLocation(const ActionArg& arg);
ActionResult Show(const ActionArg& arg);
}  // namespace warp_ui

// GameOverUI: the three handlers differ only in the screen they show.
ActionResult showResultScreen(int screen);  // 0x07eb110
namespace game_over_ui {
int GetResult();  // the unused argument is removed by the linker
}  // namespace game_over_ui

// PanelResultUI
namespace panel_result_ui {
ActionResult Show(const ActionArg& arg);
}  // namespace panel_result_ui

// Timer
namespace timer {
ActionResult Wait(const ActionArg& arg);
}  // namespace timer

// Audio
namespace audio {
ActionResult PlayOneshotSystemSE(const ActionArg& arg);
ActionResult PlayJingle(const ActionArg& arg);
ActionResult PlayJingleNotWait(const ActionArg& arg);
ActionResult PlayJingleTimeWait(const ActionArg& arg);
ActionResult PlayBGM(const ActionArg& arg);
ActionResult StopAllBGM(const ActionArg& arg);
ActionResult StopBGM(const ActionArg& arg);
ActionResult Prepare(const ActionArg& arg);
ActionResult PlayZoneBGM(const ActionArg& arg);
ActionResult SetBGMVolume(const ActionArg& arg);
ActionResult SetBGMPitch(const ActionArg& arg);
ActionResult SetBGMTrackVolume(const ActionArg& arg);
ActionResult OnGameOver(const ActionArg& arg);
ActionResult PlayZoneBaseAmbience(const ActionArg& arg);
ActionResult StopZoneBaseAmbience(const ActionArg& arg);
ActionResult PlayZoneAudio(const ActionArg& arg);
ActionResult StopZoneAudio(const ActionArg& arg);
ActionResult WaitSamplePosition(const ActionArg& arg);
ActionResult WaitForEndPlayBgm(const ActionArg& arg);
ActionResult PlayAndWaitMusicalInstrument(const ActionArg& arg);
ActionResult SetSeVolume(const ActionArg& arg);
ActionResult PlayBaseAmbienceSe(const ActionArg& arg);
ActionResult StopSE(const ActionArg& arg);
ActionResult SetMountainDelayEffect(const ActionArg& arg);
ActionResult ClearDelayEffect(const ActionArg& arg);
ActionResult StopOtherThanSystemSE(const ActionArg& arg);
ActionResult StopZoneBgm(const ActionArg& arg);
ActionResult StopWindAmbienceSE(const ActionArg& arg);
ActionResult CancelStopWindAmbienceSE(const ActionArg& arg);
}  // namespace audio

// Hud
ActionResult ShowRupee(const ActionArg& arg);
ActionResult WaitRupeeCount(const ActionArg& arg);
ActionResult SetHeartUpdateEnable(const ActionArg& arg);
ActionResult PlayCraneInAnim(const ActionArg& arg);
ActionResult PlayCraneOutAnim(const ActionArg& arg);
ActionResult PlayInAnim(const ActionArg& arg);
ActionResult PlayOutAnim(const ActionArg& arg);
ActionResult SetOpenMenuEnable(const ActionArg& arg);

// Camera
ActionResult Activate(const ActionArg& arg);
ActionResult FocusCameraReset(const ActionArg& arg);
ActionResult ApplyPreset(const ActionArg& arg);
ActionResult SetLookAtOffsetAdditional(const ActionArg& arg);
ActionResult SetFixedCamera(const ActionArg& arg);
ActionResult SetFixedCameraWithChase(const ActionArg& arg);
ActionResult SetFocusedCamera(const ActionArg& arg);
ActionResult LookAt2ActorsCenterAsTalker(const ActionArg& arg);
ActionResult LookAt3ActorsCenterAsTalker(const ActionArg& arg);
ActionResult WaitZeldaScroll(const ActionArg& arg);
ActionResult SetTonemapExposure(const ActionArg& arg);
ActionResult SetTonemapExposureTL(const ActionArg& arg);
ActionResult Quake(const ActionArg& arg);
ActionResult Shake(const ActionArg& arg);
ActionResult Reset(const ActionArg& arg);
ActionResult ShakeTL(const ActionArg& arg);
ActionResult QuakeTL(const ActionArg& arg);

// Environment
ActionResult ChangeEnvironment(const ActionArg& arg);
ActionResult ChangeEnvironmentNonWait(const ActionArg& arg);
ActionResult SetLookAtEnvironmentNonWait(const ActionArg& arg);
ActionResult StashSaveDepthOfField(const ActionArg& arg);
ActionResult StashPopDepthOfField(const ActionArg& arg);
ActionResult StashSaveIntensity(const ActionArg& arg);
ActionResult StashPopIntensity(const ActionArg& arg);

// Vibration
ActionResult PlayVibration(const ActionArg& arg);
ActionResult StopAllVibration(const ActionArg& arg);

// GameControl
int CompareCurrentLevelTime(const QueryArg& arg);
int ComparePreviousLevelTime(const QueryArg& arg);
ActionResult RequestLevelJump(const ActionArg& arg);
ActionResult RequestLevelJumpInCurrentLevel(const ActionArg& arg);
ActionResult RequestWarp(const ActionArg& arg);
ActionResult RequestRestartWarp(const ActionArg& arg);
ActionResult SaveForGameClear(const ActionArg& arg);
ActionResult GoToEnding(const ActionArg& arg);
ActionResult RequestAutoSave(const ActionArg& arg);
ActionResult RequestAutoSaveCaptureFirst(const ActionArg& arg);
ActionResult LoadZone(const ActionArg& arg);
ActionResult OverwriteZone(const ActionArg& arg);
ActionResult Quit(const ActionArg& arg);
ActionResult Retry(const ActionArg& arg);

// FlowControl
int CompareInt(const QueryArg& arg);
int CompareFloat(const QueryArg& arg);
int CompareString(const QueryArg& arg);
int Random(const QueryArg& arg);
int Branch(const QueryArg& arg);
ActionResult SetReturnValue(const ActionArg& arg);
ActionResult PreloadTimeline(const ActionArg& arg);
ActionResult InvokeTimeline(const ActionArg& arg);
ActionResult InvokeStreamSyncTimeline(const ActionArg& arg);

// Fade
ActionResult StartParam(const ActionArg& arg);
ActionResult StartPreset(const ActionArg& arg);
ActionResult StartParamTL(const ActionArg& arg);

// RapidflowGame
ActionResult SetGameConfig(const ActionArg& arg);
ActionResult StartTimerUI(const ActionArg& arg);
ActionResult StartGameUI(const ActionArg& arg);

// PanelDungeon
int CheckRetireResult(const QueryArg& arg);
int CheckPanelAddStone(const QueryArg& arg);
ActionResult RetryCommon(const ActionArg& arg);
ActionResult RetryTimeLimit(const ActionArg& arg);
ActionResult ShowPanelMenuUi(const ActionArg& arg);
ActionResult ShowAmiiboUi(const ActionArg& arg);
ActionResult ShowAmiiboReceiveUi(const ActionArg& arg);
ActionResult ShowAmiiboGiftUi(const ActionArg& arg);
ActionResult ShowRetireUi(const ActionArg& arg);
ActionResult ShowPanelTutorialUi(const ActionArg& arg);
ActionResult Retire(const ActionArg& arg);

}  // namespace event
