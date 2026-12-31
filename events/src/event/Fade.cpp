// "Fade" event system.
#include "event/Handlers.h"
#include "event/FlowRunner.h"
#include "game/Fade.h"
#include "game/World.h"

namespace event {

// 0x0809800 _ZN5event10StartParamERKNS_9ActionArgE
ActionResult StartParam(const ActionArg& arg) {
    int mode = arg.params().getInt("mode");
    FadeColor color(arg.params().getFloat("colorR"), arg.params().getFloat("colorG"), arg.params().getFloat("colorB"));
    float seconds = arg.params().getFloat("time");
    FadeParam param(mode, color, seconds);
    return startFade(param);
}

// 0x080a940 _ZN5event11StartPresetERKNS_9ActionArgE
ActionResult StartPreset(const ActionArg& arg) {
    int preset = arg.params().getInt("preset");
    return startFade(FadePresets::instance().find(preset));
}

static float fadeAlpha(int mode, float speed, float seconds) {
    switch (mode) {
    case 0: return 255.0f - speed * seconds;
    case 1: return speed * seconds;
    default: return 0;
    }
}

// 0x080aaf0 _ZN5event12StartParamTLERKNS_9ActionArgE
// 0x080b390 _ZZN5event12StartParamTLERKNS_9ActionArgEENK3$_0clEv
// 0x080b140 _ZNSt3__110__function6__funcIZN5event12StartParamTLERKNS2_9ActionArgEE3$_1NS_9allocatorIS6_EEFvfEEclEOf
// 0x080af40 _ZNSt3__110__function6__funcIZN5event12StartParamTLERKNS2_9ActionArgEE3$_2NS_9allocatorIS6_EEFvvEEclEv
ActionResult StartParamTL(const ActionArg& arg) {
    LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
    if (screen) {
        int mode = arg.params().getInt("mode");
        float duration = arg.clip().mClip->mDuration;
        runClip(
            arg.runner(), arg,
            [arg] {
                LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
                screen.get()->setColor(arg.params().getFloat("colorR"), arg.params().getFloat("colorG"),
                                       arg.params().getFloat("colorB"));
            },
            [mode, speed = 255.0f / duration](const float& seconds) {
                float alpha = fadeAlpha(mode, speed, seconds);
                LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
                screen.get()->setAlpha(alpha);
            },
            [mode] {
                const int lastMode = mode;
                LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
                screen.get()->setAlpha(lastMode == 1 ? 255 : 0);
            });
    }
    return {};
}

}  // namespace event

// 0x0809940 _Z9startFade12FadeParamRef
event::ActionResult startFade(FadeParamRef param) {
    LockedScreen<FadeScreen> screen = ScreenManager::instance().find<FadeScreen>();
    if (!screen) return nullptr;
    TaskManager& tasks = World::instance().mTasks;
    auto task = std::make_shared<FadeTask>(screen.get());
    screen.get()->start(param, FadeScreen::cState_Start);
    tasks.add(task, false, TaskOptions());
    return task;
}
// 0x0809e80 _ZN13ScreenManager4findI10FadeScreenEE12LockedScreenIT_Ev
// 0x080a1a0 _ZN12LockedScreenI10FadeScreenED2Ev
// 0x080a220 _ZN12LockedScreenI10FadeScreenED0Ev
// 0x080a2a0 _ZN8FadeTaskC1ENSt3__110shared_ptrI10FadeScreenEE
// 0x080a380 _ZN8FadeTaskD1Ev
// 0x080a430 _ZN8FadeTaskD0Ev
// 0x080a4c0 _ZN8FadeTask5endedEv
// 0x080a4d0 _ZN8FadeTask6isDoneEv
// 0x080a4f0 _ZN8FadeTask6updateEv
// 0x080a520 _ZN8FadeTask4skipEv
// 0x080a550 _ZN8FadeTask9isSkippedEv
// 0x080a560 _ZTv0_n24_N8FadeTaskD1Ev
// 0x080a610 _ZTv0_n24_N8FadeTaskD0Ev
// 0x080a6b0 _ZTv0_n32_N8FadeTask4skipEv
// 0x080a6e0 _ZTv0_n40_N8FadeTask9isSkippedEv
// 0x080a700 _ZNSt3__120__shared_ptr_emplaceI8FadeTaskNS_9allocatorIS1_EEED2Ev
// 0x080a7c0 _ZNSt3__120__shared_ptr_emplaceI8FadeTaskNS_9allocatorIS1_EEED0Ev
// 0x080a880 _ZNSt3__120__shared_ptr_emplaceI8FadeTaskNS_9allocatorIS1_EEE16__on_zero_sharedEv
