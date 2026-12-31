// "GameControl" event system: level changes, saving and play time.
#include "event/Handlers.h"
#include "event/FlowPlayer.h"
#include "game/GameState.h"
#include "game/PanelDungeon.h"
#include "game/Retry.h"
#include "game/World.h"

namespace event {

static const float cMicrosecondsPerSecond = 1000000.0f;

// 0x0800710 _ZN5event13OverwriteZoneERKNS_9ActionArgE
ActionResult OverwriteZone(const ActionArg& arg) {
    ore::StringView condition = arg.params().getString("conditionName");
    std::shared_ptr<Level> holder = World::instance().mScene->findLevel();
    if (Level* level = holder.get()) {
        if (ZoneOverwriter* zones = dynamicCast<ZoneOverwriter>(level->mZones)) zones->overwrite(condition);
    }
    return {};
}

// 0x0800bd0 _ZN5event23CompareCurrentLevelTimeERKNS_8QueryArgE
int CompareCurrentLevelTime(const QueryArg& arg) {
    float time = arg.params().getFloat("time");
    float elapsed = (gGameData.mClock->mNow - gGameData.mSave->mLevelStartTime) / cMicrosecondsPerSecond;
    return !(elapsed < time);
}

// 0x0800c50 _ZN5event24ComparePreviousLevelTimeERKNS_8QueryArgE
int ComparePreviousLevelTime(const QueryArg& arg) {
    float time = arg.params().getFloat("time");
    return !(gGameData.mSave->mPreviousLevelTime / cMicrosecondsPerSecond < time);
}

// 0x07ff680 _ZN5event16SaveForGameClearERKNS_9ActionArgE
ActionResult SaveForGameClear(const ActionArg&) {
    ore::copyString("Field", gGameData.mSave->mLevelName, sizeof(SaveData::mLevelName));
    ore::copyString("Field_01G", gGameData.mSave->mZoneName, sizeof(SaveData::mZoneName));
    nn::util::Vector3f position = nn::util::Vector3f::ConstantZero;
    gGameData.mSave->mPosition[0] = position.GetX();
    gGameData.mSave->mPosition[1] = position.GetY();
    gGameData.mSave->mPosition[2] = position.GetZ();
    gGameData.mSave->_121 = 0;
    return {};
}

// 0x07ff160 _ZN5event16RequestLevelJumpERKNS_9ActionArgE
ActionResult RequestLevelJump(const ActionArg& arg) {
    ore::StringView level = arg.params().getString("level");
    ore::StringView locator = arg.params().getString("locator");
    float x = arg.params().getFloat("offsetX");
    float z = arg.params().getFloat("offsetZ");
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    nn::util::Vector3f offset(x, 0.0f, z);
    if (player != nullptr) player->requestJump(level, locator, offset);
    return {};
}

// 0x07ff2d0 _ZN5event30RequestLevelJumpInCurrentLevelERKNS_9ActionArgE
ActionResult RequestLevelJumpInCurrentLevel(const ActionArg& arg) {
    ore::StringView level = gGameData.mSave->mLevelName;
    ore::StringView locator = arg.params().getString("locator");
    float x = arg.params().getFloat("offsetX");
    float z = arg.params().getFloat("offsetZ");
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    nn::util::Vector3f offset(x, 0.0f, z);
    if (player != nullptr) player->requestJump(level, locator, offset);
    return {};
}

// 0x07ff430 _ZN5event11RequestWarpERKNS_9ActionArgE
ActionResult RequestWarp(const ActionArg& arg) {
    ore::StringView locator = arg.params().getString("locator");
    float x = arg.params().getFloat("offsetX");
    float z = arg.params().getFloat("offsetZ");
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    nn::util::Vector3f offset(x, 0.0f, z);
    if (player != nullptr) player->requestWarp(locator, offset);
    return {};
}

// 0x07ff580 _ZN5event18RequestRestartWarpERKNS_9ActionArgE
ActionResult RequestRestartWarp(const ActionArg& arg) {
    if (PanelDungeonManager::instance().mIsActive) {
        restartPanelDungeon(&PanelDungeonManager::instance());
        return RequestLevelJumpInCurrentLevel(arg);
    }
    return RequestWarp(arg);
}

// 0x07ff710 _ZN5event5RetryERKNS_9ActionArgE
ActionResult Retry(const ActionArg& arg) {
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    RetryState::instance();
    gIsRetry = true;
    if (player != nullptr) player->requestJump({}, "$RETRY", nn::util::Vector3f::ConstantZero);
    return {};
}

// 0x07ff840 _ZN5event4QuitERKNS_9ActionArgE
ActionResult Quit(const ActionArg& arg) {
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    if (player != nullptr) player->requestJump({}, "$QUIT", nn::util::Vector3f::ConstantZero);
    return {};
}

// 0x07ff900 _ZN5event10GoToEndingERKNS_9ActionArgE
ActionResult GoToEnding(const ActionArg& arg) {
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    if (player != nullptr) player->requestJump({}, "$ENDING", nn::util::Vector3f::ConstantZero);
    return {};
}

}  // namespace event
