// The enemy "BomberGreen" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY bombergreen
#include "actor/StateSetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterWait(unsigned char previous); void runWait(); void enterWalk(unsigned char previous); void runWalk();
    void enterBegin(unsigned char previous); void runBegin(); void enterCount(unsigned char previous); void runCount();
    void enterExplode(unsigned char previous); void runExplode();
    States<16> mMachine;                                            // 0x0ff0
    char _13d0[0x13d8 - 0x13d0];
    std::shared_ptr<Model> mModel;                                  // 0x13d8
    std::shared_ptr<Clips> mClips;                                  // 0x13e8
    std::shared_ptr<Walk> mWalk;                                    // 0x13f8
    std::shared_ptr<AttackPart> mAttack;                            // 0x1408
    std::shared_ptr<DamagePart> mDamage;                            // 0x1418
    std::shared_ptr<Reactions> mReactions;                          // 0x1428
    std::shared_ptr<Tailor> mTailor;                                // 0x1438
    std::shared_ptr<OwnMaterials> mMaterials;                       // 0x1448
    std::shared_ptr<HitColor> mHitColor;                            // 0x1458
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x1468
    std::shared_ptr<Motion> mMotions[10];                           // 0x1478
    char _1518[0x10];
    std::shared_ptr<MaterialClip> mColorClip;                       // 0x1528
    std::shared_ptr<AttackPart> mExplosion;                         // 0x1538
    std::shared_ptr<MaterialClip> mFlashClip;                       // 0x1548
};
static_assert(__builtin_offsetof(Self, mModel) == 0x13d8 && __builtin_offsetof(Self, mFlashClip) == 0x1548, "");
extern const char cExplosion[];
extern const char* const cMotions[10];                              // 0x1b65c80: "countdown_run" and others

// family 0x01bb3f0 _ZN3per11bombergreen4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "BomberGreen", 0.39000002f, 0.3f, send(mWalk, 0x91f737c8, mId);)
    {
        MODEL("SkeletalModelCom", "BomberGreen")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "BomberGreen:body_attack", 0.58f, "n_hara", listenHit(mAttack, HIT(hit));)
    THROW_ATTACK("BomberGreen:ThrowAttkColCom", "BomberGreen:throw_attack", 0.5f, 0.6f, "n_hara")
    DAMAGE_CALLS("DamageColComp", 0.55f, "n_hara", mDamage->setOnHit(REACT(react)); listenGuarded(mDamage, HURT(guarded)); listenHurt(mDamage, HURT(damaged));)
    {
        AttackParams shapes(SELF_OWNER, cExplosion, MODEL_BODY);
        SphereShape sphere(1.5f);
        shapes.addShape(sphere, "n_hara");
        mExplosion = insertAttack(this, NAME("ExplosionColComp"), std::shared_ptr<Before>(mModel), shapes);
        mExplosion->setName("BomberGreen:explosion_attack");
        mExplosion->setEnabled(false);
    }
    for (size_t i = 0; i < 10; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeOwnMaterials(this, NAME("MaterialAnimationCom"), mModel, 3);
    mHitColor = makeOwnColor(this, NAME("DamageColor"), mMaterials, 0);
    mColorClip = makeMaterialClip(findMaterialClip(file.get(), "BomberGreen"), mMaterials->place(1));
    mFlashClip = makeMaterialClip(findMaterialClip(file.get(), "bombFlash"), mMaterials->place(2));
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Walk", &Self::enterWalk, &Self::runWalk);
    mMachine.set(2, "CountDownBegin", &Self::enterBegin, &Self::runBegin);
    mMachine.set(3, "CountDown", &Self::enterCount, &Self::runCount);
    mMachine.set(4, "Explosion", &Self::enterExplode, &Self::runExplode);
    REACTION_STATES(5)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(5)
    CALL_SELF
    mReactions->setColor(mHitColor);
    SET_BODY(HitSetup, 0x5b0, mClips, mMotions[1])
    {
        const ClipSetup setup = clipSetup<ClipSetup>(mClips);
        STATE_OF(BodyState, 0x8b0).setUp(setup);
        STATE_OF(bool, 0x9e4) = false;
        STATE_OF(unsigned char, 0x9d4) &= ~2;
    }
    {
        const BraceSetup setup = clipSetup<BraceSetup>(mClips);
        STATE_OF(BodyState, 0x2c0).setUp(setup);
    }
    {
        DeadSetup setup(mClips, mMotions[2]);
        setup.mKind = 2;
        STATE_OF(BodyState, 0x700).setUp(setup);
        STATE_OF(unsigned char, 0x820) = 20;
    }
    { FallSetup setup(mClips, mMotions[3]); STATE_OF(FallState, 0xa30).setUp(setup); }
    { CarrySetup setup(mClips, mMotions[4]); STATE_OF(CarryState, 0xbd0).setUp(setup); }
    { ThrowSetup setup(mClips, mMotions[4]); STATE_OF(ThrowState, 0xb28).setUp(setup); }
    THROWN_BY(mThrowAttack)
    STATE_OF(CarryState, 0xbd0).setKind(4);
    more();
    ready();
}
}
}
