// The enemy "Hidy" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/hidy.cpp
#define ENEMY hidy
#define WALK_NUMBER 205
#define LOAD_NOEXCEPT noexcept
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
#include "actor/EnemyWalkHere.h"
#include "actor/SceneNode.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
extern const char cHurtWhenHidden[];                                // 0x16f197c: other settings for the part that is hurt
void contactHit(const std::weak_ptr<Self>&, const HitInfo&) noexcept;
// Materials that are asked for by kind, and a clip for them.
void makeKindMaterialsInto(NOESCAPE std::shared_ptr<OwnMaterials>* out, Node* parent, NOESCAPE const Name& name, const std::shared_ptr<Model>& model, NOESCAPE const unsigned char& kind);
MAKER std::shared_ptr<OwnMaterials> makeKindMaterials(Node* parent, const Name& name, const std::shared_ptr<Model>& model, const unsigned char& kind) {        // 0x03b48e0
    std::shared_ptr<OwnMaterials> made; beforeClip(); makeKindMaterialsInto(&made, parent, name, model, kind); return made;
}
__attribute__((used)) inline void otherKindMaterials(std::shared_ptr<OwnMaterials>* out, Node* e, const Name& name, const std::shared_ptr<Model>& model, const unsigned char& kind) { *out = makeKindMaterials(e, name, model, kind); }
void playOn(OwnMaterials* materials, int place, MaterialClip* clip, float blend);
MAKER void play(OwnMaterials* materials, int place, std::shared_ptr<MaterialClip> clip, float blend) { beforeClip(); playOn(materials, place, clip.get(), blend); }              // 0x1055830
__attribute__((used)) inline void otherPlay(OwnMaterials* materials, int place, const std::shared_ptr<MaterialClip>& clip, float blend) { play(materials, place, clip, blend); }
void makeColorClipFrom(NOESCAPE std::shared_ptr<MaterialClip>* out, MaterialClipData* data, void* more, MaterialPlace* place);
MAKER std::shared_ptr<MaterialClip> makeColorClip(MaterialSource source, MaterialPlace* place) {                                                             // 0x0fe7170, as makeMaterialClip
    std::shared_ptr<MaterialClip> made; beforeClip(); makeColorClipFrom(&made, source.mObject.get(), source.mMore, place); return made;
}
__attribute__((used)) inline void otherColorClip(std::shared_ptr<MaterialClip>* out, const MaterialSource& source, MaterialPlace* place) { *out = makeColorClip(source, place); }
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
struct MaterialCalls {
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) FOUR(4) FOUR(5) FOUR(6) virtual void a7(); virtual void b7(); virtual void c7();
    virtual MaterialPlace* target();                                // 0xf8
};
struct PlaceCalls { FOUR(0) FOUR(1) FOUR(2) virtual void setTime(float time); };          // 0x60
struct ShownModel { FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4(); virtual void c4(); virtual void show(const char* mesh, bool on); };      // 0x98
#undef FOUR
// The class of this enemy, WalkHere of actor/EnemyWalkHere.h; here it goes in front of the first child, and the check of that child has its own type.
struct CheckedChild : Object {}; struct FirstChild : CheckedChild {};
struct WalkHidy : CharacterControl {
    using Before = FirstChild;
    WalkHidy(const WalkArg& arg, const Scene& scene, const WalkSettings& settings) : CharacterControl(arg, scene, PARAMS_OF(settings)) { mIsActor = true; }
    ~WalkHidy() override {}
    __attribute__((noinline)) static bool isChildOf(const Node* parent, std::shared_ptr<CheckedChild> o) {         // 0x0fa9780, Node::isChild
        return o && static_cast<Node*>(static_cast<Object*>(o.get()))->mParent.lock().get() == sharedFrom<Node>(parent->weak_from()).get();
    }
};
inline std::shared_ptr<CharacterControl> insertWalkBefore(Node* parent, const Name& name, const std::shared_ptr<WalkHidy::Before>& before, const Scene& scene, const WalkSettings& settings) {
    return insertedPart<WalkHidy>(parent, name, before, scene, settings);
}
// What colours the enemy when it is hit; here it is made in the set-up itself.
#define COLOR_NUMBER 206
struct ColorPart : SceneNodeOf<COLOR_NUMBER> { using SceneNodeOf::SceneNodeOf; ~ColorPart(); };
struct ColorHere : ColorPart {                                      // vtable 0x1b5bb50, 0xe0 bytes
    __attribute__((noinline)) ColorHere(const NodeArg<ParentOf<COLOR_NUMBER>>& arg, std::shared_ptr<Materials> materials, int kind = 1, unsigned char state = 0) : ColorPart(arg) { beforeClip(); setUpFor(materials.get(), kind, state); }       // 0x00e5f60
    void setUpFor(Materials* materials, int kind, unsigned char state);
    ~ColorHere();
    char _58[0xe0 - 0x58];
};
__attribute__((used)) inline void otherColorHere(ColorHere* made, const NodeArg<ParentOf<COLOR_NUMBER>>& arg, const std::shared_ptr<Materials>& materials, int kind, unsigned char state) { new (made) ColorHere(arg, materials, kind, state); }
inline std::shared_ptr<ColorPart> addColorHere(Node* parent, const Name& name, const std::shared_ptr<Materials>& materials) { return appendPart<ColorHere>(parent, name, materials, 0); }
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp() noexcept;
    void setUpWalk() noexcept; void setUpModel() noexcept; void setUpDamage() noexcept; void setUpAttack() noexcept; void setUpMotions() noexcept; void setUpStates() noexcept; void setUpReactions() noexcept; void setUpTailor() noexcept;     // the parts of it, inlined
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Begin) X(Escape) X(Turn) X(Move) X(End) X(LookAround)
#undef X
    void leaveWait(unsigned char next); void leaveEnd(unsigned char next);
    std::shared_ptr<Motion> mMotions[5];                            // 0x0ff0
    States<18> mMachine;                                            // 0x1040
    char _states[0x1494 - 0x1040 - sizeof(States<18>)];
    unsigned char mHiding;                                          // 0x1494: 1 and 2 have other settings
    float m_1498;
    char _149c[4];
    Vector3f mTarget;                                               // 0x14a0
    char _14b0[8];
    float m_14b8;
    bool m_14bc;
    char _14bd[0x14d0 - 0x14bd];
    std::shared_ptr<Model> mModel;                                  // 0x14d0
    std::shared_ptr<Clips> mClips;                                  // 0x14e0
    std::shared_ptr<BoneJoint> mJoint;                              // 0x14f0
    std::shared_ptr<Walk> mWalk;                                    // 0x1500
    std::shared_ptr<AttackPart> mAttack;                            // 0x1510
    std::shared_ptr<DamagePart> mDamage;                            // 0x1520
    std::shared_ptr<Reactions> mReactions;                          // 0x1530
    std::shared_ptr<Tailor> mTailor;                                // 0x1540
    std::shared_ptr<OwnMaterials> mMaterials;                       // 0x1550
    std::shared_ptr<HitColor> mHitColor;                            // 0x1560
};
static_assert(__builtin_offsetof(Self, mHitColor) == 0x1560 && __builtin_offsetof(Self, m_14bc) == 0x14bc, "");
extern const char* const cMotions[5];                               // 0x1b80540: "wait" and others

// The game has the parts of the set-up inline, but as functions: only then the temporary objects share their places on the stack.
inline void Self::setUpWalk() noexcept {
    WalkSettings settings(0.54f, 0.1f);
    settings.mContactOffset = 0.01f;
    settings.mStepOffset = 0.01f;
    reinterpret_cast<std::shared_ptr<CharacterControl>&>(mWalk) = insertWalkBefore(this, NAME("CharacterMovementComponent"), std::shared_ptr<WalkHidy::Before>((const std::shared_ptr<WalkHidy::Before>&)firstChild()), currentScene(), settings);
    mWalk->setActorName("Hidy");
    mWalk->setE0(0.49999997f);
    send(mWalk, 0x91f737c8, mId);
}
inline void Self::setUpModel() noexcept {
    ModelSource source = findModel(mFile.get(), "Hidy");
    mModel = prependModel(this, NAME("SkeletalModelComponentHidy"), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationComponent"), mModel);
    mJoint = makeJoint(mModel.get(), "attach_b", Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne);
    mMaterials = makeKindMaterials(this, NAME("MaterialAnimation"), mModel, 2);
    reinterpret_cast<std::shared_ptr<ColorPart>&>(mHitColor) = addColorHere(this, NAME("DamageColor"), (const std::shared_ptr<Materials>&)mMaterials);
    ((ShownModel*)mModel.get())->show("Grass_low__MI_Grass_01", false);
    ((ShownModel*)mModel.get())->show("Rock_low__MI_Rock_01", false);
    ((ShownModel*)mModel.get())->show("SkullStone_low__MI_SkullStone_01", false);
    MaterialSource colors = findMaterialClip(mFile.get(), "Hidy");
    if (colors.mMore) {
        std::shared_ptr<MaterialClip> clip = makeColorClip(colors, ((MaterialCalls*)mMaterials.get())->target());
        play(mMaterials.get(), 1, clip, 0.0f);
        if (MaterialPlace* place = mMaterials->place(1)) ((PlaceCalls*)place)->setTime(0.0f);
    }
}
inline void Self::setUpDamage() noexcept {
    SphereShape sphere(0.6f);
    DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
    shapes.addShape(sphere, "n_hara");
    DamageParams hidden(SELF_OWNER, cHurtWhenHidden, MODEL_BODY);
    hidden.addShape(sphere, "n_hara");
    mDamage = insertDamage(this, NAME("DamageCollisionComponent"), std::shared_ptr<Before>(mModel), shapes);
    mDamage->setOffset(Vector3f(0, 0.6f, 0));
    mDamage->setOnHit(REACT_THIS(reactFor));
    listenHurt(mDamage, HURT_THIS(damagedFor));
    listenGuarded(mDamage, HURT_THIS(guarded));
    if (mHiding == 1 || mHiding == 2) at<const void*>(mDamage.get(), 0x2c0) = cHurtWhenHidden;
}
inline void Self::setUpAttack() noexcept {
    AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
    SphereShape sphere(0.6f);
    shapes.addShape(sphere, "n_hara");
    mAttack = insertAttack(this, NAME("HidyAttackColComp"), std::shared_ptr<Before>(mModel), shapes);
    mAttack->setName("Hidy:body_attack");
    mAttack->setEnabled(true);
    mAttack->setOffset(Vector3f(0, 0.6f, 0));
    std::weak_ptr<Self> self = SELF_POINTER;
    mAttack->setCanHit(TEST(contact));
    listenHit(mAttack, HIT(hit));
}
inline void Self::setUpMotions() noexcept {
    for (size_t i = 0; i < 5; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), cMotions[i]), mClips->bones());
}
inline void Self::setUpStates() noexcept {
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
#define Y(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S, &Self::leave##S);
    Y(0, Wait) X(2, Begin) X(1, Escape) X(3, Turn) X(4, Move) Y(5, End) X(6, LookAround)
#undef X
#undef Y
    REACTION_STATES(7)
    change(&mMachine, 0);
}
inline void Self::setUpReactions() noexcept {
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    ALL_ON(7)
    CALL_THIS
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("Hidy"), mClips);
}
inline void Self::setUpTailor() noexcept {
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
}

// family 0x03aef80 _ZN3per4hidy4Self5setUpEv
__attribute__((used)) void Self::setUp() noexcept {
    setUpWalk();
    setUpModel();
    setUpDamage();
    setUpAttack();
    setUpMotions();
    setUpStates();
    setUpReactions();
    setUpTailor();
    m_1498 = 0;
    m_14b8 = 0;
    mTarget = Vector3f(0, 0, 0);
    m_14bc = true;
}
}
}
