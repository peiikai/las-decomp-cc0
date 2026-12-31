// The enemy "Peahat" sets itself up. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY peahat
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterWait(unsigned char previous); void runWait(); void enterBegin(unsigned char previous); void runBegin();
    void enterRise(unsigned char previous); void runRise(); void enterFly(unsigned char previous); void runFly();
    void enterFall(unsigned char previous); void runFall(); void enterEnd(unsigned char previous); void runEnd();
    std::shared_ptr<Motion> mMotions[4];                            // 0xff0
    States<17> mMachine;                                            // 0x1030
    char _1440[0x1470 - 0x1440];
    std::shared_ptr<Model> mModel;                                  // 0x1470
    std::shared_ptr<Clips> mClips;                                  // 0x1480
    std::shared_ptr<Walk> mWalk;                                    // 0x1490
    std::shared_ptr<AttackPart> mAttack;                            // 0x14a0
    std::shared_ptr<DamagePart> mDamage;                            // 0x14b0
    std::shared_ptr<Reactions> mReactions;                          // 0x14c0
    std::shared_ptr<Tailor> mTailor;                                // 0x14d0
    std::shared_ptr<Materials> mMaterials;                          // 0x14e0
    std::shared_ptr<HitColor> mHitColor;                            // 0x14f0
};

// family 0x0570840 _ZN3per6peahat4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    WALK("CharaControlCom", "Peahat", 0.49f, 0.45f, mWalk->setE0(0.49999997f); send(mWalk, 0x91f737c8, mId);)
    std::shared_ptr<File> file = mFile;
    ModelSource source = findModel(file.get(), "Peahat");
    mModel = prependModel(this, NAME("SkeletalModelCom"), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    ATTACK_CALLS("SwordAttackColComp", "Peahat:body_attack", 0.52f, "center", mAttack->setEnabled(true); mAttack->setCanHit(TEST_THIS(contact)); listenHit(mAttack, HIT_THIS(hit));)
    DAMAGE_CALLS("DamageColComp", 0.55f, "center", mDamage->setOnHit(REACT_THIS(reactFor)); listenHurt(mDamage, HURT_THIS(damagedFor)); listenGuarded(mDamage, HURT_THIS(guarded));)
    static const char* const cMotions[] = {"wait", "fly_st", "fly", "fly_ed"};
    for (size_t i = 0; i < 4; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "FlyBegin", &Self::enterBegin, &Self::runBegin);
    mMachine.set(2, "FlyRise", &Self::enterRise, &Self::runRise);
    mMachine.set(3, "Fly", &Self::enterFly, &Self::runFly);
    mMachine.set(4, "FlyFall", &Self::enterFall, &Self::runFall);
    mMachine.set(5, "FlyEnd", &Self::enterEnd, &Self::runEnd);
    REACTION_STATES(6)
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(6)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Peahat"), mClips);
    at<StateMotions>(this, 0x2c0).setFirst(nullptr);
    at<StateMotions>(this, 0x2c0).setSecond(nullptr);
    at<StateMotions>(this, 0x8b0).setFirst(nullptr);
    at<StateMotions>(this, 0x8b0).setSecond(nullptr);
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    more();
    ready();
}
}
}
