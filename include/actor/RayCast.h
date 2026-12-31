// A line sent through the physics of the running level. The classes stand for the ones around PhysX (PxRaycastBuffer and its hit); names are guesses.
#pragma once
#include <float.h>
#include "actor/std.h"
#include "lib/actor.h"
#include "actor/Matrix.h"
#include "nn/Vector3f.h"
#ifndef NOESCAPE
#define NOESCAPE __attribute__((noescape))                          // the real body does not keep the address
#endif

namespace ray {
using nn::util::Vector3f;
struct Struck;                                                      // what was struck
struct Owner;                                                       // the actor it belongs to
struct ShapeUser { void* _0; std::weak_ptr<Struck> mStruck; };
struct ActorUser { void* _0; Owner* mOwner; };
template <class User> struct Bound { char _0[0x10]; User* mUser; }; // a PxActor or PxShape with its user data
struct Touch {                                                      // PxRaycastHit
    Bound<ActorUser>* mActor = nullptr;
    Bound<ShapeUser>* mShape = nullptr;                                     // 0x08
    unsigned mFace = ~0u;                                           // 0x10
    unsigned short mFlags = 0;                                      // 0x14
    float mX = 0, mY = 0, mZ = 0;                                   // 0x18
    float mNormalX = 0, mNormalY = 0, mNormalZ = 0;                 // 0x24
    float mDistance = FLT_MAX;                                      // 0x30
    float mU = 0, mV = 0;                                           // 0x34
};
struct TouchCallback {                                              // PxRaycastCallback
    virtual unsigned char process(const Touch* touches, unsigned count);
    virtual void finish();
    virtual ~TouchCallback() {}
    Touch mBlock;                                                   // 0x08
    bool mHasBlock = false;                                         // 0x48
    Touch* mTouches = nullptr;                                      // 0x50
    unsigned mMaximum = 0, mCount = 0;                              // 0x58
};
struct Touches : TouchCallback {                                    // PxRaycastBuffer
    unsigned char process(const Touch* touches, unsigned count) override;
};
struct Hit {                                                        // what was found
    virtual ~Hit() {}
    bool isHit() const { return mFlags & 1; }
    void clear() { mFlags = 0; mObject.reset(); }
    const Vector3f& position() {
        if (!(mFlags & 8)) { mFlags |= 8; mPosition = Vector3f(mTouch->mX, mTouch->mY, mTouch->mZ); }
        return mPosition;
    }
    const Vector3f& normal() {
        if (!(mFlags & 0x10)) { mFlags |= 0x10; mNormal = Vector3f(mTouch->mNormalX, mTouch->mNormalY, mTouch->mNormalZ); }
        return mNormal;
    }
    const std::shared_ptr<Struck>& object() noexcept {
        if (!(mFlags & 4)) { mFlags |= 4; findObject(); }
        return mObject;
    }
    __attribute__((visibility("hidden"))) void findObject() noexcept;                       // put in at link time, see ray_physics.cpp
    Owner* owner() const { const ActorUser* user = mTouch->mActor->mUser; return user ? user->mOwner : nullptr; }
    unsigned face() const { return mTouch->mFace; }
    Vector3f mPosition;                                             // 0x10
    Vector3f mNormal;                                               // 0x20
    std::shared_ptr<Struck> mObject;                                // 0x30
    unsigned char mFlags = 0;                                       // 0x40
    const Touch* mTouch = nullptr;                                  // 0x48
};
struct Ray : Hit {
    Ray() { mTouch = &mTouches.mBlock; mAll = &mTouches; }
    ~Ray() override {}
    Touches mTouches;                                               // 0x50
    Touches* mAll;                                                  // 0xb0
};
struct Filter {
    Filter(unsigned layers, unsigned ignored) : mLayers(layers), mIgnored(ignored) {}
    unsigned mLayers, mIgnored;                                     // 0x4: the id of the actor that asks
    unsigned mMore = 0, mLast = 0;                                  // 0x8
};
struct Physics {
    bool castLine(Ray& ray, const Vector3f& from, const Vector3f& to, const Filter& filter) {
        Vector3f way; way.mValue = to.mValue - from.mValue;
        HalfLanes squared = dots(way.mValue, way.mValue);
        Lanes s = vcombine_f32(squared, squared);
        Lanes e = refine(refine(vrsqrteq_f32(s), s), s);
        Vector3f direction; direction.mValue = Lanes(vandq_u32(vreinterpretq_u32_f32(way.mValue * e), vmvnq_u32(vceqzq_f32(s))));
        if (squared[0] == 0) return false;
        return cast(ray, from, direction, filter, vsqrtq_f32(s)[0]);
    }
    bool cast(Ray& ray, NOESCAPE const Vector3f& from, NOESCAPE const Vector3f& direction, NOESCAPE const Filter& filter, float length) noexcept;    // 0x10cda90
};
struct Surface {                                                    // what the ground is made of at one place
    Surface() {}
    void take(const std::shared_ptr<Struck>& object, unsigned face) noexcept;       // 0x0825a20
    __attribute__((visibility("hidden"))) void take(const Touch& touch, const std::shared_ptr<Struck>& object, unsigned face) noexcept;       // the first is not used: only seen at link time, see ray_physics.cpp
    void clear() { mBits = 0; }
    unsigned short kind() const { return mKind; }
    union { unsigned mBits; struct { unsigned short mKind : 6, mMore : 10; }; };
};
struct World { char _0[0x38]; Physics* mPhysics; };                 // 0x38
extern __attribute__((visibility("hidden"))) std::weak_ptr<World> gWorld;       // 0x1ccf6b0
extern __attribute__((visibility("hidden"))) Physics* const gNoPhysics;         // 0x1ccf6c8: used while there is no world
__attribute__((visibility("hidden"))) Physics* const& physics();                // in a file of its own, see ray_physics.cpp
inline Filter layersOnly(unsigned layers) { return Filter(layers, 0); }
inline Filter layersFor(unsigned layers, unsigned ignored) { return Filter(layers, ignored); }
}
