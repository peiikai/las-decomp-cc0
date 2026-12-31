// The enemy "Keese" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY keese
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void tellWalk(bool on) noexcept;                                // 0x044f120: guess
    void enterWait(unsigned char previous); void runWait(); void enterStart(unsigned char previous); void runStart();
    void enterLoop(unsigned char previous); void runLoop(); void enterFly(unsigned char previous); void runFly();
    std::shared_ptr<Motion> mMotions[7];                            // 0x0ff0
    States<15> mMachine;                                            // 0x1060
    char _1400[0x60];
    std::shared_ptr<Model> mModel;                                  // 0x1460
    std::shared_ptr<Clips> mClips;                                  // 0x1470
    std::shared_ptr<Walk> mWalk;                                    // 0x1480
    std::shared_ptr<AttackPart> mAttack;                            // 0x1490
    std::shared_ptr<DamagePart> mDamage;                            // 0x14a0
    std::shared_ptr<Reactions> mReactions;                          // 0x14b0
    std::shared_ptr<Tailor> mTailor;                                // 0x14c0
    std::shared_ptr<Materials> mMaterials;                          // 0x14d0
    std::shared_ptr<HitColor> mHitColor;                            // 0x14e0
};
extern const char* const cMotions[7];                               // 0x1b89180: "attack_lp" and others

// Matches (0 words) when the row of std::__1::__shared_count::__release_shared is 1000 5 or 1000 6 instead of 1000 1. With 1000 1 one block stands in
// another place: the one that destroys a motion's file belongs in the loop, and that needs more last releases. That row is used everywhere, so it is not changed here.
// family 0x044d620 _ZN3per5keese4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "Keese", 0.44f, 0.5f, mWalk->m_1c4 = false;)
    bool on;
    if (m_d8 == 3 && m_d4 != 0) on = false; else on = true;
    tellWalk(on);
    {
        MODEL("SkeletalModelCom", "Keese")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("SwordAttackColComp", "Keese:body_attack", 0.42f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.41f, "n_hara", )
    for (size_t i = 0; i < 7; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "AttackStart", &Self::enterStart, &Self::runStart);
    mMachine.set(2, "AttackLoop", &Self::enterLoop, &Self::runLoop);
    mMachine.set(3, "FlyWait", &Self::enterFly, &Self::runFly);
    REACTION_STATES(4)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    mReactions->m_294 = 1.5f;
    ALL_ON(4)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Keese"), mClips);
    more();
    ready();
}
}
}
