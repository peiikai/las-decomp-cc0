#pragma once
// Questions to the scene of PhysX: what a ray meets, what a moved form touches, what lies in a form. Names are ours, those of PhysX are from its headers.
#include "engine/ShapeGeometry.h"

namespace engine {
class SweepHit {                        // vtable 0x1b71620, size 0x50
public:
    SweepHit(physx::PxSweepHit* hit) : mFlags(0), mHit(hit) {}
    virtual ~SweepHit() {}
    const std::shared_ptr<PhysicsShape>& getShape() noexcept;
    void clear() {
        mFlags = 0;
        mShape.reset();
    }
    char _8[0x28];
    std::shared_ptr<PhysicsShape> mShape;       // +0x30
    uint8_t mFlags;                     // +0x40: what was asked for already; 4: the shape
    physx::PxSweepHit* mHit;            // +0x48
};
struct SweepRoom {                      // where the hits are kept
    void* mUnknown0;
    physx::PxSweepHit* mHits;           // +0x08: of PhysX, those of the engine follow
    uint32_t mCount;                    // +0x10
};
struct SweepFound {                     // the first base, but it stands behind the second, which has virtual functions
    physx::PxHitCallback<physx::PxSweepHit>* mBuffer = nullptr;     // +0x58
    SweepHit* mHits = nullptr;          // +0x60
};
class SweepResults : public SweepFound, public physx::PxHitBuffer<physx::PxSweepHit> {     // vtable 0x1c50da8
public:
    explicit SweepResults(const SweepRoom& room);
    void clear();
};
class HitPart;                          // what a ray touched: a shape or an actor, not known
class RayHit {                          // size 0x50
public:
    virtual void update();
    void clear() {
        mFlags = 0;
        mPart.reset();
    }
    char _8[0x28];
    std::shared_ptr<HitPart> mPart;     // +0x30
    uint8_t mFlags;                     // +0x40
    physx::PxRaycastHit* mHit;
};
class RayResults : public physx::PxHitBuffer<physx::PxRaycastHit> {     // the same for rays
public:
    void refresh();
    void clear() {
        for (unsigned i = 0; i < mBuffer->nbTouches; i++) mHits[i].clear();
        mBuffer->nbTouches = 0;
        mBuffer->hasBlock = false;
    }
    physx::PxHitCallback<physx::PxRaycastHit>* mBuffer; // +0x60
    RayHit* mHits;                      // +0x68
};
class OverlapHit {                      // size 0x28
public:
    virtual ~OverlapHit();
    void clear() {
        mFlags = 0;
        mShape.reset();
    }
    uint8_t mFlags;                     // +0x08
    std::shared_ptr<PhysicsShape> mShape;       // +0x10
    physx::PxOverlapHit* mHit;          // +0x20
};
class OverlapResults : public physx::PxHitBuffer<physx::PxOverlapHit> {
public:
    void clear() {
        for (unsigned i = 0; i < mBuffer->nbTouches; i++) mHits[i].clear();
        mBuffer->nbTouches = 0;
        mBuffer->hasBlock = false;
    }
    physx::PxHitCallback<physx::PxOverlapHit>* mBuffer; // +0x38
    OverlapHit* mHits;                  // +0x40
};
// A hit with the buffer of PhysX behind it, where only one is asked for.
template <class Hit, class PxHit> struct SingleHit : Hit {
    char mRoom[sizeof(physx::PxHitBuffer<PxHit>)];
    physx::PxHitCallback<PxHit>* mBuffer;
};
typedef SingleHit<SweepHit, physx::PxSweepHit> OneSweep;        // +0xa8
typedef SingleHit<RayHit, physx::PxRaycastHit> OneRay;          // +0xb0
typedef SingleHit<OverlapHit, physx::PxOverlapHit> OneOverlap;  // +0x60
inline physx::PxTransform toPhysX(const Pose& pose) {
    const Vector3f position = pose.mPosition;
    const Quaternion rotation = pose.mRotation;
    physx::PxTransform result;
    result.q = physx::PxQuat(rotation.mValue[0], rotation.mValue[1], rotation.mValue[2], rotation.mValue[3]);
    result.p = physx::PxVec3{position.mValue[0], position.mValue[1], position.mValue[2]};
    return result;
}
inline physx::PxVec3 toPhysX(const Vector3f& v) { return physx::PxVec3{v.mValue[0], v.mValue[1], v.mValue[2]}; }
}  // namespace engine
