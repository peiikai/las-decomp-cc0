// The physics of the running level. The game has it in a file of its own: it was put into its callers only at link time.
#include "actor/RayCast.h"
namespace ray {
Physics* const& physics() { auto world = gWorld.lock(); if (!world) return gNoPhysics; return world->mPhysics; }
void Surface::take(const Touch&, const std::shared_ptr<Struck>& object, unsigned face) noexcept { take(object, face); }
inline std::shared_ptr<Struck> objectOf(const Bound<ShapeUser>* shape) {
    const ShapeUser* user = shape ? shape->mUser : nullptr;
    if (!user) return nullptr;
    return std::shared_ptr<Struck>(user->mStruck);
}
void Hit::findObject() noexcept { mObject = objectOf(mTouch->mShape); }
}
