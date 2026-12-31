// The enemy "Spark" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY spark
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
bool isDone(struct Done* what, long index) noexcept;                // 0x0023490
void remove(Node* thing);                                           // 0x0fac040

// What moves the spark along the walls ("SparkMoveCom").
struct MoveParams { std::shared_ptr<EnemyBase> mOwner; unsigned char mA = 1, mB = 0; float mSpeed = 0; };
struct Move {}; struct WallMove : Move {}; struct LineMove : Move {};
void insertWallMoveInto(NOESCAPE std::shared_ptr<WallMove>* out, Node* parent, NOESCAPE const Name& name, Before* before, Node* owner, unsigned char a, unsigned char b, float speed);
MAKER std::shared_ptr<WallMove> insertWallMove(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const MoveParams& params) {            // 0x06b2fa0
    std::shared_ptr<WallMove> made; beforeClip(); insertWallMoveInto(&made, parent, name, before.get(), params.mOwner.get(), params.mA, params.mB, params.mSpeed); return made;
}
void insertLineMoveInto(NOESCAPE std::shared_ptr<LineMove>* out, Node* parent, NOESCAPE const Name& name, Before* before, Node* owner, unsigned char a, unsigned char b, float speed);
MAKER std::shared_ptr<LineMove> insertLineMove(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const MoveParams& params) {            // 0x06b32d0
    std::shared_ptr<LineMove> made; beforeClip(); insertLineMoveInto(&made, parent, name, before.get(), params.mOwner.get(), params.mA, params.mB, params.mSpeed); return made;
}
__attribute__((used)) inline void otherMoves(std::shared_ptr<Move>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const MoveParams& params) {
    out[0] = insertWallMove(e, name, before, params); out[1] = insertLineMove(e, name, before, params);
}

struct Property { int mValue; unsigned char mKind; int number() const { return mKind == 3 ? mValue : 0; } float real() const { return (mKind | 1) == 3 ? *(const float*)&mValue : 0; } };

static const char* const cFront[] = {"wait", "dead"};
static const char* const cSide[] = {"wait_side", "dead_side"};

struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    bool isSide() noexcept;                                         // 0x06b3d10
    const Property& property(int i) const { return ((const Property*)((const char*)this + 0xbc))[i]; }
    void enterWait(unsigned char previous); void runWait(); void enterDead(unsigned char previous); void runDead();
    States<13> mMachine;                                            // 0x0ff0
    std::shared_ptr<Move> mMove;                                    // 0x1320
    std::shared_ptr<Model> mModel;                                  // 0x1330
    std::shared_ptr<Clips> mClips;                                  // 0x1340
    std::shared_ptr<AttackPart> mAttack;                            // 0x1350
    std::shared_ptr<DamagePart> mDamage;                            // 0x1360
    std::shared_ptr<Reactions> mReactions;                          // 0x1370
    std::shared_ptr<Tailor> mTailor;                                // 0x1380
    std::shared_ptr<Materials> mMaterials;                          // 0x1390
    std::shared_ptr<HitColor> mHitColor;                            // 0x13a0
    std::shared_ptr<Motion> mMotions[2];                            // 0x13b0
};
static_assert(__builtin_offsetof(Self, mMotions) == 0x13b0, "");

// family 0x06afd80 _ZN3per5spark4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    if (isDone(at<Done*>(this, 0x250), 0)) { remove(this); return; }
    unsigned char a = property(0).number(), b = property(1).number(), kind = property(2).number();
    float speed = property(3).real();
    {
        MoveParams params;
        params.mOwner = SELF_POINTER;
        params.mA = a; params.mB = b; params.mSpeed = speed;
        switch (kind) {
        case 0: mMove = insertWallMove(this, NAME("SparkMoveCom"), nullptr, params); break;
        case 1: mMove = insertLineMove(this, NAME("SparkMoveCom"), nullptr, params); break;
        default: mMove = insertWallMove(this, NAME("SparkMoveCom"), nullptr, params); break;
        }
    }
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    {
        MODEL("SkeletalModelCom", "Spark")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "Spark:body_attack", 0.55f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.5f, "n_hara", )
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "LinkageDead", &Self::enterDead, &Self::runDead);
    REACTION_STATES(2)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    const char* const* names = cFront;
    if (isSide()) names = cSide;
    for (int i = 0; i < 2; i++) mMotions[i] = makeMotion(findMotion(file.get(), names[i]), mClips->bones());
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->mStates[0x11] = 0;
    ALL_ON(2)
    CALL_SELF
    OFF(Brace) OFF(Damage) OFF(Defense)
    if (property(4).mKind == 3 && property(4).mValue == 1) OFF(Suspend)
    BODY_STATES(mMotions[1])
    more();
    ready();
}
}
}
