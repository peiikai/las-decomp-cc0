// The enemy "AnaMonea" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY anamonea
#include "actor/EnemySetUp.h"
#include "engine/FixedString.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    __attribute__((always_inline)) void loadMotions();
    void setReactions();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Attack) X(Damage) X(Stun) X(StunEnd) X(StunEndVibration) X(Burn) X(Dead) X(DeadBowWow) X(DeadBurn) X(End)
#undef X
    void leaveStunEndVibration(unsigned char next);
    States<12> mMachine;                                            // 0x0ff0
    std::shared_ptr<Motion> mMotions[10];                           // 0x12f0
    std::shared_ptr<Model> mModel;                                  // 0x1390
    std::shared_ptr<Clips> mClips;                                  // 0x13a0
    std::shared_ptr<Solid> mSolid;                                  // 0x13b0
    std::shared_ptr<AttackPart> mAttack;                            // 0x13c0
    std::shared_ptr<DamagePart> mDamage;                            // 0x13d0
    std::shared_ptr<DamagePart> mStunDamage;                        // 0x13e0
    std::shared_ptr<Reactions> mReactions;                          // 0x13f0
    std::shared_ptr<Tailor> mTailor;                                // 0x1400
    std::shared_ptr<HitColor> mHitColor;                            // 0x1410
    std::shared_ptr<Materials> mMaterials;                          // 0x1420
    char mSuspend[0x40];                                            // 0x1430: a state that is an object
    LoopMotion mLoop;                                               // 0x1470
    LoopMotionClips mAttackMotions, mStunMotions;                   // 0x1610
    int m_1670;
    int mLeafMaterial, mPistilMaterial;                             // 0x1674
    char _167c[0x16b0 - 0x167c];
    int m_16b0, m_16b4;
    float m_16b8, m_16bc;
};
static_assert(__builtin_offsetof(Self, mMotions) == 0x12f0 && __builtin_offsetof(Self, mSuspend) == 0x1430 && __builtin_offsetof(Self, mAttackMotions) == 0x1610 && __builtin_offsetof(Self, m_16b0) == 0x16b0, "");
extern const char cStunDamage[];                                    // 0x16eee7c
Reaction reactStunned(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;
void damagedStunned(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;
void guardedStunned(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;

void Self::loadMotions() {
    std::shared_ptr<File> file = mFile;
    mClips = makeClips(this, NAME("AnaMonea:SklAnimCom"), mModel);
    static const engine::FixedString<16> cMotions[] = {"wait", "attack_st", "attack_ed", "damage", "damage_fire", "piyo", "piyo_ed", "dead", "dead_bowwow", "dead_fire"};
    for (size_t i = 0; i < 10; i++) {
        MotionSource found = findMotion(file.get(), cMotions[i].mText);
        // not an `if`: the landing pads tell them apart
        found.mMore ? (void)(mMotions[i] = makeMotion(found, mClips->bones())) : (void)0;
    }
}
void Self::setReactions() {
    mReactions = makeReactions(this, NAME("AnaMonea:EnemyReactionCom"), cReactions);
    OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Damage) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum) OFF(Dead)
    mReactions->m_171 = false;
    CALL_THIS
}
// family 0x017ee40 _ZN3per8anamonea4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    mMachine.setOwner(this);
    mMachine.set(0, "mSuspendReactionState", (void*)mSuspend);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(1, Wait) X(2, Attack) X(3, Damage) X(4, Stun) X(5, StunEnd)
    mMachine.set(6, "StunEndVibration", &Self::enterStunEndVibration, &Self::runStunEndVibration, &Self::leaveStunEndVibration);
    X(7, Burn) X(8, Dead) X(9, DeadBowWow) X(10, DeadBurn)
#undef X
    mMachine.set(11, "End", nullptr, &Self::runEnd);
    std::shared_ptr<File> file = mFile;
    ModelSource source = findModel(file.get(), "AnaMonea");
    mModel = insertModel(this, NAME("AnaMonea:SklMdlCom"), nullptr, source, Manager::instance().mWorld);
    const Scene& scene = currentScene();
    {
        CapsuleShape capsule(1.2f, 1.5f);
        mSolid = insertSolid(this, NAME("AnaMonea:Collision"), std::shared_ptr<Before>(firstChild()), scene, capsule, true);
        send(mSolid, 0xd1f73fc8, mId);
        mSolid->setOffset(Vector3f(0, 1.5f, 0));
    }
    ATTACK("AnaMonea:AttkColCom", "AnaMonea:body_attack", 1.5f, "pistil_b", listenHit(mAttack, HIT(hit));)
    DAMAGE("AnaMonea:NrmlDmgColCom", 1.6f, "pistil_b", )
    {
        SphereShape sphere(1.6f);
        DamageParams shapes(SELF_OWNER, cStunDamage, MODEL_BODY);
        shapes.addShape(sphere, "pistil_b");
        mStunDamage = insertDamage(this, NAME("AnaMonea:StunDmgColCom"), std::shared_ptr<Before>(mModel), shapes);
        mStunDamage->setOnHit(REACT(reactStunned));
        listenHurt(mStunDamage, HURT(damagedStunned));
        listenGuarded(mStunDamage, HURT(guardedStunned));
    }
    loadMotions();
    setClips(&mLoop, mClips);
    mAttackMotions.set(mMotions[1], nullptr, mMotions[2]);
    mStunMotions.set(nullptr, mMotions[5], mMotions[6]);
    mLeafMaterial = findMaterial(mModel, "leaf1_low__MI_body");
    mPistilMaterial = findMaterial(mModel, "pistil_low__MI_body");
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    COLORS("AnaMonea:MatAnim", "AnaMonea:DmgColor")
    setReactions();
    m_16b0 = 2; m_16b4 = 2;
    m_16b8 = -0.75f; m_16bc = -0.75f;
    more();
    ready();
}
}
}
