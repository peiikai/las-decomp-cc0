// The walking part of an enemy (insertWalk of actor/EnemySetUp.h) for the enemies whose set-up function has all of it inside: the insertion of actor/Part.h and
// the constructor of families/lib/control.cpp. Set WALK_NUMBER before including it: a number of its own for each enemy keeps the counts apart. Define
// INSERTED_PART (actor/Part.h) as `__attribute__((always_inline)) inline` before all includes: the game inlined the insertion before the link.
// Everything but the PhysX names is a guess.
#pragma once
#include "actor/EnemySetUp.h"
#include "actor/SkeletonMover.h"

namespace per {
namespace ENEMY {
struct PxBase {                                                     // physx, only what is used here, in the order of the PhysX 3.4 vtables
    virtual void release() = 0;
    virtual const char* getConcreteTypeName() const = 0;
    virtual bool isReleasable() const = 0;
    virtual ~PxBase() {}
    virtual bool isKindOf(const char*) const = 0;
    unsigned short mConcreteType, mBaseFlags;
};
struct PxShape : PxBase {
    virtual unsigned getReferenceCount() const = 0;
    virtual void acquireReference() = 0;
    void* userData;                                                 // 0x10
};
struct PxRigidActor : PxBase {
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual unsigned getShapes(PxShape** buffer, unsigned size, unsigned start = 0) const = 0;      // 0xd0
};
struct ShapeRef {                                                   // keeps a shape alive while it is used
    explicit ShapeRef(PxShape* shape) noexcept : mShape(shape) { mShape->acquireReference(); }
    ~ShapeRef() { if (mShape) mShape->release(); }
    explicit operator bool() const { return mShape != nullptr; }
    PxShape* operator->() const { return mShape; }
    PxShape* mShape;
};
struct ShapeBody {
    char _0[0x18];
    PxRigidActor* mActor;                                           // 0x18
    ShapeRef getShape() const noexcept {
        PxShape* shapes[32];
        mActor->getShapes(shapes, 1);
        return ShapeRef(shapes[0]);
    }
};
struct ShapeBodyOwner { char _0[0x28]; ShapeBody* mBody; };
struct WalkMover { char _0[0x38]; ShapeBodyOwner* mOwner; };
typedef float Vector4 __attribute__((ext_vector_type(4)));
struct ControlHits;
struct HitEntry { std::shared_ptr<void> mShape; char _10[0x38]; std::shared_ptr<void> mBody, mOther; };          // 0x70 bytes
struct ContactEntry { std::shared_ptr<void> mShape; char _10[0x40]; std::shared_ptr<void> mBody; };              // 0x60 bytes
struct Zero4 { float x = 0, y = 0, z = 0, w = 0; };
struct ControlParams {                                              // the second base class of the settings

    void* mMaterial = nullptr;                                      // 0x00
    void* _8 = nullptr;
    float mSlopeLimit = 0.707f, _14 = 0, _18 = 0;                            // 0x10: moved out
    float mContactOffset = 0.1f, mStepOffset = 0.5f;                // 0x1c, 0x20
    float mDensity = 10, mScale = 0.999f;                           // 0x24, 0x28
    float _30 __attribute__((aligned(16))) = 0.5f, _34 = 0.5f, _38 = 0.01f;
    void* _40 = nullptr;
    ControlHits* mHits = nullptr;                                   // 0x48: who is told about a hit
};
struct SettingsStart { virtual ~SettingsStart() {} void* _8; };
struct WalkSettings : SettingsStart, ControlParams {                // CapsuleSettings of actor/EnemySetUp.h with its base classes
    WalkSettings(float radius, float half) : mCapsule(radius, half) { _30 = 0.5f; _34 = 0.5f; _38 = 0.01f; mHits = nullptr; }
    CapsuleData mCapsule;                                           // 0x60
};
struct Listener { virtual void w0(); };
typedef NodeArg<ParentOf<WALK_NUMBER>> WalkArg;
struct alignas(16) MoverPart : Component<WALK_NUMBER>, Listener {
    MoverPart(const WalkArg& arg, const Scene& scene, ControlParams& params);                    // 0x10b6dc0
    ~MoverPart() override;
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6();
    virtual void c7(); virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11(); virtual void c12(); virtual void c13();   // guess: only their number is known
    char _150[8];
    WalkMover* mMover;                                              // 0x158
    char _160[0x44];
    float mUp;                                                      // 0x1a4
    char _1a8[0x30];
};
struct HitsBase { virtual void v0(); };
struct ControlHits : HitsBase { void v0() override; void* mOwner; };                             // vtable 0x1c50360
struct ControlPart : MoverPart {                                    // vtable 0x1c501f0
    ControlPart(const WalkArg& arg, const Scene& scene, ControlParams& params) : MoverPart(arg, scene, prepare(params)) { mSign = mUp <= 0 ? -1.0f : 1.0f; }
    ~ControlPart() override;                                        // 0x10b77d0
    ControlParams& prepare(ControlParams& params) {
        mGroup = params.mSlopeLimit;
        params.mSlopeLimit = 0;
        params.mHits = &mHits;
        return params;
    }
    std::vector<HitEntry> mHitList;                                 // 0x1d8
    std::vector<ContactEntry> mContacts;                            // 0x1f0
    std::vector<void*> mPushed;                                     // 0x208
    alignas(16) ControlHits mHits;                                  // 0x220
    Zero4 mMove, mPush, mGround;                                    // 0x230: only known to be zero
    Vector4 mUpwards = {0, 1, 0, 0};                                // 0x260
    float mSign;                                                    // 0x270: 1 or -1
    float mGroup;                                                   // 0x274: guess, the slope limit
    float mSkin = 0.02f, mScale = 1.0f, mSpeed = 0;                 // 0x278
    bool mIsOn = true;                                              // 0x284
    bool _285 = false, _286 = false, mIsActor = false, _288 = false;
    bool _289 = false, _28a = false;
};
struct CharacterControl : ControlPart {                             // vtable 0x1b61860
    CharacterControl(const WalkArg& arg, const Scene& scene, ControlParams& params) : ControlPart(arg, scene, params) {
        ShapeRef shape = mMover->mOwner->mBody->getShape();
        if (shape) shape->userData = &mFlags;
    }
    ~CharacterControl() override {}
    int _28c = 0, _290 = 0;
    bool _294 = false, _295 = false;
    unsigned mFlags = 0x80000;                                      // 0x298: the shape points to it
};
#ifndef PARAMS_OF
#define PARAMS_OF(SETTINGS) const_cast<WalkSettings&>(SETTINGS)
#endif
struct WalkHere : CharacterControl {                                // the class of this enemy
    WalkHere(const WalkArg& arg, const Scene& scene, const WalkSettings& settings) : CharacterControl(arg, scene, PARAMS_OF(settings)) { mIsActor = true; }
    ~WalkHere() override {}                                         // must be known: the failed allocation destroys the new object directly
};
inline std::shared_ptr<CharacterControl> insertWalkHere(Node* parent, const Name& name, const Scene& scene, const WalkSettings& settings) {
    return insertedPart<WalkHere>(parent, name, nullptr, scene, settings);
}
#define WALK_HERE(PART, NAMED, RADIUS, HALF, THEN) { \
        WalkSettings settings(RADIUS, HALF); \
        settings.mContactOffset = 0.01f; \
        settings.mStepOffset = 0.01f; \
        reinterpret_cast<std::shared_ptr<CharacterControl>&>(mWalk) = insertWalkHere(this, NAME(PART), scene, settings); \
        mWalk->setActorName(NAMED); \
        THEN \
    }
}
}
