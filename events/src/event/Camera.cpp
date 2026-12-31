// "Camera" event system.
#include <algorithm>
#include "event/FlowRunner.h"
#include "event/Handlers.h"
#include "game/Camera.h"
#include "game/LoadManager.h"
#include "game/ToneMap.h"
#include "game/Transform.h"
#include "game/World.h"

namespace event {

// 0x07f3f30 _ZN8TimeTaskD1Ev
// 0x07f3f90 _ZN8TimeTaskD0Ev
// 0x07f3fe0 _ZN8TimeTask5endedEv
// 0x07f3ff0 _ZN8TimeTask6isDoneEv
// 0x07f4010 _ZN8TimeTask6updateEv
// 0x07f4050 _ZN8TimeTask4skipEv
// 0x07f4080 _ZN8TimeTask9isSkippedEv
// 0x07f4090 _ZTv0_n24_N8TimeTaskD1Ev
// 0x07f4100 _ZTv0_n24_N8TimeTaskD0Ev
// 0x07f4160 _ZTv0_n32_N8TimeTask4skipEv
// 0x07f41a0 _ZTv0_n40_N8TimeTask9isSkippedEv
// 0x07f41c0 _ZNSt3__120__shared_ptr_emplaceI8TimeTaskNS_9allocatorIS1_EEED2Ev
// 0x07f4240 _ZNSt3__120__shared_ptr_emplaceI8TimeTaskNS_9allocatorIS1_EEED0Ev
// 0x07f42c0 _ZNSt3__120__shared_ptr_emplaceI8TimeTaskNS_9allocatorIS1_EEE16__on_zero_sharedEv

// 0x07f5970 _ZN5event11ApplyPresetERKNS_9ActionArgE
ActionResult ApplyPreset(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("name");
    float chaseRatio = arg.params().getFloat("chaseRatio");
    std::shared_ptr<Zone> zone = World::instance().mZone;
    if (!isAlive<const Zone>(zone)) return nullptr;
    zone->cameras()->mPresets.apply(name.data(), name.size(), chaseRatio);
    return nullptr;
}

// 0x07f4340 _ZN5event8ActivateERKNS_9ActionArgE
ActionResult Activate(const ActionArg&) {
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    camera->blend(1.0f, level->mDepthOfField);
    camera->disable();
    return nullptr;
}

// 0x07f4610 _ZN5event5ResetERKNS_9ActionArgE
// 0x07f4f30 _ZNSt3__110__function6__funcIZN5event5ResetERKNS2_9ActionArgEE3$_0NS_9allocatorIS6_EEFbvEEclEv
// 0x07f4ce0 _ZNSt3__110__function6__funcIZN5event5ResetERKNS2_9ActionArgEE3$_1NS_9allocatorIS6_EEFvvEEclEv
ActionResult Reset(const ActionArg& arg) {
    float chaseRatio = arg.params().getFloat("chaseRatio");
    {
        std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
        camera->mChaseRatio = chaseRatio;
        camera->disable();
    }
    if (chaseRatio >= 1.0f) return nullptr;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    if (level->mCameraBlend.isDone()) return nullptr;
    return World::instance().mTasks.wait([level] { return level->mCameraBlend.isDone(); },
                                         [level] { level->mCameraBlend.finish(); }, false, TaskOptions());
}

// 0x07f4f60 _ZN5event16FocusCameraResetERKNS_9ActionArgE
// 0x07f5940 _ZNSt3__110__function6__funcIZN5event16FocusCameraResetERKNS2_9ActionArgEE3$_2NS_9allocatorIS6_EEFbvEEclEv
// 0x07f56f0 _ZNSt3__110__function6__funcIZN5event16FocusCameraResetERKNS2_9ActionArgEE3$_3NS_9allocatorIS6_EEFvvEEclEv
ActionResult FocusCameraReset(const ActionArg& arg) {
    float chaseRatio = arg.params().getFloat("chaseRatio");
    std::shared_ptr<Level> owner = World::instance().mScene->findLevel();
    Level* zones = owner.get();
    if (zones)
        if (isAlive(zones->mFocusCamera)) {
            zones->mFocusCamera->mChaseRatio = chaseRatio;
            zones->mFocusCamera->disable();
    }
    if (chaseRatio >= 1.0f) return nullptr;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    if (level->mCameraBlend.isDone()) return nullptr;
    return World::instance().mTasks.wait([level] { return level->mCameraBlend.isDone(); },
                                         [level] { level->mCameraBlend.finish(); }, false, TaskOptions());
}

// 0x07f5bc0 _ZN5event25SetLookAtOffsetAdditionalERKNS_9ActionArgE
ActionResult SetLookAtOffsetAdditional(const ActionArg&) {
    std::shared_ptr<Zone> zone = World::instance().mZone;
    if (!isAlive(zone)) return nullptr;
    std::shared_ptr<ZoneCameras> cameras = zone->mCameras;
    if (!isAlive(cameras)) return nullptr;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    if (!isAlive(level)) return nullptr;
    cameras->mPresets.setOffset(level->position());
    return nullptr;
}

// 0x07f7e80 _ZN5event5ShakeERKNS_9ActionArgE
ActionResult Shake(const ActionArg& arg) {
    uint8_t power = arg.params().getInt("power");
    float duration = arg.params().getFloat("duration");
    TaskManager& tasks = World::instance().mTasks;
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    std::shared_ptr<CameraShake> shake = camera->mShake;
    if (!camera->isActive()) {
        std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
        camera->blend(1.0f, level->mDepthOfField);
        camera->enable();
    }
    ShakeParam param(power);
    shake->start(param, duration);
    auto task = std::make_shared<TimeTask>(duration);
    tasks.add(task, false, TaskOptions());
    return task;
}

// 0x07f8640 _ZN5event7ShakeTLERKNS_9ActionArgE
ActionResult ShakeTL(const ActionArg& arg) {
    uint8_t power = arg.params().getInt("power");
    if (arg.trigger() == ActionContext::cTrigger_Enter) {
        std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
        std::shared_ptr<CameraShake> shake = camera->mShake;
        if (!camera->isActive()) {
        std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
        camera->blend(1.0f, level->mDepthOfField);
        camera->enable();
    }
        float duration = arg.clip().mClip->mDuration;
        ShakeParam param(power);
        shake->start(param, duration);
    }
    return nullptr;
}

// 0x07f8b60 _ZN5event5QuakeERKNS_9ActionArgE
ActionResult Quake(const ActionArg& arg) {
    uint8_t initPower = arg.params().getInt("initPower");
    uint8_t targetPower = arg.params().getInt("targetPower");
    float duration = arg.params().getFloat("duration");
    TaskManager& tasks = World::instance().mTasks;
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    std::shared_ptr<CameraShake> shake = camera->mShake;
    if (!camera->isActive()) {
        std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
        camera->blend(1.0f, level->mDepthOfField);
        camera->enable();
    }
    ShakeParam init(initPower);
    ShakeParam target(targetPower);
    shake->start(init, target, duration);
    auto task = std::make_shared<TimeTask>(duration);
    tasks.add(task, false, TaskOptions());
    return task;
}

// 0x07f9250 _ZN5event7QuakeTLERKNS_9ActionArgE
ActionResult QuakeTL(const ActionArg& arg) {
    uint8_t initPower = arg.params().getInt("initPower");
    uint8_t targetPower = arg.params().getInt("targetPower");
    if (arg.trigger() == ActionContext::cTrigger_Enter) {
        std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
        std::shared_ptr<CameraShake> shake = camera->mShake;
        if (!camera->isActive()) {
        std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
        camera->blend(1.0f, level->mDepthOfField);
        camera->enable();
    }
        float duration = arg.clip().mClip->mDuration;
        ShakeParam init(initPower);
        ShakeParam target(targetPower);
        shake->start(init, target, duration);
    }
    return nullptr;
}

// 0x07fb8b0 _ZN5event15WaitZeldaScrollERKNS_9ActionArgE
ActionResult WaitZeldaScroll(const ActionArg&) {
    std::shared_ptr<Zone> zone = World::instance().mZone;
    if (!isAlive(zone)) return nullptr;
    std::shared_ptr<ZoneCameras> cameras = zone->mCameras;
    if (!isAlive(cameras)) return nullptr;
    TaskManager& tasks = World::instance().mTasks;
    auto isSkipped = std::make_shared<bool>(false);
    return tasks.wait(
        [cameras, isSkipped] {
            if (*isSkipped) return true;
            return cameras->mPresets.mIsScrolled;
        },
        [isSkipped] { *isSkipped = true; }, false, TaskOptions());
}

// 0x07fe380 _ZN5event27SetLookAtEnvironmentNonWaitERKNS_9ActionArgE
ActionResult SetLookAtEnvironmentNonWait(const ActionArg&) {
    std::shared_ptr<PostEffects> effects = World::instance().mScene->findPostEffects();
    std::shared_ptr<Level> levelOwner = World::instance().mScene->findLevel();
    if (!effects) return nullptr;
    Level* level = levelOwner.get();
    if (!level) return nullptr;
    std::shared_ptr<CurrentLevel> camera = LevelManager::instance().mLevel;
    if (!camera) return nullptr;
    const nn::util::Vector3f& target = camera->lookAt();
    ZoneObject* zone = nullptr;
    auto it = std::find_if(level->mZoneObjects.begin(), level->mZoneObjects.end(),
                           [&target](ZoneObject* zone) { return zone->mArea->contains(target); });
    if (it != level->mZoneObjects.end()) zone = *it;
    if (!zone) return nullptr;
    World& world = World::instance();
    world.mEnvironment = zone->settings()->mEnvironment;
    auto& depthOfField = effects->mDepthOfField;
    depthOfField.set(zone, false);
    ZoneObject* settings = zone->settings();
    depthOfField.change(settings->mDepthOfField, settings->mDepthOfFieldLength, 0);
    return nullptr;
}

}  // namespace event

struct ShakePower {
    float mStrength;
    float mSpeed;
    float mChange;
    float _0c;
    float mScale[3];
};
static const ShakePower sShakePowers[] = {
    {0.05f, 10.0f, 0.25f, 0, {1, 1, 1}},
    {0.1f, 10.0f, 0.25f, 0, {1, 1, 1}},
    {0.2f, 10.0f, 0.25f, 0, {1, 1, 1}},
};

// 0x07f8580 _ZN10ShakeParamC1Eh
ShakeParam::ShakeParam(uint8_t power) : ShakeParam() {
    const ShakePower* entry = &sShakePowers[0];
    if (power == 2) entry = &sShakePowers[1];
    if (power == 3) entry = &sShakePowers[2];
    float strength = power != 0 ? entry->mStrength : 0.0f;
    mSpeed = nn::util::Vector3f(entry->mSpeed, entry->mSpeed, entry->mSpeed);
    mScale = nn::util::Vector3f(entry->mScale[0], entry->mScale[1], entry->mScale[2]);
    mChange = nn::util::Vector3f(entry->mChange, entry->mChange, entry->mChange);
    mStrength = strength;
}
