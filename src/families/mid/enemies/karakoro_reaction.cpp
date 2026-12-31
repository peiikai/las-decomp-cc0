// How the enemy "Karakoro" reacts to hits. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY karakoro_reaction
#include "actor/EnemySetUp.h"

namespace per { namespace ENEMY {
struct CarrySetup {                                                 // how the enemy is carried, as in actor/StateSetUp.h
    CarrySetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : mClips(clips), mMotion(motion) {}
    std::shared_ptr<Clips> mClips;
    std::shared_ptr<Motion> mMotion;                                // 0x10
    unsigned short mTime = 360;                                     // 0x20
    bool m_22 = true, m_23 = false, m_24 = true;
};
struct Thrower;                                                     // what the call gets, not known
typedef std::function<void(const Thrower&)> ThrownCall;
struct CarryState {                                                 // 0x0bd0 of the enemy
    void setUp(NOESCAPE const CarrySetup& setup);                   // 0x07d1130
    char _0[0x1e0];
    ThrownCall mOnThrown;                                           // 0x1e0: guess
    char _210[0x306 - 0x210];
    unsigned char mKind;                                            // 0x306
    void setOnThrown(ThrownCall call) { mOnThrown = call; }
};
void thrownAway(const std::weak_ptr<Self>& self, const Thrower& by);
struct Self : EnemyBase {
    void makeReaction(const std::weak_ptr<Self>& self);
    char _ff0[0x1590 - 0xff0];
    std::shared_ptr<Motion> mMotions[11];                           // 0x1590
    std::shared_ptr<Model> mModel;                                  // 0x1640
    std::shared_ptr<Clips> mClips;                                  // 0x1650
    char _1660[0x16b0 - 0x1660];
    std::shared_ptr<Reactions> mReactions;                          // 0x16b0
    std::shared_ptr<Tailor> mTailor;                                // 0x16c0
    std::shared_ptr<HitColor> mHitColor;                            // 0x16d0
    char _16e0[0x1700 - 0x16e0];
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x1700
};
static_assert(__builtin_offsetof(Self, mThrowAttack) == 0x1700, "");

// family 0x0445390 _ZN3per17karakoro_reaction4Self12makeReactionERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeReaction(const std::weak_ptr<Self>& self) {
    mReactions = makeReactions(this, NAME("Karakoro:EnemyReactionCom"), cReactions);
    ON(Brace, 13) ON(Defense, 17) ON(Stun, 21) ON(Suspend, 22)
    OFF(Hazy) OFF(Damage) OFF(Burn) OFF(Vacuum) OFF(Fall) OFF(Dead)
    mReactions->m_171 = false;
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Karakoro"), mClips);
    const CarrySetup setup(mClips, mMotions[4]);
    at<CarryState>(this, 0xbd0).setUp(setup);
    THROWN_BY(mThrowAttack)
    at<CarryState>(this, 0xbd0).mKind = 4;
    at<CarryState>(this, 0xbd0).setOnThrown([self](const Thrower& by) { thrownAway(self, by); });
}
} }
