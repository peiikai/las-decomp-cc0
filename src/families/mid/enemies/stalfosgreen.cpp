// The enemy "StalfosGreen" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY stalfosgreen
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
extern const char cJump[];                                          // 0x16f6a04
#define ACTS(X) X(Wait) X(Standby) X(WaitFall) X(Run) X(Wake) X(JumpBegin) X(BeginLoop) X(Rise) X(RiseLoop) X(Levitation) X(Fall) X(Landing)
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void setMode(unsigned char mode) noexcept;                      // 0x06bc950
    void prepare();                                                 // 0x06bf2a0
#define X(S) void enter##S(unsigned char previous); void run##S();
    ACTS(X)
#undef X
    States<23> mMachine;                                            // 0x0ff0
    char _1550[0x1594 - 0x1550];
    int mAngle;                                                     // 0x1594
    float m_1598;
    char _159c[4];
    std::shared_ptr<Model> mModel;                                  // 0x15a0
    std::shared_ptr<Clips> mClips;                                  // 0x15b0
    std::shared_ptr<Walk> mWalk;                                    // 0x15c0
    std::shared_ptr<AttackPart> mAttack;                            // 0x15d0
    std::shared_ptr<AttackPart> mJumpAttack;                        // 0x15e0
    std::shared_ptr<DamagePart> mDamage;                            // 0x15f0
    std::shared_ptr<Reactions> mReactions;                          // 0x1600
    std::shared_ptr<Tailor> mTailor;                                // 0x1610
    std::shared_ptr<Materials> mMaterials;                          // 0x1620
    std::shared_ptr<HitColor> mHitColor;                            // 0x1630
    std::shared_ptr<Shadow> mShadow;                                // 0x1640
    std::shared_ptr<Motion> mMotions[10];                           // 0x1650
};
static_assert(__builtin_offsetof(Self, mModel) == 0x15a0 && __builtin_offsetof(Self, mAngle) == 0x1594, "");
extern const char* const cMotions[10];                              // 0x1baca08: "jump_ed" and others

// family 0x06b9650 _ZN3per12stalfosgreen4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    mAngle = 0x038e38e4;
    m_1598 = 0.6f;
    {
        CapsuleSettings settings(0.49f, 0.7f);
        settings.mContactOffset = 0.01f;
        settings.mStepOffset = 0.01f;
        settings.mScale = 0.9f;
        mWalk = insertWalk(this, NAME("CharaControlCom"), nullptr, scene, settings);
        mWalk->setActorName("StalfosGreen");
        mWalk->setE0(0.49999997f);
        setMode(0);
    }
    {
        MODEL("SkeletalModelCom", "StalfosGreen")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("BodyAttackColComp", "StalfosGreen:body_attack", 0.55f, "n_hara", listenHit(mAttack, HIT(hit));)
    {
        AttackParams shapes(SELF_OWNER, cJump, MODEL_BODY);
        SphereShape sphere(0.4f);
        shapes.addShape(sphere, "leg_R_c");
        mJumpAttack = insertAttack(this, NAME("JumpAttackColComp"), std::shared_ptr<Before>(mModel), shapes);
        mJumpAttack->setName("StalfosGreen:jump_attack");
        mJumpAttack->setEnabled(false);
        mJumpAttack->setCanHit(TEST(jumpContact));
        listenHit(mJumpAttack, HIT(jumpHit));
    }
    DAMAGE("DamageColComp", 0.54f, "n_hara", )
    for (size_t i = 0; i < 10; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mShadow = makeShadow(this, NAME("EnemyStalfosGreen:Shadow"));
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Standby", &Self::enterStandby, &Self::runStandby);
    mMachine.set(2, "WaitFall", &Self::enterWaitFall, &Self::runWaitFall);
    mMachine.set(3, "Run", &Self::enterRun, &Self::runRun);
    mMachine.set(4, "Wake", &Self::enterWake, &Self::runWake);
    mMachine.set(5, "JumpAttackBegin", &Self::enterJumpBegin, &Self::runJumpBegin);
    mMachine.set(6, "JumpAttackBeginLoop", &Self::enterBeginLoop, &Self::runBeginLoop);
    mMachine.set(7, "JumpAttackRise", &Self::enterRise, &Self::runRise);
    mMachine.set(8, "JumpAttackRiseLoop", &Self::enterRiseLoop, &Self::runRiseLoop);
    mMachine.set(9, "JumpAttackLevitation", &Self::enterLevitation, &Self::runLevitation);
    mMachine.set(10, "JumpAttackFall", &Self::enterFall, &Self::runFall);
    mMachine.set(11, "JumpAttackLanding", &Self::enterLanding, &Self::runLanding);
    REACTION_STATES(12)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(12)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("StalfosGreen"), mClips);
    prepare();
    more();
    ready();
}
}
}
