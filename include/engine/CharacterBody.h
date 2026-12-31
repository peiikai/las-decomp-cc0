#pragma once
// Bodies of the scene that a character controller of PhysX moves. Names are ours.
#include "engine/SceneBody.h"

namespace physx {
class PxController {
public:
    virtual int getType() const = 0;
    virtual void release() = 0;
    virtual uint8_t move(const PxVec3& way, float minDistance, float time, const void* filters, const void* obstacles) = 0;     // +0x10
    virtual bool setPosition(const PxExtendedVec3& position) = 0;                       // +0x18
    virtual const PxExtendedVec3& getPosition() const = 0;
    virtual bool setFootPosition(const PxExtendedVec3& position) = 0;
    virtual PxExtendedVec3 getFootPosition() const = 0;                                 // +0x30
    virtual PxRigidDynamic* getActor() const = 0;
    virtual void setStepOffset(float offset) = 0;                                       // +0x40
    virtual float getStepOffset() const = 0;
    virtual void setNonWalkableMode(int mode) = 0;
    virtual int getNonWalkableMode() const = 0;
    virtual float getContactOffset() const = 0;                                         // +0x60
    virtual void setContactOffset(float offset) = 0;
    virtual PxVec3 getUpDirection() const = 0;                                          // +0x70
    virtual void setUpDirection(const PxVec3& up) = 0;
    virtual float getSlopeLimit() const = 0;                                            // +0x80
    virtual void setSlopeLimit(float limit) = 0;
    virtual void invalidateCache() = 0;                                                 // +0x90
};
}  // namespace physx

namespace engine {
struct ControllerData {                 // what the controller is made with
    physx::PxFilterData mFilter;
    physx::PxController* mController;   // +0x10
};
struct ControllerActor {
    virtual ~ControllerActor();
    physx::PxController* mController;   // +0x08
    char _10[0x28];
    PhysicsActor* mActor;               // +0x38
};

class CharacterBody : public SceneNode, public BodyInterface {
public:
    void updateActor() override;
    void setMaterial(const void* material) override;
    void getUnknown3() override;
    void setFilters(const uint32_t* words) override;
    void setFilter(unsigned shape, const uint32_t* words) override;
    physx::PxFilterData getFilter(unsigned shape) const override;
    void setEnabled(bool isEnabled) override;
    bool isEnabled() const override;
    unsigned getShapeCount() const override;
    const std::shared_ptr<PhysicsShape>& getShape(unsigned shape) const override;
    PhysicsMaterial getMaterial(unsigned shape, unsigned index) const override;

    PhysicsActor* getActor() const { return mActor->mActor; }
    void updateFilters() noexcept;             // 0x10b68a0
    virtual void leaveScene();
    void start();                              // 0x10b5190
    void setFootPosition(const Vector3f& position) noexcept;
    physx::PxExtendedVec3 getFootPosition() const noexcept { return mData->mController->getFootPosition(); }
    void setPosition(const Vector3f& position);

    ControllerData* mData;              // +0x150
    ControllerActor* mActor;            // +0x158
    std::weak_ptr<PhysicsScene> mScene; // +0x160
    char _170[0x20];
    Vector3f mVelocity;                 // +0x190
    char _1a0[0x10];
    Vector3f mGravity;                  // +0x1b0
    char _1c0[0xc];
    bool mIsEnabled;                    // +0x1cc
    bool mIsMoving;                     // +0x1cd
    int mMoveCall;                      // +0x1d0
};
static_assert(__builtin_offsetof(CharacterBody, mData) == 0x150 && __builtin_offsetof(CharacterBody, mIsEnabled) == 0x1cc, "");
}  // namespace engine
