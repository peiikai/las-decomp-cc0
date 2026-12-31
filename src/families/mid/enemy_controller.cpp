// Creates the part that moves an enemy as a capsule ("Gesso:CharaCtrlComp") and tells the physics engine the enemy's name.
// The texts are from the game, all other names are guesses.
// build: lto ../actor/child.cpp
#include "actor/std.h"
#include "actor/Factory.h"

namespace per {
struct PhysicsWorld { char _0[0x38]; char mScene; };                    // 0x38: what the controllers are made in
}
extern std::weak_ptr<per::PhysicsWorld> gPhysicsWorld;                  // 0x1ccf6b0
extern char gNoScene;                                                   // 0x1ccf6c8: used while there is no world

struct ArgA;                                                            // here: what the controllers are made in
namespace per {
inline const ArgA& currentScene() {
    auto world = gPhysicsWorld.lock();
    if (!world) return *(const ArgA*)&gNoScene;
    return *(const ArgA*)&world->mScene;
}

struct Shape { virtual ~Shape() {} int mKind; Shape(int kind) : mKind(kind) {} };
struct Round : Shape {                                                  // the measures stand in a base class: they are stored before the vtable
    Round(float radius, float halfHeight) : Shape(1), mRadius(radius), mHalfHeight(halfHeight) {}
    float mRadius, mHalfHeight;                                         // 0xc, 0x10
};
struct Capsule : Round { Capsule(float radius, float halfHeight) : Round(radius, halfHeight) {} };                  // vtable 0x1bc22f0
}
struct ControllerSettings {                                             // the part every controller has
    virtual ~ControllerSettings() {}
    void* _8;
    void* mMaterial = nullptr;                                          // 0x10
    void* _18 = nullptr;
    float mSlopeLimit = 0.707f;                                         // 0x20
    float _24 = 0, _28 = 0;
    float mContactOffset = 0.1f, mStepOffset = 0.5f;                    // 0x2c, 0x30
    float mDensity = 10, mScale = 0.999f;                               // 0x34, 0x38
    float _40 __attribute__((aligned(16))) = 0.5f, _44 = 0.5f, _48 = 0.01f;
    void* _50 = nullptr;
    void* _58 = nullptr;
};
struct ArgB : ControllerSettings {                                      // vtable 0x1bc2310
    ArgB(float R, float H) : mCapsule(R, H) { _40 = 0.5f; _44 = 0.5f; _48 = 0.01f; }
    per::Capsule mCapsule;                                              // 0x60
};

namespace per {
struct Message {
    Message(unsigned kind, unsigned sender, void* data) : mKind(kind), mSender(sender), mData(data) {}
    unsigned mKind, mSender;
    void* mData;
};
struct PhysicsActor {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1)
    virtual void setName(const char* name);                             // 0x40
};
struct Controller { char _0[0x18]; PhysicsActor** mActor; };
struct ControllerLink { char _0[0x38]; Controller* mController; };
struct MoverPart {
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4();
    virtual void receive(const Message& m) noexcept;                    // 0x90
    char _8[0x150];
    ControllerLink* mLink;                                              // 0x158
};
struct Class;                                                           // the class of child.cpp, here a MoverPart
}
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Class>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // as in child.cpp
}}
namespace per {
std::shared_ptr<Class> createChild(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const ArgA& scene, const ArgB& settings);   // 0x35f9e0

struct Creature : Node {
    char _88[0xa8 - 0x88];
    unsigned mId;                                                       // 0xa8
    char _ac[0xff0 - 0xac];
    std::shared_ptr<Class> mMover;                                      // 0xff0
    void send(std::shared_ptr<Class> part) {
        if (part) ((MoverPart*)part.get())->receive(Message(0x91f737c8, mId, nullptr));
    }
    MoverPart* mover() const { return (MoverPart*)mMover.get(); }
};
// T gives the enemy's name, the part's name and the size of the capsule.
template <class T> struct Moved : Creature {
    __attribute__((used)) void setUp() noexcept {
        const ArgA& scene = currentScene();
        ArgB settings(T::radius(), T::halfHeight());
        settings.mContactOffset = 0.01f;
        settings.mStepOffset = 0.01f;
        mMover = createChild(this, T::part(), nullptr, scene, settings);
        mover()->mLink->mController->mActor[0]->setName(T::name());
        send(mMover);
    }
};
#define ENEMY(NAME, PART, RADIUS, HALF_HEIGHT) struct NAME { \
        static const char* name() { return #NAME; } \
        static Name part() { return Name(#NAME ":" PART, sizeof(#NAME ":" PART) - 1); } \
        static float halfHeight() { return HALF_HEIGHT; } \
        static float radius() { return RADIUS; } \
    }; \
    template struct Moved<NAME>;
ENEMY(Gesso, "CharaCtrlComp", 0.6f - 0.01f, 0.2f)
ENEMY(Hiploop, "CharaCtrlComp", 0.6f - 0.01f, 0.2f)
ENEMY(Kuribo, "CharaMovementComp", 0.5f - 0.01f, 0.4f)
}
// family 0x035a230 _ZN3per5MovedINS_5GessoEE5setUpEv
// family 0x03d4ea0 _ZN3per5MovedINS_7HiploopEE5setUpEv
// family 0x0466d80 _ZN3per5MovedINS_6KuriboEE5setUpEv
