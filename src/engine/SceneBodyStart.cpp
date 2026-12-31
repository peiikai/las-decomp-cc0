// build: lto MessageLabel.cpp PhysicsActor.cpp
// A body of the scene is made known to its node: name, owner, and the functions called when the node moves.
#include "engine/CharacterBody.h"
#include <math.h>

#define USED __attribute__((used))
using namespace physx;

namespace engine {
// OPEN 0x10b2e20 _ZNK6engine12PhysicsActor8getOwnerEv: the actor as const void* stays in x1 as in the game; with weak_ptr's lock 1000 1000 1000 and its copy 1000 900 22 words are left (one block)
__attribute__((noinline)) std::shared_ptr<BodyNode> PhysicsActor::getOwner() const {
    std::weak_ptr<SceneNode> owner = mOwner;
    return castNode<BodyNode>(owner.lock());
}
USED void useOwner(const PhysicsActor& actor, std::shared_ptr<BodyNode>& to) { to = actor.getOwner(); }

// OPEN 0x10bb770 _ZN6engine9SceneBody7setNameEPKc: place of the arguments before the call, a flag instead of the owner's address, one landing pad
USED void SceneBody::setName(const char* name) {
    {
        SharedText made = makeText(name, name ? strlen(name) : 0);
        std::shared_ptr<const char> file = made.mFile;
        const char* data = made.mText.mText;
        size_t length = made.mText.mLength;
        made.mFile.reset();
        made.mText.mText = nullptr;
        made.mText.mLength = 0;
        mName.mFile = std::move(file);
        mName.mText = NameText(data, length);
    }
    getActor()->setName(mName.mText.mText);
}
// 0x10badc0 _ZN6engine9SceneBody5startEv
USED void SceneBody::start() {
    {
        const MoveCall call = [this](MoveArgs&) { moveActor(); };
        mMoveCall = mMoveCalls->add(call);
    }
    if (!castActor<DynamicActor>(mActor)) return;
    for (unsigned i = 0; i < getShapeCount(); i++) {
        if (!isTrigger(i)) {
            listen();
            return;
        }
    }
}
inline void CharacterBody::setFootPosition(const Vector3f& position) noexcept {
    if (!getActor()->isInScene()) return;
    mData->mController->setFootPosition(PxExtendedVec3{position.GetX(), position.GetY(), position.GetZ()});
    mGravity = Vector3f::ConstantZero;
    mVelocity = Vector3f::ConstantZero;
}
// 0x10b5190 _ZN6engine13CharacterBody5startEv
// 0x10b6c30 _ZNSt3__110__function6__funcIZN6engine13CharacterBody5startEvE3$_1NS_9allocatorIS4_EEFvRNS2_8MoveArgsEEEclES8_
USED void CharacterBody::start() {
    getActor()->setOwner(sharedFrom<BodyNode>(mSelf));
    const MoveCall call = [this](MoveArgs&) {                 // the node was moved by others: the controller follows
        if (!getActor()->isInScene() || mIsMoving) return;
        const Vector3f& position = getPlace();
        PxExtendedVec3 foot = getFootPosition();
        if (fabsf(float(foot.x) - position.GetX()) < 0.0001f && fabsf(float(foot.y) - position.GetY()) < 0.0001f && fabsf(float(foot.z) - position.GetZ()) < 0.0001f) return;
        setFootPosition(getPlace());
    };
    mMoveCall = mMoveCalls->add(call);
}
}  // namespace engine
