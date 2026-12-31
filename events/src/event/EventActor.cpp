// What an actor does for the flows: helpers to find the actors and points that an action names.
#include "event/EventActor.h"
#include "event/FlowRunner.h"
#include "game/World.h"

std::shared_ptr<Actor> findActorById(uint64_t id, const std::shared_ptr<Scene>& scene);  // 0x08f8200

namespace event {

static inline std::shared_ptr<Actor> linkedActor(const LevelRecord::Link* links, const std::shared_ptr<Scene>& scene, LevelTable* const& table,
                                                 size_t index) {
    return findActorById(*table->actorId(links[index].mId), scene);
}

// 0x0022780 _ZN5event10LevelActor4linkEm
LevelLink*& LevelActor::link(size_t index) {
    LevelLink*& link = mLinks.at(index);
    if (link->mActor.expired()) {
        if (std::shared_ptr<Actor> actor = linkedActor(mRecord->links(), mScene.lock(), mTable, index)) link->mActor = actor;
    }
    return link;
}

// 0x002ebe0 _ZNK5event9LevelLink4lockEv
std::shared_ptr<LevelActor> LevelLink::lock() const {
    return pointerCast<LevelActor>(mActor.lock());
}

// 0x00fb2d0 _ZN5event11linkedPointERKNSt3__110shared_ptrI5ActorEEi
nn::util::Vector3f linkedPoint(const std::shared_ptr<Actor>& actor, int index) {
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(actor);
    if (!isAlive(level)) return nn::util::Vector3f::ConstantZero;
    if (static_cast<size_t>(index) < level->mPoints.size()) return level->mPoints[index]->position();
    return actor->worldPosition();
}

// 0x0103320 _ZN5event11linkedActorERKNSt3__110shared_ptrI5ActorEEi
std::shared_ptr<LevelActor> linkedActor(const std::shared_ptr<Actor>& actor, int index) {
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(actor);
    if (!isAlive(level)) return nullptr;
    if (static_cast<size_t>(index) < level->mLinks.size()) return level->link(index)->lock();
    return nullptr;
}

// 0x0102c70 _ZN5event9findActorERKNSt3__110shared_ptrINS_9FlowOwnerEEERKNS_8ActorRefE
std::shared_ptr<LevelActor> findActor(const std::shared_ptr<FlowOwner>& owner, const ActorRef& ref) {
    std::shared_ptr<EventActor> actor = findEventActor(owner, ref);
    if (!isAlive(actor)) return nullptr;
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(actor->mActor.lock());
    if (!isAlive(level)) return nullptr;
    return level;
}

// 0x0102fc0 _ZN5event9findActorEPNS_10FlowRunnerERKNS_8ActorRefE
std::shared_ptr<LevelActor> findActor(FlowRunner* runner, const ActorRef& ref) {
    std::shared_ptr<EventActor> actor = findEventActor(runner, ref);
    if (!isAlive(actor)) return nullptr;
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(actor->mActor.lock());
    if (!isAlive(level)) return nullptr;
    return level;
}

// Flags of the save file by name, and of the level by number.
struct NamedFlags {
    void set(const ore::StringView& name, bool value);  // 0x0dfa7b0
};
struct LevelFlags {
    void set(unsigned index, bool value);  // 0x0104510
};
extern NamedFlags gNamedFlags;  // 0x1cc1120
extern LevelFlags gLevelFlags;  // 0x1cc1188

// 0x0103500 _ZN5event10EventActor14setActorSwitchERKNS_9ActionArgE
ActionResult EventActor::setActorSwitch(const ActionArg& arg) {
    int index = arg.params().getInt("switchIndex");
    bool value = arg.params().getBool("value");
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(mActor.lock());
    if (isAlive(level)) level->setSwitch(index, value);
    return {};
}

// 0x0103ab0 _ZN5event10EventActor19setFlagFromArgumentERKNS_9ActionArgE
ActionResult EventActor::setFlagFromArgument(const ActionArg& arg) {
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(mActor.lock());
    if (isAlive(level)) {
        int index = arg.params().getInt("argumentIndex");
        if (index >= 0) {
            const Actor::Argument& argument = level->mArguments[index];
            if (static_cast<unsigned>(index) < 8 && level->isText(argument)) {
                ore::StringView name = level->text(argument);
                gNamedFlags.set(name, arg.params().getBool("value"));
            }
        }
    }
    return {};
}

// 0x01041e0 _ZN5event10EventActor24setLevelFlagFromArgumentERKNS_9ActionArgE
ActionResult EventActor::setLevelFlagFromArgument(const ActionArg& arg) {
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(mActor.lock());
    if (isAlive(level)) {
        int index = arg.params().getInt("argumentIndex");
        if (index >= 0) {
            const Actor::Argument& argument = level->mArguments[index];
            if (static_cast<unsigned>(index) < 8 && argument.mType == Actor::Argument::FLAG) {
                gLevelFlags.set(argument.mValue, arg.params().getBool("value"));
            }
        }
    }
    return {};
}

// 0x0100360 _ZN5event10EventActor4warpERKN2nn4util8Vector3fE
void EventActor::warp(const nn::util::Vector3f& position) {
    warp(position, mActor.lock()->world().mRotation);
}

// 0x01000a0 _ZN5event10EventActor6moveToERKNSt3__110shared_ptrIK9TransformEEiff
ActionResult EventActor::moveTo(const std::shared_ptr<const Transform>& target, int speed, float distance, float timeOut) {
    if (!isAlive(target)) return nullptr;
    return moveTo(pointAt(target->world(), nn::util::Vector3f(0.0f, 0.0f, distance)), speed, timeOut);
}

// 0x0100840 _ZN5event10EventActor9trailRailERKNSt3__110shared_ptrINS_10LevelActorEEElif
ActionResult EventActor::trailRail(const std::shared_ptr<LevelActor>& owner, long rail, int speed, float timeOut) {
    if (!mTrailRail) return nullptr;
    if (!isAlive(owner)) return nullptr;
    return mTrailRail(owner, rail, static_cast<Speed>(speed), timeOut);
}

// 0x0100610 _ZN5event10EventActor9trailRailElif
ActionResult EventActor::trailRail(long rail, int speed, float timeOut) {
    std::shared_ptr<LevelActor> level = pointerCast<LevelActor>(mActor.lock());
    if (!level) return nullptr;
    return trailRail(level, rail, speed, timeOut);
}

// 0x0100460 _ZN5event10EventActor4warpERKN2nn4util8Vector3fERKNS2_10QuaternionE
void EventActor::warp(const nn::util::Vector3f& position, const nn::util::Quaternion& rotation) {
    if (mWarp) {
        mWarp(position, rotation);
        return;
    }
    mActor.lock()->setWorldPosition(position);
    mActor.lock()->setWorldRotation(rotation);
}

}  // namespace event
