// The enemy "Monea" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/monea.cpp
#define ENEMY monea
#include "actor/EnemyLoadHere.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
unsigned char isSpecialPlace(const void* place) noexcept;                    // 0x002bf00: guess
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(GuardStart) X(GuardLoop) X(GuardEnd)
#undef X
    std::shared_ptr<Motion> mMotions[7];                            // 0x0ff0
    States<15> mMachine;                                            // 0x1060
    std::shared_ptr<Model> mModel;                                  // 0x1400
    std::shared_ptr<Clips> mClips;                                  // 0x1410
    std::shared_ptr<Solid> mSolid;                                  // 0x1420
    std::shared_ptr<AttackPart> mAttack;                            // 0x1430
    std::shared_ptr<DamagePart> mDamage;                            // 0x1440
    std::shared_ptr<Reactions> mReactions;                          // 0x1450
    std::shared_ptr<Tailor> mTailor;                                // 0x1460
    std::shared_ptr<Materials> mMaterials;                          // 0x1470
    std::shared_ptr<HitColor> mHitColor;                            // 0x1480
    char _1490[9];
    unsigned char m_1499;
};
static_assert(__builtin_offsetof(Self, mMachine) == 0x1060 && __builtin_offsetof(Self, mModel) == 0x1400 && __builtin_offsetof(Self, m_1499) == 0x1499, "");
extern const char* const cMotions[7];                               // 0x1b942d0: "damage" and others

// family 0x0513060 _ZN3per5monea4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    {
        ModelSource source = findModel(file.get(), "Monea");
        mModel = insertModel(this, NAME("SkeletalModelCom"), nullptr, source, Manager::instance().mWorld);
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    {
        CapsuleShape capsule(0.55f, 0.475f);
        mSolid = insertSolid(this, NAME("Collision"), std::shared_ptr<Before>(firstChild()), scene, capsule, true);
        send(mSolid, 0xd1f73fc8, mId);
        mSolid->setOffset(Vector3f(0, 0.475f, 0));
    }
    {
        AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
        SphereShape sphere(0.75f);
        const ShapePlace place = {Vector3f(0, 0.7f, 0), nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne};
        shapes.addShape(sphere, "n_hara", place);
        mAttack = insertAttack(this, NAME("AttackColComp"), std::shared_ptr<Before>(mModel), shapes);
        mAttack->setName("Monea:body_attack");
        mAttack->setEnabled(true);
        mAttack->setCanHit(TEST(contact));
        listenHit(mAttack, HIT(hit));
    }
    DAMAGE("DamageColComp", 0.78f, "n_hara", )
    for (size_t i = 0; i < 7; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(0, Wait) X(1, GuardStart) X(2, GuardLoop) X(3, GuardEnd)
#undef X
    REACTION_STATES(4)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    ALL_ON(4)
    OFF(Brace) OFF(Defense)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Monea"), mClips);
    m_1499 = isSpecialPlace(mPlace);
    more();
    ready();
}
}
}
