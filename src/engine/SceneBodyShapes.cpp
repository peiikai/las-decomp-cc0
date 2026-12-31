// build: lto
// Bodies of the scene that make their actor of PhysX from one shape and a material of their own.
#include "engine/ShapeGeometry.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
struct PhysicsSdk {
    char _0[0x28];
    PxPhysics* mPhysics;                // +0x28
};
struct PhysicsWorld {
    char _0[0x10];
    PhysicsSdk* mSdk;                   // +0x10
};
extern std::weak_ptr<PhysicsWorld> gPhysicsWorld;       // 0x1ccf6b0

template <class Geometry> struct ShapeSettings {
    ShapeSettings()
        : mIsStatic(true), mActorFlags(11), mPlace(cStanding), mShapePlace(cStanding), mStaticFriction(0.5f), mDynamicFriction(0.5f), mRestitution(0.1f), mSurface(0) {}
    void finish(const bool& isStatic, const ActorFlags& flags) {
        mIsStatic = isStatic;
        mActorFlags = flags;
    }
    void setMaterial(std::shared_ptr<PhysicsMaterial>&& material) { mMaterial = std::move(material); }

    Geometry mGeometry;
    bool mIsStatic;                    // +0x20 (sphere), +0x28
    ActorFlags mActorFlags;
    Place mPlace;                       // +0x30
    Place mShapePlace;                  // +0x60
    float mStaticFriction;              // +0x90
    float mDynamicFriction;
    float mRestitution;
    int mSurface;                       // +0x9c: found from the material by those who touch the body
    std::shared_ptr<PhysicsMaterial> mMaterial;         // +0xa0
};
template <class Geometry> class ShapeBody : public SceneBody {
public:
    ShapeBody(const NodeArgs& args, const std::weak_ptr<PhysicsScene>& scene, const Geometry& geometry, bool isStatic, const ActorFlags& flags);
    ~ShapeBody() override;
    void makeActor();
    ShapeSettings<Geometry> mSettings;  // +0x270
};
inline MaterialHandle createMaterial(PxPhysics* physics, float staticFriction, float dynamicFriction, float restitution, void* data) {
    PxMaterial* material = physics->createMaterial(staticFriction, dynamicFriction, restitution);
    MaterialHandle result(material);
    if (result.mMaterial->mMaterial) result.mMaterial->mMaterial->userData = data;
    material->release();
    return result;
}
// 0x10b3570 _ZN6engine9ShapeBodyINS_11BoxGeometryEE9makeActorEv
// 0x10b42b0 _ZN6engine9ShapeBodyINS_15CapsuleGeometryEE9makeActorEv
// 0x10bf010 _ZN6engine9ShapeBodyINS_14SphereGeometryEE9makeActorEv
template <class Geometry> USED void ShapeBody<Geometry>::makeActor() {
    std::shared_ptr<PhysicsWorld> world = gPhysicsWorld.lock();
    mSettings.setMaterial(createMaterial(world->mSdk->mPhysics, mSettings.mStaticFriction, mSettings.mDynamicFriction, mSettings.mRestitution, &mSettings.mSurface).mMaterial);
    createActor(mSettings.mIsStatic, mSettings.mPlace, mSettings.mGeometry, mSettings.mShapePlace, mSettings.mMaterial, mSettings.mActorFlags);
    start();
}
inline void copySize(PxSphereGeometry& to, const PxSphereGeometry& from) { to.radius = from.radius; }
// 0x10bf860 _ZN6engine9ShapeBodyINS_14SphereGeometryEEC2ERKNS_8NodeArgsERKNSt3__18weak_ptrINS_12PhysicsSceneEEERKS1_bRKN5physx7PxFlagsIhEE
template <class Geometry> USED ShapeBody<Geometry>::ShapeBody(const NodeArgs& args, const std::weak_ptr<PhysicsScene>& scene, const Geometry& geometry, bool isStatic, const ActorFlags& flags)
    : SceneBody(args, scene) {
    copySize(mSettings.mGeometry.mOwn, *geometry.mGeometry);
    mSettings.finish(isStatic, flags);
}
template ShapeBody<SphereGeometry>::ShapeBody(const NodeArgs&, const std::weak_ptr<PhysicsScene>&, const SphereGeometry&, bool, const ActorFlags&);
template void ShapeBody<BoxGeometry>::makeActor();
template void ShapeBody<CapsuleGeometry>::makeActor();
template void ShapeBody<SphereGeometry>::makeActor();
}  // namespace engine
