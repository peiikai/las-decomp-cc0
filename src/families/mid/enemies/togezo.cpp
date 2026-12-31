// The enemy "Togezo" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY togezo
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void nameClips();                                               // 0x071a670, named_clips.cpp
    void makeReaction();                                            // 0x071ac40
    void enterWait(unsigned char previous); void runWait(); void enterWalk(unsigned char previous); void runWalk();
    void enterDiscover(unsigned char previous); void runDiscover(); void enterRun(unsigned char previous); void runRun();
    void enterRebound(unsigned char previous); void runRebound();
    void enterStunWait(unsigned char previous); void runStunWait(); void leaveStunWait(unsigned char next); void enterStunEnd(unsigned char previous); void runStunEnd();
    States<13> mMachine;                                            // 0x0ff0
    char _1320[0x20];
    std::shared_ptr<Motion> mRunStart, mRunLoop, mRunEnd;           // 0x1340
    std::shared_ptr<Motion> mStunStart, mStunLoop, mStunEnd;        // 0x1370
    char _13a0[0x30];
    std::shared_ptr<Model> mModel;                                  // 0x13d0
    std::shared_ptr<Clips> mClips;                                  // 0x13e0
    std::shared_ptr<Walk> mWalk;                                    // 0x13f0
    std::shared_ptr<AttackPart> mAttack;                            // 0x1400
    std::shared_ptr<DamagePart> mDamage;                            // 0x1410
    std::shared_ptr<Reactions> mReactions;                          // 0x1420
    std::shared_ptr<Tailor> mTailor;                                // 0x1430
    std::shared_ptr<HitColor> mHitColor;                            // 0x1440
    std::shared_ptr<Materials> mMaterials;                          // 0x1450
    char _1460[0x50];
    LoopMotion mRun;                                                // 0x14b0
    LoopMotionClips mRunClips;                                      // 0x1650
    StunMotion mStun;                                               // 0x1680
    char _1860[0x187c - 0x1860];
    float m_187c, m_1880, m_1884, m_1888, m_188c, m_1890;
};
static_assert(__builtin_offsetof(Self, mStun) == 0x1680 && __builtin_offsetof(Self, m_187c) == 0x187c, "");

// family 0x07170c0 _ZN3per6togezo4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Walk", &Self::enterWalk, &Self::runWalk);
    mMachine.set(2, "Discover", &Self::enterDiscover, &Self::runDiscover);
    mMachine.set(3, "Run", &Self::enterRun, &Self::runRun);
    mMachine.set(4, "Rebound", &Self::enterRebound, &Self::runRebound);
    mMachine.set(5, "StunWait", &Self::enterStunWait, &Self::runStunWait, &Self::leaveStunWait);
    mMachine.set(6, "StunEnd", &Self::enterStunEnd, &Self::runStunEnd);
    OBJECT_STATE(7, 0x5a0, "mDamageReactionState")
    OBJECT_STATE(8, 0x400, "mBurnReactionState")
    OBJECT_STATE(9, 0x6f0, "mDeadReactionState")
    OBJECT_STATE(10, 0xa20, "mFallReactionState")
    OBJECT_STATE(11, 0xf80, "mVacuumReactionState")
    OBJECT_STATE(12, 0xf40, "mSuspendReactionState")
    const Scene& scene = currentScene();
    WALK("Togezo:CharCtrlCom", "Togezo", 0.49f, 0.35f, mWalk->setE0(0.49999997f); send(mWalk, 0x91f737c8, mId);)
    std::shared_ptr<File> file = mFile;
    MODEL("Togezo:SklMdlCom", "Togezo")
    nameClips();
    ATTACK("Togezo:AttkColComp", "Togezo:body_attack", 0.6f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("Togezo:DmgColComp", 0.58f, "n_hara", )
    setClips(&mRun, mClips);
    mRunClips.set(mRunStart, mRunLoop, mRunEnd);
    setMotions(&mStun, mClips, nullptr, mStunStart, mStunLoop, nullptr, mStunEnd);
    m_187c = 0; m_1880 = 0; m_1884 = 0; m_1888 = 0; m_188c = 0; m_1890 = 0.1f;
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    COLORS("Togezo:MatAnim", "Togezo:DmgColor")
    makeReaction();
    more();
    ready();
}
}
}
