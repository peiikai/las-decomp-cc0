// The enemy "Peese" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/peese.cpp
#define ENEMY peese
#define WALK_NUMBER 201
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
// Here the compiler of the game did not see that this is a part of the settings on the stack: it reads the slope limit back.
#define PARAMS_OF(SETTINGS) *(ControlParams*)((unsigned long)&SETTINGS + 0x10)
#include "actor/EnemyWalkHere.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(WalkForward) X(WalkBack) X(RunLeft) X(RunRight)
#undef X
    std::shared_ptr<Motion> mMotions[7];                            // 0x0ff0
    States<15> mMachine;                                            // 0x1060
    char _1400[0x1428 - 0x1400];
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
static_assert(__builtin_offsetof(Self, mMachine) == 0x1060 && __builtin_offsetof(Self, mModel) == 0x1428 && __builtin_offsetof(Self, mHitColor) == 0x14a8, "");
extern const char* const cMotions[7];                               // 0x1b9a550: "walk_f" and others

// family 0x0579610 _ZN3per5peese4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    WALK_HERE("CharaControlCom", "Peese", 0.365f, 0.1f,
        send(mWalk, 0x91f737c8, 0);
        listenTouched(mWalk, CONTACT_THIS);
        listenBlocked(mWalk, BLOCK_THIS);
    )
    std::shared_ptr<File> file = mFile;
    ModelSource source = findModel(file.get(), "Peese");
    mModel = prependModel(this, NAME("SkeletalModelCom"), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    ATTACK_CALLS("SwordAttackColComp", "Peese:body_attack", 0.5f, "n_hara",
        mAttack->setEnabled(true);
        mAttack->setOffset(Vector3f(0, 0.5f, 0));
        mAttack->setCanHit(TEST_THIS(contact));
        listenHit(mAttack, HIT_THIS(hit));
    )
    {
        SphereShape sphere(0.52f);
        DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
        shapes.addShape(sphere, "n_hara");
        mDamage = insertDamage(this, NAME("DamageColComp"), std::shared_ptr<Before>(mModel), shapes);
        mDamage->setOffset(Vector3f(0, 0.52f, 0));
        mDamage->setOnHit(REACT_THIS(reactFor));
        listenHurt(mDamage, HURT_THIS(damagedFor));
        listenGuarded(mDamage, HURT_THIS(guarded));
    }
    for (size_t i = 0; i < 7; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(0, WalkForward) X(1, WalkBack) X(2, RunLeft) X(3, RunRight)
#undef X
    REACTION_STATES(4)
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(4)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Peese"), mClips);
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    more();
    ready();
}
}
}
