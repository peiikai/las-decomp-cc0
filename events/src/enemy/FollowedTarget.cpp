// The object that an enemy follows, with the place where it was last. Names are guesses.
#include "game/Transform.h"

class FollowedTarget {
public:
    bool set(const std::shared_ptr<Actor>& target);  // 0x07c4d10, true if it is a new one
    void update();                                   // 0x07c4e70

    std::weak_ptr<Actor> mTarget;
    nn::util::Vector3f mPosition;  // 0x10
};

static inline bool isInScene(std::shared_ptr<Actor> actor) { return actor && !(actor->mFlags & Actor::FLAG_REMOVED); }

// 0x07c4d10 _ZN14FollowedTarget3setERKNSt3__110shared_ptrI5ActorEE
bool FollowedTarget::set(const std::shared_ptr<Actor>& target) {
    if (!isInScene(target)) return false;
    if (mTarget.lock() == target) return false;
    mTarget = target;
    update();
    return true;
}

// 0x07c4e70 _ZN14FollowedTarget6updateEv
void FollowedTarget::update() {
    std::shared_ptr<Actor> target = mTarget.lock();
    if (isInScene(target)) mPosition = target->worldPosition();
}
