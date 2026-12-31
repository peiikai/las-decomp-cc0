// build: lto
// flags: -g
// The constructors of the areas of the level (lib/area.h). Names are guesses.
#include "lib/area.h"

namespace per {
#define START(...) AreaBase(place, owner), mShape(__VA_ARGS__), mOwnPlace(cStanding), mShapePlace(cStanding), mA(0.5f), mB(0.5f), mC(0.1f), mRest()
constexpr Sphere cPoint;
inline void copySize(Sphere& to, const Sphere& from) { to.mRadius = from.mRadius; }
inline void copySize(Capsule& to, const Capsule& from) { to.mRadius = from.mRadius; to.mHalfHeight = from.mHalfHeight; }
inline void copySize(Box& to, const Box& from) { to.mHalf = from.half(); }

template <class G> Area<G>::Area(Where place, const std::weak_ptr<Seen>& owner, const Shape& like, bool on, const Layer& layer) : START() {
    copySize(mShape.mOwn, *static_cast<const G*>(like.mGeometry));
    finish(on, layer);
}
template <class G> Area<G>::Area(Where place, const std::weak_ptr<Seen>& owner, const Shape& like, const Transform& transform, bool on, const Layer& layer) : START() {
    copySize(mShape.mOwn, *static_cast<const G*>(like.mGeometry));
    mShapePlace = transform;
    finish(on, layer);
}
template <> Area<Box>::Area(Where place, const std::weak_ptr<Seen>& owner, const Lanes& half, bool on, const Layer& layer) : START() {
    static_cast<Box*>(mShape.mGeometry)->mHalf = {half[0], half[1], half[2]};
    finish(on, layer);
}
template <> Area<Sphere>::Area(Where place, const std::weak_ptr<Seen>& owner, float radius, bool on, const Layer& layer) : START(cPoint) {
    mShape.mOwn.mRadius = radius;
    finish(on, layer);
}
template <> Area<Capsule>::Area(Where place, const std::weak_ptr<Seen>& owner, float radius, float height, bool on, const Layer& layer) : START() {
    mShape.mOwn.mRadius = radius;
    mShape.mOwn.mHalfHeight = height * 0.5f;
    finish(on, layer);
}
template Area<Sphere>::Area(Where, const std::weak_ptr<Seen>&, const Shape&, bool, const Layer&);
template Area<Capsule>::Area(Where, const std::weak_ptr<Seen>&, const Shape&, bool, const Layer&);
template Area<Box>::Area(Where, const std::weak_ptr<Seen>&, const Shape&, bool, const Layer&);
template Area<Capsule>::Area(Where, const std::weak_ptr<Seen>&, const Shape&, const Transform&, bool, const Layer&);
template Area<Box>::Area(Where, const std::weak_ptr<Seen>&, const Shape&, const Transform&, bool, const Layer&);
}

// Matched against the game (one address of each family):
