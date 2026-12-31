// "Environment" event system: lighting and weather.
#include "event/FlowRunner.h"
#include <algorithm>
#include "event/Handlers.h"
#include "game/ToneMap.h"
#include "game/World.h"

namespace event {

// 0x07fe0f0 _ZN5event17ChangeEnvironmentERKNS_9ActionArgE
ActionResult ChangeEnvironment(const ActionArg& arg) {
    ChangeEnvironmentNonWait(arg);
    return waitSeconds(arg.params().getFloat("duration"));
}

// 0x07fc990 _ZNSt3__110shared_ptrI9ValueTaskE11make_sharedIJRfS4_S4_ZN5event18SetTonemapExposureERKNS5_9ActionArgEE3$_0EEES2_DpOT_
// 0x07fcb10 _ZN9ValueTaskC1EfffRKNSt3__18functionIFvfEEE
// 0x07fcc50 _ZN9ValueTaskD1Ev
// 0x07fccf0 _ZN9ValueTaskD0Ev
// 0x07fcd80 _ZN9ValueTask5endedEv
// 0x07fcd90 _ZN9ValueTask6isDoneEv
// 0x07fcdb0 _ZN9ValueTask6updateEv
// 0x07fce60 _ZN9ValueTask4skipEv
// 0x07fce90 _ZN9ValueTask9isSkippedEv
// 0x07fcea0 _ZTv0_n24_N9ValueTaskD1Ev
// 0x07fcf40 _ZTv0_n24_N9ValueTaskD0Ev
// 0x07fcfd0 _ZTv0_n32_N9ValueTask4skipEv
// 0x07fd010 _ZTv0_n40_N9ValueTask9isSkippedEv
// 0x07fd180 _ZZN5event18SetTonemapExposureERKNS_9ActionArgEENK3$_0clEf
// 0x07fd300 _ZNSt3__120__shared_ptr_emplaceI9ValueTaskNS_9allocatorIS1_EEED2Ev
// 0x07fd3b0 _ZNSt3__120__shared_ptr_emplaceI9ValueTaskNS_9allocatorIS1_EEED0Ev
// 0x07fd460 _ZNSt3__120__shared_ptr_emplaceI9ValueTaskNS_9allocatorIS1_EEE16__on_zero_sharedEv

// 0x07fc4a0 _ZN5event18SetTonemapExposureERKNS_9ActionArgE
ActionResult SetTonemapExposure(const ActionArg& arg) {
    float target = arg.params().getFloat("targetValue");
    float duration = arg.params().getFloat("duration");
    TaskManager& tasks = World::instance().mTasks;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    if (!isAlive(level)) return nullptr;
    std::shared_ptr<LevelLighting> lighting = level->mLighting;
    if (!isAlive(lighting)) return nullptr;
    ToneMap toneMap;
    lighting->getToneMap(&toneMap);
    float from = toneMap.mExposure;
    std::weak_ptr<LevelLighting> weak = lighting;
    auto task = std::make_shared<ValueTask>(from, target, duration, [weak](float exposure) {
        std::shared_ptr<LevelLighting> alive = weak.lock();
        if (!isAlive(alive)) return;
        ToneMap toneMap;
        alive->getToneMap(&toneMap);
        toneMap.mExposure = exposure;
        alive->setToneMap(toneMap);
    });
    tasks.add(task, false, TaskOptions());
    return task;
}

// 0x07fd510 _ZN5event20SetTonemapExposureTLERKNS_9ActionArgE
// 0x07fded0 _ZZN5event20SetTonemapExposureTLERKNS_9ActionArgEENK3$_2clEf
// 0x07fdbe0 _ZZN5event20SetTonemapExposureTLERKNS_9ActionArgEENK3$_3clEv
ActionResult SetTonemapExposureTL(const ActionArg& arg) {
    float target = arg.params().getFloat("targetValue");
    if (arg.trigger() == ActionContext::cTrigger_Normal || arg.trigger() == ActionContext::cTrigger_Oneshot) return nullptr;
    float duration = arg.clip().mClip->mDuration;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    if (!isAlive(level)) return nullptr;
    std::shared_ptr<LevelLighting> lighting = level->mLighting;
    if (!isAlive(lighting)) return nullptr;
    std::weak_ptr<LevelLighting> weak = lighting;
    ToneMap toneMap;
    lighting->getToneMap(&toneMap);
    runClip(
        arg.runner(), arg, [] {},
        [from = toneMap.mExposure, target, duration, weak](float seconds) {
            std::shared_ptr<LevelLighting> alive = weak.lock();
            if (!isAlive(alive)) return;
            float ratio = seconds / duration;
            ToneMap toneMap;
            alive->getToneMap(&toneMap);
            toneMap.mExposure = from + ratio * (target - from);
            alive->setToneMap(toneMap);
        },
        [target, weak] {
            std::shared_ptr<LevelLighting> alive = weak.lock();
            if (!isAlive(alive)) return;
            ToneMap toneMap;
            alive->getToneMap(&toneMap);
            toneMap.mExposure = target;
            alive->setToneMap(toneMap);
        });
    return nullptr;
}

// 0x07fead0 _ZN5event21StashSaveDepthOfFieldERKNS_9ActionArgE
ActionResult StashSaveDepthOfField(const ActionArg& arg) {
    std::shared_ptr<PostEffects> holder = World::instance().mScene->findPostEffects();
    if (PostEffects* effects = holder.get()) {
        unsigned frames = unsigned(arg.params().getFloat("duration") * gFramesPerSecond);
        effects->mDepthOfField.save(frames);
    }
    return {};
}

// 0x07fec60 _ZN5event20StashPopDepthOfFieldERKNS_9ActionArgE
ActionResult StashPopDepthOfField(const ActionArg& arg) {
    std::shared_ptr<PostEffects> holder = World::instance().mScene->findPostEffects();
    if (PostEffects* effects = holder.get()) {
        unsigned frames = unsigned(arg.params().getFloat("duration") * gFramesPerSecond);
        effects->mDepthOfField.pop(frames);
    }
    return {};
}

// 0x07fedf0 _ZN5event18StashSaveIntensityERKNS_9ActionArgE
ActionResult StashSaveIntensity(const ActionArg& arg) {
    std::shared_ptr<PostEffects> holder = World::instance().mScene->findPostEffects();
    if (PostEffects* effects = holder.get()) {
        float attenuation = arg.params().getFloat("attenuation");
        unsigned frames = unsigned(arg.params().getFloat("duration") * gFramesPerSecond);
        effects->mDepthOfField.saveIntensity(attenuation, frames);
    }
    return {};
}

// 0x07fefb0 _ZN5event17StashPopIntensityERKNS_9ActionArgE
ActionResult StashPopIntensity(const ActionArg& arg) {
    std::shared_ptr<PostEffects> holder = World::instance().mScene->findPostEffects();
    if (PostEffects* effects = holder.get()) {
        float duration = arg.params().getFloat("duration");
        effects->mDepthOfField.popIntensity(duration);
    }
    return {};
}

// 0x07fe1a0 _ZN5event24ChangeEnvironmentNonWaitERKNS_9ActionArgE
ActionResult ChangeEnvironmentNonWait(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("name");
    float duration = arg.params().getFloat("duration");
    std::shared_ptr<PostEffects> effects = World::instance().mScene->findPostEffects();
    if (effects) {
        int frames = std::min(int(duration * gFramesPerSecond), 0x7f);
        effects->changeDepthOfField(name, frames > 0 ? frames : 0);
    }
    return nullptr;
}

}  // namespace event
