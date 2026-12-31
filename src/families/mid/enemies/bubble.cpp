// The enemy "Bubble" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY bubble
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterWaitMove(unsigned char previous); void runWaitMove();
    States<12> mMachine;                                            // 0x0ff0
    char _12f0[8];
    std::shared_ptr<Model> mModel;                                  // 0x12f8
    std::shared_ptr<Clips> mClips;                                  // 0x1308
    std::shared_ptr<Walk> mWalk;                                    // 0x1318
    std::shared_ptr<AttackPart> mAttack;                            // 0x1328
    std::shared_ptr<DamagePart> mDamage;                            // 0x1338
    std::shared_ptr<Reactions> mReactions;                          // 0x1348
    std::shared_ptr<Tailor> mTailor;                                // 0x1358
    std::shared_ptr<HitColor> mHitColor;                            // 0x1368
    std::shared_ptr<Materials> mMaterials;                          // 0x1378
    std::shared_ptr<Motion> mMotions[2];                            // 0x1388
};
static_assert(__builtin_offsetof(Self, mModel) == 0x12f8, "");

// family 0x0229540 _ZN3per6bubble4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    WALK("CharaControlCom", "Bubble", 0.49f, 0.3f, send(mWalk, 0x91f737c8, mId);
        clearLayers(mWalk, 0x80); clearLayers(mWalk, 0x100);
        listenTouched(mWalk, CONTACT_THIS); listenBlocked(mWalk, BLOCK_THIS);)
    std::shared_ptr<File> file = mFile;
    {
        MODEL("SkeletalModelCom", "Bubble")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    std::weak_ptr<Self> self = SELF_POINTER;
    ATTACK("AttackColComp", "Bubble:body_attack", 0.55f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.53f, "n_hara", )
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "WaitMove", &Self::enterWaitMove, &Self::runWaitMove);
    REACTION_STATES(1)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    static const char* const cMotions[] = {"dead", "wait_move"};
    for (size_t i = 0; i < 2; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(1)
    OFF(Defense)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Bubble"), mClips);
    more();
    ready();
}
}
}
