// "Hud" event system: hearts, rupees and the menu.
#include "event/Handlers.h"
#include "game/Hud.h"
#include "game/LoadManager.h"
#include "game/World.h"

namespace event {

// 0x07e2310 _ZN13ScreenManager4findI9HudScreenEE12LockedScreenIT_Ei
// 0x07f25b0 _ZN5event9ShowRupeeERKNS_9ActionArgE
ActionResult ShowRupee(const ActionArg& arg) {
    bool visible = arg.params().getBool("visible");
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->setRupeesVisible(visible);
    hud.get()->refreshRupees(visible);
    return {};
}

// 0x07f28b0 _ZN5event14WaitRupeeCountERKNS_9ActionArgE
// 0x07f2d00 _ZNSt3__110__function6__funcIZN5event14WaitRupeeCountERKNS2_9ActionArgEE3$_0NS_9allocatorIS6_EEFbvEEclEv
// 0x07f2b00 _ZNSt3__110__function6__funcIZN5event14WaitRupeeCountERKNS2_9ActionArgEE3$_1NS_9allocatorIS6_EEFvvEEclEv
ActionResult WaitRupeeCount(const ActionArg&) {
    return World::instance().mTasks.wait(
        [] {
            LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
            if (!((hud.get()->layout()->mRoot->mFlags & 1) && !LoadManager::instance().isIdle())) return true;
            return hud.get()->mRupeePanel.mState != 1;
        },
        [] {
            LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
            hud.get()->mRupeePanel.finish();
        },
        false, TaskOptions());
}

// 0x07f3050 _ZN5event20SetHeartUpdateEnableERKNS_9ActionArgE
ActionResult SetHeartUpdateEnable(const ActionArg& arg) {
    bool enable = arg.params().getBool("enable");
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->setHeartUpdateEnabled(enable);
    return {};
}

// 0x07f3a80 _ZN5event17SetOpenMenuEnableERKNS_9ActionArgE
ActionResult SetOpenMenuEnable(const ActionArg& arg) {
    bool enable = arg.params().getBool("enable");
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->setOpenMenuEnabled(enable);
    return {};
}

// 0x07f3200 _ZN5event15PlayCraneInAnimERKNS_9ActionArgE
ActionResult PlayCraneInAnim(const ActionArg&) {
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->mAnimator.play(4);
    return {};
}

// 0x07f3500 _ZN5event16PlayCraneOutAnimERKNS_9ActionArgE
ActionResult PlayCraneOutAnim(const ActionArg&) {
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->mAnimator.play(5);
    return {};
}

// 0x07f3680 _ZN5event10PlayInAnimERKNS_9ActionArgE
ActionResult PlayInAnim(const ActionArg&) {
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->playIn();
    return {};
}

// 0x07f3880 _ZN5event11PlayOutAnimERKNS_9ActionArgE
ActionResult PlayOutAnim(const ActionArg&) {
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    hud.get()->playOut();
    return {};
}

}  // namespace event
