// build: lto
// The part that moves an actor with a PhysX shape: its constructor (0x179630). The game has one copy for each kind of actor.
// All names are guesses, except for the PhysX ones.
#include <memory>
#include <vector>

namespace physx {                                // only what is used here, in the order of the PhysX 3.4 vtables
struct PxBase {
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
    void* userData;                              // 0x10
};
struct PxRigidActor : PxBase {
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual unsigned getShapes(PxShape** buffer, unsigned size, unsigned start = 0) const = 0;      // 0xd0
};
}

// Keeps a shape alive while it is used.
struct ShapeRef {
    explicit ShapeRef(physx::PxShape* shape) noexcept : mShape(shape) { mShape->acquireReference(); }
    ~ShapeRef() { if (mShape) mShape->release(); }
    explicit operator bool() const { return mShape != nullptr; }
    physx::PxShape* operator->() const { return mShape; }
    physx::PxShape* mShape;
};
struct Body {
    char _0[0x18];
    physx::PxRigidActor* mActor;                 // 0x18
    ShapeRef getShape() const noexcept {
        physx::PxShape* shapes[32];
        mActor->getShapes(shapes, 1);
        return ShapeRef(shapes[0]);
    }
};
struct BodyOwner { char _0[0x28]; Body* mBody; };                    // 0x28
struct Mover { char _0[0x38]; BodyOwner* mOwner; };                  // 0x38

typedef float Vector4 __attribute__((ext_vector_type(4)));
struct ControlName; struct ControlNode;
struct ControlHits;
struct Hit { std::shared_ptr<void> mShape; char _10[0x38]; std::shared_ptr<void> mBody, mOther; };        // 0x70 bytes
struct Contact { std::shared_ptr<void> mShape; char _10[0x40]; std::shared_ptr<void> mBody; };            // 0x60 bytes
struct Zero4 { float x = 0, y = 0, z = 0, w = 0; };

struct ControlParams {
    char _0[0x10];
    int mGroup;                                  // 0x10: moved out
    char _14[0x34];
    ControlHits* mHits;                          // 0x48: who is told about a hit
};

struct Component {                               // guess: the base class of the parts, 30 virtual functions
    virtual int v0(); virtual ~Component(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    char _8[0x140];
};
struct Listener { virtual void w0(); };          // guess
struct alignas(16) MoverPart : Component, Listener {                      // vtable 0x1c50038, 0x1e0 bytes
    MoverPart(const ControlName& name, ControlNode* node, ControlParams& params);      // 0x10b6dc0
    ~MoverPart() override;
    char _150[8];
    Mover* mMover;                               // 0x158
    char _160[0x44];
    float mUp;                                   // 0x1a4
    char _1a8[0x30];
};

struct HitsBase { virtual void v0(); };
struct ControlHits : HitsBase {                  // vtable 0x1c50360
    void v0() override;
    struct ControlPart* mOwner;                  // 0x228: set later
};

struct ControlPart : MoverPart {                 // vtable 0x1c501f0
    ControlPart(const ControlName& name, ControlNode* node, ControlParams& params) : MoverPart(name, node, prepare(params)) {
        mSign = mUp <= 0 ? -1.0f : 1.0f;
    }
    ~ControlPart() override;
    ControlParams& prepare(ControlParams& params) {
        mGroup = params.mGroup;
        params.mGroup = 0;
        params.mHits = &mHits;
        return params;
    }

    std::vector<Hit> mHitList;                   // 0x1d8
    std::vector<Contact> mContacts;              // 0x1f0
    std::vector<void*> mPushed;                  // 0x208
    alignas(16) ControlHits mHits;               // 0x220
    Zero4 mMove, mPush, mGround;                 // 0x230: only known to be zero
    Vector4 mUpwards = {0, 1, 0, 0};             // 0x260
    float mSign;                                 // 0x270: 1 or -1
    int mGroup;                                  // 0x274
    float mSkin = 0.02f, mScale = 1.0f, mSpeed = 0;                  // 0x278
    bool mIsOn = true;                           // 0x284
    bool _285 = false, _286 = false, mIsActor = false, _288 = false;
    bool _289 = false, _28a = false;
};

struct CharacterControl : ControlPart {          // vtable 0x1b61860
    CharacterControl(const ControlName& name, ControlNode* node, ControlParams& params) : ControlPart(name, node, params) {
        ShapeRef shape = mMover->mOwner->mBody->getShape();
        if (shape) shape->userData = &mFlags;
    }
    ~CharacterControl() override;

    int _28c = 0, _290 = 0;
    bool _294 = false, _295 = false;
    unsigned mFlags = 0x80000;                   // 0x298: the shape points to it
};

namespace per {
template <int N> struct ActorControl : CharacterControl {
    __attribute__((used)) ActorControl(const ControlName& name, ControlNode* node, ControlParams& params) : CharacterControl(name, node, params) { mIsActor = true; }
    ~ActorControl() override;
};
template struct ActorControl<1>;
}

// Matched against the game (one address of each family):
// family 0x0179630 _ZN3per12ActorControlILi1EEC1ERK11ControlNameP11ControlNodeR13ControlParams
