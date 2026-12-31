// The enemy "BonePutterBounce" sets itself up. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY boneputter_bounce
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterBegin(unsigned char previous); void runBegin(); void runPanel();
    void enterJump(unsigned char previous); void runJump(); void leaveJump(unsigned char next); void enterEnd(unsigned char previous); void runEnd();
    std::shared_ptr<Motion> mMotions[4];                            // 0xff0
    States<15> mMachine;                                            // 0x1030
    char _13d0[0x1428 - 0x13d0];
    std::shared_ptr<Model> mModel;                                  // 0x1428
    std::shared_ptr<Clips> mClips;                                  // 0x1438
    std::shared_ptr<Walk> mWalk;                                    // 0x1448
    std::shared_ptr<AttackPart> mAttack;                            // 0x1458
    std::shared_ptr<DamagePart> mDamage;                            // 0x1468
    std::shared_ptr<Reactions> mReactions;                          // 0x1478
    std::shared_ptr<Tailor> mTailor;                                // 0x1488
    std::shared_ptr<Materials> mMaterials;                          // 0x1498
    std::shared_ptr<HitColor> mHitColor;                            // 0x14a8
};

// family 0x01e9f90 _ZN3per17boneputter_bounce4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::shared_ptr<File> file = mFile;
    const Scene& scene = currentScene();
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "BonePutterBounce", 0.49f, 0.3f, mWalk->setE0(0.49999997f); send(mWalk, 0xd1f73fc8, mId);)
    {
        ModelSource source = findModel(file.get(), "BonePutter");
        mModel = prependModel(this, NAME("SkeletalModelCom"), source, Manager::instance().mWorld);
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
        showPart(mModel, "wing_low__MI_wing", false);
    }
    ATTACK("BonePutterBounce:AttkColCom", "BonePutterBounce:body_attack", 0.6f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE_CALLS("DamageColComp", 0.75f, "n_hara", mDamage->setOffset(Vector3f{0, 0.75f, 0});
        mDamage->setOnHit(REACT_THIS(reactFor)); listenHurt(mDamage, HURT_THIS(damagedFor)); listenGuarded(mDamage, HURT(guarded));)
    static const char* const cMotions[] = {"wait", "jump_st", "jump", "jump_ed"};
    for (size_t i = 0; i < 4; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "JumpBegin", &Self::enterBegin, &Self::runBegin);
    mMachine.set(1, "JumpPanel", nullptr, &Self::runPanel);
    mMachine.set(2, "Jump", &Self::enterJump, &Self::runJump, &Self::leaveJump);
    mMachine.set(3, "JumpEnd", &Self::enterEnd, &Self::runEnd);
    REACTION_STATES(4)
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(4)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("BonePutterBounce"), mClips);
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    more();
    ready();
}
}
}
