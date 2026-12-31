// "Camera" event system: looking at the middle of some actors.
#include "event/EventActor.h"
#include "event/FlowRunner.h"
#include "event/Handlers.h"
#include "game/Camera.h"
#include "game/CameraParams.h"
#include "game/LoadManager.h"
#include "game/Transform.h"

// The point of an actor that a camera looks at, a child of it. The name is a guess.
struct LookPoint : CameraTarget {
    // As in Transform. It has a copy of its own because it is out of date here far more often than elsewhere.
    const nn::util::Vector3f& worldPosition() const noexcept {
        if (mDirty) updateWorld();
        return mWorld.mPosition;
    }
};

// The same point for a place that only needs its position.
static inline const std::shared_ptr<LookPoint>& placeOf(const event::LevelActor& actor) { return reinterpret_cast<const std::shared_ptr<LookPoint>&>(actor.mTransform); }
std::shared_ptr<LookPoint> findLookPoint(Actor* actor, const std::function<bool(const std::shared_ptr<LookPoint>&)>& filter);  // 0x00fa840

namespace event {

static std::shared_ptr<LookPoint> lookPoint(Actor* actor) {
    return findLookPoint(actor, [](const std::shared_ptr<LookPoint>&) { return true; });
}

// 0x07f9750 _ZN5event27LookAt2ActorsCenterAsTalkerERKNS_9ActionArgE
ActionResult LookAt2ActorsCenterAsTalker(const ActionArg& arg) {
    ActorRef ref1 = arg.params().getActor("actor1");
    ActorRef ref2 = arg.params().getActor("actor2");
    float weight1 = arg.params().getFloat("weight1");
    float weight2 = arg.params().getFloat("weight2");
    float duration = arg.params().getFloat("duration");
    float chaseRatio = arg.params().getFloat("chaseRatio");
    float distanceOffset = arg.params().getFloat("distanceOffset");
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    camera->enable();
    std::shared_ptr<LevelActor> actor1 = findActor(arg.context()->mFlow->lockOwner(), ref1);
    std::shared_ptr<LevelActor> actor2 = findActor(arg.context()->mFlow->lockOwner(), ref2);
    if (!isAlive(std::shared_ptr<const Actor>(actor1))) return nullptr;
    if (!isAlive(std::shared_ptr<const Actor>(actor2))) return nullptr;
    std::shared_ptr<const LookPoint> point1 = lookPoint(actor1.get());
    std::shared_ptr<const LookPoint> point2 = lookPoint(actor2.get());
    if (!isAlive(std::shared_ptr<const CameraTarget>(point1))) {
        point1 = placeOf(*actor1);
        if (!isAlive(std::shared_ptr<const CameraTarget>(point1))) return nullptr;
    }
    if (!isAlive(std::shared_ptr<const CameraTarget>(point2))) {
        point2 = placeOf(*actor2);
        if (!isAlive(std::shared_ptr<const CameraTarget>(point2))) return nullptr;
    }
    float weights = weight1 + weight2;
    if (weights <= 0.0f) return nullptr;
    nn::util::Vector3f center = (point1->worldPosition() * weight1 + point2->worldPosition() * weight2) * (1.0f / weights);
    camera->lookAt(center, chaseRatio, distanceOffset);
    return waitSeconds(duration);
}

// 0x07fa500 _ZN5event27LookAt3ActorsCenterAsTalkerERKNS_9ActionArgE
ActionResult LookAt3ActorsCenterAsTalker(const ActionArg& arg) {
    ActorRef ref1 = arg.params().getActor("actor1");
    ActorRef ref2 = arg.params().getActor("actor2");
    ActorRef ref3 = arg.params().getActor("actor3");
    float weight1 = arg.params().getFloat("weight1");
    float weight2 = arg.params().getFloat("weight2");
    float weight3 = arg.params().getFloat("weight3");
    float duration = arg.params().getFloat("duration");
    float chaseRatio = arg.params().getFloat("chaseRatio");
    float distanceOffset = arg.params().getFloat("distanceOffset");
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    camera->enable();
    std::shared_ptr<LevelActor> actor1 = findActor(arg.context()->mFlow->lockOwner(), ref1);
    std::shared_ptr<LevelActor> actor2 = findActor(arg.context()->mFlow->lockOwner(), ref2);
    std::shared_ptr<LevelActor> actor3 = findActor(arg.context()->mFlow->lockOwner(), ref3);
    if (!isAlive(std::shared_ptr<const Actor>(actor1))) return nullptr;
    if (!isAlive(std::shared_ptr<const Actor>(actor2))) return nullptr;
    if (!isAlive(std::shared_ptr<const Actor>(actor3))) return nullptr;
    std::shared_ptr<const LookPoint> point1 = lookPoint(actor1.get());
    std::shared_ptr<const LookPoint> point2 = lookPoint(actor2.get());
    std::shared_ptr<const LookPoint> point3 = lookPoint(actor3.get());
    if (!isAlive(std::shared_ptr<const CameraTarget>(point1))) {
        point1 = placeOf(*actor1);
        if (!isAlive(std::shared_ptr<const CameraTarget>(point1))) return nullptr;
    }
    if (!isAlive(std::shared_ptr<const CameraTarget>(point2))) {
        point2 = placeOf(*actor2);
        if (!isAlive(std::shared_ptr<const CameraTarget>(point2))) return nullptr;
    }
    if (!isAlive(std::shared_ptr<const CameraTarget>(point3))) {
        point3 = placeOf(*actor3);
        if (!isAlive(std::shared_ptr<const CameraTarget>(point3))) return nullptr;
    }
    float weights = weight1 + weight2 + weight3;
    if (weights <= 0.0f) return nullptr;
    nn::util::Vector3f center = (point1->worldPosition() * weight1 + point2->worldPosition() * weight2 + point3->worldPosition() * weight3) * (1.0f / weights);
    camera->lookAt(center, chaseRatio, distanceOffset);
    return waitSeconds(duration);
}

}  // namespace event
