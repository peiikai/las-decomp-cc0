// The enemy "SoldierIronBall" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY soldierironball
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
bool isDone(struct Done* what, long index) noexcept;                // 0x0023490
void remove(Object* object) noexcept;                               // 0x0fac040
struct Progress {                                                   // what the player has done
    Progress(); ~Progress();                                        // 0x0cdf1c0, 0x0cdf010
    static std::unique_ptr<Progress> sInstance;                     // 0x1cb9fb8
    static Progress& instance() { if (!sInstance) sInstance.reset(new Progress); return *sInstance; }
    char _0[0x15e0]; bool m_15e0; char _15e1[0x1920 - 0x15e1];
};
struct Saved { char _0[0xc2]; unsigned char mBits; };
extern Saved* gSaved;                                               // 0x1cc1368
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void prepare();                                                 // 0x06aad00
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Turn) X(Move) X(Sign) X(Start) X(Loop) X(End) X(Pull) X(EnterEvent) X(DieEvent)
#undef X
    States<21> mMachine;                                            // 0x0ff0
    char _14e0[0x1530 - 0x14e0];
    std::shared_ptr<Model> mModel;                                  // 0x1530
    std::shared_ptr<Clips> mClips;                                  // 0x1540
    std::shared_ptr<Walk> mWalk;                                    // 0x1550
    std::shared_ptr<AttackPart> mAttack;                            // 0x1560
    std::shared_ptr<DamagePart> mDamage;                            // 0x1570
    std::shared_ptr<Reactions> mReactions;                          // 0x1580
    std::shared_ptr<Tailor> mTailor;                                // 0x1590
    std::shared_ptr<Materials> mMaterials;                          // 0x15a0
    std::shared_ptr<HitColor> mHitColor;                            // 0x15b0
    char _15c0[0x10];
    std::shared_ptr<Motion> mMotions[11];                           // 0x15d0
};
static_assert(__builtin_offsetof(Self, mModel) == 0x1530 && __builtin_offsetof(Self, mMotions) == 0x15d0, "");
extern const char* const cMotions[11];                              // 0x1bab378: "damage_b" and others

// family 0x06a62c0 _ZN3per15soldierironball4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    if (Progress::instance().m_15e0 ? isDone(at<Done*>(this, 0x250), 0) : (gSaved->mBits >> 4 & 1) != 0) { remove(this); return; }
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "SoldierIronBall", 0.99f, 3.0f, send(mWalk, 0x91f737c8, mId);)
    {
        MODEL("SkeletalModelCom", "SoldierIronBall")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "SoldierIronBall:body_attack", 1.2f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 1.0f, "n_hara", )
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Turn", &Self::enterTurn, &Self::runTurn);
    mMachine.set(2, "Move", &Self::enterMove, &Self::runMove);
    mMachine.set(3, "SignAttack", &Self::enterSign, &Self::runSign);
    mMachine.set(4, "StartAttack", &Self::enterStart, &Self::runStart);
    mMachine.set(5, "LoopAttack", &Self::enterLoop, &Self::runLoop);
    mMachine.set(6, "EndAttack", &Self::enterEnd, &Self::runEnd);
    mMachine.set(7, "ThrowPull", &Self::enterPull, &Self::runPull);
    mMachine.set(8, "EnterEvent", &Self::enterEnterEvent, &Self::runEnterEvent);
    mMachine.set(9, "DieEvent", &Self::enterDieEvent, &Self::runDieEvent);
    REACTION_STATES(10)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    for (size_t i = 0; i < 11; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(10)
    OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum)
    CALL_SELF
    mReactions->setColor(mHitColor);
    DAMAGE_STATE(mMotions[1], mMotions[0])
    BODY_STATES(mMotions[3], mMotions[2])
    prepare();
    more();
    ready();
}
}
}
