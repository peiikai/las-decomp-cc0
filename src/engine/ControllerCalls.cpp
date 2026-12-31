// build: lto
// What a character controller of PhysX asks about the things that it stands on, handed on to the engine's own object. Names are ours, those of PhysX are from its headers.
#include "engine/CharacterBody.h"

#define USED __attribute__((used))
using namespace physx;

namespace physx {
typedef PxFlags<uint8_t> PxControllerBehaviorFlags;
class PxObstacle;
class PxControllerBehaviorCallback {
public:
    virtual PxControllerBehaviorFlags getBehaviorFlags(const PxShape& shape, PxActor& actor) = 0;
protected:
    virtual ~PxControllerBehaviorCallback() {}
};
}  // namespace physx

namespace engine {
struct ControllerFlags {                // the same bits as those of PhysX
    ControllerFlags(const ControllerFlags& other) : mBits(other.mBits) {}
    uint8_t mBits;
};
class ControllerQuestions {
public:
    virtual ~ControllerQuestions();
    virtual ControllerFlags getFlags(const std::shared_ptr<const PhysicsShape>& shape, PhysicsActor* actor) = 0;     // +0x10
};
class ControllerCalls : public PxControllerBehaviorCallback {
public:
    PxControllerBehaviorFlags getBehaviorFlags(const PxShape& shape, PxActor& actor) override;
    ControllerQuestions* mQuestions;    // +0x08
};
inline std::shared_ptr<const PhysicsShape> getShapeOf(const PxShape& shape) {
    const PhysicsShape* found = static_cast<const PhysicsShape*>(shape.userData);
    if (found) {
        std::shared_ptr<const PhysicsShape> shared = found->shared_from_this();
        return std::move(shared);
    }
    return std::shared_ptr<const PhysicsShape>();
}
inline PhysicsActor* getActorOf(PxActor& actor) {
    ActorLink* link = static_cast<ActorLink*>(actor.is<PxRigidActor>()->userData);
    return link ? link->mActor : nullptr;
}
// 0x10b0840 _ZN6engine15ControllerCalls16getBehaviorFlagsERKN5physx7PxShapeERNS1_7PxActorE
USED PxControllerBehaviorFlags ControllerCalls::getBehaviorFlags(const PxShape& shape, PxActor& actor) {
    return PxControllerBehaviorFlags(mQuestions->getFlags(getShapeOf(shape), getActorOf(actor)).mBits);
}
}  // namespace engine
