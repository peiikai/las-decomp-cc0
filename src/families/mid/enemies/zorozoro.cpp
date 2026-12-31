// The enemy "ZoroZoro" sets itself up. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY zorozoro
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterUnder(unsigned char previous); void runUnder(); void enterPop(unsigned char previous); void runPop(); void leavePop(unsigned char next);
    void enterWait(unsigned char previous); void runWait(); void enterMove(unsigned char previous); void runMove();
    void enterTurn(unsigned char previous); void runTurn();
    std::shared_ptr<Motion> mMotions[4];                            // 0x0ff0
    char _1030[8];
    MotionCues mPopCues;                                            // 0x1038
    char _1078[8];
    States<16> mMachine;                                            // 0x1080
    char _1460[4];
    float m_1464;
    char _1468[8];
    nn::util::Quaternion mTurn;                                     // 0x1470
    char _1480[0x10];
    int m_1490;
    char _1494[0xc];
    std::shared_ptr<Model> mModel;                                  // 0x14a0
    std::shared_ptr<Object> m_14b0;
    std::shared_ptr<Clips> mClips;                                  // 0x14c0
    std::shared_ptr<Walk> mWalk;                                    // 0x14d0
    std::shared_ptr<AttackPart> mAttack;                            // 0x14e0
    std::shared_ptr<DamagePart> mDamage;                            // 0x14f0
    std::shared_ptr<Reactions> mReactions;                          // 0x1500
    std::shared_ptr<Tailor> mTailor;                                // 0x1510
    std::shared_ptr<Materials> mMaterials;                          // 0x1520
    std::shared_ptr<HitColor> mHitColor;                            // 0x1530
};
static_assert(__builtin_offsetof(Self, mModel) == 0x14a0 && __builtin_offsetof(Self, mMachine) == 0x1080, "");
void popped(const std::weak_ptr<Self>& self);

// family 0x07ba550 _ZN3per8zorozoro4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    WALK("CharaControlCom", "ZoroZoro", 0.24f, 0.6f, mWalk->setE0(0.49999997f); mWalk->m_1c4 = false; send(mWalk, 0x91f737c8, mId);)
    ModelSource source = findModel(mFile.get(), "ZoroZoro");
    mModel = prependModel(this, NAME("SkeletalModelCom"), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    ATTACK_CALLS("SwordAttackColComp", "ZoroZoro:body_attack", 0.3f, "n_hara", mAttack->setEnabled(false); mAttack->setOffset(Vector3f{0, 0.3f, 0});
        mAttack->setCanHit(TEST_THIS(contact)); listenHit(mAttack, HIT_THIS(hit));)
    DAMAGE_CALLS("DamageColComp", 0.4f, "n_hara", mDamage->setEnabled(false); mDamage->setOffset(Vector3f{0, 0.4f, 0});
        mDamage->setOnHit(REACT_THIS(reactFor)); listenHurt(mDamage, HURT_THIS(damagedFor)); listenGuarded(mDamage, HURT_THIS(guarded));)
    static const char* const cMotions[] = {"under_wait", "pop", "wait", "walk"};
    for (size_t i = 0; i < 4; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), cMotions[i]), mClips->bones());
    {
        const std::weak_ptr<Self> self = SELF_POINTER;
        mPopCues.setMotion(mClips, mMotions[1]);
        std::unique_ptr<CallCue> cue(new CallCue());
        cue->mFrame = 45;
        cue->setCall(CUE(popped));
        mPopCues.mCues.push_back(std::move(cue));
    }
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Under", &Self::enterUnder, &Self::runUnder);
    mMachine.set(1, "Pop", &Self::enterPop, &Self::runPop, &Self::leavePop);
    mMachine.set(2, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(3, "Move", &Self::enterMove, &Self::runMove);
    mMachine.set(4, "Turn", &Self::enterTurn, &Self::runTurn);
    REACTION_STATES(5)
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(5)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("ZoroZoro"), mClips);
    change(&mMachine, 0);
    if (std::shared_ptr<Before>(firstChild())) placeFirst();
    mTailor = makeTailor(this, mPlayer, mClips, &mMachine, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    m_1464 = 0;
    mTurn = nn::util::Quaternion::ConstantIdentity;
    m_1490 = 3;
    more();
    ready();
}
}
}
