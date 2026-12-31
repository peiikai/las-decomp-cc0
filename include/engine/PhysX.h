#pragma once
// The classes of PhysX 3.4 as the engine calls them: only their tables of functions, with the names of the public headers.
// (The headers themselves are in external/PhysX-3.4; src/engine is built without their folders.)
#include <cfloat>
#include <cstdint>

namespace physx {
struct PxVec3 { float x, y, z; };
struct PxQuat {
    PxQuat() {}
    PxQuat(float nx, float ny, float nz, float nw) : x(nx), y(ny), z(nz), w(nw) {}
    PxQuat operator*(const PxQuat& q) const {
        return PxQuat{w * q.x + q.w * x + y * q.z - q.y * z, w * q.y + q.w * y + z * q.x - q.z * x,
                      w * q.z + q.w * z + x * q.y - q.x * y, w * q.w - x * q.x - y * q.y - z * q.z};
    }
    float x, y, z, w;
};
struct PxTransform { PxQuat q; PxVec3 p; };
struct PxExtendedVec3 {
    PxExtendedVec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
    double x, y, z;
};
struct PxFilterData { uint32_t word0, word1, word2, word3; };
template <class T> struct PxFlags {      // never in a register: it has a constructor that copies
    PxFlags() : mBits(0) {}
    PxFlags(const PxFlags& other) : mBits(other.mBits) {}
    explicit PxFlags(T bits) : mBits(bits) {}
    bool isSet(unsigned flag) const { return mBits & flag; }
    T mBits;
};
typedef PxFlags<uint8_t> PxShapeFlags;
class PxScene;
class PxGeometry;
class PxRigidActor;

class PxBase {
public:
    virtual void release() = 0;
    virtual const char* getConcreteTypeName() const;
    virtual bool isReleasable() const;
    virtual ~PxBase();                                              // 0x18, 0x20
    virtual bool isKindOf(const char* name) const;                  // 0x28
    template <class T> T* is() { return isKindOf(T::cName()) ? static_cast<T*>(this) : nullptr; }
    uint16_t mConcreteType, mBaseFlags;
    void* userData;                     // +0x10
};
class PxMaterial : public PxBase {
public:
    virtual uint32_t getReferenceCount() const = 0;                 // 0x30
    virtual void acquireReference() = 0;                            // 0x38
};
class PxActor : public PxBase {
public:
    static const char* cName() { return "PxActor"; }
    enum Flag { eVISUALIZATION = 1, eDISABLE_GRAVITY = 2 };
    virtual int getType() const = 0;                                // 0x30
    virtual PxScene* getScene() const = 0;                          // 0x38
    virtual void setName(const char* name) = 0;
    virtual const char* getName() const = 0;
    virtual void getWorldBounds(float inflation) const = 0;
    virtual void setActorFlag(Flag flag, bool value) = 0;           // 0x58
    virtual void setActorFlags(uint8_t flags) = 0;
    virtual uint8_t getActorFlags() const = 0;
    virtual void setDominanceGroup(uint8_t group) = 0;
    virtual uint8_t getDominanceGroup() const = 0;
    virtual void setOwnerClient(uint8_t client) = 0;
    virtual uint8_t getOwnerClient() const = 0;
    virtual void setClientBehaviorFlags(uint32_t flags) = 0;
    virtual uint32_t getClientBehaviorFlags() const = 0;
    virtual void* getAggregate() const = 0;                         // 0xa0
};
class PxShape;
class PxRigidActor : public PxActor {
public:
    static const char* cName() { return "PxRigidActor"; }
    virtual PxTransform getGlobalPose() const = 0;                  // 0xa8
    virtual void setGlobalPose(const PxTransform& pose, bool autowake = true) = 0;      // 0xb0
    virtual PxShape* createShape(const PxGeometry& geometry, PxMaterial* const* materials, uint16_t count, PxShapeFlags flags) = 0;
    PxShape* createShape(const PxGeometry& geometry, PxMaterial& material, PxShapeFlags flags) {
        PxMaterial* materials = &material;
        return createShape(geometry, &materials, uint16_t(1), flags);
    }
    virtual void attachShape(PxShape& shape) = 0;                   // 0xc0
    virtual void detachShape(PxShape& shape, bool wake = true) = 0;
    virtual uint32_t getNbShapes() const = 0;                       // 0xd0
    virtual uint32_t getShapes(PxShape** buffer, uint32_t size, uint32_t start = 0) const = 0;
    virtual uint32_t getNbConstraints() const = 0;
    virtual uint32_t getConstraints(void** buffer, uint32_t size, uint32_t start = 0) const = 0;        // 0xe8
};
class PxRigidBody : public PxRigidActor {
public:
    enum BodyFlag { eKINEMATIC = 1 };
    virtual void setCMassLocalPose(const PxTransform& pose) = 0;    // 0xf0
    virtual PxTransform getCMassLocalPose() const = 0;
    virtual void setMass(float mass) = 0;                           // 0x100
    virtual float getMass() const = 0;
    virtual float getInvMass() const = 0;
    virtual void setMassSpaceInertiaTensor(const PxVec3& inertia) = 0;
    virtual PxVec3 getMassSpaceInertiaTensor() const = 0;
    virtual PxVec3 getMassSpaceInvInertiaTensor() const = 0;
    virtual PxVec3 getLinearVelocity() const = 0;                   // 0x130
    virtual void setLinearVelocity(const PxVec3& velocity, bool autowake = true) = 0;
    virtual PxVec3 getAngularVelocity() const = 0;                  // 0x140
    virtual void setAngularVelocity(const PxVec3& velocity, bool autowake = true) = 0;
    virtual void addForce(const PxVec3& force, int mode = 0, bool autowake = true) = 0;
    virtual void addTorque(const PxVec3& torque, int mode = 0, bool autowake = true) = 0;
    virtual void clearForce(int mode = 0) = 0;                      // 0x160
    virtual void clearTorque(int mode = 0) = 0;
    virtual void setRigidBodyFlag(BodyFlag flag, bool value) = 0;   // 0x170
    virtual void setRigidBodyFlags(uint16_t flags) = 0;
    virtual PxFlags<uint16_t> getRigidBodyFlags() const = 0;                 // 0x180
    virtual void setMinCCDAdvanceCoefficient(float value) = 0;
    virtual float getMinCCDAdvanceCoefficient() const = 0;
    virtual void setMaxDepenetrationVelocity(float value) = 0;
    virtual float getMaxDepenetrationVelocity() const = 0;
    virtual void setMaxContactImpulse(float value) = 0;
    virtual float getMaxContactImpulse() const = 0;                 // 0x1b0
};
class PxRigidDynamic : public PxRigidBody {
public:
    virtual void setKinematicTarget(const PxTransform& target) = 0; // 0x1b8
    virtual bool getKinematicTarget(PxTransform& target) const = 0;
    virtual void setLinearDamping(float value) = 0;
    virtual float getLinearDamping() const = 0;
    virtual void setAngularDamping(float value) = 0;
    virtual float getAngularDamping() const = 0;
    virtual void setMaxAngularVelocity(float value) = 0;
    virtual float getMaxAngularVelocity() const = 0;
    virtual bool isSleeping() const = 0;                            // 0x1f8
    virtual void setSleepThreshold(float value) = 0;
    virtual float getSleepThreshold() const = 0;
    virtual void setStabilizationThreshold(float value) = 0;
    virtual float getStabilizationThreshold() const = 0;
    virtual uint8_t getRigidDynamicLockFlags() const = 0;
    virtual void setRigidDynamicLockFlag(int flag, bool value) = 0;
    virtual void setRigidDynamicLockFlags(uint8_t flags) = 0;
    virtual void setWakeCounter(float value) = 0;
    virtual float getWakeCounter() const = 0;
    virtual void wakeUp() = 0;                                      // 0x248
    virtual void putToSleep() = 0;
};
class PxShape : public PxBase {
public:
    virtual void acquireReference() = 0;                            // 0x30
    virtual int getGeometryType() const = 0;                        // 0x38; 3: a box
    virtual void setGeometry(const PxGeometry& geometry) = 0;
    virtual void getGeometry() const = 0;
    virtual bool getBoxGeometry(void* geometry) const = 0;          // 0x50
    virtual bool getSphereGeometry(void* geometry) const = 0;
    virtual bool getCapsuleGeometry(void* geometry) const = 0;      // 0x60
    virtual bool getPlaneGeometry(void* geometry) const = 0;
    virtual bool getConvexMeshGeometry(void* geometry) const = 0;   // 0x70
    virtual bool getTriangleMeshGeometry(void* geometry) const = 0;
    virtual bool getHeightFieldGeometry(void* geometry) const = 0;  // 0x80
    virtual PxRigidActor* getActor() const = 0;
    virtual void setLocalPose(const PxTransform& pose) = 0;         // 0x90
    virtual PxTransform getLocalPose() const = 0;
    virtual void setSimulationFilterData(const PxFilterData& data) = 0;     // 0xa0
    virtual PxFilterData getSimulationFilterData() const = 0;
    virtual void setQueryFilterData(const PxFilterData& data) = 0;          // 0xb0
    virtual PxFilterData getQueryFilterData() const = 0;
    virtual void setMaterials(PxMaterial* const* materials, uint16_t count) = 0;        // 0xc0
    virtual uint16_t getNbMaterials() const = 0;
    virtual uint32_t getMaterials(PxMaterial** buffer, uint32_t size, uint32_t start = 0) const = 0;    // 0xd0
    virtual PxMaterial* getMaterialFromInternalFaceIndex(uint32_t index) const = 0;
    virtual void setContactOffset(float offset) = 0;                // 0xe0
    virtual float getContactOffset() const = 0;
    virtual void setRestOffset(float offset) = 0;
    virtual float getRestOffset() const = 0;
    enum Flag { eSIMULATION_SHAPE = 1, eSCENE_QUERY_SHAPE = 2, eTRIGGER_SHAPE = 4 };
    virtual void setFlag(Flag flag, bool value) = 0;                // 0x100
    virtual void setFlags(PxShapeFlags flags) = 0;
    virtual PxShapeFlags getFlags() const = 0;                             // 0x110
};
class PxAggregate : public PxBase {
public:
    virtual bool addActor(PxActor& actor) = 0;                      // 0x30
    virtual bool removeActor(PxActor& actor) = 0;                   // 0x38
};
class PxInputData {                     // bytes that PhysX reads
public:
    virtual uint32_t read(void* to, uint32_t count) = 0;
    virtual uint32_t getLength() const = 0;
    virtual void seek(uint32_t position) = 0;
    virtual uint32_t tell() const = 0;
protected:
    virtual ~PxInputData() {}
};
class PxDefaultMemoryInputData : public PxInputData {
public:
    PxDefaultMemoryInputData(uint8_t* data, uint32_t length);      // 0x13c24e8
    uint32_t read(void* to, uint32_t count) override;
    uint32_t getLength() const override;
    void seek(uint32_t position) override;
    uint32_t tell() const override;
private:
    uint32_t mSize;
    const uint8_t* mData;
    uint32_t mPosition;
};
class PxTriangleMesh : public PxBase {};
class PxPhysics {
public:
    PxTriangleMesh* createTriangleMesh(PxInputData& data) { return (*reinterpret_cast<PxTriangleMesh* (***)(PxPhysics*, PxInputData&)>(this))[0x30 / 8](this, data); }
    PxRigidActor* createRigidStatic(const PxTransform& pose) { return (*reinterpret_cast<PxRigidActor* (***)(PxPhysics*, const PxTransform&)>(this))[0xb0 / 8](this, pose); }
    PxRigidDynamic* createRigidDynamic(const PxTransform& pose) { return (*reinterpret_cast<PxRigidDynamic* (***)(PxPhysics*, const PxTransform&)>(this))[0xb8 / 8](this, pose); }
    PxMaterial* createMaterial(float staticFriction, float dynamicFriction, float restitution) {
        return (*reinterpret_cast<PxMaterial* (***)(PxPhysics*, float, float, float)>(this))[0x108 / 8](this, staticFriction, dynamicFriction, restitution);
    }
};
// Only what the engine calls of it. lockWrite() and the like stand at the end of the table.
class PxQueryFilterCallback;
struct PxQueryCache;
struct PxQueryFlag { enum Enum { eSTATIC = 1, eDYNAMIC = 2, ePREFILTER = 4, ePOSTFILTER = 8, eANY_HIT = 16, eNO_BLOCK = 32 }; };
struct PxHitFlag { enum Enum { ePOSITION = 1, eNORMAL = 2, eDISTANCE = 4, eMESH_MULTIPLE = 32, eFACE_INDEX = 1024, eDEFAULT = 0x407 }; };
typedef PxFlags<uint16_t> PxQueryFlags;
typedef PxFlags<uint16_t> PxHitFlags;
struct PxQueryFilterData {              // size 0x14
    PxQueryFilterData() : flags(PxQueryFlag::eDYNAMIC | PxQueryFlag::eSTATIC), clientId(0) {}
    PxFilterData data;
    PxQueryFlags flags;                 // +0x10
    uint8_t clientId;                   // +0x12
};
struct PxOverlapHit {                   // size 0x18
    PxRigidActor* actor;
    PxShape* shape;
    uint32_t faceIndex;
};
struct PxSweepHit {                     // size 0x38
    PxSweepHit() : actor(nullptr), shape(nullptr), faceIndex(0xffffffff), flags(0), position(PxVec3{0, 0, 0}), normal(PxVec3{0, 0, 0}), distance(FLT_MAX) {}
    PxRigidActor* actor;
    PxShape* shape;
    uint32_t faceIndex;                 // +0x10
    PxHitFlags flags;
    PxVec3 position, normal;            // +0x18, +0x24
    float distance;                     // +0x30
};
struct PxRaycastHit : PxSweepHit { float u, v; };       // size 0x40
template <class Hit> struct PxHitCallback {
    PxHitCallback(Hit* buffer, uint32_t size) : hasBlock(false), touches(buffer), maxNbTouches(size), nbTouches(0) {}
    virtual int processTouches(const Hit* buffer, uint32_t count) = 0;
    virtual void finalizeQuery() {}
    virtual ~PxHitCallback() {}
    Hit block;                          // +0x08
    bool hasBlock;                      // +0x40
    Hit* touches;                       // +0x48
    uint32_t maxNbTouches, nbTouches;   // +0x50
};
template <class Hit> struct PxHitBuffer : PxHitCallback<Hit> {
    PxHitBuffer(Hit* buffer, uint32_t size) : PxHitCallback<Hit>(buffer, size) {}
    int processTouches(const Hit*, uint32_t) override { return 0; }
};
class PxScene {                         // the flags are a value in PhysX, which is passed by its address
public:
    bool raycast(const PxVec3& origin, const PxVec3& way, float distance, PxHitCallback<PxRaycastHit>& hits, const PxHitFlags& hitFlags, const PxQueryFilterData& data, PxQueryFilterCallback* filter, const PxQueryCache* cache = nullptr) const {
        return (*reinterpret_cast<bool (*const*const*)(const PxScene*, const PxVec3&, const PxVec3&, float, PxHitCallback<PxRaycastHit>&, const PxHitFlags&, const PxQueryFilterData&, PxQueryFilterCallback*, const PxQueryCache*)>(this))[0x2d0 / 8](this, origin, way, distance, hits, hitFlags, data, filter, cache);
    }
    bool sweep(const PxGeometry& form, const PxTransform& pose, const PxVec3& way, float distance, PxHitCallback<PxSweepHit>& hits, const PxHitFlags& hitFlags, const PxQueryFilterData& data, PxQueryFilterCallback* filter, const PxQueryCache* cache = nullptr, float inflation = 0) const {
        return (*reinterpret_cast<bool (*const*const*)(const PxScene*, const PxGeometry&, const PxTransform&, const PxVec3&, float, PxHitCallback<PxSweepHit>&, const PxHitFlags&, const PxQueryFilterData&, PxQueryFilterCallback*, const PxQueryCache*, float)>(this))[0x2d8 / 8](this, form, pose, way, distance, hits, hitFlags, data, filter, cache, inflation);
    }
    bool overlap(const PxGeometry& form, const PxTransform& pose, PxHitCallback<PxOverlapHit>& hits, const PxQueryFilterData& data, PxQueryFilterCallback* filter) const {
        return (*reinterpret_cast<bool (*const*const*)(const PxScene*, const PxGeometry&, const PxTransform&, PxHitCallback<PxOverlapHit>&, const PxQueryFilterData&, PxQueryFilterCallback*)>(this))[0x2e0 / 8](this, form, pose, hits, data, filter);
    }
    void lockRead(const char* file, unsigned line) { (*reinterpret_cast<void (***)(PxScene*, const char*, unsigned)>(this))[0x328 / 8](this, file, line); }
    void unlockRead() { (*reinterpret_cast<void (***)(PxScene*)>(this))[0x330 / 8](this); }
    void lockWrite(const char* file, unsigned line) { (*reinterpret_cast<void (***)(PxScene*, const char*, unsigned)>(this))[0x338 / 8](this, file, line); }
    void unlockWrite() { (*reinterpret_cast<void (***)(PxScene*)>(this))[0x340 / 8](this); }
    void addActor(PxActor& actor) { (*reinterpret_cast<void (***)(PxScene*, PxActor&)>(this))[0x60 / 8](this, actor); }
    void removeActor(PxActor& actor, bool wake = true) { (*reinterpret_cast<void (***)(PxScene*, PxActor&, bool)>(this))[0x70 / 8](this, actor, wake); }
};
}  // namespace physx
