// The enemy "Ballerine" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY ballerine
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterWaitMove(unsigned char previous); void runWaitMove();
    States<12> mMachine;                                            // 0x0ff0
    std::shared_ptr<Model> mModel;                                  // 0x12f0
    std::shared_ptr<Clips> mClips;                                  // 0x1300
    std::shared_ptr<Walk> mWalk;                                    // 0x1310
    std::shared_ptr<AttackPart> mAttack;                            // 0x1320
    std::shared_ptr<DamagePart> mDamage;                            // 0x1330
    std::shared_ptr<Reactions> mReactions;                          // 0x1340
    std::shared_ptr<Tailor> mTailor;                                // 0x1350
    std::shared_ptr<Materials> mMaterials;                          // 0x1360
    std::shared_ptr<HitColor> mHitColor;                            // 0x1370
    std::shared_ptr<Motion> mMotions[2];                            // 0x1380
};

// family 0x01b1b30 _ZN3per9ballerine4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "Ballerine", 0.44f, 0.25f, send(mWalk, 0x91f737c8, mId);
        clearLayers(mWalk, 0x80); clearLayers(mWalk, 0x100);
        listenTouched(mWalk, CONTACT); listenBlocked(mWalk, BLOCK);)
    {
        MODEL("SkeletalModelCom", "Ballerine")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "Ballerine:body_attack", 0.6f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.55f, "n_hara", )
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "WaitMove", &Self::enterWaitMove, &Self::runWaitMove);
    REACTION_STATES(1)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    static const char* const cMotions[] = {"shake", "wait_move"};
    for (size_t i = 0; i < 2; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(1)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("Ballerine"), mClips);
    if (m_c8 == 3 && m_c4 == 1) OFF(Suspend)
    more();
    ready();
}
}
}
