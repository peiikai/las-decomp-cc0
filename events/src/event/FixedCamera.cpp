// "Camera" event system: the camera that talks use, set to one place.
#include "actor/TurnOfAngles.h"
#include "event/Handlers.h"
#include "game/Camera.h"
#include "game/LoadManager.h"
#include "game/ToneMap.h"
#include "game/World.h"

namespace event {

// 0x07f5ff0 _ZN5event14SetFixedCameraERKNS_9ActionArgE
// 0x07f72b0 _ZNSt3__110__function6__funcIZN5event14SetFixedCameraERKNS2_9ActionArgEE3$_0NS_9allocatorIS6_EEFbvEEclEv
// 0x07f7060 _ZNSt3__110__function6__funcIZN5event14SetFixedCameraERKNS2_9ActionArgEE3$_1NS_9allocatorIS6_EEFvvEEclEv
ActionResult SetFixedCamera(const ActionArg& arg) {
    float x = arg.params().getFloat("posX");
    float y = arg.params().getFloat("posY");
    float z = arg.params().getFloat("posZ");
    float rotX = radians(arg.params().getFloat("rotX"));
    float rotY = radians(arg.params().getFloat("rotY"));
    float rotZ = radians(arg.params().getFloat("rotZ"));
    float distance = arg.params().getFloat("distanceToLookAt");
    float fov = radians(arg.params().getFloat("fieldOfViewY"));
    float near = arg.params().getFloat("nearClipDistance");
    float far = arg.params().getFloat("farClipDistance");
    bool withClipping = arg.params().getBool("clipDistanceCtrl");
    float chaseRatio;
    if (!static_cast<const evfl::ParamAccessor*>(arg.mContext)->FindFloat(&chaseRatio, evfl::toLibrary("chaseRatio"))) chaseRatio = 1.0f;
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    std::shared_ptr<CurrentLevel> level = LevelManager::instance().mLevel;
    camera->mChaseRatio = 1.0f;
    camera->enable();
    CameraParams params;
    params = camera->camera()->mParams;
    params.setPosition(nn::util::Vector3f(x, y, z));
    params.setRotation(turnOfAnglesHere(nn::util::Vector3f(rotX, rotY, rotZ)));
    params.setDistance(distance);
    params.setFov(fov);
    if (withClipping) {
        params.setNear(near);
        params.setFar(far);
    }
    camera->blend(chaseRatio, params);
    if (chaseRatio >= 1.0f || arg.trigger() != ActionContext::cTrigger_Normal) return nullptr;
    return World::instance().mTasks.wait([level] { return level->mCameraBlend.isDone(); },
                                         [level] { level->mCameraBlend.finish(); }, false, TaskOptions());
}

}  // namespace event
