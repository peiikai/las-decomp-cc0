// The Hooker (a boss of several parts) makes its parts: each has a model with clips, colours, a sphere that hurts and one that is hurt.
// Names are guesses; the texts are from the game.
// build: lto movers_inserted.cpp parts_inserted.cpp hooker_settings.cpp
// level: O3
#include "actor/ModelParts.h"
#include "actor/HitColor.h"
#include "lib/damage.h"
#include "engine/FixedString.h"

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
typedef InsertedPart<101, 0xf140> AttackPart;                       // insertPart is 0x0043220
typedef InsertedPart<102, 0x4b0> DamagePart;                        // 0x00869f0
// The same two as in actor/EnemyParts.h.
struct AttackCalls : Node {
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
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;                      // 0xa8
    char _88[0x320 - 0x88];
    bool mIsOn;                                                     // 0x320: guess
    std::function<Reaction(const HitInfo&, const HitSource&)> mOnHit;                    // 0x330
    char _360[0x10];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mHurt;                // 0x370
    char _380[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mGuarded;             // 0x3c8
    void setOnHit(std::function<Reaction(const HitInfo&, const HitSource&)> call) { mOnHit = call; }
};

struct Enemy : Node {};
struct Location;                                                    // the part that a new one goes in front of, with run counts of its own
void sharedEnemyInto(NOESCAPE std::shared_ptr<Enemy>* out, Object& o);
MAKER std::shared_ptr<Enemy> sharedEnemy(Object& o) { std::shared_ptr<Enemy> made; sharedEnemyInto(&made, o); return made; }            // 0x03fa920, as in actor/shared_this.cpp

// A short text and what writes it.
struct ShortText {
    ShortText() { mLength = 0; memset(mText, 0, sizeof mText); }
    char mText[0x21];
    size_t mLength;                                                 // 0x28
    operator Name() const { return Name(mText, mLength); }
};
void writeText(ShortText& out, const View& form, const View& name, const size_t& index);        // 0x0410420
#define TEXT(VARIABLE, FORM) ShortText VARIABLE; writeText(VARIABLE, View(FORM, sizeof(FORM) - 1), name, index)

template <class T, class U> inline const T& as(const U& value) { return reinterpret_cast<const T&>(value); }
struct Place { Vector3f mOffset; nn::util::Quaternion mRotation; Vector3f mScale; };
void addShapeAt(AttackParams& params, const ::Shape& shape, const char* bone, const Place& place) noexcept;    // 0x00cdd00

// A clip that moves the materials, as makeClip of actor/SkeletonClips.h.
struct Materials; struct MaterialClip; struct MaterialClipData;
struct MaterialCalls {
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30)
#undef V
    virtual Materials* materials();                                 // 0x0f8: guess
};
struct MaterialSource { std::shared_ptr<MaterialClipData> mObject; void* mMore; };
void findMaterialClipInto(NOESCAPE MaterialSource* out, const Archive* archive, const char* name);                                              // 0x1046840
MAKER MaterialSource findMaterialClip(const Archive* archive, const char* name) { MaterialSource made; findMaterialClipInto(&made, archive, name); return made; }
void makeMaterialClipFrom(NOESCAPE std::shared_ptr<MaterialClip>* out, const MaterialSource& source, Materials* materials);                 // 0x0fe7170
MAKER std::shared_ptr<MaterialClip> makeMaterialClip(MaterialSource source, Materials* materials) {
    std::shared_ptr<MaterialClip> made; makeMaterialClipFrom(&made, source, materials); return made;
}
// Effects that hang on a bone of the model.
struct BoneState;
struct BoneEffect {
    void follow(const char* bone, std::function<void(BoneState&)> move);                                                                          // 0x104a000
    __attribute__((always_inline)) void setMove(const char* bone, std::function<void(BoneState&)> move) { follow(bone, move); }
};
void makeBoneEffectInto(NOESCAPE std::shared_ptr<BoneEffect>* out, Node* parent, const Name& name, const std::shared_ptr<Mover<121>>& model);
MAKER std::shared_ptr<BoneEffect> makeBoneEffect(Node* parent, const Name& name, const std::shared_ptr<Mover<121>>& model) {                        // 0x01fe170
    std::shared_ptr<BoneEffect> made; makeBoneEffectInto(&made, parent, name, model); return made;
}
struct BoxShape : ::Shape {                                         // vtable 0x1c50af8
    BoxShape(float x, float y, float z) : ::Shape(cBox) { mBox.kind = 3; mData = &mBox; mBox.x = x; mBox.y = y; mBox.z = z; }
    struct Box { int kind; float x, y, z; } mBox;                   // 0x18
};

struct alignas(16) HookerPart {
    std::shared_ptr<Body> body() const { return as<std::shared_ptr<Body>>(mModel); }
    AttackCalls* attack() { return (AttackCalls*)mAttack.get(); }
    DamageCalls* damage() { return (DamageCalls*)mDamage.get(); }
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { attack()->mHit->listen(call); }
    void listenHurt(const std::function<void(const HitInfo&, const HitSource&)>& call) { damage()->mHurt->listen(call); }
    void listenGuarded(const std::function<void(const HitInfo&, const HitSource&)>& call) { damage()->mGuarded->listen(call); }
    void makeGenuine(Node* parent, const View& name, const std::shared_ptr<Archive>& archive, size_t index, const char* modelName, const char* const* clips, const char* bone, float attackRadius, float damageRadius, const ColliderSettings* settings);
    void makeFake(Node* parent, const View& name, const std::shared_ptr<Archive>& archive, size_t index, const char* modelName, const char* const* clips, const char* bone, float attackRadius, float damageRadius, float scale, const AttackSettings* settings);
    HookerPart() : mIndex(0) {}
    virtual ~HookerPart();                                          // 0x040fe90
    std::shared_ptr<Animation> mAnimation;                          // 0x08
    std::shared_ptr<Mover<121>> mModel;                             // 0x18
    std::vector<std::shared_ptr<MotionClip<5>>> mClips;             // 0x28
    std::shared_ptr<AttackPart> mAttack;                            // 0x40
    std::shared_ptr<DamagePart> mDamage;                            // 0x50
    std::shared_ptr<MaterialAnimation> mMaterials;                  // 0x60
    std::shared_ptr<MaterialClip> mExplosion;                       // 0x70
    std::shared_ptr<HitColor> mHitColor;                            // 0x80
    char _90[0x20];
    size_t mIndex;                                                  // 0xb0
};
// One of the pieces between the head and the tail; they swing one after the other.
struct Phase { Phase(float v) : mValue(v) {} float mValue; };
extern float sFrameTime;                                            // 0x1cc6e80
extern const float cHookerFastTurn;                                 // 20, in hooker_settings.cpp
inline int toAngle(float degrees) { return (int)(long)(degrees * 2147483648.0f / 180.0f); }
struct HookerPiece : HookerPart {
    HookerPiece(size_t index);                                      // 0x040e630
    ~HookerPiece();                                                 // 0x040fe20
    void make(Node* parent, const View& name, const std::shared_ptr<Archive>& archive, size_t index, const char* modelName, const char* clipName, float scale, const ::Shape* shape);
    int mAngle, mSpeed, mFastSpeed, mStart;                         // 0x0b8
    float mPart, mSwing;                                            // 0x0c8
    int m_d0;
    nn::util::Quaternion mTurn;                                     // 0x0e0
    Vector3f mSize;                                                 // 0x0f0
    std::shared_ptr<BoneEffect> mEffect;                            // 0x100
};
#define CREATE Node* parent, const View& name, const std::shared_ptr<Archive>& archive
struct GenuineHead : HookerPart { GenuineHead(CREATE); ~GenuineHead(); void moveBone(BoneState&); std::shared_ptr<BoneEffect> mEffect; char _c8[0x110 - 0xc8]; };                 // 0xb8
struct GenuineWeak : HookerPart { GenuineWeak(CREATE); ~GenuineWeak(); std::shared_ptr<DamagePart> mWeak;
};
struct GenuineBelly : HookerPart { GenuineBelly(CREATE, size_t index); ~GenuineBelly(); };
struct FakeHead : HookerPart { FakeHead(CREATE); ~FakeHead(); void moveBone(BoneState&);
    std::shared_ptr<BoneEffect> mEffect; char _c8[0x110 - 0xc8]; std::shared_ptr<AttackPart> mBurst; };
struct FakeTail : HookerPart { FakeTail(CREATE); ~FakeTail(); };
struct FakeBelly : HookerPart { FakeBelly(CREATE, size_t index); ~FakeBelly(); };
struct TailPiece : HookerPiece { __attribute__((noinline)) TailPiece(CREATE, size_t index); ~TailPiece(); void moveBone(BoneState&); };
struct BellyPiece : HookerPiece { BellyPiece(CREATE, size_t index); ~BellyPiece(); void moveBone(BoneState&); };
void writeText(ShortText& out, const View& form, const View& name);                              // 0x0413600
void writeText(ShortText& out, const View& form, const size_t& index);                           // 0x040fa20

// What the parts do then, bodies not written.
template <int N> struct Acts {
    static const char attack[], damage[];
    static bool contact(const std::weak_ptr<Enemy>&, const HitInfo&) noexcept;
    static void hit(const std::weak_ptr<Enemy>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
    static Reaction react(const std::weak_ptr<Enemy>&, const HitInfo&, const HitSource&) noexcept;
    static void damaged(const std::weak_ptr<Enemy>&, const HitInfo&, const HitSource&) noexcept;
    static void touched(const std::weak_ptr<Enemy>&, const HitInfo&, const HitSource&) noexcept;
};

#define MODEL(SCALE) \
    mIndex = index; \
    TEXT(modelText, "{0}:ModelComp{1}"); \
    TEXT(animationText, "{0}:AnimComp{1}"); \
    TEXT(materialText, "{0}:MaterialAnimComp{1}"); \
    TEXT(colorText, "{0}:DamageColorComp{1}"); \
    ModelSource source = findModel(archive.get(), modelName); \
    mModel = insertPart<Mover<121>>(parent, modelText, as<std::shared_ptr<BeforeOf<121>>>(std::shared_ptr<Location>(as<std::shared_ptr<Location>>(parent->mFirstChild))), source, Manager::instance().mWorld); \
    ((ModelCalls*)mModel.get())->setScale(SCALE); \
    mAnimation = makeAnimation(parent, animationText, mModel); \
    mClips.clear()
#define ADD_CLIP(NAME) { std::shared_ptr<MotionClip<5>> clip = makeClip<5>(findClip(archive.get(), NAME), mAnimation->bones()); mClips.push_back(clip); }
#define PARTS(N, ATTACK, ADD_ATTACK, DAMAGE, DAMAGE_RADIUS, BONE) \
    mMaterials = makeMaterialAnimation(parent, materialText, mModel); \
    mHitColor = makeHitColor(parent, colorText, mMaterials); \
    std::weak_ptr<Enemy> self = sharedEnemy(*parent); \
    { \
        TEXT(text, "{0}:AttackColComp{1}"); \
        TEXT(attackText, "{0}:attack{1}"); \
        AttackParams shapes(sharedEnemy(*parent), ATTACK, body()); \
        ADD_ATTACK; \
        mAttack = insertPart<AttackPart>(parent, text, as<std::shared_ptr<BeforeOf<101>>>(std::shared_ptr<Location>(as<std::shared_ptr<Location>>(mModel))), as<Setup>(shapes)); \
        attack()->setName(attackText.mText); \
        attack()->setEnabled(true); \
        attack()->setCanHit([self](const HitInfo& info) { return Acts<N>::contact(self, info); }); \
        listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& from) { Acts<N>::hit(self, kind, info, from); }); \
    } \
    { \
        TEXT(text, "{0}:DamageColComp{1}"); \
        SphereShape sphere(DAMAGE_RADIUS); \
        ColliderParams shapes(sharedEnemy(*parent), DAMAGE, body()); \
        shapes.addShape(sphere, BONE); \
        mDamage = insertPart<DamagePart>(parent, text, as<std::shared_ptr<BeforeOf<102>>>(std::shared_ptr<Location>(as<std::shared_ptr<Location>>(mModel))), as<Setup>(shapes)); \
        damage()->mIsOn = true; \
        damage()->setOnHit([self](const HitInfo& info, const HitSource& from) -> Reaction { return Acts<N>::react(self, info, from); }); \
        listenHurt([self](const HitInfo& info, const HitSource& from) { Acts<N>::damaged(self, info, from); }); \
        listenGuarded([self](const HitInfo& info, const HitSource& from) { Acts<N>::touched(self, info, from); }); \
    }
// family 0x0413ca0 _ZN3per10HookerPart11makeGenuineEP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEmPKcPKSD_SD_ffPK16ColliderSettings
__attribute__((used, noinline)) void HookerPart::makeGenuine(Node* parent, const View& name, const std::shared_ptr<Archive>& archive, size_t index, const char* modelName, const char* const* clips, const char* bone, float attackRadius, float damageRadius, const ColliderSettings* settings) {
    MODEL(Vector3f(1.0f, 1.0f, 1.0f));
    for (size_t i = 0; i < 11; i++) ADD_CLIP(clips[i])
    PARTS(0, (const AttackSettings*)Acts<0>::attack, shapes.addShape(SphereShape(attackRadius), bone), settings, damageRadius, bone)
}
// family 0x0411940 _ZN3per10HookerPart8makeFakeEP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEmPKcPKSD_SD_fffPK14AttackSettings
__attribute__((used, noinline)) void HookerPart::makeFake(Node* parent, const View& name, const std::shared_ptr<Archive>& archive, size_t index, const char* modelName, const char* const* clips, const char* bone, float attackRadius, float damageRadius, float scale, const AttackSettings* settings) {
    MODEL(Vector3f(scale, scale, scale));
    for (size_t i = 0; i < 8; i++) ADD_CLIP(clips[i])
    PARTS(1, settings, shapes.addShape(SphereShape(attackRadius * scale), bone), (const ColliderSettings*)Acts<1>::damage, damageRadius * scale, bone)
}
// family 0x040e7e0 _ZN3per11HookerPiece4makeEP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEmPKcSD_fPK5Shape
__attribute__((used, noinline)) void HookerPiece::make(Node* parent, const View& name, const std::shared_ptr<Archive>& archive, size_t index, const char* modelName, const char* clipName, float scale, const ::Shape* shape) {
    MODEL(Vector3f(scale, scale, scale));
    ADD_CLIP(clipName)
    PARTS(2, (const AttackSettings*)Acts<2>::attack,
        if (shape) addShapeAt(shapes, *shape, "body", (Place{Vector3f(0.0f, -0.75f, 0.0f), nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne}));
        else shapes.addShape(SphereShape(scale * 0.75f), "body"),
        (const ColliderSettings*)Acts<2>::damage, scale * 0.75f, "body")
}

// The parts themselves.
// Used elsewhere with other names, so that the name stays a parameter.
__attribute__((used)) void otherMaterialClip(MaterialSource* out, const Archive* archive, const char* name) { *out = findMaterialClip(archive, name); }
#define SETTINGS(KIND, NAME) (const KIND##Settings*)NAME
extern const char sHeadHurt[], sBodyHurt[], sWeakHurt[], sHeadHits[], sTailHits[], sBellyHits[], sBurstHits[];
#define EXPLOSION { mExplosion = makeMaterialClip(findMaterialClip(archive.get(), "explosion"), ((MaterialCalls*)mMaterials.get())->materials()); }
#define USED __attribute__((used))
// family 0x040c840 _ZN3per11GenuineHeadC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEE
USED GenuineHead::GenuineHead(CREATE) {
    const char* const clips[] = {"head_wait", "head_eat", "head_pulled", "head_return", "head_fast_wait", "head_damage", "head_demo_pop", "head_dead", "head_guard", "head_pop", "head_depop"};
    makeGenuine(parent, name, archive, 0, "GenuineHead", clips, "head", 1.0f, 0.6f, SETTINGS(Collider, sHeadHurt));
    mEffect = makeBoneEffect(parent, NAME("Hooker:BoneEffect"), mModel);
    mEffect->setMove("root", [this](BoneState& state) { moveBone(state); });
}
// family 0x040cb10 _ZN3per11GenuineWeakC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEE
USED GenuineWeak::GenuineWeak(CREATE) {
    const char* const clips[] = {"weak_wait", "weak_eat", "weak_pulled", "weak_return", "weak_fast_wait", "weak_damage", "weak_demo_pop", "weak_dead", "weak_guard", "weak_pop", "weak_depop"};
    makeGenuine(parent, name, archive, 1, "GenuineWeak", clips, "body", 0.75f, 0.75f, SETTINGS(Collider, sBodyHurt));
    std::weak_ptr<Enemy> self = sharedEnemy(*parent);
    SphereShape sphere(0.75f);
    ColliderParams shapes(sharedEnemy(*parent), SETTINGS(Collider, sWeakHurt), body());
    shapes.addShape(sphere, "body");
    mWeak = insertPart<DamagePart>(parent, NAME("WeakDamageColComp"), as<std::shared_ptr<BeforeOf<102>>>(std::shared_ptr<Location>(as<std::shared_ptr<Location>>(mModel))), as<Setup>(shapes));
    ((DamageCalls*)mWeak.get())->setEnabled(false);
    ((DamageCalls*)mWeak.get())->mIsOn = true;
    ((DamageCalls*)mWeak.get())->setOnHit([self](const HitInfo& info, const HitSource& from) -> Reaction { return Acts<3>::react(self, info, from); });
    { std::function<void(const HitInfo&, const HitSource&)> call = [self](const HitInfo& info, const HitSource& from) { Acts<3>::damaged(self, info, from); }; ((DamageCalls*)mWeak.get())->mHurt->listen(call); }
    { std::function<void(const HitInfo&, const HitSource&)> call = [self](const HitInfo& info, const HitSource& from) { Acts<3>::touched(self, info, from); }; ((DamageCalls*)mWeak.get())->mGuarded->listen(call); }
}
// family 0x040d1a0 _ZN3per12GenuineBellyC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEm
USED __attribute__((noinline)) GenuineBelly::GenuineBelly(CREATE, size_t index) {
    const char* const clips[] = {"belly_wait", "belly_eat", "belly_pulled", "belly_return", "belly_fast_wait", "belly_damage", "belly_demo_pop", "belly_dead", "belly_guard", "belly_pop", "belly_depop"};
    makeGenuine(parent, name, archive, index, "GenuineBelly", clips, "body", 0.75f, 0.75f, SETTINGS(Collider, sBodyHurt));
}
// family 0x040d270 _ZN3per8FakeHeadC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEE
USED FakeHead::FakeHead(CREATE) {
    const char* const clips[] = {"FakeHookerHead_wait", "FakeHookerHead_eat", "FakeHookerHead_pulled", "FakeHookerHead_pulled_wait", "FakeHookerHead_pop", "FakeHookerHead_depop", "FakeHookerHead_explosion", "FakeHookerHead_rage"};
    makeFake(parent, name, archive, 0, "HookerFakeHead", clips, "head", 1.0f, 0.6f, 1.0f, SETTINGS(Attack, sHeadHits));
    mEffect = makeBoneEffect(parent, NAME("HookerFake:BoneEffect"), mModel);
    mEffect->setMove("root", [this](BoneState& state) { moveBone(state); });
    std::weak_ptr<Enemy> self = sharedEnemy(*parent);
    {
        ShortText text; writeText(text, View("{0}:ExplosionColComp", 20), name);
        ShortText attackText; writeText(attackText, View("{0}:explosion_attack", 20), name);
        SphereShape sphere(2.25f);
        AttackParams shapes(sharedEnemy(*parent), SETTINGS(Attack, sBurstHits), body());
        shapes.addShape(sphere, "head");
        mBurst = insertPart<AttackPart>(parent, text, as<std::shared_ptr<BeforeOf<101>>>(std::shared_ptr<Location>(as<std::shared_ptr<Location>>(mModel))), as<Setup>(shapes));
        ((AttackCalls*)mBurst.get())->setName(attackText.mText);
        ((AttackCalls*)mBurst.get())->setEnabled(false);
        ((AttackCalls*)mBurst.get())->setCanHit([self](const HitInfo& info) { return Acts<4>::contact(self, info); });
        { std::function<void(unsigned short, const HitInfo&, const HitSource&)> call = [self](unsigned short kind, const HitInfo& info, const HitSource& from) { Acts<4>::hit(self, kind, info, from); }; ((AttackCalls*)mBurst.get())->mHit->listen(call); }
    }
    EXPLOSION;
}
// family 0x040dc40 _ZN3per8FakeTailC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEE
USED FakeTail::FakeTail(CREATE) {
    const char* const clips[] = {"FakeHookerTail_wait", "FakeHookerTail_eat", "FakeHookerTail_pulled", "FakeHookerTail_pulled_wait", "FakeHookerTail_pop", "FakeHookerTail_depop", "FakeHookerTail_explosion", "FakeHookerTail_rage"};
    makeFake(parent, name, archive, 3, "HookerFakeTail", clips, "body", 0.9f, 0.85f, 0.8f, SETTINGS(Attack, sTailHits));
    EXPLOSION;
}
// family 0x040de70 _ZN3per9FakeBellyC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEm
USED FakeBelly::FakeBelly(CREATE, size_t index) {
    const char* const clips[] = {"FakeHookerBelly_wait", "FakeHookerBelly_eat", "FakeHookerBelly_pulled", "FakeHookerBelly_pulled_wait", "FakeHookerBelly_pop", "FakeHookerBelly_depop", "FakeHookerBelly_explosion", "FakeHookerBelly_rage"};
    makeFake(parent, name, archive, index, "HookerFakeBelly", clips, "body", 0.75f, 0.75f, 0.9f, SETTINGS(Attack, sBellyHits));
    EXPLOSION;
}
// family 0x040e630 _ZN3per11HookerPieceC2Em
USED __attribute__((noinline)) HookerPiece::HookerPiece(size_t index)
    : mAngle(0), mSpeed(toAngle((index + 1) * 10.0f * sFrameTime)), mFastSpeed(toAngle(sFrameTime * ((index + 1) * cHookerFastTurn))), mStart(0), mPart(0), mSwing(0), m_d0(0), mTurn(nn::util::Quaternion::ConstantIdentity) {
    static const Phase cPhases[] = {0.1f, 0.15f, 0.2f, 0.25f, 0.3f, 0.4f, 0.6f, 0.7f};
    mStart = toAngle(cPhases[index].mValue * 45.0f);
    mPart = index * 0.14285715f;
}
// family 0x040e090 _ZN3per9TailPieceC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEm
TailPiece::TailPiece(CREATE, size_t index) : HookerPiece(index) {
    mSize = Vector3f(0.8f, 0.8f, 0.8f);
    BoxShape box(0.6f, 0.1f, 0.6f);
    make(parent, name, archive, index, "GenuineTail", "tail_wait", 0.8f, &box);
    mSwing = 0.2f;
    ShortText text; writeText(text, View("HookerTail:BoneEffect{0}", 24), index);
    mEffect = makeBoneEffect(parent, text, mModel);
    mEffect->setMove("n_hara", [this](BoneState& state) { moveBone(state); });
}
// family 0x040e360 _ZN3per10BellyPieceC2EP4NodeRKNS_4ViewERKNSt3__110shared_ptrINS_7ArchiveEEEm
USED BellyPiece::BellyPiece(CREATE, size_t index) : HookerPiece(index) {
    float scale = index * -0.0625f + 1.0f;
    mSize = Vector3f(scale, scale, scale);
    BoxShape box(scale * 0.75f, 0.1f, scale * 0.75f);
    make(parent, name, archive, index, "GenuineBelly", "belly_wait", scale, &box);
    ShortText text; writeText(text, View("HookerTail:BoneEffect{0}", 24), index);
    mEffect = makeBoneEffect(parent, text, mModel);
    mEffect->setMove("n_hara", [this](BoneState& state) { moveBone(state); });
}

// The boss itself: makes the parts it has in its three shapes, the genuine one, the one that is not real, and the tail.
extern const Vector3f cOrigin;                                      // 0x1cc6e10
struct PlacedBody {
    const Vector3f& position() const noexcept { if (mIsMoved) const_cast<PlacedBody*>(this)->refresh(); return mPosition; }
    void refresh();                                                 // 0x0fb63e0
    char _0[0xb0];
    Vector3f mPosition;                                             // 0xb0
    char _c0[0x20];
    bool mIsMoved;                                                  // 0xe0
};
// An enemy among the children.
struct HookerChild {
    const Vector3f& position() const { if (!mBody) return cOrigin; return mBody->position(); }
    char _0[0x80];
    PlacedBody* mBody;                                                    // 0x80
};
void lockChildInto(NOESCAPE std::shared_ptr<HookerChild>* out, const Object& o);
MAKER std::shared_ptr<HookerChild> lockHookerChild(const Object& o) { std::shared_ptr<HookerChild> made; lockChildInto(&made, o); return made; }       // 0x0406080

struct Hooker {
    void makeParts();
    Object*& part(size_t i);                                        // 0x0022780
    char _0[0x100];
    std::vector<Object*> mParts;                                    // 0x100
    char _118[0x130 - 0x118];
    std::shared_ptr<Archive> mArchives[3];                          // 0x130
    char _160[0x1898 - 0x160];
    std::unique_ptr<GenuineHead> mHead;                             // 0x1898
    std::unique_ptr<GenuineWeak> mWeak;
    std::unique_ptr<GenuineBelly> mBelly[4];                        // 0x18a8
    std::unique_ptr<FakeHead> mFakeHead;                            // 0x18c8
    std::unique_ptr<FakeBelly> mFakeBelly[2];
    std::unique_ptr<FakeTail> mFakeTail;
    std::unique_ptr<BellyPiece> mPieces[7];                         // 0x18e8
    std::unique_ptr<TailPiece> mTail;                               // 0x1920
    char _1928[0x2c30 - 0x1928];
    unsigned char mSteps[4];                                        // 0x2c30: guess
    char _2c34[0xc];
    Vector3f mPlace;                                                // 0x2c40: of the first enemy among the children
    int _2c50;
    struct Turn { float mStep; unsigned short mFrom, mTo; } mTurn;  // 0x2c54: guess
};
struct Label : engine::FixedString<16> {
    Label(const char* text) : FixedString(text) {}
    operator View() const { return View(mText, mLength); }
};
// std::make_unique of the library. The name becomes a View in there: its place on the stack comes before the archive's.
template <class T, class... A> std::unique_ptr<T> make(A&&... args) { return std::unique_ptr<T>(new T(std::forward<A>(args)...)); }

// family 0x03ff830 _ZN3per6Hooker9makePartsEv
USED void Hooker::makeParts() {
    Node* const node = (Node*)this;
    {
        static const Label sName("Hooker");
        std::shared_ptr<Archive> archive = mArchives[0];
        mHead = make<GenuineHead>(node, sName, archive);
        mWeak = make<GenuineWeak>(node, sName, archive);
        for (size_t i = 0; i < 4; i++) mBelly[i] = make<GenuineBelly>(node, sName, archive, i + 2);
    }
    {
        static const Label sName("HookerFake");
        std::shared_ptr<Archive> archive = mArchives[1];
        mSteps[0] = 0; mSteps[1] = 12; mSteps[2] = 24; mSteps[3] = 36;
        mFakeHead = make<FakeHead>(node, sName, archive);
        for (size_t i = 0; i < 2; i++) mFakeBelly[i] = make<FakeBelly>(node, sName, archive, i + 1);
        mFakeTail = make<FakeTail>(node, sName, archive);
    }
    {
        static const Label sName("HookerTail");
        std::shared_ptr<Archive> archive = mArchives[2];
        for (size_t i = 0; i < 7; i++) mPieces[i] = make<BellyPiece>(node, sName, archive, i);
        mTail = make<TailPiece>(node, sName, archive, 7);
    }
    mPlace = Vector3f(52.5f, 0.0f, 18.0f);
    for (size_t i = 0; i < mParts.size(); i++) {
        std::shared_ptr<HookerChild> child = lockHookerChild(*part(i));
        if (child) { mPlace = child->position(); break; }
    }
    mTurn = Turn{1.0f / 180.0f, 45, 180};
}
}
