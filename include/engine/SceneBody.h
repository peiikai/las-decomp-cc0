#pragma once
// Bodies of PhysX in the scene: a node of the scene that moves an actor of PhysX along, or is moved by it. Names are ours.
#include <array>
#include <functional>
#include <memory>
#include "engine/AssetBuffer.h"
#include "engine/Heap.h"
#include "engine/MessageFile.h"
#include "engine/PhysX.h"
#include "engine/Signal.h"
#include "nn/Vector3f.h"

namespace nn { namespace util {
struct __attribute__((visibility("default"))) Quaternion {
    Vector3f::Lanes mValue;
    static const Quaternion ConstantIdentity;
};
}}  // namespace nn::util

namespace engine {
using nn::util::Quaternion;
using nn::util::Vector3f;

struct MoveArgs;
using MoveCall = std::function<void(MoveArgs&)>;
class MoveCalls {                       // functions that are called when the node has moved
public:
    virtual ~MoveCalls();
    virtual void unknown2();
    virtual void unknown3();
    virtual int add(const MoveCall& call) = 0;      // +0x20
};
struct NodeTransform {                  // size 0x30
    Vector3f mPosition;
    Quaternion mRotation;
    float mScale[4];
};
// The kinds of nodes and of actors are compared by the address of an object like AssetType; the two classes are different ones. Names are ours.
struct NodeType {                       // vtable 0x1b51300
    NodeType() {}
    virtual bool isKind(const NodeType& other) const;
};
struct ActorType {                      // vtable 0x1b53138
    ActorType() {}
    virtual bool isKind(const ActorType& other) const;
};
// A node of the scene; only what the bodies need of it.
class SceneNode {                       // size 0x148
public:
    SceneNode() {}
    explicit SceneNode(const class NodeArgs& args);         // 0xfb5670
    virtual void unknown0();
    virtual void unknown1();
    virtual ~SceneNode();
    virtual void enter();                                   // +0x20
    virtual void unknown5();
    virtual void unknown6();
    virtual void unknown7();
    virtual void updateActor();                             // +0x40
    virtual void unknown9();
    virtual void unknown10();
    virtual void unknown11();
    virtual void unknown12();
    virtual bool isKind(const NodeType& type) const;       // +0x68
    virtual void unknown14();
    virtual void unknown15();

    void updateTransform();                                 // 0xfb63e0
    void setTransform(const NodeTransform& transform);      // 0xfb68e0
    const Vector3f& getPosition() noexcept;
    const Vector3f& getPlace() {                            // the same, but the call may throw
        if (mIsOld) updateTransform();
        return mPosition;
    }
    const Quaternion& getRotation() noexcept;
    const NodeTransform& getTransform() noexcept {
        if (mIsOld) updateTransform();
        return reinterpret_cast<const NodeTransform&>(mPosition);
    }

    std::weak_ptr<SceneNode> mSelf;     // +0x08
    char _18[0x28];
    uint32_t mFlags;                    // +0x40
    char _44[0x5c];
    float mScale[4];                    // +0xa0
    Vector3f mPosition;                 // +0xb0, in the world
    Quaternion mRotation;               // +0xc0
    char _d0[0x10];
    bool mIsOld;                        // +0xe0: position and rotation have to be worked out again
    char _e1[0x17];
    MoveCalls* mMoveCalls;              // +0xf8
    char _100[0x48];
};
// Another way to look at a node: what the actors of PhysX remember as their owner.
class BodyNode : public SceneNode {
public:
    static const NodeType& getStaticType() {
        static NodeType type;
        return type;
    }
};
template <class T> inline std::shared_ptr<T> castNode(const std::shared_ptr<SceneNode>& node) {
    SceneNode* object = node.get();
    const NodeType& type = T::getStaticType();
    if (object && object->isKind(type)) return std::shared_ptr<T>(node, static_cast<T*>(object));
    return std::shared_ptr<T>();
}
template <class T> std::shared_ptr<T> sharedFrom(const std::weak_ptr<SceneNode>& node) { return castNode<T>(std::shared_ptr<SceneNode>(node)); }

extern nn::mem::StandardAllocator gPhysicsHeap;         // 0x1ccf668
struct DeletePhysics {
    template <class T> void operator()(T* object) const noexcept {
        object->~T();
        gPhysicsHeap.Free(object);
    }
};
class PhysicsMaterial {                 // vtable 0x1c50cb0
public:
    PhysicsMaterial() : mMaterial(nullptr) {}
    explicit PhysicsMaterial(physx::PxMaterial* material) noexcept : mMaterial(material) { mMaterial->acquireReference(); }
    virtual ~PhysicsMaterial();
    void setData(void* data) { if (mMaterial) mMaterial->userData = data; }
    physx::PxMaterial* mMaterial;
};
// Makes the engine's object around a material at a place that has none yet. The callers read it again after each call of PhysX,
// so it is not a return value for them.
void makeMaterial(std::shared_ptr<PhysicsMaterial>* __restrict place, physx::PxMaterial* const& material);      // 0x10c64b0
struct MaterialHandle {                 // name is ours
    explicit MaterialHandle(physx::PxMaterial* material) { makeMaterial(&mMaterial, material); }
    MaterialHandle(MaterialHandle&& other) : mMaterial(std::move(other.mMaterial)) {}
    ~MaterialHandle() { mMaterial.~shared_ptr(); }
    union { std::shared_ptr<PhysicsMaterial> mMaterial; };
};
struct Pose { Vector3f mPosition; Quaternion mRotation; };
class PhysicsShape final : public std::enable_shared_from_this<PhysicsShape> {        // vtable 0x1c50fb8
public:
    explicit PhysicsShape(physx::PxShape* shape);           // 0x10c4690
    ~PhysicsShape();                                        // 0x10c4a40
    virtual bool isKind(const ActorType& type) const;
    PhysicsMaterial getMaterial(unsigned index) const noexcept;
    template <class T> T getGeometry() const noexcept;      // BoxGeometry, CapsuleGeometry of engine/ShapeGeometry.h
    void setGeometry(const class ShapeGeometry& geometry) noexcept;
    uint8_t getType() const noexcept { return mShape->getGeometryType(); }
    void setPose(const physx::PxTransform& pose) const noexcept { mShape->setLocalPose(pose); }
    bool isTrigger() const noexcept { return mShape->getFlags().isSet(physx::PxShape::eTRIGGER_SHAPE); }
    physx::PxFilterData getFilter() const noexcept { return mShape->getSimulationFilterData(); }
    physx::PxFilterData getQueryFilter() const noexcept { return mShape->getQueryFilterData(); }
    physx::PxShape* mShape = nullptr;   // +0x18
    Vector3f mSize = Vector3f(0.5f, 0.5f, 0.5f);          // +0x20: of a box half of it, of a sphere the radius three times
    bool mUnknown30 = true, mUnknown31 = true;
    std::shared_ptr<PhysicsMaterial> mUnknown38;
    char _48[8];
};
struct ShapeList {                      // up to 64
    uint8_t mCount = 0;
    std::array<std::shared_ptr<PhysicsShape>, 64> mShapes{};    // +0x08
};
class PhysicsActor;
struct ActorLink {                      // vtable 0x1c50f20: what an actor of PhysX remembers
    ActorLink() : mActor(nullptr) {}
    virtual bool isKind(const ActorType& type) const;
    virtual int getKind() const;
    virtual ~ActorLink() {}
    PhysicsActor* mActor;
};
struct ActorHolder {                    // the actor of PhysX, let go of at the end
    explicit ActorHolder(physx::PxRigidActor* actor) : mActor(actor), mIsKept(false) {}
    ~ActorHolder() {
        if (!mIsKept) mActor->release();
        mActor->userData = nullptr;
        mActor = nullptr;
    }
    operator physx::PxRigidActor*() const { return mActor; }
    physx::PxRigidActor* operator->() const { return mActor; }
    physx::PxRigidActor* mActor;
    bool mIsKept;
};
struct ContactArgs;                     // what the signals of an actor tell; not known yet
struct TouchArgs;
// An actor of PhysX with what the engine keeps for it.
class PhysicsActor : public std::enable_shared_from_this<PhysicsActor> {
public:
    explicit PhysicsActor(physx::PxRigidActor* actor);      // 0x10c27f0
    void readShapes() noexcept;                             // 0x10c2e30
    virtual bool isKind(const ActorType& type) const;
    virtual int getKind() const;
    virtual ~PhysicsActor();
    bool isInScene() const noexcept { return mHasScene ? *mActor && (*mActor)->getScene() : mIsInScene; }
    size_t getShapeCount() const { return mShapes.mCount; }
    void setName(const char* name) noexcept { (*mActor)->setName(name); }
    const std::shared_ptr<PhysicsShape>& getShape(unsigned shape) const noexcept { return mShapes.mShapes.at(shape); }
    void setFilter(unsigned shape, const physx::PxFilterData& data) noexcept;
    template <class F> void forEachShape(F function) const {
        for (size_t i = 0; i < mShapes.mCount; i++) function(getShape(i));
    }
    std::shared_ptr<BodyNode> getOwner() const;              // 0x10b2e20
    void setOwner(std::shared_ptr<SceneNode> owner);
    void rememberOwner(std::shared_ptr<SceneNode> owner) { mOwner = owner; }
    void setPose(const Vector3f& position, const Quaternion& rotation) noexcept;
    Pose getPose() const noexcept;

    std::unique_ptr<ActorHolder, DeletePhysics> mActor;     // +0x18
    ShapeList mShapes;                  // +0x20
    void* mUnknown428 = nullptr;
    void* mUnknown430 = nullptr;
    std::weak_ptr<SceneNode> mOwner;    // +0x438
    std::shared_ptr<ActorLink> mLink;   // +0x448
    bool mIsInScene = false;            // +0x458
    bool mHasScene = false;             // +0x459: ask PhysX whether it is in a scene
    Signal<void(ContactArgs&)> mOnContact1, mOnContact2, mOnContact3;      // +0x460
    Signal<void(TouchArgs&)> mOnTouch1, mOnTouch2;  // +0x568
    Signal<void(PhysicsActor*)> mOnEnd;             // +0x618
};
class DynamicActor : public PhysicsActor {
public:
    explicit DynamicActor(physx::PxRigidActor* actor) : PhysicsActor(actor), mDynamic(nullptr), mIsKinematic(false) {
        mDynamic = actor->mConcreteType == 6 ? static_cast<physx::PxRigidDynamic*>(actor) : nullptr;
        mIsKinematic = mDynamic->getRigidBodyFlags().isSet(physx::PxRigidBody::eKINEMATIC);
    }
    static const ActorType& getStaticType() {
        static ActorType type;
        return type;
    }
    void setKinematic(bool isKinematic) noexcept {
        bool wasKinematic = mIsKinematic;
        mDynamic->setRigidBodyFlag(physx::PxRigidBody::eKINEMATIC, isKinematic);
        mIsKinematic = isKinematic;
        if (wasKinematic && !isKinematic && isInScene()) mDynamic->wakeUp();
    }
    void setTarget(const Vector3f& position, const nn::util::Quaternion& rotation) noexcept;
    physx::PxRigidDynamic* mDynamic;    // +0x670
    bool mIsKinematic;                  // +0x678
};
class StaticActor : public PhysicsActor {
public:
    explicit StaticActor(physx::PxRigidActor* actor) : PhysicsActor(actor) {}
    static const ActorType& getStaticType() {
        static ActorType type;
        return type;
    }
    void touch();              // PhysX looks at the shapes again
};
template <class T> inline T* castActor(PhysicsActor* actor) {
    const ActorType& type = T::getStaticType();
    return actor && actor->isKind(type) ? static_cast<T*>(actor) : nullptr;
}
template <class T> inline std::shared_ptr<T> castActor(const std::shared_ptr<PhysicsActor>& actor) {
    T* cast = castActor<T>(actor.get());
    return cast ? std::shared_ptr<T>(actor, cast) : std::shared_ptr<T>();
}

struct StepArgs;
using StepCall = std::function<void(StepArgs&)>;
class StepCalls {                       // functions that are called after a step of the scene
public:
    virtual ~StepCalls();
    virtual void unknown2();
    virtual void unknown3();
    virtual int add(const StepCall& call) = 0;      // +0x20
};
struct CollisionFilter {                // what a shape touches; PhysX keeps it as PxFilterData
    CollisionFilter() : mWords{0, 0, 0}, mIsOff(true), mUnknown(0), mIsSet(true) {}
    uint32_t mWords[3];
    uint32_t mIsOff : 1, mUnknown : 30, mIsSet : 1;
};
class RayResults; class SweepResults; class OverlapResults; class ShapeGeometry;    // engine/SceneQuery.h
class RayHit; class SweepHit; class OverlapHit;
template <class Hit, class PxHit> struct SingleHit;
struct SceneParts {                     // what the scene has of PhysX; the first is its scene
    physx::PxScene* mScene;
    char _8[0x18];
    physx::PxQueryFilterCallback* mFindsOne;    // +0x20: decides what a question to the scene finds
    physx::PxQueryFilterCallback* mFindsAll;    // +0x28
};
class PhysicsScene {
public:
    bool castRayAny(SingleHit<RayHit, physx::PxRaycastHit>& hit, const Vector3f& from, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept;
    bool castRay(SingleHit<RayHit, physx::PxRaycastHit>& hit, const Vector3f& from, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept;
    bool castRay(RayResults& results, const Vector3f& from, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept;
    bool sweep(SingleHit<SweepHit, physx::PxSweepHit>& hit, const ShapeGeometry& form, const Pose& pose, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept;
    bool sweep(SweepResults& results, const ShapeGeometry& form, const Pose& pose, const Vector3f& way, const CollisionFilter& filter, float length) const noexcept;
    bool overlap(SingleHit<OverlapHit, physx::PxOverlapHit>& hit, const ShapeGeometry& form, const Pose& pose, const CollisionFilter& filter) const noexcept;
    bool overlap(OverlapResults& results, const ShapeGeometry& form, const Pose& pose, const CollisionFilter& filter) const noexcept;

    void remove(PhysicsActor* actor) noexcept {
        if (!(*actor->mActor)->getScene()) return;
        mScene->mScene->lockWrite(nullptr, 0);
        mScene->mScene->removeActor(**actor->mActor);
        mScene->mScene->unlockWrite();
        actor->mIsInScene = false;
    }
    char _0[0xb0];
    SceneParts* mScene;                 // +0xb0
    char _b8[0x1d8];
    StepCalls* mStepCalls;              // +0x290
};

// What all bodies can do.
class BodyInterface {
public:
    virtual ~BodyInterface() {}
    virtual void setMaterial(const void* material) = 0;                             // +0x10
    virtual void getUnknown3() = 0;
    virtual void setFilters(const uint32_t* words) = 0;                             // +0x20
    virtual void setFilter(unsigned shape, const uint32_t* words) = 0;              // +0x28
    virtual physx::PxFilterData getFilter(unsigned shape) const = 0;                // +0x30
    virtual void setEnabled(bool isEnabled) = 0;                                    // +0x38
    virtual bool isEnabled() const = 0;                                             // +0x40
    virtual unsigned getShapeCount() const = 0;                                     // +0x48
    virtual const std::shared_ptr<PhysicsShape>& getShape(unsigned shape) const = 0;        // +0x50
    virtual PhysicsMaterial getMaterial(unsigned shape, unsigned index) const = 0;  // +0x58
};
class PhysicsGroup {                     // an aggregate of PhysX
public:
    void remove(const std::shared_ptr<PhysicsActor>& actor);    // 0x10c1710
    physx::PxAggregate* mAggregate;
};
struct BodyGroup {
    char _0[0x58];
    std::shared_ptr<PhysicsGroup> mGroup;
};
typedef Signal<void(std::shared_ptr<PhysicsActor>)> ActorCalls;       // called with the actor

typedef physx::PxShapeFlags ActorFlags;
// Where an actor or a shape is made, as plain numbers.
struct alignas(16) Place {
    Vector3f getPosition() const { Vector3f result; result.mValue = *reinterpret_cast<const Vector3f::Lanes*>(mPosition); return result; }
    Quaternion getRotation() const { Quaternion result; result.mValue = *reinterpret_cast<const Vector3f::Lanes*>(mRotation); return result; }
    float mPosition[4], mRotation[4], mScale[4];
};
class NodeArgs;                         // what a node is made with
extern const Place cStanding;           // 0x1cc6e10: at the origin, not turned, not scaled
class SceneBody : public SceneNode, public BodyInterface {
public:
    SceneBody() {}
    SceneBody(const NodeArgs& args, const std::weak_ptr<PhysicsScene>& scene);      // 0x10b9b20
    void updateActor() noexcept override;
    void setMaterial(const void* material) override;
    void getUnknown3() override;
    void setFilters(const uint32_t* words) override;
    void setFilter(unsigned shape, const uint32_t* words) override;
    physx::PxFilterData getFilter(unsigned shape) const noexcept override;
    void setEnabled(bool isEnabled) override;
    bool isEnabled() const override;
    unsigned getShapeCount() const override;
    const std::shared_ptr<PhysicsShape>& getShape(unsigned shape) const override;
    PhysicsMaterial getMaterial(unsigned shape, unsigned index) const noexcept override;
    virtual void readActor();                   // +0xd0
    virtual void onEnabled();                   // +0xd8
    virtual void onDisabled();                  // +0xe0

    std::shared_ptr<PhysicsActor> getActor() const { return mActor; }
    const void* getUnknown518() const;
    void setGravity(bool isOn) noexcept;
    void setKinematic(bool isKinematic) noexcept;
    void updateFilters() noexcept;              // 0x10bc4b0
    void moveActor() noexcept;                  // 0x10bafa0
    void updateMoving() noexcept;               // 0x10bccc0

    bool leaveScene();                          // 0x10bc920
    bool isTrigger(unsigned shape) const noexcept { return getShape(shape)->isTrigger(); }
    bool createActor(bool isStatic, const Place& place, const class ShapeGeometry& geometry, const Place& shapePlace,
                     const std::shared_ptr<PhysicsMaterial>& material, ActorFlags flags);        // 0x10bd8f0
    bool createEmptyActor(bool isStatic, const Vector3f& position, const Quaternion& rotation);     // 0x10bdc60: no shape yet
    void createMeshActor(std::shared_ptr<struct MeshFile> mesh, const Place& place, const std::shared_ptr<PhysicsMaterial>& material);      // 0x10bdff0
    void start();                               // 0x10badc0
    void setName(const char* name);             // 0x10bb770
    void listen();                              // 0x10bd000
    void afterStep();

    std::weak_ptr<PhysicsScene> mScene;         // +0x150
    std::shared_ptr<struct MeshFile> mMeshFile;     // +0x160
    std::shared_ptr<PhysicsActor> mActor;       // +0x170
    std::shared_ptr<BodyGroup> mGroup;  // +0x180
    SharedText mName;                   // +0x190
    int mMoveCall = 0;                  // +0x1b0
    int mStepCall = 0;                  // +0x1b4: 0 if the scene does not call
    ActorCalls mOnEnter;                // +0x1b8
    ActorCalls mOnLeave;                // +0x210
    int mUnknown268 = -1;
    bool mIsEnabled = true;                // +0x26c
    bool mIsReading = false;                // +0x26d: the node is moved by the actor just now
};
static_assert(__builtin_offsetof(SceneBody, mActor) == 0x170 && __builtin_offsetof(DynamicActor, mDynamic) == 0x670, "");
}  // namespace engine
