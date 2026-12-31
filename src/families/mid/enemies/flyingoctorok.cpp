// The enemy "FlyingOctorok" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/flyingoctorok.cpp ../mouth_bones.cpp
#define ENEMY flyingoctorok
#define WALK_NUMBER 202
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
#include "actor/EnemyWalkHere.h"
#include "actor/MouthBones.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
struct Bones0 { void* _0; const MouthBones* mNames; };
struct ModelData { char _0[0x38]; const Bones0** mBones; };
struct ModelInner { char _0[0x10]; ModelData* mData; };
struct ModelShape { char _0[0x60]; ModelInner* mInner; };
struct ModelBody { char _0[0x148]; ModelShape* mShape; };
__attribute__((always_inline)) inline int findName(const MouthBones* names, const char* name) { return names ? names->find(name) : -1; }
struct Range { float mFrom, mTo; };
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Walk) X(Chase) X(Turn) X(Attack) X(Jump) X(WaitDefenseless)
#undef X
    void leaveTurn(unsigned char next);
    States<18> mMachine;                                            // 0x0ff0
    char _1440[8];
    std::shared_ptr<Reactions> mReactions;                          // 0x1448
    std::shared_ptr<Model> mModel;                                  // 0x1458
    std::shared_ptr<Clips> mClips;                                  // 0x1468
    std::shared_ptr<Motion> mMotions[6];                            // 0x1478
    std::shared_ptr<Walk> mWalk;                                    // 0x14d8
    std::shared_ptr<AttackPart> mAttack;                            // 0x14e8
    std::shared_ptr<DamagePart> mDamage;                            // 0x14f8
    std::shared_ptr<Tailor> mTailor;                                // 0x1508
    std::shared_ptr<HitColor> mHitColor;                            // 0x1518
    std::shared_ptr<Materials> mMaterials;                          // 0x1528
    char _1538[0x1590 - 0x1538];
    int mMouth;                                                     // 0x1590: the number of a bone
    alignas(16) StunMotion mStun;                                   // 0x15a0
    char _1780[0x1c];
    Range mRanges[3];                                               // 0x179c
};
static_assert(__builtin_offsetof(Self, mMachine) == 0xff0 && __builtin_offsetof(Self, mReactions) == 0x1448 && __builtin_offsetof(Self, mMouth) == 0x1590 && __builtin_offsetof(Self, mRanges) == 0x179c, "");
extern const char* const cMotions[6];                               // 0x1b7a9e0: "attack_st" and others

// family 0x034cea0 _ZN3per13flyingoctorok4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    const Scene& scene = currentScene();
    WALK_HERE("CharaControlCom", "FlyingOctorok", 0.49f, 0.35f, send(mWalk, 0x91f737c8, mId);)
    std::shared_ptr<File> file = mFile;
    ModelSource source = findModel(file.get(), "FlyingOctorok");
    mModel = prependModel(this, NAME("SkeletalModelCom"), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    mMouth = findName(((const ModelBody*)mModel.get())->mShape->mInner->mData->mBones[0]->mNames, "mouth");
    for (size_t i = 0; i < 6; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    ATTACK("AttackColComp", "EnemyFlyingOctorok:body_attack", 0.65f, "head", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.63f, "head", )
    setMotions(&mStun, mClips, nullptr, nullptr, mMotions[4], nullptr, mMotions[5]);
    mRanges[0] = {0, 0};
    mRanges[1] = {0.1f, 0};
    mRanges[2] = {0.1f, 0};
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(0, Wait) X(1, Walk) X(2, Chase)
    mMachine.set(3, "Turn", &Self::enterTurn, &Self::runTurn, &Self::leaveTurn);
    X(4, Attack) X(5, Jump) X(6, WaitDefenseless)
#undef X
    REACTION_STATES(7)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    ALL_ON(7)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("FlyingOctorok"), mClips);
    more();
    ready();
}
}
}
