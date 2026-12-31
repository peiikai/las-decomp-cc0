// What an enemy is after. All names are ours.
#include "enemy/Target.h"

// 0x0765020 _ZNK6Target7isAliveEv
bool Target::isAlive() const {
    std::shared_ptr<event::ActorBase> object = mObject.lock();
    return object && !(object->mFlags & SceneObject::FLAG_REMOVED);
}
