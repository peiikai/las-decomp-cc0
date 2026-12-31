#pragma once
#include "enemy/Shake.h"
#include "game/Collision.h"
#include "game/SceneObject.h"
#include "game/StateMachine.h"

// Building blocks of the reactions that every enemy class shares: being hit, stunned, thrown, burnt and so on.
// All names are ours, taken from what the code does.

struct EnemyOwner {
    char _0[0x250];
    bool _250;
};

// A model part that can be shown and hidden.
class ActorNode {
public:
    enum { FLAG_REMOVED = 0x40000000 };

    virtual void _v0(); virtual void _v1(); virtual void _v2(); virtual void _v3(); virtual void _v4(); virtual void _v5();
    virtual void _v6(); virtual void _v7(); virtual void _v8(); virtual void _v9(); virtual void _v10(); virtual void _v11();
    virtual void _v12(); virtual void _v13(); virtual void _v14(); virtual void _v15(); virtual void _v16(); virtual void _v17();
    virtual void _v18(); virtual void _v19(); virtual void _v20();
    virtual void setVisible(bool visible);  // vtable 0xa8
    virtual bool isVisible();               // 0xb0

    char _8[0x38];
    unsigned mFlags;  // 0x40
};

inline bool isInScene(std::shared_ptr<ActorNode> node) { return node && !(node->mFlags & ActorNode::FLAG_REMOVED); }

// Nodes of the enemy that are hidden together. A class of its own, since its pointers were counted apart from the others.
struct Type_1cab398 : ActorNode {};

// Shows or hides every node that it is called for.
struct SetVisible {
    void operator()(const std::shared_ptr<Type_1cab398>& node) const;  // 0x07d21e0
    bool mVisible;
};

// Counts repeats of a step.
struct StepCounter {
    float mInterval;
    signed char mCount, mLimit;

    void start(float interval, signed char limit) {
        mInterval = interval;
        mCount = 0;
        mLimit = limit;
    }
    // Over that many frames.
    void start(signed char limit) {
        mLimit = limit;
        mInterval = limit ? 1.0f / limit : 0.0f;
        mCount = 0;
    }
    bool advance() {
        if (mCount >= mLimit) return false;
        ++mCount;
        return true;
    }
};

// Progress of something that takes a fixed number of frames.
struct FrameTimer {
    float mStep;
    int mFrame, mFrames;

    void start(int frames) {
        mFrames = frames;
        mStep = 1.0f / frames;
        mFrame = 0;
    }
};

// The model of a stunned enemy.
class StunModel : public ActorNode {
public:
    void play();   // 0x0e3e210, the animation "ac_Stun"
    void close();  // 0x0e3e760, a guess
    std::shared_ptr<Actor> parent() const { return mParent.lock(); }

    std::weak_ptr<Actor> mParent;        // 0x48
    class StunAnimation* mAnimation;     // 0x58
};
void loopAnimation(StunAnimation* animation);  // 0x0e3e7e0, a guess
void stopAnimation(StunAnimation* animation);  // 0x0e3e650, a guess

struct EnemyMover {
    char _00[0xb0];
    nn::util::Vector3f mSpeed;  // 0xb0, a guess
    char _c0[0xb3];
    bool _173;
};

// The enemy is defeated: it stops, shakes and disappears.
class DefeatPart {
public:
    typedef StateMachine<DefeatPart, 5> States;
    enum { STATE_BURST = 4 };

    ~DefeatPart();                 // 0x015a570
    void enter(Actor& actor);        // 0x07d3260
    void leave(Actor& actor);        // 0x07d4640

    // The states.
    void hide();
    void show(unsigned char previous);
    void stopShake(unsigned char next);
    void stopShakeAgain(unsigned char next);
    void updateBurst();
    void updateShake();
    void finishShake();              // 0x07d0e40
    void launch(std::shared_ptr<const Actor> attack);  // 0x07d2490, flies away from what hit it, a guess
    float findGroundHeight();        // 0x07d0950, a guess
    std::function<void(std::shared_ptr<const Actor>)> launcher();
    std::function<bool(const std::shared_ptr<CharacterBody>&)> switchOff();  // part of enter()
    void restart();                  // 0x07d50a0
    void stopMoving();               // 0x07d4cd0
    int state() const { return mStates.current(); }
    void land();                     // 0x07d2df0, called with an object that it does not look at

    bool move(Actor&) {
        if (mFrame < mFrames) ++mFrame;
        mStates.update();
        return mStates.current() != STATE_BURST;
    }
    void finish(Actor&) {}

    char _0[0x10];
    States mStates;                                    // 0x010
    std::function<void()> mOnLand;                     // 0x180, a guess
    std::function<void()> mOnLaunch;                   // 0x1b0, a guess
    char _1e0[0x50];
    EnemyOwner* mOwner;                                // 0x230
    char _238[0x18];
    std::shared_ptr<CharacterBody> mBody;              // 0x250
    std::shared_ptr<struct EnemyMover> mMover;         // 0x260
    std::shared_ptr<class StunModel> mStun;            // 0x270, a guess
    std::shared_ptr<ActorNode> mNode;                  // 0x280
    std::vector<std::unique_ptr<SwitchedOffBody>> mBodies;  // 0x290, until it is seen again
    std::vector<std::shared_ptr<Type_1cab398>> mNodes;     // 0x2a8
    Shake mShake;                                      // 0x2c0
    nn::util::Vector3f mFlight;                        // 0x2f0, where it flies to, a guess
    char _300[4];
    bool mWasActive;                                   // 0x304
    bool _305;
    char _306;
    bool _307;
    float mGroundHeight;                               // 0x308, a guess
    int _30c;
    float mStep;                                       // 0x310, one frame as a part of all
    int mFrame;                                        // 0x314
    int mFrames;                                       // 0x318
    unsigned short mBurstFrames;                       // 0x31c, 0 stands for 360
    bool _31e;
    char _31f;
    bool mShowsStun;                                   // 0x320, a guess
    bool mShakes;                                      // 0x321
    char _322[0xe];
    TouchFunction mOnTouch;                            // 0x330, a guess
    char _360[4];
    bool _364;
    char _365[0xb];
};

// Every part has the same interface: enter(), then move() each frame until it returns false, then finish(). leave() is called
// when the enemy changes to another state.

// The enemy shrinks until it is gone.
struct ShrinkPart {
    void enter(Actor& actor);  // 0x07c8a40
    bool move(Actor& actor);   // 0x07c9580
    void finish(Actor&) {}
    void leave(Actor& actor) { actor.remove(); }

    std::shared_ptr<Transform> mNode;
    std::shared_ptr<Transform> mTarget;
    StepCounter mCounter;      // 0x20
};

// The same, and something happens at the end.
struct VanishPart {
    typedef std::function<void(Actor&)> Callback;

    void enter(Actor& actor);  // 0x07d60c0
    bool move(Actor& actor);   // 0x07d64f0
    void finish(Actor& actor) { callFinished(*reinterpret_cast<void**>(reinterpret_cast<char*>(&mFinished) + 0x20), actor); }
    void leave(Actor&) {}
    // The original takes the function by reference. The linker passes the one field that is used.
    static void callFinished(void* function, Actor& actor);  // 0x07d65e0

    std::shared_ptr<Transform> mNode;
    std::shared_ptr<Transform> mTarget;
    Callback mFinished;        // 0x20
    StepCounter mCounter;      // 0x50
};

// Lies on the ground, wobbles and gets up again.
struct WobblePart {
    ~WobblePart();              // 0x015aa30
    void enter(Actor& actor);   // 0x07cadd0
    bool move(Actor& actor);    // 0x07cb6d0
    void finish(Actor&) {}
    void leave(Actor& actor);   // 0x07cb960
    void restart(Actor& actor);

    char _0[0x54];
    FrameTimer mTimer;     // 0x54
    Shake mShake;          // 0x60
    LayerMask mMask;       // 0x90, what the body touched before
    unsigned char mStep;   // 0x94
};

void removeFromPhysics(Actor& actor);  // 0x07cb530
void stopStars(Actor& actor);          // 0x07cb780, they turn over its head

// The first part of an actor that the function accepts.
template <class T>
std::shared_ptr<T> findPart(Actor& actor, const std::function<bool(const std::shared_ptr<T>&)>& accept);
template <class T>
std::shared_ptr<T> findPart(Actor& actor) {
    return findPart<T>(actor, [](const std::shared_ptr<T>&) { return true; });
}

struct FallPart {
    ~FallPart();                // 0x015ac10
    void enter(Actor& actor);   // 0x07c9670
    bool move(Actor& actor);    // 0x07ca080
    void finish(Actor& actor) { actor.remove(); }
    void leave(Actor& actor);   // 0x07ca5c0

    char _0[0xf0] __attribute__((aligned(16)));
};

// A model that plays one animation, for example the flames around a burning enemy.
struct AnimatedModel : ActorNode {
    char _44[0x99];
    unsigned char mStopped;  // 0xdd
};

class EffectPart {
public:
    virtual ~EffectPart() {}
    void enter(Actor& actor);  // 0x07d5910
    void leave(Actor& actor);  // 0x07d5f60
    void finish(Actor&) {}
    bool move(Actor&) const { return isInScene(mModel) && mModel->mStopped == 0; }

    std::shared_ptr<AnimatedModel> mModel;               // 0x08
    std::vector<std::shared_ptr<ActorNode>> mParts;  // 0x18
};

// Sixteen flags.
struct Flags16 {
    unsigned short mBits;

    bool test(unsigned long i) const { return static_cast<unsigned short>(mBits & 1 << i) != 0; }
    void set(unsigned long i) { mBits |= 1 << i; }
};

struct Type_1cab328 : SceneObject {
    TYPE_INFO(Type_1cab328, SceneObject);
};

// What a hit does to an enemy.
struct HitResult {
    enum { NONE = 3 };
    unsigned char mKind;
    unsigned char _1;
};
HitResult hitResult(unsigned char state, void* attack) noexcept;  // 0x00b3d40

struct Hit {
    enum Kind : unsigned char { SWORD = 5, SPIN = 12, DASH = 13, THROW = 15, SHOT = 19 };  // guesses for mState
    char _0[0x20];
    struct { char _0[0xd]; unsigned char mState; }* mAttacker;  // 0x20
    void* mAttack;                                              // 0x28
};

struct HitRecord {
    char _000[0x20];
    Hit mHit;  // 0x20
    char _050[0x360];
};

// A thing with numbered slots of which one is active, for example the points of a body that flash.
struct SlotSet : Type_1cab328 {
    enum { COUNT = 12, NONE = 0xff };
    TYPE_INFO(SlotSet, Type_1cab328);
    virtual void _v80(); virtual void _v88(); virtual void _v90(); virtual void _v98(); virtual void _va0(); virtual void _va8();
    virtual void _vb0(); virtual void _vb8(); virtual void _vc0(); virtual void _vc8(); virtual int hitKind() noexcept;  // 0xd0
   
    virtual bool isGuarded() noexcept;  // 0xd8

    nn::util::Vector3f mSpeed;  // 0xb0
    char _c0[0xa];
    Flags16 mClosed;           // 0xca
    Flags16 mUsed;             // 0xcc
    unsigned char mIds[13];    // 0xce
    unsigned char mCount;      // 0xdb
    unsigned char mCurrent;    // 0xdc
    char _dd[3];
    StepCounter mCounter;      // 0xe0
    char _e8[0x39];
    bool mTurns;               // 0x121, a guess

    void select(unsigned char slot);  // 0x0131030
    void begin(const unsigned char& kind, void* from, void* data);  // 0x0131230
    void end(void* from, void* data);                               // 0x0131560
    bool tryBegin(void* from, void* data, bool force);              // 0x0131c80
};

inline bool isInScene(std::shared_ptr<const SceneObject> object) { return object && !(object->mFlags & Transform::FLAG_REMOVED); }

// Two kinds of bodies, see Children.cpp. The first ones are switched off while the enemy reacts, a guess: the ones that feel hits.
struct Type_1cab388 : Body {};
struct Type_1cab4a0 : CharacterBody {};
extern template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab388>&)>);
extern template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab398>&)>);
extern template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab4a0>&)>);

void turnUpright(unsigned turn, struct Turnable* object) noexcept;  // 0x07cc790

// Moves an enemy while it reacts to a hit.
class KnockbackPart {
public:
    virtual ~KnockbackPart();           // 0x015ae50
    virtual void enter(Actor& actor);   // 0x07cc330
    virtual bool move(Actor& actor);    // 0x07cf410
    virtual void finish(Actor&) {}
    virtual void leave(Actor& actor);   // 0x07cdea0
    virtual void setStrength(float& power, StepCounter& counter, unsigned char kind);  // 0x07ce2b0

    bool beginNextSlot();
    void switchOffBodies(Actor& actor);  // these three are parts of enter()
    void hideNodes(Actor& actor);
    void untouchBodies(Actor& actor);
    bool isStrongHit() noexcept;                        // 0x07ce140
    void updateSenses();                               // 0x07cc630
    bool turnToTarget(Actor& actor) noexcept;                 // 0x07cef40
    bool walk(Actor& actor, bool kind) noexcept;        // 0x07ce390
    bool walk(const Transform* self, const std::array<HitRecord, 8>* hits, const Hit* hit, int hitKind, bool kind, bool _6) noexcept;  // 0x07ce520
    void setMotion(int motion, bool done, bool blend);  // 0x07cf0a0

    // The actor stands on something that it was turned to when it was hit. A guess.
    bool isOnFloor() const {
        std::shared_ptr<SceneObject> floor = mFloor;
        return floor && !(floor->mFlags & Transform::FLAG_REMOVED) && _18 != nullptr && _28 != nullptr;
    }

    std::shared_ptr<SceneObject> mFloor;  // 0x08
    void* _18;
    char _20[8];
    void* _28;
    char _30[0x40];
    std::shared_ptr<SlotSet> mSlots;  // 0x70
    std::vector<std::shared_ptr<Type_1cab4a0>> mBodies;  // 0x80, no longer touch the layers 0x10 until leave()
    std::vector<std::shared_ptr<Type_1cab388>> mHitBodies;     // 0x98, switched off until leave()
    std::vector<std::shared_ptr<Type_1cab398>> mNodes;        // 0xb0, hidden until leave()
    char _c8[8];
    std::function<void()> _d0;        // 0xd0
    char _100[4];
    unsigned mTurn;                   // 0x104
    char _108[0x10];
    StepCounter mCounter;             // 0x118
    signed char mSteps;               // 0x120
    bool _121;
    unsigned char mUpright;           // 0x122, a guess
    char _123;
    unsigned char mHides;             // 0x124, what enter() switches off: 1 bodies, 2 nodes
    char _125[3];
    bool mKnowsHit;                   // 0x128, updateSenses() was called
    char _129[0xb];
    bool mBlend;                      // 0x134
};

class TurnPart : public KnockbackPart {
public:
    void enter(Actor& actor) override;
};

class WalkPart : public KnockbackPart {
public:
    void enter(Actor& actor) override;
    bool move(Actor& actor) override { return KnockbackPart::move(actor) || beginNextSlot(); }
};

class ThrownPart : public KnockbackPart {
public:
    void enter(Actor& actor) override;   // 0x07c72c0
    bool move(Actor& actor) override { return KnockbackPart::move(actor) || beginNextSlot(); }
};

class BouncePart : public KnockbackPart {
public:
    void enter(Actor& actor) override;   // 0x07c6620
    bool move(Actor& actor) override;
    void finish(Actor& actor) override;  // 0x07c6950

    std::shared_ptr<ActorNode> mTarget;  // 0x138
    std::function<void(Actor&)> _150;    // 0x150
    unsigned char mStep;                 // 0x180
    StepCounter mCounter;                // 0x184
};

class LaunchPart : public KnockbackPart {
public:
    void enter(Actor& actor) override;   // 0x07c78c0
    bool move(Actor& actor) override;    // 0x07c7e00
    void finish(Actor&) override {}
    void setStrength(float& power, StepCounter& counter, unsigned char kind) override;  // 0x07c8750

    std::function<void(int)> _140;       // 0x140, the arguments are not known; the two types differ
    std::function<void(bool)> _170;      // 0x170, not void(float): its destructor has another profile than the one in ValueTask
};
