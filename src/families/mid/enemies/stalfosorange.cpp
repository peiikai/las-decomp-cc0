// The enemy "StalfosOrange" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../hand_bones.cpp
#define ENEMY stalfosorange
#include "actor/EnemySetUp.h"
#include "actor/HandBones.h"

namespace per {
namespace ENEMY {
#define ACTS(X) X(Wait) X(Attack) X(AvoidanceStart) X(AvoidanceLoop) X(AvoidanceEnd) X(Standby) X(Run) X(Wake)
struct Property { int mValue; unsigned char mKind; bool isNumber() const { return mKind == 3; } };                              // as in spark.cpp
struct Bones0 { void* _0; const HandBones* mNames; };
struct ModelData { char _0[0x38]; const Bones0** mBones; };
struct ModelInner { char _0[0x10]; ModelData* mData; };
struct ModelShape { char _0[0x60]; ModelInner* mInner; };
struct ModelBody { char _0[0x148]; ModelShape* mShape; };
__attribute__((always_inline)) inline int findName(const HandBones* names, const char* name) { return names ? names->find(name) : -1; }
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void setMode(unsigned char mode) noexcept;                      // 0x06c8420
#define X(S) void enter##S(unsigned char previous); void run##S();
    ACTS(X)
#undef X
    const Property& property(int i) const { return ((const Property*)((const char*)this + 0xbc))[i]; }
    States<19> mMachine;                                            // 0x0ff0
    char _1470[0x14b4 - 0x1470];
    int mAngle;                                                     // 0x14b4
    float m_14b8;
    char _14bc[4];
    std::shared_ptr<Model> mModel;                                  // 0x14c0
    std::shared_ptr<Clips> mClips;                                  // 0x14d0
    std::shared_ptr<Walk> mWalk;                                    // 0x14e0
    std::shared_ptr<AttackPart> mAttack;                            // 0x14f0
    std::shared_ptr<DamagePart> mDamage;                            // 0x1500
    std::shared_ptr<Reactions> mReactions;                          // 0x1510
    std::shared_ptr<Tailor> mTailor;                                // 0x1520
    std::shared_ptr<OwnMaterials> mMaterials;                       // 0x1530
    std::shared_ptr<HitColor> mHitColor;                            // 0x1540
    std::shared_ptr<MaterialClip> mMaterialClip;                    // 0x1550
    std::shared_ptr<Motion> mMotions[14];                           // 0x1560
    char _1640[0x18];
    int mHand;                                                      // 0x1658: the bone "attach_R"
    bool m_165c;
    char _165d[7];
    bool m_1664, m_1665;
    unsigned char m_1666;
};
static_assert(__builtin_offsetof(Self, mModel) == 0x14c0 && __builtin_offsetof(Self, mHand) == 0x1658, "");
extern const char* const cMotions[14];                              // 0x1bad548: "attack" and others

// family 0x06c51a0 _ZN3per13stalfosorange4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    mAngle = 0x038e38e4;
    m_14b8 = 0.5f;
    {
        CapsuleSettings settings(0.49f, 0.7f);
        settings.mContactOffset = 0.01f;
        settings.mStepOffset = 0.01f;
        mWalk = insertWalk(this, NAME("CharaControlCom"), nullptr, scene, settings);
        mWalk->setActorName("StalfosOrange");
        mWalk->setE0(0.49999997f);
        setMode(0);
    }
    {
        MODEL("SkeletalModelCom", "StalfosOrange")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("SwordAttackColComp", "StalfosOrange:body_attack", 0.55f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.54f, "n_hara", )
    for (size_t i = 0; i < 14; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeOwnMaterials(this, NAME("MaterialAnimation"), mModel, 2);
    mHitColor = makeOwnColor(this, NAME("DamageColor"), mMaterials, 0);
    mMaterialClip = makeMaterialClip(findMaterialClip(file.get(), "Stalfoscolor"), mMaterials->place(1));
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(2, "AvoidanceStart", &Self::enterAvoidanceStart, &Self::runAvoidanceStart);
    mMachine.set(3, "AvoidanceLoop", &Self::enterAvoidanceLoop, &Self::runAvoidanceLoop);
    mMachine.set(4, "AvoidanceEnd", &Self::enterAvoidanceEnd, &Self::runAvoidanceEnd);
    mMachine.set(6, "Run", &Self::enterRun, &Self::runRun);
    mMachine.set(5, "Standby", &Self::enterStandby, &Self::runStandby);
    mMachine.set(7, "Wake", &Self::enterWake, &Self::runWake);
    mMachine.set(1, "Attack", &Self::enterAttack, &Self::runAttack);
    REACTION_STATES(8)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(8)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("StalfosOrange"), mClips);
    mHand = findName(((const ModelBody*)mModel.get())->mShape->mInner->mData->mBones[0]->mNames, "attach_R");
    m_165c = false;
    if (property(0).isNumber()) m_165c = property(0).mValue == 1;
    m_1665 = m_165c;
    m_1666 = 5;
    if (property(2).isNumber() && property(2).mValue == 1) m_1666 = 0;
    m_1664 = false;
    if (property(1).isNumber()) {
        m_1664 = property(1).mValue == 1;
        if (m_1664) m_1666 = 0;
    }
    more();
    ready();
}
}
}
