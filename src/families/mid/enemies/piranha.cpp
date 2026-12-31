// The enemy "Piranha" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/piranha.cpp
// level: O3
#define ENEMY piranha
#define WALK_NUMBER 208
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
#include "actor/EnemyWalkHere.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
struct WaterEvents;                                                 // a listener that hangs under the enemy
void addWaterEventsInto(NOESCAPE std::shared_ptr<WaterEvents>* out, Node* parent, NOESCAPE const Name& name);
MAKER std::shared_ptr<WaterEvents> addWaterEvents(Node* parent, const Name& name) { std::shared_ptr<WaterEvents> made; beforeClip(); addWaterEventsInto(&made, parent, name); return made; }     // 0x035dfc0
__attribute__((used)) inline void otherWaterEvents(std::shared_ptr<WaterEvents>* out, Node* e, const Name& name) { *out = addWaterEvents(e, name); }
struct Pivot : Before {};                                           // the model hangs before it
void insertPivotInto(NOESCAPE std::shared_ptr<Pivot>* out, Node* parent, NOESCAPE const Name& name, Before* before);
MAKER std::shared_ptr<Pivot> insertPivot(Node* parent, const Name& name, const std::shared_ptr<Before>& before) { std::shared_ptr<Pivot> made; beforeClip(); insertPivotInto(&made, parent, name, before.get()); return made; }     // 0x0020d10
__attribute__((used)) inline void otherPivot(std::shared_ptr<Pivot>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before) { *out = insertPivot(e, name, before); }
// The jump is a machine of its own.
struct Jump : TableMachine<Jump, 5> {
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Reset) X(Sign) X(Rise) X(Fall) X(Land)
#undef X
    void set(int i, const char* name, void (Jump::*enter)(unsigned char), void (Jump::*run)()) {
        mSlots[i].enter = enter; mSlots[i].run = run; mSlots[i].leave = nullptr;
        mIsObject.mBytes[0] &= ~(1 << i);
        mNames[i] = name;
    }
    void setUp(const std::weak_ptr<Self>& enemy) noexcept {
        mEnemy = enemy;
        mOwner = this;
        mIsObject.mBytes[0] = 0;
#define X(I, S) set(I, #S, &Jump::enter##S, &Jump::run##S);
        X(0, Reset) X(1, Sign) X(2, Rise) X(3, Fall) X(4, Land)
#undef X
    }
    char _170[8];
    std::weak_ptr<Self> mEnemy;                                     // 0x178
};
static_assert(__builtin_offsetof(Jump, mEnemy) == 0x178, "");
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    typedef const std::weak_ptr<Self>& Me;
    void setUpWalk() noexcept; void setUpPivot() noexcept; void setUpModel() noexcept; void setUpMaterials() noexcept; void setUpColor() noexcept;     // the parts of it, inlined
    void setUpAttack(Me self) noexcept; void setUpDamage(Me self) noexcept; void setUpWaterEvents() noexcept; void setUpStates() noexcept; void setUpTailor(); void setUpReactions(Me self) noexcept;
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Swim) X(Reverse) X(JumpMove) X(Dive)
#undef X
    void leaveSwim(unsigned char next); void leaveReverse(unsigned char next); void leaveJumpMove(unsigned char next); void leaveDive(unsigned char next);
    std::shared_ptr<Walk> mWalk;                                    // 0x0ff0
    std::shared_ptr<Before> mPivot;                                 // 0x1000
    std::shared_ptr<Model> mModel;                                  // 0x1010
    std::shared_ptr<Clips> mClips;                                  // 0x1020
    std::shared_ptr<Motion> mMotions[4];                            // 0x1030
    std::shared_ptr<Materials> mMaterials;                          // 0x1070
    std::shared_ptr<HitColor> mHitColor;                            // 0x1080
    std::shared_ptr<AttackPart> mAttack;                            // 0x1090
    std::shared_ptr<DamagePart> mDamage;                            // 0x10a0
    std::shared_ptr<WaterEvents> mWaterEvents;                      // 0x10b0
    States<15> mMachine;                                            // 0x10c0
    char _states[0x1478 - 0x10c0 - sizeof(States<15>)];
    std::shared_ptr<Tailor> mTailor;                                // 0x1478
    std::shared_ptr<Reactions> mReactions;                          // 0x1488
    char _1498[0x1500 - 0x1498];
    Jump mJump;                                                     // 0x1500
};
static_assert(__builtin_offsetof(Self, mJump) == 0x1500, "");

// The game has the parts of the set-up inline, but as functions, as in hidy.cpp.
inline std::shared_ptr<CharacterControl> insertWalkBefore(Node* parent, const Name& name, const std::shared_ptr<WalkHere::Before>& before, const Scene& scene, const WalkSettings& settings) {
    return insertedPart<WalkHere>(parent, name, before, scene, settings);
}
inline void Self::setUpWalk() noexcept {
    const Scene& scene = currentScene();
    WalkSettings settings(0.59000003f, 0.5f);
    settings.mContactOffset = 0.01f;
    settings.mStepOffset = 0.01f;
    reinterpret_cast<std::shared_ptr<CharacterControl>&>(mWalk) = insertWalkBefore(this, NAME("Piranha:CharaCtrlComp"), nullptr, scene, settings);
    mWalk->setActorName("Piranha");
    send(mWalk, 0x91f737c8, mId);
}
inline void Self::setUpPivot() noexcept { mPivot = insertPivot(this, NAME("Piranha:PivotComp"), std::shared_ptr<Before>(firstChild())); }
inline void Self::setUpModel() noexcept {
    {
        ModelSource source = findModel(mFile.get(), "Piranha");
        mModel = insertModel(this, NAME("Piranha:SklMdlComp"), mPivot, source, Manager::instance().mWorld);
    }
    mClips = makeClips(this, NAME("Piranha:SklAnimComp"), mModel);
    static const char* const names[] = {"dive", "jump", "jump_attack", "wait_move"};
    Bones* bones = as<std::shared_ptr<Animation>>(mClips)->bones();
    for (size_t i = 0; i < 4; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), names[i]), bones);
}
inline void Self::setUpMaterials() noexcept { mMaterials = makeMaterials(this, NAME("Piranha:MtlAnimComp"), mModel); }
inline void Self::setUpColor() noexcept { mHitColor = makeHitColor(this, NAME("Piranha:DmgClrComp"), mMaterials); }
inline void Self::setUpAttack(Me self) noexcept {
    SphereShape sphere(0.52f);
    AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
    shapes.addShape(sphere);
    mAttack = insertAttack(this, NAME("Piranha:AtkColComp"), std::shared_ptr<Before>(mModel), shapes);
    mAttack->setName("Piranha:body_attack");
    mAttack->setOffset(Vector3f(0, 0.68f, 0.1f));
    mAttack->setCanHit(TEST(contact));
    listenHit(mAttack, HIT(hit));
}
inline void Self::setUpDamage(Me self) noexcept {
    SphereShape sphere(0.6f);
    DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
    shapes.addShape(sphere);
    mDamage = insertDamage(this, NAME("Piranha:DmgColComp"), std::shared_ptr<Before>(mModel), shapes);
    mDamage->setOffset(Vector3f(0, 0.68f, 0.1f));
    mDamage->setOnHit(REACT(react));
    listenHurt(mDamage, HURT(damaged));
    listenGuarded(mDamage, HURT(guarded));
}
inline void Self::setUpWaterEvents() noexcept { mWaterEvents = addWaterEvents(this, NAME("Piranha:WaterEventComp")); }
inline void Self::setUpStates() noexcept {
    mMachine.setOwner(this);
#define Y(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S, &Self::leave##S);
    Y(0, Swim) Y(1, Reverse) Y(2, JumpMove) Y(3, Dive)
#undef Y
    REACTION_STATES(4)
}
inline void Self::setUpTailor() {
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("Piranha:TailorPlayerComp"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
}
inline void Self::setUpReactions(Me self) noexcept {
    setUpTailor();
    mReactions = makeReactions(this, NAME("Piranha:ReactionComp"), cReactions);
    ALL_ON(4)
    OFF(Stun) OFF(Defense) OFF(Fall)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Piranha"), mClips);
}

// family 0x05b4080 _ZN3per7piranha4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    setUpWalk();
    setUpPivot();
    setUpModel();
    setUpMaterials();
    setUpColor();
    setUpAttack(self);
    setUpDamage(self);
    setUpWaterEvents();
    setUpStates();
    setUpReactions(self);
    mJump.setUp(self);
    more();
    ready();
}
}
}
