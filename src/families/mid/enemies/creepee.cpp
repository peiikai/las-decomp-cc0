// The enemy "Creepee" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/creepee.cpp
// level: O3
#define ENEMY creepee
#define WALK_NUMBER 210
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
#include "actor/EnemyWalkHere.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
struct FieldObject;                                                 // FieldEntity of lib/actor.h: the type object is made here as well
struct WalkFilter { short mValues[4]; float mSizes[2]; };           // what the walking part meets, a guess
extern const WalkFilter cFilter;                                    // 0x16effc0
void setFilterOf(FieldObject* part, const WalkFilter& filter, unsigned id);
MAKER void setFilter(const std::shared_ptr<FieldObject>& part, const WalkFilter& filter, unsigned id) { beforeClip(); setFilterOf(part.get(), filter, id); }     // 0x0829e50
__attribute__((used)) inline void otherFilter(const std::shared_ptr<FieldObject>& part, const WalkFilter& filter, unsigned id) { setFilter(part, filter, id); }
inline std::shared_ptr<FieldObject> asFieldObject(const std::shared_ptr<Object>& part) {
    const Type& type = TypeOf<FieldObject>::get();
    if (part && part->isKindOf(type)) return reinterpret_cast<const std::shared_ptr<FieldObject>&>(part);
    return {};
}
inline void setFilter(std::shared_ptr<Walk> part, const WalkFilter& filter, unsigned id) { setFilter(asFieldObject(reinterpret_cast<const std::shared_ptr<Object>&>(part)), filter, id); }
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    typedef const std::weak_ptr<Self>& Me;
    void setUpWalk() noexcept; void setUpModel() noexcept; void setUpMaterials() noexcept; void setUpColor() noexcept;     // the parts of it, inlined
    void setUpAttack(Me self) noexcept; void setUpDamage(Me self) noexcept; void setUpStates() noexcept; void setUpTailor(); void setUpReactions(Me self) noexcept; void setUpShotCues(Me self) noexcept; void setUpAvoidCues(Me self) noexcept;
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Move) X(Shot) X(Avoid) X(MagicPowderDead)
#undef X
    void leaveWait(unsigned char next); void leaveMove(unsigned char next); void leaveAvoid(unsigned char next);
    std::shared_ptr<Walk> mWalk;                                    // 0x0ff0
    std::shared_ptr<Model> mModel;                                  // 0x1000
    std::shared_ptr<Clips> mClips;                                  // 0x1010
    std::shared_ptr<Motion> mMotions[3];                            // 0x1020
    std::shared_ptr<Materials> mMaterials;                          // 0x1050
    std::shared_ptr<HitColor> mHitColor;                            // 0x1060
    std::shared_ptr<AttackPart> mAttack;                            // 0x1070
    std::shared_ptr<DamagePart> mDamage;                            // 0x1080
    States<16> mMachine;                                            // 0x1090
    char _states[0x14a0 - 0x1090 - sizeof(States<16>)];
    std::shared_ptr<Tailor> mTailor;                                // 0x14a0
    std::shared_ptr<Reactions> mReactions;                          // 0x14b0
    char _14c0[0x1508 - 0x14c0];
    std::shared_ptr<Joint> mMouth;                                  // 0x1508
    char _1518[8];
    MotionCues mShotCues;                                           // 0x1520
    char _1560[8];
    MotionCues mAvoidCues;                                          // 0x1568
};
static_assert(__builtin_offsetof(Self, mAvoidCues) == 0x1568, "");
void shot(const std::weak_ptr<Self>& self); void sank(const std::weak_ptr<Self>& self); void rose(const std::weak_ptr<Self>& self);

// The game has the parts of the set-up inline, but as functions, as in hidy.cpp.
inline void Self::setUpWalk() noexcept {
    const Scene& scene = currentScene();
    WalkSettings settings(0.52f, 0.25f);
    settings.mContactOffset = 0.01f;
    settings.mStepOffset = 0.01f;
    reinterpret_cast<std::shared_ptr<CharacterControl>&>(mWalk) = insertWalkHere(this, NAME("Creepee:CharaCtrlComp"), scene, settings);
    mWalk->setActorName("Creepee");
    setFilter(mWalk, cFilter, mId);
}
inline void Self::setUpModel() noexcept {
    {
        ModelSource source = findModel(mFile.get(), "Creepee");
        mModel = insertModel(this, NAME("Creepee:SklModelComp"), std::shared_ptr<Before>(firstChild()), source, Manager::instance().mWorld);
        mMouth = makeJoint(mModel.get(), "mouth", Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne);
    }
    mClips = makeClips(this, NAME("Creepee:SklAnimComp"), mModel);
    static const char* const names[] = {"avoid", "shot", "wait_move"};
    Bones* bones = as<std::shared_ptr<Animation>>(mClips)->bones();
    for (size_t i = 0; i < 3; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), names[i]), bones);
}
inline void Self::setUpMaterials() noexcept { mMaterials = makeMaterials(this, NAME("Creepee:MtlAnimComp"), mModel); }
inline void Self::setUpColor() noexcept { mHitColor = makeHitColor(this, NAME("Creepee:DmgClrComp"), mMaterials); }
inline void Self::setUpAttack(Me self) noexcept {
    SphereShape sphere(0.6f);
    AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
    shapes.addShape(sphere, "n_hara");
    mAttack = insertAttack(this, NAME("Creepee:AtkColComp"), std::shared_ptr<Before>(mModel), shapes);
    mAttack->setName("Creepee:body_attack");
    mAttack->setCanHit(TEST(contact));
    listenHit(mAttack, HIT(hit));
}
inline void Self::setUpDamage(Me self) noexcept {
    SphereShape sphere(0.55f);
    DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
    shapes.addShape(sphere, "n_hara");
    mDamage = insertDamage(this, NAME("Creepee:DmgColComp"), std::shared_ptr<Before>(mModel), shapes);
    mDamage->setOnHit(REACT(react));
    listenHurt(mDamage, HURT(damaged));
    listenGuarded(mDamage, HURT(guarded));
}
inline void Self::setUpStates() noexcept {
    mMachine.setOwner(this);
#define Y(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S, &Self::leave##S);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    Y(0, Wait) Y(1, Move) X(2, Shot) Y(3, Avoid) X(4, MagicPowderDead)
#undef X
#undef Y
    REACTION_STATES(5)
}
inline void assign(float& to, const float& value) { to = value; }
inline void Self::setUpTailor() {
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("Creepee:TailorPlayerComp"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
}
inline void Self::setUpReactions(Me self) noexcept {
    setUpTailor();
    mReactions = makeReactions(this, NAME("Creepee:ReactionComp"), cReactions);
    mReactions->m_171 = false;
    assign(mReactions->m_294, 4.0f);
    ALL_ON(5)
    OFF(Stun) OFF(Defense) OFF(Fall) OFF(Vacuum)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Creepee"), mClips);
}

// The frame of the first cue and the 4.0 above are passed by reference: the compiler then keeps them as whole numbers and builds the second from the first.
#define ADD(CUES, FRAME, F) { \
        std::unique_ptr<CallCue> cue(new CallCue()); \
        SET(cue->mFrame, FRAME); \
        cue->setCall(CUE(F)); \
        std::unique_ptr<Cue> made(std::move(cue)); CUES.mCues.push_back(std::move(made)); \
    }
#define SET(TO, VALUE) assign(TO, VALUE)
inline void Self::setUpShotCues(Me self) noexcept {
    mShotCues.setMotion(mClips, mMotions[1]);
    ADD(mShotCues, 10, shot)
}
#undef SET
#define SET(TO, VALUE) TO = VALUE
inline void Self::setUpAvoidCues(Me self) noexcept {
    mAvoidCues.setMotion(mClips, mMotions[0]);
    ADD(mAvoidCues, 10, sank) ADD(mAvoidCues, 30, rose)
}
#undef SET
#undef ADD

// family 0x023fd60 _ZN3per7creepee4Self5setUpEv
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
    setUpShotCues(self);
    setUpAvoidCues(self);
    more();
    ready();
}
}
}
