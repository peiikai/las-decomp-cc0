// Lines sent through the physics of the level by several actors, see actor/RayCast.h. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp ray_physics.cpp
#include "actor/RayCast.h"
#include "actor/Birth.h"
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace ray {
using birth::Body;
struct LineSender : Object {
    USED void sendTo(Ray& ray) const;
    const Vector3f& position() const { if (!mBody) return Body::sNowhere.mAt; return mBody->position(); }
    char _44[0x80 - 0x44];
    Body* mBody;                                                    // 0x080
    char _88[0x20];
    unsigned mId;                                                   // 0x0a8
    char _ac[0x260 - 0xac];
    Vector3f mStart;                                                // 0x260
};
// family 0x05a5780 _ZNK3ray10LineSender6sendToERNS_3RayE
void LineSender::sendTo(Ray& ray) const {
    Physics* const& engine = physics();
    const Vector3f above = {0, 0.1f, 0};
    engine->castLine(ray, mStart + above, position() + above, Filter(0x810200c8, mId));
}

struct PairOwner : Object { char _44[0xa8 - 0x44]; unsigned mId; }; // 0x0a8
struct PairSender {
    USED void sendBetween(Ray& ray, const Vector3f& from, const Vector3f& to) const;
    char _0[0x280];
    PairOwner* mOwner;                                              // 0x280
};
// family 0x0dca5b0 _ZNK3ray10PairSender11sendBetweenERNS_3RayERKN2nn4util8Vector3fES7_
void PairSender::sendBetween(Ray& ray, const Vector3f& from, const Vector3f& to) const {
    ray.clear();
    Physics* const engine = physics();
    if (engine) engine->castLine(ray, from, to, Filter(0x810200c6, mOwner->mId));
}

struct Layers { Layers(unsigned bits) : mBits(bits) {} unsigned mBits; };
struct Walker : Object { char _44[0x80 - 0x44]; Body* mBody; char _88[0x14d0 - 0x88]; int mWay;     // 0x080, 0x14d0
    const Vector3f& position() const { if (!mBody) return Body::sNowhere.mAt; return mBody->position(); } };
struct Seat { Walker* mActor; };
USED bool castForward(Ray& ray, const Seat& seat, float length);
// family 0x05bba20 _ZN3ray11castForwardERNS_3RayERKNS_4SeatEf
bool castForward(Ray& ray, const Seat& seat, float length) {
    Physics* const& engine = physics();
    if (!engine) return false;
    Vector3f from = seat.mActor->position() + Vector3f(0, 0.75f, 0);
    Vector3f direction = Vector3f::ConstantUnitX;
    if (seat.mActor->mWay < 0) direction.mValue = -direction.mValue;
    length *= 1.5f;
    static const Layers layers(0x248);
    return engine->cast(ray, from, direction, Filter(layers.mBits, 0), length);
}

template <int N> struct Eyed : Object {
    USED bool isInSight(const Vector3f& place) const;
    char _44[0x80 - 0x44];
    struct EyeModel* mModel;                                        // 0x080
};
template <int N> Vector3f eyeOf(struct EyeModel* model) noexcept;   // 0x07652a0, 0x0777120
// family 0x07650b0 _ZNK3ray4EyedILi0EE9isInSightERKN2nn4util8Vector3fE
// family 0x0776f30 _ZNK3ray4EyedILi1EE9isInSightERKN2nn4util8Vector3fE
template <int N> bool Eyed<N>::isInSight(const Vector3f& place) const {
    Physics* const& engine = physics();
    Ray ray;
    return engine->castLine(ray, eyeOf<N>(mModel), place, layersOnly(0x810200c8));
}
template struct Eyed<0>;
template struct Eyed<1>;

struct Group { unsigned mLayers, mId; };
struct StepMotion { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) virtual Group group(int part); };
struct Stepper : Object {
    USED bool castDown(Ray& ray) const;
    const Vector3f& position() const { if (!mBody) return Body::sNowhere.mAt; return mBody->position(); }
    char _44[0x80 - 0x44];
    Body* mBody;                                                    // 0x080
    char _88[0x4d0 - 0x88];
    StepMotion* mMotion;                                            // 0x4d0
    char _4d8[0x558 - 0x4d8];
    float mStep;                                                    // 0x558
    char _55c[0x638 - 0x55c];
    float mHeight;                                                  // 0x638
};
// family 0x0a8d200 _ZNK3ray7Stepper8castDownERNS_3RayE
bool Stepper::castDown(Ray& ray) const {
    ray.clear();
    Physics* const& engine = physics();
    if (engine) {
        const float height = mHeight, step = mStep;
        Vector3f from = position();
        Vector3f down; down.mValue = -Vector3f::ConstantUnitY.mValue;
        const Filter filter = layersFor(0x910734da, mMotion->group(0).mId);
        engine->cast(ray, from, down, filter, height + step + 0.1f + 50.0f);
    }
    return ray.isHit();
}

struct PartOwner : Object { char _44[0x80 - 0x44]; Body* mBody;     // 0x080
    const Vector3f& position() const { if (!mBody) return Body::sNowhere.mAt; return mBody->position(); } };
void ownerInto(NOESCAPE std::shared_ptr<PartOwner>* out, const struct Part* part);     // 0x08c7cf0
struct Part { MAKER std::shared_ptr<PartOwner> make() const { std::shared_ptr<PartOwner> made; ownerInto(&made, this); return made; } std::shared_ptr<PartOwner> owner() const noexcept { return make(); }
    USED void castDown(); char _0[0x3c0]; Ray mRay; };              // 0x3c0
// family 0x08a4c30 _ZN3ray4Part8castDownEv
void Part::castDown() {
    Physics* const& engine = physics();
    if (!engine) return;
    Vector3f from = owner()->position();
    Vector3f to = owner()->position() + Vector3f(0, -100, 0);
    engine->castLine(mRay, from, to, layersOnly(0xc8));
}

struct Place { USED Vector3f ground() const; char _0[0x10]; Vector3f mAt; };             // 0x10
// family 0x07c4fa0 _ZNK3ray5Place6groundEv
Vector3f Place::ground() const {
    Physics* const& engine = physics();
    Ray ray;
    const Vector3f* found = &mAt;
    if (engine->cast(ray, mAt + Vector3f(0, 0.5f, 0), Vector3f(0, -1, 0), layersOnly(0x810200c8), 5)) found = &ray.position();
    return *found + Vector3f(0, 0.1f, 0);
}

struct PlaceOf { Vector3f ground() const noexcept; char _0[0x20]; };              // 0x07c4fa0
Vector3f watcherEye(struct WatcherModel* model) noexcept;           // 0x076bf10
struct Watcher {
    USED bool isHidden() const;
    char _0[0x80];
    struct WatcherModel* mModel;                                    // 0x080
    char _88[0x1790 - 0x88];
    PlaceOf mPlace;                                                 // 0x1790
};
// family 0x076a3f0 _ZNK3ray7Watcher8isHiddenEv
bool Watcher::isHidden() const {
    Vector3f from = mPlace.ground();
    Vector3f to = watcherEye(mModel);
    Physics* const& engine = physics();
    Ray ray;
    return !engine->castLine(ray, from, to, layersOnly(0x810200c8));
}
}
