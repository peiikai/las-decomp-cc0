// Three enemies that walk (Mimic, Heiho, Pawn) set themselves up: states, the capsule that moves them, model, clips, the parts that hurt and that are hurt,
// the part that dresses the player, colours. Names are guesses; the texts are from the game.
// build: lto movers_inserted.cpp parts_inserted.cpp
#include "actor/ModelParts.h"
#include "actor/HitColor.h"
#include "actor/StateTable.h"
#include "lib/damage.h"

struct HitInfo; struct HitSource;                // what the callbacks get, not known
struct Reaction { unsigned char kind = 3, detail = 0; };

namespace per {
using nn::util::Vector3f;
struct Setup;                                                       // parts_inserted.cpp: what the constructors get
template <int N, int cSize> struct InsertedPart : PartOf<N> {
    InsertedPart(const NodeArg<ParentOf<N>>& arg, const Setup& setup);
    virtual ~InsertedPart();
    char _88[cSize - 0x88];
};
struct WalkerAnimation : Animation {};                              // the same classes, with run counts of their own
struct WalkerFile : Archive {};
typedef InsertedPart<101, 0xf140> AttackPart;                       // insertPart is 0x0043220
typedef InsertedPart<102, 0x4b0> DamagePart;                        // 0x00869f0
typedef std::function<void(unsigned short, const HitInfo&, const HitSource&)> HitCall;
typedef std::function<void(const HitInfo&, const HitSource&)> HurtCall;
struct AttackCalls : Node {                                         // as in hooker_parts.cpp
    virtual void setName(const char* name) noexcept;                // 0x80
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;                      // 0xa8
    char _88[0xf088 - 0x88];
    std::shared_ptr<Event<void(unsigned short, const HitInfo&, const HitSource&)>> mHit;  // 0xf088
    char _f098[0xf0d0 - 0xf098];
    std::function<bool(const HitInfo&)> mCanHit;                    // 0xf0d0
    void setCanHit(std::function<bool(const HitInfo&)> call) { mCanHit = call; }
};
struct DamageCalls : Node {
    char _88[0x330 - 0x88];
    std::function<Reaction(const HitInfo&, const HitSource&)> mOnHit;                    // 0x330
    char _360[0x10];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mHurt;                // 0x370
    char _380[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mGuarded;             // 0x3c8
    char _3d8[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mTouched;             // 0x420
    void setOnHit(std::function<Reaction(const HitInfo&, const HitSource&)> call) { mOnHit = call; }
};
template <class T, class U> inline const T& as(const U& value) { return reinterpret_cast<const T&>(value); }

// The capsule with which an enemy moves.
struct PhysicsWorld { char _0[0x38]; char mScene; };
extern std::weak_ptr<PhysicsWorld> gPhysicsWorld;                   // 0x1ccf6b0
extern char gNoScene;                                               // 0x1ccf6c8: used while there is no world
struct Scene;
inline const Scene& currentScene() {
    auto world = gPhysicsWorld.lock();
    if (!world) return *(const Scene*)&gNoScene;
    return *(const Scene*)&world->mScene;
}
struct ShapeData { virtual ~ShapeData() {} int mKind; ShapeData(int kind) : mKind(kind) {} };
struct RoundData : ShapeData {                                      // the measures stand in a base class: they are stored before the vtable
    RoundData(float radius, float half) : ShapeData(1), mRadius(radius), mHalf(half) {}
    float mRadius, mHalf;                                           // 0xc, 0x10
};
struct CapsuleData : RoundData { CapsuleData(float radius, float half) : RoundData(radius, half) {} };                 // vtable 0x1bc22f0
struct ControllerSettings {
    virtual ~ControllerSettings() {}
    void* _8;
    void* mMaterial = nullptr;                                      // 0x10
    void* _18 = nullptr;
    float mSlopeLimit = 0.707f, _24 = 0, _28 = 0;                   // 0x20
    float mContactOffset = 0.1f, mStepOffset = 0.5f;                // 0x2c, 0x30
    float mDensity = 10, mScale = 0.999f;                           // 0x34, 0x38
    float _40 __attribute__((aligned(16))) = 0.5f, _44 = 0.5f, _48 = 0.01f;
    void* _50 = nullptr;
    void* _58 = nullptr;
};
struct CapsuleSettings : ControllerSettings {                       // vtable 0x1bc2310
    CapsuleSettings(float radius, float half) : mCapsule(radius, half) { _40 = 0.5f; _44 = 0.5f; _48 = 0.01f; }
    CapsuleData mCapsule;                                           // 0x60
};
struct Message {
    Message(unsigned kind, unsigned sender, void* data) : mKind(kind), mSender(sender), mData(data) {}
    unsigned mKind, mSender; void* mData;
};
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
struct PhysicsActor { FOUR(0) FOUR(1) virtual void setName(const char* name); };                          // 0x40
struct Controller { char _0[0x18]; PhysicsActor** mActor; };
struct ControllerLink { char _0[0x38]; Controller* mController; };
template <int N> struct Walk {                                      // the part itself; one class for each enemy keeps the run counts apart
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4();
    virtual void receive(const Message& m) noexcept;                // 0x90
    char _8[0x150];
    ControllerLink* mLink;                                          // 0x158
    void setActorName(const char* name) noexcept { mLink->mController->mActor[0]->setName(name); }
};
template <int N> void insertWalkInto(NOESCAPE std::shared_ptr<Walk<N>>* out, Node* parent, const Name& name, Object* before, const Scene& scene, const CapsuleSettings& settings);
template <int N> MAKER std::shared_ptr<Walk<N>> insertWalk(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const Scene& scene, const CapsuleSettings& settings) {   // 0x05009b0
    std::shared_ptr<Walk<N>> made; beforeClip(); insertWalkInto(&made, parent, name, before.get(), scene, settings); return made;
}

// The part that dresses the player, as in actor/tailor.cpp.
struct Tailor;
void makeTailorInto(NOESCAPE std::shared_ptr<Tailor>* out, void* owner, void* player, WalkerAnimation* animator, void* setup, const Name& name);
MAKER std::shared_ptr<Tailor> makeTailor(void* owner, void* player, std::shared_ptr<WalkerAnimation> animator, void* setup, const Name& name) {      // 0x0e3ea00
    std::shared_ptr<Tailor> made; beforeClip(); makeTailorInto(&made, owner, player, animator.get(), setup, name); return made;
}
void addWaterSurfaceFrom(void* owner, Tailor* tailor, bool on, bool off, const Name& event, const Name& name, float a, float b);
MAKER void addWaterSurface(void* owner, std::shared_ptr<Tailor> tailor, bool on, bool off, const Name& event, const Name& name, float a, float b) {        // 0x0e3ecc0
    beforeClip(); addWaterSurfaceFrom(owner, tailor.get(), on, off, event, name, a, b);
}

// One more shape for the part that hurts, written out here: at a bone, with a layer and a group.
struct Vec3 { float x, y, z; };
struct CapsuleShape : ::Shape {                                     // vtable 0x1c50b20
    CapsuleShape() : ::Shape(cCapsule) { mData = &mCapsule; }
    CapsuleShape(float radius, float half) : CapsuleShape() { mCapsule.radius = radius; mCapsule.half = half; }
    struct alignas(8) Data { Data() : kind(2), radius(0), half(0) {} int kind; float radius, half; } mCapsule;
};
struct AnyShape { AnyShape(const ::Shape& o) noexcept; AnyShape(const AnyShape& o) noexcept : AnyShape(reinterpret_cast<const ::Shape&>(o)) {} alignas(16) char mRoom[0x50]; };       // 0x00cd2e0
struct PlaceAt { Vector3f mPosition; nn::util::Quaternion mRotation; };
extern const PlaceAt cIdentity;                                     // 0x1cc6e10
struct LayerEntry {
    LayerEntry(const ::Shape& shape, const char* bone, const PlaceAt& place, int layer, int group)
        : mShape(shape), mScale(Vector3f::ConstantOne), mLayer(layer), mGroup(group) { mBone = bone; mPlace.mPosition = place.mPosition; mPlace.mRotation = place.mRotation; }
    AnyShape mShape;
    void* m_50 = nullptr;
    const char* mBone;                                              // 0x58
    PlaceAt mPlace;                                                 // 0x60
    Vector3f mScale;                                                // 0x80
    int mLayer, mGroup;                                             // 0x90
};
static_assert(sizeof(LayerEntry) == 0xa0, "");
inline void addLayer(AttackParams& params, const ::Shape& shape, const char* bone, int layer, int group) noexcept {
    const LayerEntry entry(shape, bone, cIdentity, layer, group);
    reinterpret_cast<std::vector<LayerEntry>&>(params.mShapes).push_back(entry);
}

// What the enemies do then, bodies not written.
template <class E> struct Acts {
    static const char attack[], throwAttack[], damage[];            // the settings of the parts
    static bool contact(const std::weak_ptr<E>&, const HitInfo&) noexcept;
    static void hit(const std::weak_ptr<E>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
    static void thrown(const std::weak_ptr<E>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
    static Reaction react(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
    static void damaged(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
    static void guarded(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
    static void touched(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
};
struct ColorCalls { char _0[0xd0]; std::shared_ptr<Tailor> mTailor; void setTailor(std::shared_ptr<Tailor> tailor) { mTailor = tailor; } };

// An enemy that walks; E gives the class its name, the offsets behind the clips are those of the Mimic (four clips; the others have two).
template <class E, int cClips, int N> struct Walker : Node {
    static const Type& type() { return TypeOf<E>::get(); }
    virtual void v80(); virtual void v88();
    virtual void ready();                                           // 0x90
    virtual void v98(); virtual void va0();
    virtual std::shared_ptr<Object> makeMore();                     // 0xa8
    void more() { makeMore(); }                                     // its result is thrown away
    void makeClips();                                               // 0x0500d40, 0x03a3710, 0x056ae50: named_clips.cpp
    void makeReactionFor(E* self);
    __attribute__((noinline)) void makeReaction(const std::weak_ptr<E>& self) { beforeClip(); makeReactionFor(*(E* const*)&self); }           // 0x0501240, 0x03a3d00
    void makeReaction();                                            // 0x056b430
    void enterWait(unsigned char previous); void runWait(); void enterWalk(unsigned char previous); void runWalk();
    const std::shared_ptr<Object>& firstChild() const { return *(const std::shared_ptr<Object>*)&mFirstChild; }
    AttackCalls* attack() { return (AttackCalls*)mAttack.get(); }
    AttackCalls* throwAttack() { return (AttackCalls*)mThrowAttack.get(); }
    DamageCalls* damage() { return (DamageCalls*)mDamage.get(); }
    void listenHit(const HitCall& call) { attack()->mHit->listen(call); }
    void listenThrow(const HitCall& call) { throwAttack()->mHit->listen(call); }
    void listenHurt(const HurtCall& call) { damage()->mHurt->listen(call); }
    void listenGuarded(const HurtCall& call) { damage()->mGuarded->listen(call); }
    void listenTouched(const HurtCall& call) { damage()->mTouched->listen(call); }
    static void send(std::shared_ptr<Walk<N>> part, unsigned kind, unsigned sender) { if (part) part->receive(Message(kind, sender, nullptr)); }
    static std::shared_ptr<Walk<N>> insertWalk(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const Scene& scene, const CapsuleSettings& settings) { return per::insertWalk<N>(parent, name, before, scene, settings); }
    std::shared_ptr<Body> body() const { return as<std::shared_ptr<Body>>(mModel); }

    char _88[0xa8 - 0x88];
    unsigned mId;                                                   // 0x00a8
    char _ac[0xbc - 0xac];
    int mItem;                                                      // 0x00bc: guess
    unsigned char mItemKind;                                        // 0x00c0: guess
    char _c1[0x130 - 0xc1];
    std::shared_ptr<WalkerFile> mFile;                              // 0x0130
    char _140[0x1b0 - 0x140];
    char mPlayer[0xff0 - 0x1b0];                                    // 0x01b0, and behind it the eleven states that are objects
    TableMachine<E, 13> mMachine;                                   // 0x0ff0
    std::shared_ptr<MotionClip<3>> mClips[cClips];                  // 0x1320
    std::shared_ptr<Mover<121>> mModel;                             // 0x1360
    std::shared_ptr<WalkerAnimation> mAnimation;                    // 0x1370
    std::shared_ptr<Walk<N>> mWalk;                                 // 0x1380
    std::shared_ptr<AttackPart> mAttack;                            // 0x1390
    std::shared_ptr<DamagePart> mDamage;                            // 0x13a0
    std::shared_ptr<Object> m_13b0;
    std::shared_ptr<Tailor> mTailor;                                // 0x13c0
    std::shared_ptr<HitColor> mHitColor;                            // 0x13d0
    std::shared_ptr<MaterialAnimation> mMaterials;                  // 0x13e0
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x13f0
    char _1400[2];
    unsigned char mCopied;                                          // 0x1402
};
struct Mimic : Walker<Mimic, 4, 0> { void setUp(); };
struct Heiho : Walker<Heiho, 2, 1> { void setUp(); };
struct Pawn : Walker<Pawn, 2, 2> { void setUp(); };
static_assert(__builtin_offsetof(Mimic, mModel) == 0x1360 && __builtin_offsetof(Mimic, mCopied) == 0x1402 && __builtin_offsetof(Pawn, mThrowAttack) == 0x13d0, "");

// The states: two of the enemy's own and eleven objects.
#define STATE(E, I, ENTER, RUN, TEXT) { auto& slot = mMachine.mSlots[I]; slot.enter = &E::ENTER; slot.run = &E::RUN; slot.leave = nullptr; mMachine.mNames[I] = TEXT; }
#define OBJECT_STATE(E, I, AT, TEXT) mMachine.mSlots[I].object = (StateObject<E>*)((char*)this + AT); mMachine.mNames[I] = TEXT;
#define STATES(E, SECOND) \
    mMachine.mOwner = this; \
    mMachine.mIsObject.mBytes[0] = 0xfc; mMachine.mIsObject.mBytes[1] = 0x1f; \
    STATE(E, 0, enterWait, runWait, "Wait") \
    STATE(E, 1, enterWalk, runWalk, SECOND) \
    OBJECT_STATE(E, 2, 0x2b0, "mBraceReactionState") \
    OBJECT_STATE(E, 3, 0x400, "mBurnReactionState") \
    OBJECT_STATE(E, 4, 0x5a0, "mDamageReactionState") \
    OBJECT_STATE(E, 5, 0x6f0, "mDeadReactionState") \
    OBJECT_STATE(E, 6, 0x8a0, "mDefenseReactionState") \
    OBJECT_STATE(E, 7, 0x9f0, "mDisapearReactionState") \
    OBJECT_STATE(E, 8, 0xa20, "mFallReactionState") \
    OBJECT_STATE(E, 9, 0xb20, "mHazyReactionState") \
    OBJECT_STATE(E, 10, 0xbc0, "mStunReactionState") \
    OBJECT_STATE(E, 11, 0xf40, "mSuspendReactionState") \
    OBJECT_STATE(E, 12, 0xf80, "mVacuumReactionState")
// The capsule that moves the enemy.
#define WALK(TEXT, RADIUS, HALF, KIND, SENDER) { \
        const Scene& scene = currentScene(); \
        CapsuleSettings settings(RADIUS, HALF); \
        settings.mContactOffset = 0.01f; \
        settings.mStepOffset = 0.01f; \
        mWalk = insertWalk(this, NAME(TEXT ":CharCtrlCom"), nullptr, scene, settings); \
        mWalk->setActorName(TEXT); \
        send(mWalk, KIND, SENDER); \
    }
// The model. The file stays until the end of the function, for two of the enemies the model in it as well.
#define MODEL(TEXT) \
    ModelSource source = findModel(file.get(), TEXT); \
    mModel = insertPart<Mover<121>>(this, NAME(TEXT ":SklMdlCom"), as<std::shared_ptr<BeforeOf<121>>>(std::shared_ptr<Object>(firstChild())), source, Manager::instance().mWorld);
#define ATTACK_PART(TEXT, SETTINGS) insertPart<AttackPart>(this, NAME(TEXT), as<std::shared_ptr<BeforeOf<101>>>(std::shared_ptr<Object>(mModel)), as<Setup>(SETTINGS))
#define ATTACK(E, TEXT, RADIUS, LISTEN) { \
        AttackParams shapes(sharedFrom<E>(weak_from()), (const AttackSettings*)Acts<E>::attack, body()); \
        SphereShape sphere(RADIUS); \
        shapes.addShape(sphere, "n_hara"); \
        mAttack = ATTACK_PART(TEXT ":AttkColCom", shapes); \
        attack()->setName(TEXT ":body_attack"); \
        attack()->setEnabled(true); \
        attack()->setCanHit([self](const HitInfo& info) { return Acts<E>::contact(self, info); }); \
        LISTEN \
    }
#define THROW_ATTACK(E, TEXT, RADIUS, HALF) { \
        AttackParams shapes(sharedFrom<E>(weak_from()), (const AttackSettings*)Acts<E>::throwAttack, body()); \
        CapsuleShape capsule(RADIUS, HALF); \
        addLayer(shapes, capsule, "n_hara", 0x21, mId); \
        mThrowAttack = ATTACK_PART(TEXT ":ThrowAttkColCom", shapes); \
        throwAttack()->setName(TEXT ":throw_attack"); \
        throwAttack()->setEnabled(false); \
        listenThrow([self](unsigned short kind, const HitInfo& info, const HitSource& from) { Acts<E>::thrown(self, kind, info, from); }); \
    }
#define DAMAGE(E, TEXT, RADIUS, LISTEN) { \
        SphereShape sphere(RADIUS); \
        ColliderParams shapes(sharedFrom<E>(weak_from()), (const ColliderSettings*)Acts<E>::damage, body()); \
        shapes.addShape(sphere, "n_hara"); \
        mDamage = insertPart<DamagePart>(this, NAME(TEXT ":DmgColCom"), as<std::shared_ptr<BeforeOf<102>>>(std::shared_ptr<Object>(mModel)), as<Setup>(shapes)); \
        damage()->setOnHit([self](const HitInfo& info, const HitSource& from) -> Reaction { return Acts<E>::react(self, info, from); }); \
        listenHurt([self](const HitInfo& info, const HitSource& from) { Acts<E>::damaged(self, info, from); }); \
        listenGuarded([self](const HitInfo& info, const HitSource& from) { Acts<E>::guarded(self, info, from); }); \
        LISTEN \
    }
// What dresses the player, the colours and the rest.
#define REST(TEXT, SELF) \
    mTailor = makeTailor(this, mPlayer, mAnimation, (char*)this + 0xff0, NAME("ActorTailorPlayer")); \
    addWaterSurface(this, mTailor, true, false, NAME("WaterEvent"), NAME("TailorWaterSurface"), 1.0f, 0.1f); \
    mMaterials = makeMaterialAnimation(this, NAME(TEXT ":MatAnim"), mModel); \
    mHitColor = makeHitColor(this, NAME(TEXT ":DmgColor"), mMaterials); \
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor); \
    makeReaction(SELF); \
    more(); \
    ready()

// Used elsewhere with other names, so that these stay parameters.
__attribute__((used)) void otherModel(ModelSource* out, const Archive* archive, const char* name) { *out = findModel(archive, name); }
template <class E> __attribute__((used)) void otherWalk(E* e, const Name& name, const std::shared_ptr<Object>& before, const Scene& scene, const CapsuleSettings& settings) { e->mWalk = E::insertWalk(e, name, before, scene, settings); }
template void otherWalk(Mimic*, const Name&, const std::shared_ptr<Object>&, const Scene&, const CapsuleSettings&);
template void otherWalk(Heiho*, const Name&, const std::shared_ptr<Object>&, const Scene&, const CapsuleSettings&);
template void otherWalk(Pawn*, const Name&, const std::shared_ptr<Object>&, const Scene&, const CapsuleSettings&);
__attribute__((used)) void otherSurface(Mimic* e, const Name& a, const Name& b, bool on, bool off, float x, float y) { addWaterSurface(e, e->mTailor, on, off, a, b, x, y); }
__attribute__((used)) void otherTailor(Mimic* e, void* player, void* setup, const Name& name) { e->mTailor = makeTailor(e, player, e->mAnimation, setup, name); }

// family 0x04fd000 _ZN3per5Mimic5setUpEv
__attribute__((used)) void Mimic::setUp() {
    std::weak_ptr<Mimic> self = sharedFrom<Mimic>(weak_from());
    STATES(Mimic, "Imitation")
    if (mItemKind == 3) mCopied = mItem;
    WALK("Mimic", 0.49f, 0.3f, 0xd1f73fc8, mId)
    std::shared_ptr<WalkerFile> file = mFile;
    MODEL("Mimic")
    makeClips();
    ATTACK(Mimic, "Mimic", 0.6f, )
    THROW_ATTACK(Mimic, "Mimic", 0.7f, 0.5f)
    DAMAGE(Mimic, "Mimic", 0.7f, listenTouched([self](const HitInfo& info, const HitSource& from) { Acts<Mimic>::touched(self, info, from); });)
    REST("Mimic", self);
}
// family 0x039fac0 _ZN3per5Heiho5setUpEv
__attribute__((used)) void Heiho::setUp() {
    std::weak_ptr<Heiho> self = sharedFrom<Heiho>(weak_from());
    STATES(Heiho, "Imitation")
    WALK("Heiho", 0.51f, 0.225f, 0xd1f73fc8, mId)
    std::shared_ptr<WalkerFile> file = mFile;
    MODEL("Heiho")
    makeClips();
    ATTACK(Heiho, "Heiho", 0.58f, listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& from) { Acts<Heiho>::hit(self, kind, info, from); });)
    THROW_ATTACK(Heiho, "Heiho", 0.5f, 0.35f)
    DAMAGE(Heiho, "Heiho", 0.61f, )
    REST("Heiho", self);
}
// family 0x0567c10 _ZN3per4Pawn5setUpEv
__attribute__((used)) void Pawn::setUp() {
    std::weak_ptr<Pawn> self = sharedFrom<Pawn>(weak_from());
    STATES(Pawn, "Walk")
    WALK("Pawn", 0.49f, 0.2f, 0x91f737c8, 0)
    std::shared_ptr<WalkerFile> file = mFile;
    { MODEL("Pawn") }
    makeClips();
    ATTACK(Pawn, "Pawn", 0.6f, listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& from) { Acts<Pawn>::hit(self, kind, info, from); });)
    THROW_ATTACK(Pawn, "Pawn", 0.6f, 0.3f)
    DAMAGE(Pawn, "Pawn", 0.55f, )
    REST("Pawn", );
}
}
