// build: lto PhysicsActor.cpp
// Bodies of the scene that stand still and have the form of a mesh from a file. Names are ours.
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

struct MeshBlock {                      // a mesh as PhysX has written it; behind it what the surfaces are
    char _0[8];
    uint32_t mSize;                     // +0x08
    char _c[4];
    uint16_t mKind;                     // +0x10: 0: triangles
    char _12[0x1a];
    uint8_t mData[4];                   // +0x2c, in version 4 +0x30
};
struct MeshEntry { uint32_t mName, mOffset; };
struct MeshFile {
    char _0[0x10];
    char* mData;                        // +0x10
    char _18[8];
    const uint32_t* mVersion;           // +0x20
    const MeshEntry* mEntries;          // +0x28
    uint32_t mCount;                    // +0x30
    MeshBlock* getBlock() const { return mCount ? reinterpret_cast<MeshBlock*>(mData + mEntries[0].mOffset) : nullptr; }
    void* getSurfaces() const {
        if (*mVersion == 4) {
            uintptr_t block = mCount ? reinterpret_cast<uintptr_t>(mData) + mEntries[0].mOffset : 0;
            return reinterpret_cast<void*>(block + reinterpret_cast<MeshBlock*>(block)->mSize + 0x30);
        }
        if (*mVersion == 3) {
            MeshBlock* block = reinterpret_cast<MeshBlock*>(mData + mEntries[0].mOffset);
            return block->mData + block->mSize;
        }
        return nullptr;
    }
};
class MeshBody : public SceneBody {
public:
    void makeActor();
    std::shared_ptr<MeshFile> mMesh;    // +0x270
    Place mPlace;                       // +0x280
    std::shared_ptr<PhysicsMaterial> mMaterial;     // +0x2b0
};
static inline PxTransform toPhysX(const Vector3f& position, const Quaternion& rotation) {
    PxVec3 p{position.GetX(), position.GetY(), position.GetZ()};
    PxQuat q{rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]};
    PxTransform pose;
    pose.q = q;
    pose.p = p;
    return pose;
}
// 0x10c8db0 _ZN6engine19makeSurfaceMaterialEPN5physx9PxPhysicsEPv
__attribute__((noinline)) MaterialHandle makeSurfaceMaterial(PxPhysics* physics, void* surfaces) {
    PxMaterial* material = physics->createMaterial(0.5f, 0.5f, 0.1f);
    MaterialHandle result(material);
    if (surfaces && result.mMaterial->mMaterial) result.mMaterial->mMaterial->userData = surfaces;
    material->release();
    return result;
}
// 0x10c8c90 _ZN6engine12makeStaticOfEPNSt3__110shared_ptrINS_11StaticActorEEERKPN5physx12PxRigidActorE
__attribute__((used, noinline)) void makeStaticOf(std::shared_ptr<StaticActor>* __restrict place, PxRigidActor* const& actor) {
    new (place) std::shared_ptr<StaticActor>(new (gPhysicsHeap.Allocate(sizeof(StaticActor), 16)) StaticActor(actor), DeletePhysics());
}
struct StaticHandle {                   // like MaterialHandle
    explicit StaticHandle(PxRigidActor* const& actor) { makeStaticOf(&mActor, actor); }
    ~StaticHandle() { mActor.~shared_ptr(); }
    union { std::shared_ptr<StaticActor> mActor; };
};
inline std::shared_ptr<PhysicsShape> makeShape(PxRigidActor* actor, const PxGeometry& geometry, PxMaterial* own, PxShapeFlags flags) {
    PxShape* raw = actor->createShape(geometry, *own, flags);
    return std::shared_ptr<PhysicsShape>(new (gPhysicsHeap.Allocate(sizeof(PhysicsShape), 16)) PhysicsShape(raw), DeletePhysics());
}
// 0x10c8a30 _ZN6engine13makeMeshActorERKNS_10PhysicsSdkEPKfPhjRKNS_5PlaceERKNS_15PhysicsMaterialE
__attribute__((noinline)) std::shared_ptr<PhysicsActor> makeMeshActor(const PhysicsSdk& sdk, const float* position, uint8_t* data, uint32_t size, const Place& place,
                                                                      const PhysicsMaterial& material) {
    Vector3f place3;
    place3.mValue = *reinterpret_cast<const Vector3f::Lanes*>(position);
    PxVec3 p{place3.GetX(), place3.GetY(), place3.GetZ()};
    PxTransform pose;
    pose.q = PxQuat{0, 0, 0, 1};
    pose.p = p;
    PxDefaultMemoryInputData input(data, size);
    PxTriangleMesh* mesh = sdk.mPhysics->createTriangleMesh(input);
    if (!mesh) return nullptr;
    PxTriangleMeshGeometry geometry(mesh);
    PxRigidActor* actor = sdk.mPhysics->createRigidStatic(pose);
    std::shared_ptr<PhysicsShape> shape = makeShape(actor, geometry, material.mMaterial, PxShapeFlags(11));
    shape->setPose(toPhysX(place.getPosition(), place.getRotation()));
    StaticHandle result(actor);
    mesh->release();
    return std::move(result.mActor);
}
USED void makeOther(std::shared_ptr<PhysicsActor>& to, const PhysicsSdk& sdk, const float* position, uint8_t* data, uint32_t size, const Place& place, const PhysicsMaterial& material) {
    to = makeMeshActor(sdk, position, data, size, place, material);
}
// OPEN 0x10bdff0 _ZN6engine9SceneBody15createMeshActorENSt3__110shared_ptrINS_8MeshFileEEERKNS_5PlaceERKNS2_INS_15PhysicsMaterialEEE: the tests of the block come out in another order
__attribute__((noinline)) void SceneBody::createMeshActor(std::shared_ptr<MeshFile> mesh, const Place& place, const std::shared_ptr<PhysicsMaterial>& material) {
    if (!mesh) return;
    std::shared_ptr<PhysicsWorld> world = gPhysicsWorld.lock();
    if (!world) return;
    std::shared_ptr<BodyNode> owner = sharedFrom<BodyNode>(mSelf);
    MeshBlock* block = mesh->getBlock();
    if (!block || block->mKind) return;
    uint8_t* data = reinterpret_cast<uint8_t*>(block) + (*mesh->mVersion == 4 ? 0x30 : 0x2c);
    mActor = makeMeshActor(*world->mSdk, reinterpret_cast<const float*>(&Vector3f::ConstantZero), data, block->mSize, place, *material);
    mActor->setOwner(owner);
    mMeshFile = mesh;
}
// OPEN 0x10bfa40 _ZN6engine8MeshBody9makeActorEv: one landing pad has its end twice in ours
USED void MeshBody::makeActor() {
    std::shared_ptr<PhysicsWorld> world = gPhysicsWorld.lock();
    void* surfaces = mMesh->getSurfaces();
    mMaterial = std::move(makeSurfaceMaterial(world->mSdk->mPhysics, surfaces).mMaterial);
    createMeshActor(mMesh, mPlace, mMaterial);
    start();
}
}  // namespace engine
