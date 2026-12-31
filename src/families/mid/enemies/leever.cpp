// The enemy "Leever" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/leever.cpp
// level: O3
#define ENEMY leever
#define WALK_NUMBER 207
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
    void setUpAttack(Me self) noexcept; void setUpDamage(Me self) noexcept; void setUpStates() noexcept; void setUpTailor() noexcept; void setUpReactions(Me self) noexcept;
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Pop) X(Move) X(Depop)
#undef X
    void leaveDepop(unsigned char next);
    std::shared_ptr<Walk> mWalk;                                    // 0x0ff0
    std::shared_ptr<Model> mModel;                                  // 0x1000
    std::shared_ptr<Clips> mClips;                                  // 0x1010
    std::shared_ptr<Motion> mMotions[4];                            // 0x1020
    std::shared_ptr<Materials> mMaterials;                          // 0x1060
    std::shared_ptr<HitColor> mHitColor;                            // 0x1070
    std::shared_ptr<AttackPart> mAttack;                            // 0x1080
    std::shared_ptr<DamagePart> mDamage;                            // 0x1090
    States<15> mMachine;                                            // 0x10a0
    char _states[0x1450 - 0x10a0 - sizeof(States<15>)];
    std::shared_ptr<Tailor> mTailor;                                // 0x1450
    std::shared_ptr<Reactions> mReactions;                          // 0x1460
};
static_assert(__builtin_offsetof(Self, mReactions) == 0x1460, "");

// The game has the parts of the set-up inline, but as functions, as in hidy.cpp.
inline std::shared_ptr<CharacterControl> insertWalkBefore(Node* parent, const Name& name, const std::shared_ptr<WalkHere::Before>& before, const Scene& scene, const WalkSettings& settings) {
    return insertedPart<WalkHere>(parent, name, before, scene, settings);
}
inline void Self::setUpWalk() noexcept {
    const Scene& scene = currentScene();
    WalkSettings settings(0.59000003f, 0.3f);
    settings.mContactOffset = 0.01f;
    settings.mStepOffset = 0.01f;
    reinterpret_cast<std::shared_ptr<CharacterControl>&>(mWalk) = insertWalkBefore(this, NAME("Leever:CharaCtrlComp"), nullptr, scene, settings);
    mWalk->setActorName("Leever");
    send(mWalk, 0x91f737c8, mId);
}
inline void Self::setUpModel() noexcept {
    {
        ModelSource source = findModel(mFile.get(), "Leever");
        mModel = prependModel(this, NAME("Leever:SklMdlComp"), source, Manager::instance().mWorld);
    }
    mClips = makeClips(this, NAME("Leever:SklAnimComp"), mModel);
    static const char* const names[] = {"depop", "pop", "under_wait", "wait_move"};
    Bones* bones = as<std::shared_ptr<Animation>>(mClips)->bones();
    for (size_t i = 0; i < 4; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), names[i]), bones);
}
inline void Self::setUpMaterials() noexcept { mMaterials = makeMaterials(this, NAME("Leever:MtlAnimComp"), mModel); }
inline void Self::setUpColor() noexcept { mHitColor = makeHitColor(this, NAME("Leever:DmgClrComp"), mMaterials); }
inline void Self::setUpAttack(Me self) noexcept {
    SphereShape sphere(0.7f);
    AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
    shapes.addShape(sphere, "spine_b");
    mAttack = insertAttack(this, NAME("Leever:AtkColComp"), std::shared_ptr<Before>(mModel), shapes);
    mAttack->setName("Leever:body_attack");
    mAttack->setCanHit(TEST(contact));
    listenHit(mAttack, HIT(hit));
}
inline void Self::setUpDamage(Me self) noexcept { DAMAGE("Leever:DmgColComp", 0.8f, "spine_b", ) }
inline void Self::setUpStates() noexcept {
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
#define Y(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S, &Self::leave##S);
    X(0, Wait) X(1, Pop) X(2, Move) Y(3, Depop)
#undef X
#undef Y
    REACTION_STATES(4)
}
inline void Self::setUpTailor() noexcept {
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("Leever:TailorPlayerComp"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
}
inline void Self::setUpReactions(Me self) noexcept {
    mReactions = makeReactions(this, NAME("Leever:ReactionComp"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(4)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Leever"), mClips);
}

// family 0x04984c0 _ZN3per6leever4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    setUpWalk();
    setUpModel();
    setUpMaterials();
    setUpColor();
    setUpAttack(self);
    setUpDamage(self);
    setUpStates();
    setUpTailor();
    setUpReactions(self);
    more();
    ready();
}
}
}
