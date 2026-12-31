// The enemy "Rope" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY rope
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Turn) X(Move) X(Begin) X(Attack) X(End)
#undef X
    std::shared_ptr<Motion> mMotions[5];                            // 0x0ff0
    States<17> mMachine;                                            // 0x1040
    char _1450[0x1480 - 0x1450];
    std::shared_ptr<Model> mModel;                                  // 0x1480
    std::shared_ptr<Clips> mClips;                                  // 0x1490
    std::shared_ptr<Walk> mWalk;                                    // 0x14a0
    std::shared_ptr<AttackPart> mAttack;                            // 0x14b0
    std::shared_ptr<DamagePart> mDamage;                            // 0x14c0
    std::shared_ptr<Reactions> mReactions;                          // 0x14d0
    std::shared_ptr<Tailor> mTailor;                                // 0x14e0
    std::shared_ptr<Materials> mMaterials;                          // 0x14f0
    std::shared_ptr<HitColor> mHitColor;                            // 0x1500
};
static_assert(__builtin_offsetof(Self, mModel) == 0x1480 && __builtin_offsetof(Self, mMachine) == 0x1040, "");
extern const char* const cMotions[5];                               // 0x1ba48f0: "wait" and others

// family 0x062de60 _ZN3per4rope4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    WALK("CharaControlCom", "Rope", 0.49f, 0.1f,
        send(mWalk, 0x91f737c8, 0);
        std::weak_ptr<Self> self = SELF_POINTER;
        listenTouched(mWalk, CONTACT);
        listenBlocked(mWalk, BLOCK);
    )
    std::shared_ptr<File> file = mFile;
    ModelSource source = findModel(file.get(), "Rope");
    mModel = prependModel(this, NAME("SkeletalModelCom"), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    {
        const nn::util::Quaternion rotation = rotationFrom(1.5707964f, 0, 0);
        AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
        CapsuleShape capsule(0.4f, 0.5f);
        const ShapePlace place = {Vector3f(0, 0.3f, -0.1f), rotation, Vector3f::ConstantOne};
        shapes.addShape(capsule, "n_hara", place);
        mAttack = insertAttack(this, NAME("AttackColComp"), std::shared_ptr<Before>(mModel), shapes);
        mAttack->setName("Rope:body_attack");
        mAttack->setEnabled(true);
        mAttack->setCanHit(TEST_THIS(contact));
        listenHit(mAttack, HIT_THIS(hit));
    }
    {
        const nn::util::Quaternion rotation = rotationFrom(1.5707964f, 0, 0);
        DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
        CapsuleShape capsule(0.4f, 0.5f);
        const ShapePlace place = {Vector3f(0, 0.3f, -0.1f), rotation, Vector3f::ConstantOne};
        shapes.addShape(capsule, "n_hara", place);
        mDamage = insertDamage(this, NAME("DamageColComp"), std::shared_ptr<Before>(mModel), shapes);
        mDamage->setOffset(Vector3f(0, 0.8f, 0));
        mDamage->setOnHit(REACT_THIS(reactFor));
        listenHurt(mDamage, HURT_THIS(damagedFor));
        listenGuarded(mDamage, HURT_THIS(guarded));
    }
    for (size_t i = 0; i < 5; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Turn", &Self::enterTurn, &Self::runTurn);
    mMachine.set(2, "Move", &Self::enterMove, &Self::runMove);
    mMachine.set(3, "AttackBegin", &Self::enterBegin, &Self::runBegin);
    mMachine.set(4, "Attack", &Self::enterAttack, &Self::runAttack);
    mMachine.set(5, "AttackEnd", &Self::enterEnd, &Self::runEnd);
    REACTION_STATES(6)
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(6)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Rope"), mClips);
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    more();
    ready();
}
}
}
