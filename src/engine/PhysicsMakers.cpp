// build: lto PhysicsActor.cpp
// Makes the actors of PhysX with one shape and what the engine keeps for them.
#include "engine/Heap.h"
#include "engine/ShapeGeometry.h"

#define USED __attribute__((used))
using namespace physx;

namespace physx {
struct PxRigidBodyExt {
    static bool updateMassAndInertia(PxRigidBody& body, float density, const PxVec3* massLocalPose = nullptr, bool includeNonSimShapes = false);      // 0x13c96f4
};
}  // namespace physx

namespace engine {
struct PhysicsSdk {
    char _0[0x28];
    PxPhysics* mPhysics;                // +0x28
};
struct PhysicsWorld {
    char _0[0x10];
    PhysicsSdk* mSdk;                   // +0x10
};
struct ActorSettings {
    PxTransform mPose;
    PxShapeFlags mFlags = PxShapeFlags(0);                // +0x1c
    const PxGeometry* mGeometry = nullptr;
    PxMaterial* mMaterial = nullptr;
    PxTransform mShapePose;             // +0x30
};

// 0x10c4690 _ZN6engine12PhysicsShapeC2EPN5physx7PxShapeE
USED PhysicsShape::PhysicsShape(PxShape* shape) {
    shape->acquireReference();
    mShape = shape;
    shape->userData = this;
    if (!mShape) {
        mSize = Vector3f(0.5f, 0.5f, 0.5f);
        return;
    }
    uint8_t type = getType();
    if (type == PxGeometryType::eBOX) {
        BoxGeometry box = getGeometry<BoxGeometry>();
        mSize = Vector3f(box.mGeometry->halfExtents.x, box.mGeometry->halfExtents.y, box.mGeometry->halfExtents.z);
    } else if (type == PxGeometryType::eSPHERE) {
        SphereGeometry sphere = getGeometry<SphereGeometry>();
        float radius = sphere.mGeometry->radius;
        mSize = Vector3f(radius, radius, radius);
    } else if (type == PxGeometryType::eCAPSULE) {
        CapsuleGeometry capsule = getGeometry<CapsuleGeometry>();
        mSize = Vector3f(capsule.mGeometry->radius, capsule.mGeometry->halfHeight, capsule.mGeometry->radius);
    }
}
// 0x10c4a40 _ZN6engine12PhysicsShapeD2Ev
PhysicsShape::~PhysicsShape() {
    mShape->userData = nullptr;
    mShape->release();
}

inline std::shared_ptr<const PhysicsShape> makeShape(PxRigidActor* actor, const ActorSettings& settings) {
    PxShape* shape = actor->createShape(*settings.mGeometry, *settings.mMaterial, settings.mFlags);
    return std::shared_ptr<const PhysicsShape>(new (gPhysicsHeap.Allocate(sizeof(PhysicsShape), 16)) PhysicsShape(shape), DeletePhysics());
}
// OPEN 0x10c6ef0 _ZN6engine15makeStaticActorEPN5physx9PxPhysicsERKNS_13ActorSettingsE: the game has one empty landing pad for createShape and what follows, ours has two (16 words)
__attribute__((noinline)) std::shared_ptr<StaticActor> makeStaticActor(PxPhysics* physics, const ActorSettings& settings) {
    std::shared_ptr<const PhysicsShape> shape;
    PxRigidActor* actor = physics->createRigidStatic(settings.mPose);
    if (settings.mGeometry) {
        PxMaterial* const own = settings.mMaterial;
        PxShapeFlags flags = settings.mFlags;
        PxMaterial* material = own;
        PxShape* raw = actor->createShape(*settings.mGeometry, &material, 1, flags);
        shape = std::shared_ptr<const PhysicsShape>(new (gPhysicsHeap.Allocate(sizeof(PhysicsShape), 16)) PhysicsShape(raw), DeletePhysics());
        shape->setPose(settings.mShapePose);
    }
    PhysicsActor* made = new (gPhysicsHeap.Allocate(sizeof(StaticActor), 16)) StaticActor(actor);
    return std::shared_ptr<StaticActor>(static_cast<StaticActor*>(made), DeletePhysics());
}
// 0x10c6cd0 _ZN6engine16makeDynamicActorEPN5physx9PxPhysicsERKNS_13ActorSettingsE
__attribute__((noinline)) std::shared_ptr<PhysicsActor> makeDynamicActor(PxPhysics* physics, const ActorSettings& settings) {
    std::shared_ptr<const PhysicsShape> shape;
    PxRigidDynamic* actor = physics->createRigidDynamic(settings.mPose);
    if (settings.mGeometry) {
        shape = makeShape(actor, settings);
        shape->setPose(settings.mShapePose);
    }
    PxRigidBodyExt::updateMassAndInertia(*actor, 1.0f);
    actor->setActorFlag(PxActor::eDISABLE_GRAVITY, settings.mFlags.isSet(PxShape::eTRIGGER_SHAPE));
    PhysicsActor* made = new (gPhysicsHeap.Allocate(sizeof(DynamicActor), 16)) DynamicActor(actor);
    return std::shared_ptr<PhysicsActor>(static_cast<DynamicActor*>(made), DeletePhysics());
}
static inline PxTransform toPhysX(const Vector3f& position, const Quaternion& rotation) {
    PxVec3 p{position.GetX(), position.GetY(), position.GetZ()};
    PxQuat q{rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]};
    PxTransform pose;
    pose.q = q;
    pose.p = p;
    return pose;
}
static inline PxTransform toPhysX(const Place& place) {
    Vector3f position = place.getPosition();
    Quaternion rotation = place.getRotation();
    PxVec3 p{position.GetX(), position.GetY(), position.GetZ()};
    PxQuat q{rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]};
    PxTransform pose;
    pose.q = q;
    pose.p = p;
    return pose;
}
// A capsule of PhysX lies along x, ours stands.
inline ActorSettings getSettings(const Place& place, const ShapeGeometry& geometry, const Place& shapePlace,
                                        const std::shared_ptr<PhysicsMaterial>& material, const ActorFlags& flags) {
    ActorSettings settings;
    settings.mPose = toPhysX(place);
    settings.mShapePose = toPhysX(shapePlace);
    if (geometry.mType == PxGeometryType::eCAPSULE) {
        static const PxQuat turn{0, 0, 0.70710678f, 0.70710678f};
        settings.mShapePose.q = settings.mShapePose.q * turn;
    }
    settings.mGeometry = &geometry.get();
    settings.mMaterial = material->mMaterial;
    settings.mFlags = flags;
    return settings;
}
// 0x10c8880 _ZN6engine17createStaticActorERKNS_12PhysicsWorldERKNS_5PlaceERKNS_13ShapeGeometryES5_RKNSt3__110shared_ptrINS_15PhysicsMaterialEEEN5physx7PxFlagsIhEE
__attribute__((noinline)) std::shared_ptr<StaticActor> createStaticActor(const PhysicsWorld& world, const Place& place, const ShapeGeometry& geometry,
                                                const Place& shapePlace, const std::shared_ptr<PhysicsMaterial>& material, ActorFlags flags) {
    ActorSettings settings = getSettings(place, geometry, shapePlace, material, flags);
    return makeStaticActor(world.mSdk->mPhysics, settings);
}
// 0x10c86d0 _ZN6engine18createDynamicActorERKNS_12PhysicsWorldERKNS_5PlaceERKNS_13ShapeGeometryES5_RKNSt3__110shared_ptrINS_15PhysicsMaterialEEEN5physx7PxFlagsIhEE
__attribute__((noinline)) std::shared_ptr<PhysicsActor> createDynamicActor(const PhysicsWorld& world, const Place& place, const ShapeGeometry& geometry,
                                                const Place& shapePlace, const std::shared_ptr<PhysicsMaterial>& material, ActorFlags flags) {
    ActorSettings settings = getSettings(place, geometry, shapePlace, material, flags);
    return makeDynamicActor(world.mSdk->mPhysics, settings);
}
extern std::weak_ptr<PhysicsWorld> gPhysicsWorld;       // 0x1ccf6b0
// 0x10bd8f0 _ZN6engine9SceneBody11createActorEbRKNS_5PlaceERKNS_13ShapeGeometryES3_RKNSt3__110shared_ptrINS_15PhysicsMaterialEEEN5physx7PxFlagsIhEE
USED bool SceneBody::createActor(bool isStatic, const Place& place, const ShapeGeometry& geometry, const Place& shapePlace,
                            const std::shared_ptr<PhysicsMaterial>& material, ActorFlags flags) {
    std::shared_ptr<PhysicsWorld> world = gPhysicsWorld.lock();
    if (!world) return false;
    if (isStatic) mActor = createStaticActor(*world, place, geometry, shapePlace, material, flags);
    else mActor = createDynamicActor(*world, place, geometry, shapePlace, material, flags);
    std::shared_ptr<BodyNode> owner = sharedFrom<BodyNode>(mSelf);
    mActor->setOwner(owner);
    return bool(mActor);
}
inline std::shared_ptr<StaticActor> createEmptyStatic(const PhysicsWorld& world, const Vector3f& position, const Quaternion& rotation) {
    ActorSettings settings;
    settings.mPose = toPhysX(position, rotation);
    return makeStaticActor(world.mSdk->mPhysics, settings);
}
inline std::shared_ptr<PhysicsActor> createEmptyDynamic(const PhysicsWorld& world, const Vector3f& position, const Quaternion& rotation) {
    ActorSettings settings;
    settings.mPose = toPhysX(position, rotation);
    return makeDynamicActor(world.mSdk->mPhysics, settings);
}
// 0x10bdc60 _ZN6engine9SceneBody16createEmptyActorEbRKN2nn4util8Vector3fERKNS2_10QuaternionE
USED bool SceneBody::createEmptyActor(bool isStatic, const Vector3f& position, const Quaternion& rotation) {
    std::shared_ptr<PhysicsWorld> world = gPhysicsWorld.lock();
    if (!world) return false;
    if (isStatic) mActor = createEmptyStatic(*world, position, rotation);
    else mActor = createEmptyDynamic(*world, position, rotation);
    std::shared_ptr<BodyNode> owner = sharedFrom<BodyNode>(mSelf);
    mActor->setOwner(owner);
    return bool(mActor);
}
}  // namespace engine
