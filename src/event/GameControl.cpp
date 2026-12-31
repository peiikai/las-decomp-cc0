// "GameControl" event system: level changes, saving and play time.
#include "event/EventArgs.h"
#include "game/GameState.h"

namespace event {

static const float cMicrosecondsPerSecond = 1000000.0f;

// 0x0800bd0 _ZN5event23CompareCurrentLevelTimeERKNS_8QueryArgE
int CompareCurrentLevelTime(const QueryArg& arg) {
    float time = arg.params().getFloat("time");
    float elapsed = (gGameState.mClock->mNow - gGameState.mSave->mLevelStartTime) / cMicrosecondsPerSecond;
    return !(elapsed < time);
}

// 0x0800c50 _ZN5event24ComparePreviousLevelTimeERKNS_8QueryArgE
int ComparePreviousLevelTime(const QueryArg& arg) {
    float time = arg.params().getFloat("time");
    return !(gGameState.mSave->mPreviousLevelTime / cMicrosecondsPerSecond < time);
}

void unforbidLaunchAppletNow();       // 0x0800ac0
extern int gForbidLaunchAppletCount;  // 0x1cb22c0

// The next handlers are written as function objects: their result address arrives in x8, not x0.
struct Save { ActionResult operator()(const ActionArg&) const; };
struct ForbidLaunchApplet { ActionResult operator()(const ActionArg&) const; };
struct UnforbidLaunchApplet { ActionResult operator()(const ActionArg&) const; };
void forbidLaunchApplet();  // 0x08009a0

// 0x0814560 _ZNK5event4SaveclERKNS_9ActionArgE
ActionResult Save::operator()(const ActionArg&) const { return {}; }

// 0x0814790 _ZNK5event18ForbidLaunchAppletclERKNS_9ActionArgE
ActionResult ForbidLaunchApplet::operator()(const ActionArg&) const {
    forbidLaunchApplet();
    return {};
}

// 0x08146e0 _ZNK5event20UnforbidLaunchAppletclERKNS_9ActionArgE
ActionResult UnforbidLaunchApplet::operator()(const ActionArg&) const {
    int count = gForbidLaunchAppletCount - 1;
    if (count >= 0) {
        if (count != 0) goto store;
        unforbidLaunchAppletNow();
    }
    return {};
store:
    gForbidLaunchAppletCount = count;
    return {};
}

}  // namespace event
