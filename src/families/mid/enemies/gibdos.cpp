// The enemy "Gibdos" sets itself up. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY gibdos
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterWait(unsigned char previous); void runWait(); void enterWalk(unsigned char previous); void runWalk();
    void enterChange(unsigned char previous); void runChange(); void enterChanged(unsigned char previous); void runChanged();
    States<15> mMachine;                                            // 0x0ff0
    char _1390[0x13c4 - 0x1390];
    unsigned mAngle;                                                // 0x13c4: 5 degrees
    float m_13c8;
    char _13cc[0xc];
    std::shared_ptr<Model> mModel;                                  // 0x13d8
    std::shared_ptr<Clips> mClips;                                  // 0x13e8
    std::shared_ptr<Walk> mWalk;                                    // 0x13f8
    std::shared_ptr<AttackPart> mAttack;                            // 0x1408
    std::shared_ptr<DamagePart> mDamage;                            // 0x1418
    std::shared_ptr<Reactions> mReactions;                          // 0x1428
    std::shared_ptr<Tailor> mTailor;                                // 0x1438
    std::shared_ptr<Materials> mMaterials;                          // 0x1448
    std::shared_ptr<HitColor> mHitColor;                            // 0x1458
    std::shared_ptr<Object> m_1468;
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x1478
    std::shared_ptr<Motion> mMotions[3];                            // 0x1488
};
static_assert(__builtin_offsetof(Self, mModel) == 0x13d8, "");

// family 0x0379140 _ZN3per6gibdos4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    mAngle = 0x038e38e4;
    m_13c8 = 0.5f;
    WALK("CharaControlCom", "Gibdos", 0.59000003f, 0.7f, send(mWalk, 0x91f737c8, mId);)
    {
        MODEL("SkeletalModelCom", "Gibdos")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "Gibdos:body_attack", 0.7f, "n_hara", listenHit(mAttack, HIT(hit));)
    THROW_ATTACK("Gibdos:ThrowAttkColCom", "Gibdos:throw_attack", 0.7f, 0.3f, "n_hara")
    DAMAGE_CALLS("DamageColComp", 0.69f, "n_hara", mDamage->setOnHit(REACT(react)); listenGuarded(mDamage, HURT(guarded)); listenHurt(mDamage, HURT(damaged));)
    static const char* const cMotions[] = {"change", "wait", "walk"};
    for (size_t i = 0; i < 3; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimationCom"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Walk", &Self::enterWalk, &Self::runWalk);
    mMachine.set(2, "Change", &Self::enterChange, &Self::runChange);
    mMachine.set(3, "Changed", &Self::enterChanged, &Self::runChanged);
    REACTION_STATES(4)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(4)
    OFF(Burn)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Gibdos"), mClips);
    THROWN_BY(mThrowAttack)
    at<unsigned char>(this, 0xed6) = 4;
    more();
    ready();
}
}
}
