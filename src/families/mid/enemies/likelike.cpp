// The enemy "LikeLike" sets itself up. Names are guesses; the texts are from the game.
// build: lto ../parts/likelike.cpp
#define ENEMY likelike
#define WALK_NUMBER 203
#define INSERTED_PART __attribute__((always_inline)) inline     // the walking part: inlined before the link
#include "actor/EnemyLoadHere.h"
#include "actor/EnemyWalkHere.h"

namespace per {
namespace ENEMY {
EnemyParams* EnemyParams::sInstance;
struct Sizes { float x, y, z; };
struct BoxShape : Shape {                                           // vtable 0x1c50af8
    BoxShape(float x, float y, float z) : Shape(cBox), mBox{cBox, {0, 0, 0}} { mData = &mBox; mBox.mHalf = {x, y, z}; }
    struct Box { int mKind; Sizes mHalf; } mBox;
};
// What tells when something is in reach of the suction.
struct PartInfo;
typedef std::function<void(const PartInfo&)> PartCall;
struct PartCalls { void* _0; Event<void(const PartInfo&)>* mEvent; void listen(const PartCall& call) { mEvent->listen(call); } };
struct SuctionLink { char _0[0x570]; PartCalls mInside; };
struct Suction {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4();
    virtual void receive(const Message& m) noexcept;                // 0x90
    virtual void c4(); virtual void d4(); virtual void setEnabled(bool on) noexcept;        // 0xa8
#undef FOUR
    char _8[0x170 - 8];
    std::shared_ptr<SuctionLink> mLink;                             // 0x170
    std::shared_ptr<SuctionLink> getLink() const { return mLink; }
    PartCalls& inside() const { return getLink()->mInside; }
};
void insertSuctionInto(NOESCAPE std::shared_ptr<Suction>* out, Node* parent, NOESCAPE const Name& name, Before* before, const Scene& scene, const Shape& shape, const ShapePlace& place, NOESCAPE const unsigned char& group, NOESCAPE const unsigned char& layer);
MAKER std::shared_ptr<Suction> insertSuction(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const ShapePlace& place, const unsigned char& group, const unsigned char& layer) {     // 0x04a72d0
    std::shared_ptr<Suction> made; beforeClip(); insertSuctionInto(&made, parent, name, before.get(), scene, shape, place, group, layer); return made;
}
__attribute__((used)) inline void otherSuction(std::shared_ptr<Suction>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const ShapePlace& place, const unsigned char& group, const unsigned char& layer) { *out = insertSuction(e, name, before, scene, shape, place, group, layer); }
inline void send(std::shared_ptr<Suction> part, unsigned kind, unsigned sender) { if (part) part->receive(Message(kind, sender, nullptr)); }
inline void listenInside(const std::shared_ptr<Suction>& part, const PartCall& call) { part->inside().listen(call); }
void inside(const std::weak_ptr<Self>&, const PartInfo&) noexcept;
// The layers of the walking part's first shape.
struct CollisionFilter { unsigned group : 5, layers : 27; };
struct Filter {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) FOUR(4) virtual void a5(); virtual void b5(); virtual void c5(); virtual CollisionFilter get();               // 0xb8
};
struct WalkShape { char _0[0x18]; Filter* mFilter; };
struct WalkShapeRef { WalkShape* mShape; };
struct WalkShapes {
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) FOUR(4) virtual void a5(); virtual void b5(); virtual void c5();
    virtual int count() noexcept;                                   // 0xb8
    virtual WalkShapeRef* shape(int i) noexcept;                       // 0xc0
#undef FOUR
};
typedef int Layers;
inline Layers layersOf(std::shared_ptr<Walk> part) noexcept {
    return part && ((WalkShapes*)part.get())->count() ? ((WalkShapes*)part.get())->shape(0)->mShape->mFilter->get().layers : 0;
}
struct StateInfo;
typedef std::function<void(const StateInfo*)> StateCall;
void burnt(const std::weak_ptr<Self>&) noexcept; void fallen(const std::weak_ptr<Self>&) noexcept; void left(const std::weak_ptr<Self>&) noexcept;
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(EatStart) X(EatLoop) X(Spit) X(Step) X(EatMove) X(EatBomb) X(InstantDeath)
#undef X
#define X(S) void leave##S(unsigned char next);
    X(EatStart) X(EatLoop) X(Spit) X(EatMove)
#undef X
    StateCall& call(int at) { return *(StateCall*)((char*)this + at); }
    States<19> mMachine;                                            // 0x0ff0
    char _states[0x14c0 - 0xff0 - sizeof(States<19>)];
    std::shared_ptr<Model> mModel;                                  // 0x14c0
    std::shared_ptr<Clips> mClips;                                  // 0x14d0
    std::shared_ptr<Walk> mWalk;                                    // 0x14e0
    std::shared_ptr<AttackPart> mAttack;                            // 0x14f0
    std::shared_ptr<DamagePart> mDamage;                            // 0x1500
    std::shared_ptr<Reactions> mReactions;                          // 0x1510
    std::shared_ptr<Suction> mSuction;                              // 0x1520
    std::shared_ptr<Tailor> mTailor;                                // 0x1530
    std::shared_ptr<Materials> mMaterials;                          // 0x1540
    std::shared_ptr<HitColor> mHitColor;                            // 0x1550
    std::shared_ptr<Motion> mMotions[10];                           // 0x1560
    char _1600[0x60];
    Layers mLayers;                                                 // 0x1660
};
static_assert(__builtin_offsetof(Self, mMotions) == 0x1560, "");
extern const char* const cMotions[10];                              // 0x1b8e238: "damage" and others

// family 0x04a25e0 _ZN3per8likelike4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK_HERE("CharaControlCom", "LikeLike", 0.44f, 0.7f, send(mWalk, 0x91f737c8, mId);)
    mLayers = layersOf(mWalk);
    {
    ModelSource source = findModel(file.get(), "LikeLike");
    mModel = insertModel(this, NAME("SkeletalModelCom"), std::shared_ptr<Before>(firstChild()), source, Manager::instance().mWorld);
    mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "LikeLike:body_attack", 0.85f, "body", listenHit(mAttack, HIT(hit));)
    DAMAGE("DamageColComp", 0.7f, "body", )
    {
        ShapePlace place;
        place.mRotation = nn::util::Quaternion::ConstantIdentity;
        place.mScale = Vector3f::ConstantOne;
        place.mOffset = Vector3f(0, 1.5f, 0);
        const BoxShape box(0.4f, 0.4f, 0.4f);
        mSuction = insertSuction(this, NAME("SuctionColComp"), std::shared_ptr<Before>(mModel), scene, box, place, 1, 4);
        mSuction->setEnabled(true);
        listenInside(mSuction, [self](const PartInfo& info) { inside(self, info); });
        send(mSuction, 0x80000001, mId);
    }
    for (size_t i = 0; i < 10; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
#define Y(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S, &Self::leave##S);
    X(0, Wait) Y(1, EatStart) Y(2, EatLoop) Y(3, Spit) X(4, Step) Y(5, EatMove) X(6, EatBomb) X(7, InstantDeath)
#undef X
#undef Y
    REACTION_STATES(8)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    ALL_ON(8)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadHere(this, NAME("LikeLike"), mClips);
    call(0x840) = [self](const StateInfo*) { burnt(self); };
    call(0x560) = [self](const StateInfo*) { fallen(self); };
    call(0xfb0) = [self](const StateInfo*) { left(self); };
    more();
    ready();
}
}
}
