// The enemy "BombKnuckle" sets itself up. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY bombknuckle
#include "actor/EnemySetUp.h"
#include "engine/FixedString.h"

namespace per {
namespace ENEMY {
struct Done;
bool isDone(Done* what, long index) noexcept;                       // 0x0023490
void remove(Object* object) noexcept;                               // 0x0fac040

// The points on the map that belong to the enemy.
struct Point { float x, y, z; };
struct Spot { Point mAt; char _c[0x2c - 0xc]; unsigned short mCount; unsigned short _2e; unsigned short mPoints[6]; };
struct Map {
    virtual void v0(); virtual void v8(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual const Spot* getSpot(int index) const;                   // 0x38
    virtual void v40();
    virtual const Point* getPoint(int index) const;                 // 0x48
};
struct Way {
    char _0[0x18];
    int mIndex;                                                     // 0x18
    Map* mMap;                                                      // 0x20
    const Spot& spot() const { return *mMap->getSpot(mIndex); }
    const Point& point(size_t i) const { const int id = spot().mPoints[i]; return *mMap->getPoint(id); }
};
struct Skeleton;                                                    // the model again, by another name
struct Hand {                                                       // follows a bone of the model
    virtual ~Hand();
    std::shared_ptr<Skeleton> mModel;                               // 0x8
    char _18[0x168 - 0x18];
    void findBone(const char* name);
    __attribute__((noinline, used)) void setUp(std::shared_ptr<Skeleton> model, const char* bone);
};
void Hand::setUp(std::shared_ptr<Skeleton> model, const char* bone) { mModel = model; findBone(bone); }       // 0x0fd4580


struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    __attribute__((always_inline)) void loadMotions();                         // both inlined
    void setReactions();
    __attribute__((always_inline)) bool readPoints();                                              // inlined
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Restart) X(DepopWait) X(Pop) X(Depop) X(FluctuationDepop) X(BombThrow) X(Damage) X(Dead) X(End)
#undef X
    States<11> mMachine;                                            // 0x0ff0
    std::shared_ptr<Motion> mMotions[12];                           // 0x12b0
    Vector3f mPoints[6];                                            // 0x1370
    std::shared_ptr<Model> mModel;                                  // 0x13d0
    std::shared_ptr<Clips> mClips;                                  // 0x13e0
    std::shared_ptr<AttackPart> mAttack;                            // 0x13f0
    std::shared_ptr<DamagePart> mDamage;                            // 0x1400
    std::shared_ptr<Reactions> mReactions;                          // 0x1410
    std::shared_ptr<Tailor> mTailor;                                // 0x1420
    std::shared_ptr<HitColor> mHitColor;                            // 0x1430
    std::shared_ptr<Materials> mMaterials;                          // 0x1440
    char mSuspend[0x14d1 - 0x1450];                                 // 0x1450: a state that is an object
    bool m_14d1, m_14d2;
    char _14d3[0x14f0 - 0x14d3];
    Hand mHand;                                                     // 0x14f0
    MotionCues mThrowCues;                                          // 0x1658
};
static_assert(__builtin_offsetof(Self, mMotions) == 0x12b0 && __builtin_offsetof(Self, mModel) == 0x13d0 && __builtin_offsetof(Self, mThrowCues) == 0x1658, "");
void threw(const std::weak_ptr<Self>& self);

void Self::loadMotions() {
    std::shared_ptr<File> file = mFile;
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    static const engine::FixedString<20> cMotions[] = {"wait", "fluctuation_pop", "fluctuation_depop", "depop", "depop_wait", "bomb_pop", "bomb_wait", "bomb_throw",
        "bomb_depop", "bomb_damage", "damage", "dead"};
    for (size_t i = 0; i < 12; i++) {
        MotionSource found = findMotion(file.get(), cMotions[i].mText);
        found.mMore ? (void)(mMotions[i] = makeMotion(found, mClips->bones())) : (void)0;
    }
}
void Self::setReactions() {
    mReactions = makeReactions(this, NAME("BombKnck:EnemyReactionCom"), cReactions);
    mReactions->m_171 = false;
    ON(Suspend, 10)
    OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Damage) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum) OFF(Dead)
    CALL_THIS
}
bool Self::readPoints() {
    if (isDone(at<Done*>(this, 0x250), 0)) return false;
    const std::vector<Way*>& ways = at<std::vector<Way*>>(this, 0x118);
    if (ways.size() == 0) return false;
    const Way* way = ways.front();
    const Point& start = way->spot().mAt;
    const unsigned count = way->spot().mCount;
    const size_t used = std::min<size_t>(count, 6);
    if (used == 0) return false;
    for (size_t i = 0; i < used; i++) {
        const Point& point = way->point(i);
        mPoints[i] = Vector3f(start.x + point.x, start.y + point.y, start.z + point.z);
    }
    if (count < 6) return false;
    return true;
}

// family 0x01d4540 _ZN3per11bombknuckle4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    if (!readPoints()) { remove(this); return; }
    std::weak_ptr<Self> self = SELF_POINTER;
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(0, Wait) X(1, Restart) X(2, DepopWait) X(3, Pop) X(4, Depop) X(5, FluctuationDepop) X(6, BombThrow) X(7, Damage) X(8, Dead)
#undef X
    mMachine.set(9, "End", nullptr, &Self::runEnd);
    mMachine.set(10, "mSuspendReactionState", (void*)mSuspend);
    m_14d1 = false;
    m_14d2 = false;
    std::shared_ptr<File> file = mFile;
    ModelSource source = findModel(file.get(), "BombKnuckle");
    mModel = insertModel(this, NAME("BombKnck:SklMdlCom"), std::shared_ptr<Before>(firstChild()), source, Manager::instance().mWorld);
    loadMotions();
    ATTACK("BombKnck:AttkColCom", "BombKnuckle:body_attack", 0.6f, "n_hara", listenHit(mAttack, HIT(hit));)
    {
        DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
        SphereShape sphere(0.5f);
        const ShapePlace place = {Vector3f(0, 0.5f, 0), nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne};
        shapes.addShape(sphere, "n_hara", place);
        mDamage = insertDamage(this, NAME("BombKnck:DmgColCom"), std::shared_ptr<Before>(mModel), shapes);
        mDamage->setOnHit(REACT(react));
        listenHurt(mDamage, HURT(damaged));
        listenGuarded(mDamage, HURT(guarded));
    }
    {
        mThrowCues.setMotion(mClips, mMotions[7]);
        std::unique_ptr<CallCue> cue(new CallCue(11));
        cue->setCall(CUE(threw));
        mThrowCues.mCues.push_back(std::move(cue));
    }
    mHand.setUp(as<std::shared_ptr<Skeleton>>(mModel), "attach_L");
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    COLORS("BombKnck:MatAnim", "BombKnck:DmgColor")
    setReactions();
    more();
    ready();
}
}
}
