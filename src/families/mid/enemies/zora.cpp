// The enemy "Zora" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/zora.cpp
// level: O3
#define ENEMY zora
#define WALK_NUMBER 209
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
#include "actor/EnemyWalkHere.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    typedef const std::weak_ptr<Self>& Me;
    void setUpWalk() noexcept; void setUpModel() noexcept; void setUpMaterials() noexcept; void setUpColor() noexcept;     // the parts of it, inlined
    void setUpAttack(Me self) noexcept; void setUpDamage(Me self) noexcept; void setUpStates() noexcept; void setUpTailor(); void setUpReactions(Me self) noexcept; void setUpCues(Me self) noexcept;
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Hide) X(Pop) X(Turn) X(Attack) X(Wait) X(Depop)
#undef X
    void leavePop(unsigned char next); void leaveTurn(unsigned char next); void leaveAttack(unsigned char next); void leaveWait(unsigned char next);
    std::shared_ptr<Walk> mWalk;                                    // 0x0ff0
    std::shared_ptr<Model> mModel;                                  // 0x1000
    std::shared_ptr<Joint> mMouth;                                  // 0x1010
    std::shared_ptr<Clips> mClips;                                  // 0x1020
    std::shared_ptr<Motion> mMotions[6];                            // 0x1030
    std::shared_ptr<Materials> mMaterials;                          // 0x1090
    std::shared_ptr<HitColor> mHitColor;                            // 0x10a0
    std::shared_ptr<AttackPart> mAttack;                            // 0x10b0
    std::shared_ptr<DamagePart> mDamage;                            // 0x10c0
    States<17> mMachine;                                            // 0x10d0
    char _states[0x14f0 - 0x10d0 - sizeof(States<17>)];
    std::shared_ptr<Tailor> mTailor;                                // 0x14f0
    std::shared_ptr<Reactions> mReactions;                          // 0x1500
    char _1510[8];
    MotionCues mAttackCues;                                         // 0x1518
    char _1558[0x15b0 - 0x1518 - sizeof(MotionCues)];
    unsigned mFrames;                                               // 0x15b0: of the fourth motion
    char _15b4[4];
    int mHeight;                                                    // 0x15b8: a guess; the bits of a float
};
static_assert(__builtin_offsetof(Self, mHeight) == 0x15b8, "");
struct MotionLength { char _0[8]; float mFrames; };
struct MotionTimes { char _0[8]; MotionLength* mLength; };
inline unsigned framesOf(const std::shared_ptr<Motion>& motion) { unsigned frames = (*(MotionTimes**)motion.get())->mLength->mFrames + 0.5f; return frames ? frames : 1; }
void bit(const std::weak_ptr<Self>& self); void shot(const std::weak_ptr<Self>& self); void closed(const std::weak_ptr<Self>& self);

// The game has the parts of the set-up inline, but as functions, as in hidy.cpp.
inline std::shared_ptr<CharacterControl> insertWalkBefore(Node* parent, const Name& name, const std::shared_ptr<WalkHere::Before>& before, const Scene& scene, const WalkSettings& settings) {
    return insertedPart<WalkHere>(parent, name, before, scene, settings);
}
inline void Self::setUpWalk() noexcept {
    const Scene& scene = currentScene();
    WalkSettings settings(0.49f, 0.3f);
    settings.mContactOffset = 0.01f;
    settings.mStepOffset = 0.01f;
    reinterpret_cast<std::shared_ptr<CharacterControl>&>(mWalk) = insertWalkBefore(this, NAME("Zora:CharaCntlComp"), nullptr, scene, settings);
    mWalk->setActorName("Zora");
    send(mWalk, 0x91f737c8, mId);
}
inline void Self::setUpModel() noexcept {
    {
        ModelSource source = findModel(mFile.get(), "Zora");
        mModel = prependModel(this, NAME("Zora:SklMdlComp"), source, Manager::instance().mWorld);
        mMouth = makeJoint(mModel.get(), "mouth", Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne);
    }
    mClips = makeClips(this, NAME("Zora:SklAnimComp"), mModel);
    static const char* const names[] = {"wait", "water_dive", "water_fire", "water_turn", "water_up", "water_wait"};
    Bones* bones = as<std::shared_ptr<Animation>>(mClips)->bones();
    for (size_t i = 0; i < 6; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), names[i]), bones);
    mFrames = framesOf(mMotions[3]);
}
inline void Self::setUpMaterials() noexcept { mMaterials = makeMaterials(this, NAME("Zora:MtlAnimComp"), mModel); }
inline void Self::setUpColor() noexcept { mHitColor = makeHitColor(this, NAME("Zora:DmgClrComp"), mMaterials); }
inline void Self::setUpAttack(Me self) noexcept {
    SphereShape sphere(0.7f);
    AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
    shapes.addShape(sphere, "spine_b");
    mAttack = insertAttack(this, NAME("Zora:AtkColComp"), std::shared_ptr<Before>(mModel), shapes);
    mAttack->setName("Zora:body_attack");
    mAttack->setCanHit(TEST(contact));
    listenHit(mAttack, HIT(hit));
}
inline void Self::setUpDamage(Me self) noexcept {
    SphereShape sphere(0.8f);
    DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
    shapes.addShape(sphere, "spine_b");
    mDamage = insertDamage(this, NAME("Zora:DmgColComp"), std::shared_ptr<Before>(mModel), shapes);
    mDamage->setOnHit(REACT(react));
    listenHurt(mDamage, HURT(damaged));
    listenGuarded(mDamage, HURT(guarded));
}
inline void Self::setUpStates() noexcept {
    mMachine.setOwner(this);
#define Y(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S, &Self::leave##S);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(0, Hide) Y(1, Pop) Y(2, Turn) Y(3, Attack) Y(4, Wait) X(5, Depop)
#undef X
#undef Y
    REACTION_STATES(6)
}
inline void Self::setUpTailor() {
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("Zora:TailorPlayerComp"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
}
inline void Self::setUpReactions(Me self) noexcept {
    setUpTailor();
    mReactions = makeReactions(this, NAME("Zora:ReactionComp"), cReactions);
    mReactions->m_171 = false;
    mReactions->m_294 = 3.5f;
    ALL_ON(6)
    OFF(Stun) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Zora"), mClips);
}

inline void Self::setUpCues(Me self) noexcept {
    mAttackCues.setMotion(mClips, mMotions[2]);
#define ADD(FRAME, F) { \
        std::unique_ptr<CallCue> cue(new CallCue()); \
        cue->mFrame = FRAME; \
        cue->setCall(CUE(F)); \
        std::unique_ptr<Cue> made(std::move(cue)); mAttackCues.mCues.push_back(std::move(made)); \
    }
    ADD(13, bit) ADD(28, shot) ADD(36, closed)
#undef ADD
}

// family 0x07ae6f0 _ZN3per4zora4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    setUpWalk();
    setUpModel();
    setUpMaterials();
    setUpColor();
    setUpAttack(self);
    setUpDamage(self);
    setUpStates();
    setUpReactions(self);
    setUpCues(self);
    mHeight = (mItemKind | 1) == 3 ? mItem : (int)0xbf800000;
    more();
    ready();
}
}
}
