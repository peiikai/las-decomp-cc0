// The enemy "Kyorobo" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY kyorobo
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterWait(unsigned char previous); void runWait();
    void enterOut(unsigned char previous); void runOut(); void leaveOut(unsigned char next);
    void enterIn(unsigned char previous); void runIn(); void leaveIn(unsigned char next);
    void enterFire(unsigned char previous); void runFire();
    States<15> mMachine;                                            // 0x0ff0
    char _1390[0x13d8 - 0x1390];
    std::shared_ptr<Model> mModel;                                  // 0x13d8
    std::shared_ptr<Clips> mClips;                                  // 0x13e8
    std::shared_ptr<Walk> mWalk;                                    // 0x13f8
    std::shared_ptr<AttackPart> mAttack;                            // 0x1408
    std::shared_ptr<DamagePart> mDamage;                            // 0x1418
    std::shared_ptr<Reactions> mReactions;                          // 0x1428
    std::shared_ptr<Tailor> mTailor;                                // 0x1438
    std::shared_ptr<Materials> mMaterials;                          // 0x1448
    std::shared_ptr<HitColor> mHitColor;                            // 0x1458
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x1468
    std::shared_ptr<Motion> mMotions[8];                            // 0x1478
};
static_assert(__builtin_offsetof(Self, mModel) == 0x13d8, "");
extern const char* const cMotions[8];                               // 0x1b8b520: "damage" and others

// family 0x04706c0 _ZN3per7kyorobo4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "Kyorobo", 0.54f, 0.5f, send(mWalk, 0x91f737c8, mId);)
    {
        MODEL("SkeletalModelCom", "Kyorobo")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "Kyorobo:body_attack", 0.68f, "n_hara", listenHit(mAttack, HIT(hit));)
    THROW_ATTACK("Kyorobo:ThrowAttkColCom", "Kyorobo:throw_attack", 0.7f, 0.25f, "n_hara")
    DAMAGE_CALLS("DamageColComp", 0.65f, "n_hara", mDamage->setEnabled(true); mDamage->setOnHit(REACT(react)); listenHurt(mDamage, HURT(damaged)); listenGuarded(mDamage, HURT(guarded));)
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "TeleportOut", &Self::enterOut, &Self::runOut, &Self::leaveOut);
    mMachine.set(2, "TeleportIn", &Self::enterIn, &Self::runIn, &Self::leaveIn);
    mMachine.set(3, "Fire", &Self::enterFire, &Self::runFire);
    REACTION_STATES(4)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    for (size_t i = 0; i < 8; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(4)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Kyorobo"), mClips);
    THROWN_BY(mThrowAttack)
    at<unsigned char>(this, 0xed6) = 4;
    more();
    ready();
}
}
}
