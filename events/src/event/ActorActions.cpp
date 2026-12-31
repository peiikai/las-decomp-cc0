// The actions that every actor of a flow has.
#include "event/EventActor.h"
#include "event/FlowPlayer.h"
#include "event/FlowRunner.h"
#include "event/Handlers.h"
#include "game/AudioSystem.h"

namespace event {

// What the camera looks at.
enum LookAtKind { cTalker, cObject, cGimmick, cItemGettingPlayer, cOcarina, cCharacter, cInfomation };

struct Direction {
    nn::util::Vector3f operator*(float factor) const {
        typedef nn::util::Vector3f::HalfLanes HalfLanes;
        HalfLanes xy = *reinterpret_cast<const HalfLanes*>(&x), zw = HalfLanes(uint64_t(reinterpret_cast<const uint32_t&>(z)));
        return nn::util::Vector3f(__builtin_shufflevector(xy, zw, 0, 1, 2, 3)) * factor;
    }
    float x, y, z;
};
static const Direction cDirections[] = {{0, 0, 1}, {1, 0, 0}, {0, 0, -1}, {-1, 0, 0}, {0, -1, 0}, {0, 1, 0}};
static const float cFar = 100000.0f;

nn::util::Vector3f angleDirection(float degrees);                    // 0x114ce0
nn::util::Quaternion compassRotation(int direction);                 // 0x10ce60
void playSound(const ore::StringView& label, const nn::util::Vector3f& position, void* _2, float volume, float pitch);  // 0x0a5c70


// An action that is over at once can be a function without a result.
template <class F>
struct Immediate {
    F mFunction;
    ActionResult operator()(const ActionArg& arg) {
        mFunction(arg);
        return {};
    }
};
template <class F>
std::enable_if_t<!std::is_void<std::result_of_t<F(const ActionArg&)>>::value> set(ActionHandler& action, F&& function) {
    action = std::move(function);
}
template <class F>
std::enable_if_t<std::is_void<std::result_of_t<F(const ActionArg&)>>::value> set(ActionHandler& action, F&& function) {
    action = Immediate<F>{std::move(function)};
}

std::shared_ptr<LevelActor> lockLink(const LevelLink& link);  // 0x010b140, as LevelLink::lock

// 0x011a950 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_0clESC_
// 0x011a680 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_1clESC_
// 0x01190d0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_4clESC_
// 0x0118da0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_5clESC_
// 0x0118a30 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_6clESC_
// 0x0118690 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_7clESC_
// 0x0118320 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_8clESC_
// 0x0117fb0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK3$_9clESC_
// 0x0117c40 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_10clESC_
// 0x01178a0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_11clESC_
// 0x0117530 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_12clESC_
// 0x0117190 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_13clESC_
// 0x0116e20 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_14clESC_
// 0x0116ab0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_15clESC_
// 0x0116780 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_16clESC_
// 0x0116450 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_17clESC_
// 0x01160f0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_18clESC_
// 0x0115a60 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_19clESC_
// 0x01153c0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_20clESC_
// 0x0114fa0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_21clESC_
// 0x0114b20 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_22clESC_
// 0x0114820 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_23clESC_
// 0x0111870 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_28clESC_
// 0x0111400 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_29clESC_
// 0x0110ec0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_30clESC_
// 0x0110ab0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_31clESC_
// 0x0110430 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_32clESC_
// 0x010fc60 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_33clESC_
// 0x010f590 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_34clESC_
// 0x010f270 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_35clESC_
// 0x010edd0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_36clESC_
// 0x010e6b0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_37clESC_
// 0x010dfa0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_38clESC_
// 0x010d7c0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_39clESC_
// 0x010d3e0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_40clESC_
// 0x010ccb0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_41clESC_
// 0x010c830 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_42clESC_
// 0x010c120 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_44clESC_
// 0x010bdc0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_45clESC_
// 0x010bad0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_46clESC_
// 0x010b7b0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_47clESC_
// 0x010b4f0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_48clESC_
// 0x010acb0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_49clESC_
// 0x010a9e0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_50clESC_
// 0x010a0b0 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_53clESC_
// 0x0109d00 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_54clESC_
// 0x0109a10 _ZZN5event10EventActor13findOwnActionERKN3ore10StringViewERNSt3__18functionIFNS5_10shared_ptrINS_10ActionTaskEEERKNS_9ActionArgEEEEENK4$_55clESC_
bool EventActor::findOwnAction(const ore::StringView& name, ActionHandler& action) {
    std::shared_ptr<EventActor> self = lockAs<EventActor>(*this);
    if (name == "Talk") set(action, [self](const ActionArg& arg) {
        ore::StringView message = arg.params().getString("message");
        return self->talk(message, true);
    });
    else if (name == "TalkKeep" || name == "ExamineKeep") set(action, [self](const ActionArg& arg) {
        ore::StringView message = arg.params().getString("message");
        return self->talk(message, false);
    });
    else if (name == "Activate") set(action, [self](const ActionArg& arg) { self->activate(); });
    else if (name == "Deactivate") set(action, [self](const ActionArg& arg) { self->deactivate(); });
    else if (name == "PlayAnimation") set(action, [self](const ActionArg& arg) -> ActionResult {
        ore::StringView name = arg.params().getString("name");
        float blendTime = arg.params().getFloat("blendTime");
        ActionContext::Trigger trigger = arg.trigger();
        if (trigger == ActionContext::cTrigger_Enter || trigger == ActionContext::cTrigger_Leave) {
            if (self->mShowAnimation) {
                runClip(arg.runner(), arg, [self, name, blendTime] { self->mShowAnimation(name, blendTime, 0, 0.0f); },
                        [self, name, blendTime](float time) { self->mShowAnimation(name, blendTime, 1, time); },
                        [self, name, blendTime, arg] {
                            self->mShowAnimation(name, blendTime, 2, arg.clip().mClip->mDuration);
                        });
            }
            return {};
        }
        if (trigger == ActionContext::cTrigger_Normal) return self->playAnimation(name, blendTime);
        return {};
    });
    else if (name == "PlayAnimationEx") set(action, [self](const ActionArg& arg) {
        ore::StringView name = arg.params().getString("name");
        float blendTime = arg.params().getFloat("blendTime");
        self->playAnimation(name, blendTime);
        return timer::Wait(arg);
    });
    else if (name == "LookAtTalker") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cTalker);
        return waitSeconds(duration);
    });
    else if (name == "LookAtTalkersLinkedPoint") set(action, [self](const ActionArg& arg) {
        int point = arg.params().getInt("pointIndex");
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAtLinkedPoint(chaseRatio, distanceOffset, cTalker, point);
        return waitSeconds(duration);
    });
    else if (name == "LookAtCharacter") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cCharacter);
        return waitSeconds(duration);
    });
    else if (name == "LookAtInfomation") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cInfomation);
        return waitSeconds(duration);
    });
    else if (name == "LookAtObject") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cObject);
        return waitSeconds(duration);
    });
    else if (name == "LookAtObjectsLinkedPoint") set(action, [self](const ActionArg& arg) {
        int point = arg.params().getInt("pointIndex");
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAtLinkedPoint(chaseRatio, distanceOffset, cObject, point);
        return waitSeconds(duration);
    });
    else if (name == "LookAtGimmick") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cGimmick);
        return waitSeconds(duration);
    });
    else if (name == "LookAtGimmicksLinkedPoint") set(action, [self](const ActionArg& arg) {
        int point = arg.params().getInt("pointIndex");
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAtLinkedPoint(chaseRatio, distanceOffset, cGimmick, point);
        return waitSeconds(duration);
    });
    else if (name == "LookAtItemGettingPlayer") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cItemGettingPlayer);
        return waitSeconds(duration);
    });
    else if (name == "LookAtOcarina") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        float chaseRatio = arg.params().getFloat("chaseRatio");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        self->lookAt(chaseRatio, distanceOffset, cOcarina);
        return waitSeconds(duration);
    });
    else if (name == "AimPlayer") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        ore::StringView bone = arg.params().getString("boneName");
        return self->aimPlayer(duration, withoutTurn, bone);
    });
    else if (name == "AimCompanion") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        ore::StringView bone = arg.params().getString("boneName");
        return self->aimCompanion(duration, withoutTurn, bone);
    });
    else if (name == "AimLinkedActor") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("index");
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        ore::StringView bone = arg.params().getString("boneName");
        return self->aimLinkedActor(index, duration, withoutTurn, bone);
    });
    else if (name == "AimActor") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        ore::StringView bone = arg.params().getString("boneName");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        return self->aimActor(actor, duration, withoutTurn, bone);
    });
    else if (name == "AimActorLinkedPoint") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        int point = arg.params().getInt("pointIndex");
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        nn::util::Vector3f position = linkedPoint(actor, point);
        return self->aimPosition(position, duration, withoutTurn);
    });
    else if (name == "AimCompassPoint") set(action, [self](const ActionArg& arg) {
        int direction = arg.params().getInt("direction");
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        nn::util::Vector3f offset = cDirections[direction] * cFar;
        return self->aimPosition(self->mActor.lock()->worldPosition() + offset, duration, withoutTurn);
    });
    else if (name == "AimDegreeAngle") set(action, [self](const ActionArg& arg) {
        float angle = arg.params().getFloat("angle");
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        nn::util::Vector3f direction = angleDirection(angle);
        return self->aimPosition(direction * cFar + self->mActor.lock()->worldPosition(), duration, withoutTurn);
    });
    else if (name == "AimCamera") set(action, [self](const ActionArg& arg) {
        float duration = arg.params().getFloat("duration");
        bool withoutTurn = arg.params().getBool("withoutTurn");
        return self->aimCamera(duration, withoutTurn);
    });
    else if (name == "ResetAim") set(action, [self](const ActionArg& arg) {
        self->resetAim();
        return nullptr;
    });
    else if (name == "PlayWorldOriginCameraAnimation") set(action, [self](const ActionArg& arg) {
        return self->playCameraAnimation(arg, 0);
    });
    else if (name == "PlayAreaOriginCameraAnimation") set(action, [self](const ActionArg& arg) {
        return self->playCameraAnimation(arg, 1);
    });
    else if (name == "PlayActorOriginCameraAnimation") set(action, [self](const ActionArg& arg) {
        return self->playCameraAnimation(arg, 2);
    });
    else if (name == "PlayOtherActorOriginCameraAnimation") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("target");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        return self->playActorOriginCameraAnimation(arg, actor);
    });
    else if (name == "MoveToCompassPoint") set(action, [self](const ActionArg& arg) {
        int direction = arg.params().getInt("direction");
        int speed = arg.params().getInt("speed");
        float distance = arg.params().getFloat("distance");
        float timeOut = arg.params().getFloat("timeOut");
        nn::util::Vector3f offset = cDirections[direction] * distance;
        return self->moveTo(self->mActor.lock()->worldPosition() + offset, speed, timeOut);
    });
    else if (name == "MoveToLinkedActor") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("index");
        int speed = arg.params().getInt("speed");
        float distance = arg.params().getFloat("distance");
        float timeOut = arg.params().getFloat("timeOut");
        std::shared_ptr<LevelActor> target = linkedActor(self->mActor.lock(), index);
        return self->moveTo(target->transform(), speed, distance, timeOut);
    });
    else if (name == "MoveToLinkedPoint") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("index");
        int speed = arg.params().getInt("speed");
        float timeOut = arg.params().getFloat("timeOut");
        nn::util::Vector3f position = linkedPoint(self->mActor.lock(), index);
        return self->moveTo(position, speed, timeOut);
    });
    else if (name == "MoveToTargetActor") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        int speed = arg.params().getInt("speed");
        float distance = arg.params().getFloat("distance");
        float timeOut = arg.params().getFloat("timeOut");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        return self->moveTo(actor->transform(), speed, distance, timeOut);
    });
    else if (name == "MoveToTargetLinkedActor") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        int index = arg.params().getInt("index");
        int speed = arg.params().getInt("speed");
        float distance = arg.params().getFloat("distance");
        float timeOut = arg.params().getFloat("timeOut");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        std::shared_ptr<LevelActor> target = linkedActor(actor, index);
        return self->moveTo(target->transform(), speed, distance, timeOut);
    });
    else if (name == "MoveToTargetLinkedPoint") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        int index = arg.params().getInt("index");
        int speed = arg.params().getInt("speed");
        float timeOut = arg.params().getFloat("timeOut");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        nn::util::Vector3f position = linkedPoint(actor, index);
        return self->moveTo(position, speed, timeOut);
    });
    else if (name == "TrailRail") set(action, [self](const ActionArg& arg) {
        int rail = arg.params().getInt("railIndex");
        int speed = arg.params().getInt("speed");
        float timeOut = arg.params().getFloat("timeOut");
        return self->trailRail(rail, speed, timeOut);
    });
    else if (name == "TrailLinkedActorRail") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("linkIndex");
        int rail = arg.params().getInt("railIndex");
        int speed = arg.params().getInt("speed");
        float timeOut = arg.params().getFloat("timeOut");
        std::shared_ptr<LevelActor> owner = linkedActor(self->mActor.lock(), index);
        return self->trailRail(owner, rail, speed, timeOut);
    });
    else if (name == "TrailTargetActorRail") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        int rail = arg.params().getInt("railIndex");
        int speed = arg.params().getInt("speed");
        float timeOut = arg.params().getFloat("timeOut");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        return self->trailRail(actor, rail, speed, timeOut);
    });
    else if (name == "WarpToActor") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        float distance = arg.params().getFloat("distance");
        float offsetY = arg.params().getFloat("offsetY");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        nn::util::Vector3f position = pointAt(actor->world(), nn::util::Vector3f(0.0f, offsetY, distance));
        self->warp(position);
    });
    else if (name == "WarpToActorWithCompassPoint") set(action, [self](const ActionArg& arg) {
        ActorRef ref = arg.params().getActor("actor");
        float distance = arg.params().getFloat("distance");
        int direction = arg.params().getInt("direction");
        float offsetY = arg.params().getFloat("offsetY");
        std::shared_ptr<LevelActor> actor;
        if (arg.trigger() == ActionContext::cTrigger_Normal) actor = findActor(arg.context()->mFlow->lockOwner(), ref);
        else actor = findActor(arg.runner().get(), ref);
        nn::util::Vector3f position = pointAt(actor->world(), nn::util::Vector3f(0.0f, offsetY, distance));
        nn::util::Quaternion rotation = compassRotation(direction);
        self->warp(position, rotation);
    });
    else if (name == "WarpToLinkedPoint") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("index");
        float offsetY = arg.params().getFloat("offsetY");
        nn::util::Vector3f position = linkedPoint(self->mActor.lock(), index);
        position.SetY(position.GetY() + offsetY);
        self->warp(position);
    });
    else if (name == "WarpToLinkedPointWithCompassPoint") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("index");
        int direction = arg.params().getInt("direction");
        float offsetY = arg.params().getFloat("offsetY");
        nn::util::Vector3f position = linkedPoint(self->mActor.lock(), index);
        position.SetY(position.GetY() + offsetY);
        nn::util::Quaternion rotation = compassRotation(direction);
        self->warp(position, rotation);
    });
    else if (name == "PlayOneshotSE") set(action, [self](const ActionArg& arg) {
        ore::StringView label = arg.params().getString("label");
        float volume = arg.params().getFloat("volume");
        float pitch = arg.params().getFloat("pitch");
        AudioSystem::instance();
        playSound(label.data(), self->mActor.lock()->worldPosition(), nullptr, volume, pitch);
    });
    else if (name == "PlayTailorOtherChannel") set(action, [self](const ActionArg& arg) -> ActionResult {
        ore::StringView channel = arg.params().getString("channel");
        bool restart = arg.params().getBool("restart");
        int index = arg.params().getInt("index");
        switch (arg.trigger()) {
        case ActionContext::cTrigger_Normal:
        case ActionContext::cTrigger_Enter: return self->playTailor(channel, restart, index);
        case ActionContext::cTrigger_Leave: self->stopTailor(channel, index); break;
        default: break;
        }
        return {};
    });
    else if (name == "PlayTailorOtherChannelEx") set(action, [self](const ActionArg& arg) {
        ore::StringView channel = arg.params().getString("channel");
        float time = arg.params().getFloat("time");
        bool restart = arg.params().getBool("restart");
        int index = arg.params().getInt("index");
        self->playTailor(channel, restart, index);
        return waitSeconds(time);
    });
    else if (name == "PlayTailorOtherChannelNoWait") set(action, [self](const ActionArg& arg) -> ActionResult {
        ore::StringView channel = arg.params().getString("channel");
        bool restart = arg.params().getBool("restart");
        int index = arg.params().getInt("index");
        self->playTailor(channel, restart, index);
        return {};
    });
    else if (name == "StopTailorOtherChannel") set(action, [self](const ActionArg& arg) -> ActionResult {
        ore::StringView channel = arg.params().getString("channel");
        int index = arg.params().getInt("index");
        self->stopTailor(channel, index);
        return {};
    });
    else if (name == "SetTailorProperty") set(action, [self](const ActionArg& arg) -> ActionResult {
        int property = arg.params().getInt("propertyIndex");
        ore::StringView value = arg.params().getString("value");
        int index = arg.params().getInt("index");
        self->setTailorProperty(property, value, index);
        return {};
    });
    else if (name == "SetFacialExpression") set(action, [self](const ActionArg& arg) -> ActionResult {
        ore::StringView expression = arg.params().getString("expression");
        self->setFacialExpression(expression);
        return {};
    });
    else if (name == "RequestLevelJump") set(action, [self](const ActionArg& arg) {
        int index = arg.params().getInt("linkIndex");
        std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(self->mActor.lock());
        if (!isAlive(level) || static_cast<size_t>(index) >= level->mLinks.size()) return;
        std::shared_ptr<LevelActor> exit = lockLink(*level->link(index));
        if (!isAlive(exit)) return;
        FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
        ore::StringView target = exit->targetLevel(), locator = exit->targetLocator();
        if (player) player->requestJump(target, locator, nn::util::Vector3f::ConstantZero);
    });
    else if (name == "SetGravityEnable") set(action, [self](const ActionArg& arg) {
        bool enable = arg.params().getBool("enable");
        self->setGravityEnable(enable);
    });
    else if (name == "ResetVelocity") set(action, [self](const ActionArg& arg) { self->resetVelocity(); });
    else if (name == "Destroy") set(action, [self](const ActionArg& arg) { self->destroy(); });
    else if (name == "GenericTalkSequence") set(action, [self](const ActionArg& arg) {
        SequenceFlags flags = (arg.params().getBool("aimToPlayer") ? 1 : 0) | (arg.params().getBool("aimFromPlayer") ? 2 : 0) |
                              (arg.params().getBool("selfTalkAnim") ? 4 : 0) | (arg.params().getBool("playerTalkAnim") ? 8 : 0) |
                              (arg.params().getBool("cameraLookAt") ? 0x10 : 0) |
                              (arg.params().getBool("keepPersonalSpace") ? 0x20 : 0);
        float distanceOffset = arg.params().getFloat("distanceOffset");
        return self->genericTalk(flags, distanceOffset);
    });
    else if (name == "GenericExamineSequence") set(action, [self](const ActionArg& arg) {
        SequenceFlags flags = (arg.params().getBool("aimFromPlayer") ? 1 : 0) | (arg.params().getBool("cameraLookAt") ? 2 : 0) |
                    (arg.params().getBool("keepPersonalSpace") ? 4 : 0);
        float distanceOffset = arg.params().getFloat("distanceOffset");
        int lookAtMode = arg.params().getInt("examineLookAtMode");
        return self->genericExamine(flags, distanceOffset, lookAtMode);
    });
    else if (name == "GenericGimmickSequence") set(action, [self](const ActionArg& arg) {
        bool cameraLookAt = arg.params().getBool("cameraLookAt");
        float distanceOffset = arg.params().getFloat("distanceOffset");
        return self->genericGimmick(cameraLookAt, distanceOffset);
    });
    else if (name == "SetActorSwitch") set(action, [self](const ActionArg& arg) { return self->setActorSwitch(arg); });
    else if (name == "SetFlagFromLevelEditorArgument") set(action, [self](const ActionArg& arg) { return self->setFlagFromArgument(arg); });
    else if (name == "SetLevelFlagFromLevelEditorArgument") set(action, [self](const ActionArg& arg) { return self->setLevelFlagFromArgument(arg); });
    else return false;
    return true;
}

ActionHandler EventActor::findAction(const ore::StringView* const& name) {
    ActionHandler action;
    if (findOwnAction(*name, action)) return action;
    return {};
}

}  // namespace event
