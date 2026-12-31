#pragma once
#include <stdint.h>
#include <memory>
#include "game/Transform.h"

struct CameraAnimResult;
namespace event { struct CameraControls; }

// A function of its own (or a member of Place): the address of the place is then the one its constructor used.
inline void movePlace(Place& place, const nn::util::Vector3f& position) { place.mPosition = position; }

// What a camera is fixed to: a class of its own, since its pointers were counted apart from the others. The name is a guess.
struct CameraTarget : Transform {};

// How a camera stands and sees: relative to its target if there is one. Names are guesses.
struct CameraParams {
    CameraParams() : _10(0), mUsed(0), mPlace{nn::util::Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne},
                     mDistance(10.0f), mFov(0.34906587f), mNear(0.1f), mFar(4096.0f), mAspect(16.0f / 9.0f), _100(), mChanged(0xf) {}
    ~CameraParams();                              // 0x00b9bb0
    CameraParams& operator=(const CameraParams&);  // 0x00c1640
    void set(const CameraAnimResult* result, const Place& origin, int projectionMode, int rotationMode, event::CameraControls controls);  // 0x112700

    std::shared_ptr<const Transform> target() const { return mTarget; }
    // The place `mDistance` in front of the camera.
    nn::util::Vector3f lookAt() const {
        nn::util::Vector3f local(0.0f, 0.0f, -mDistance);
        return pointAt(place(), local);
    }
    // An if and not ?:, which would put mPlace first whatever the counts say.
    const Place& place() const {
        if (hasTarget()) return target()->world();
        return mPlace;
    }
    bool hasTarget() const {
        std::shared_ptr<const Transform> target = mTarget;
        return target && !(target->mFlags & Transform::FLAG_REMOVED);
    }
    void setPosition(const nn::util::Vector3f& position) {
        if (hasTarget()) std::shared_ptr<CameraTarget>(mTarget)->setWorldPosition(position);
        else movePlace(mPlace, position);
        mChanged |= cChanged_Place;
    }
    void setRotation(const nn::util::Quaternion& rotation) {
        if (hasTarget()) std::shared_ptr<CameraTarget>(mTarget)->setWorldRotation(rotation);
        else mPlace.mRotation = rotation;
        mChanged |= cChanged_Place;
    }
    void setDistance(float distance) {
        mDistance = distance;
        mUsed |= 1;
        mChanged |= cChanged_Place;
    }
    void setFov(float radians) {
        mFov = radians;
        mUsed |= 2;
        mChanged |= cChanged_Lens;
    }
    void setNear(float distance) {
        mNear = distance;
        mUsed |= 4;
        mChanged |= cChanged_Lens;
    }
    void setFar(float distance) {
        mFar = distance;
        mUsed |= 8;
        mChanged |= cChanged_Lens;
    }

    enum : unsigned { cChanged_Lens = 2, cChanged_LookAt = 4, cChanged_Place = 0xd };
    std::shared_ptr<CameraTarget> mTarget;  // 0x000
    int _10;
    unsigned mUsed;                  // 0x014
    Place mPlace;                    // 0x020
    float mDistance;                 // 0x050
    float mFov;                      // 0x054
    float mNear;                     // 0x058
    float mFar;                      // 0x05c
    float mAspect;                   // 0x060
    char _64[0x9c];
    uint64_t _100[30];
    unsigned mChanged;               // 0x1f0
};

// One of the cameras that can take over. The name is a guess.
struct SceneCamera {
    char _000[0x150];
    CameraParams mParams;  // 0x150
};
