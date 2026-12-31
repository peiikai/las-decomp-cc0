// build: lto
// The largest base class of the enemies (0xfe0 bytes): five states that are part of the object, and what goes with them.
// The game has one copy for each kind of enemy. All names are guesses.
#include <functional>
#include <memory>
#include <vector>

struct EnemyBody {                               // the class below it, 0x2c0 bytes
    virtual int getKind() const;                 // 0x1da40
    virtual ~EnemyBody();                        // 0x1da50
    char _8[0x2b8];
};

// One state with its callbacks. The classes of the five states are not known.
struct alignas(16) EnemyState {
    virtual ~EnemyState();                       // 0x15ae50
    char _8[0x130];
};
struct Turned; struct Aimed; struct Reached;     // what the callbacks get
struct Path; struct Target; struct Shot; struct Owner; struct Speaker; struct Watched; struct Hurt; struct Mark;

struct AttackState : EnemyState {                // vtable 0x1bbb5f8
    ~AttackState() override {}
    std::function<void(Aimed&)> mOnAim;          // 0x140
    std::function<void(Turned&)> mOnTurn;        // 0x170
};
struct WalkState : EnemyState {                  // vtable 0x1bbb5b0
    ~WalkState() override {}
    std::shared_ptr<Path> mPath;                 // 0x138
    std::function<void(Reached&)> mOnReach;      // 0x150
};

struct EnemySensor { ~EnemySensor(); char _0[0x378]; };      // 0x15a570
struct EnemyMover { ~EnemyMover(); char _0[0xa8]; };         // 0x15aa30
struct EnemyVoice { ~EnemyVoice(); char _0[0xf8]; };         // 0x15ac10
struct EnemyShots {                              // vtable 0x1b609c8
    virtual ~EnemyShots() {}
    std::shared_ptr<Owner> mOwner;               // 0x08
    std::vector<std::shared_ptr<Shot>> mShots;   // 0x18
    char _30[0x18];
};

namespace per {
template <int N> struct EnemyBase : EnemyBody {
    int getKind() const override;
    __attribute__((used)) ~EnemyBase() override {}

    EnemyState mWait;                            // 0x2c0
    char _400[0x10];
    WalkState mWalk;                             // 0x410
    char _590[0x20];
    EnemyState mTurn;                            // 0x5b0
    char _6f0[0x10];
    AttackState mAttack;                         // 0x700
    char _8a0[0x10];
    EnemyState mStun;                            // 0x8b0
    char _9f0[8];
    std::shared_ptr<Target> mTarget;             // 0x9f8
    std::shared_ptr<Speaker> mSpeaker;           // 0xa08
    char _a18[0x18];
    EnemyVoice mVoice;                           // 0xa30
    EnemyMover mMover;                           // 0xb28
    EnemySensor mSensor;                         // 0xbd0
    EnemyShots mShots;                           // 0xf48
    std::shared_ptr<Watched> mWatched;           // 0xf90
    std::shared_ptr<Mark> mMark;                 // 0xfa0
    std::function<void(Hurt&)> mOnHurt;          // 0xfb0
};
template struct EnemyBase<1>;
}

// Matched against the game (one address of each family):
// family 0x017cfb0 _ZN3per9EnemyBaseILi1EED1Ev
