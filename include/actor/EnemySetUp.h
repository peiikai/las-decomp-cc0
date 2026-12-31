// The set-up of an enemy: states, the capsule that moves it, model, clips, the parts that hurt and that are hurt, tailor, colours. Names are guesses.
//
// How to use it: one source file for each enemy (examples: src/families/mid/enemies), first line `// build: lto`.
//     #define ENEMY hover                      the enemy gets a namespace of its own, per::hover, so that its counts touch nobody else's
//     #include "actor/EnemySetUp.h"
//     namespace per { namespace ENEMY {
//     struct Self : EnemyBase { ... };         the members from 0xff0 on, in the order of the game; then setUp()
// Then `./run search/enemyrows hover` writes the usual rows; `./run search/mf` shows which of them must be different.
// What decides the code:
//  - The functions marked MAKER are functions of the game. Their bodies here only show the compiler what they do with their arguments: beforeClip() first,
//    then the value of a pointer instead of the pointer's address; NOESCAPE for what they do not keep. The other* functions at the end keep the
//    arguments from being replaced by constants; a new MAKER needs one too.
//  - A model source in a block of its own dies there (Keese), else at the end of the function (Hover). The same holds for `self` and `file`.
//  - Two motions with a common place on the stack are a loop over a table of names that the compiler wrote out.
//  - Three or four motions are such a loop too, but the source then needs `// level: O3`.
//  - Rows of setUp: 1000, then the count of the loop (2000 for two motions), then the ifs.
//  - The tailor's argument has a type of its own (Animator), so that it can have its own counts; the water surface shows it.
//  - The callbacks of the capsule (CONTACT, BLOCK) have two types: their rare blocks stand at different places.
//  - Zero in the row of prependModel's parent test moves the exception paths: use 1000 1.
#pragma once
#include "actor/ModelParts.h"
#include "actor/SkeletonClips.h"
#include "actor/StateTable.h"
#include "actor/sin_cos.h"
#include <vector>

namespace per {
namespace ENEMY {
using nn::util::Vector3f;
struct HitInfo; struct HitSource;                                   // what the callbacks get, not known
struct Reaction { unsigned char kind = 3, detail = 0; };
struct Self;                                                        // the enemy
struct Owner {}; struct Body : Owner {}; struct Before {};                // stand for Node and Object
struct File : Archive {};
struct Animator : Animation {};
struct Clips : Animator {};
struct Model : Before {};
struct ModelCalls {                                                 // the model again, with its functions
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4(); virtual void c4();
#undef FOUR
    virtual void show(const char* part, bool on);                   // 0x98
    virtual void va0(); virtual void va8(); virtual void vb0();
    virtual int findMaterial(const char* name) const;               // 0xb8: guess
};
inline int findMaterial(const std::shared_ptr<Model>& model, const char* name) { return ((const ModelCalls*)model.get())->findMaterial(name); }
inline void showPart(const std::shared_ptr<Model>& model, const char* part, bool on) { ((ModelCalls*)model.get())->show(part, on); }
struct Tailor; struct Materials; struct HitColor; struct Reactions;
typedef std::function<bool(const HitInfo&)> HitTest;
typedef std::function<Reaction(const HitInfo&, const HitSource&)> ReactCall;
typedef std::function<void(unsigned short, const HitInfo&, const HitSource&)> HitCall;
typedef std::function<void(const HitInfo&, const HitSource&)> HurtCall;
template <class F> struct Event {
    virtual ~Event(); virtual void v2(); virtual void v3();
    virtual void listen(const std::function<F>& call);              // 0x20
};
template <class T, class U> inline const T& as(const U& value) { return reinterpret_cast<const T&>(value); }
template <class T> inline T& at(void* object, int offset) { return *(T*)((char*)object + offset); }

// The parts of the enemy that hurt ("AttkColCom") and are hurt ("DmgColCom").
struct AttackPart {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) FOUR(3)
    virtual void setName(const char* name) noexcept;                // 0x80
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;                      // 0xa8
    char _8[0x80 - 8];
    Vector3f mOffset;                                               // 0x80, as in DamagePart
    char _90[0xf088 - 0x90];
    std::shared_ptr<Event<void(unsigned short, const HitInfo&, const HitSource&)>> mHit;  // 0xf088
    char _f098[0xf0d0 - 0xf098];
    HitTest mCanHit;                                                // 0xf0d0
    void moved();                                                   // 0x0fb6b70
    void setOffset(const Vector3f& offset) { mOffset = offset; moved(); }
    void setCanHit(HitTest call) { mCanHit = call; }
};
struct DamagePart {
    FOUR(0) FOUR(1) FOUR(2) FOUR(3)
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;                      // 0xa8
    char _8[0x80 - 8];
    Vector3f mOffset;                                               // 0x80
    char _90[0x330 - 0x90];
    ReactCall mOnHit;                                               // 0x330
    char _360[0x10];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mHurt;                // 0x370
    char _380[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mGuarded;             // 0x3c8
    char _3d8[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mTouched;             // 0x420
    void moved();                                                   // 0x0fb6b70
    void setOffset(const Vector3f& offset) { mOffset = offset; moved(); }
    void setOnHit(ReactCall call) { mOnHit = call; }
};

// The call is built first, then the part is read from the member.
inline void listenHit(const std::shared_ptr<AttackPart>& part, const HitCall& call) { part->mHit->listen(call); }
inline void listenHurt(const std::shared_ptr<DamagePart>& part, const HurtCall& call) { part->mHurt->listen(call); }
inline void listenGuarded(const std::shared_ptr<DamagePart>& part, const HurtCall& call) { part->mGuarded->listen(call); }
inline void listenTouched(const std::shared_ptr<DamagePart>& part, const HurtCall& call) { part->mTouched->listen(call); }

// Shapes and what the constructors of the two parts get.
struct Shape {
    enum Kind : unsigned char { cSphere, cPlane, cCapsule, cBox };
    Shape(Kind kind) : mKind(kind) {}
    virtual ~Shape() {}
    Kind mKind;                                                     // 0x8
    void* mData;                                                    // 0x10
};
struct SphereShape : Shape {                                        // vtable 0x1c50b98
    SphereShape(float radius) : Shape(cSphere), mSphere() { mData = &mSphere; mSphere.radius = radius; }
    struct Sphere { int kind; float radius; } mSphere;
};
struct CapsuleShape : Shape {                                       // vtable 0x1c50b20
    CapsuleShape() : Shape(cCapsule) { mData = &mCapsule; }
    CapsuleShape(float radius, float half) : CapsuleShape() { mCapsule.radius = radius; mCapsule.half = half; }
    struct alignas(8) Data { Data() : kind(2), radius(0), half(0) {} int kind; float radius, half; } mCapsule;
};
struct ShapeEntry { char _0[0xa0]; };
struct AnyShape { AnyShape(const Shape& o) noexcept; AnyShape(const AnyShape& o) noexcept : AnyShape(reinterpret_cast<const Shape&>(o)) {} alignas(16) char mRoom[0x50]; };       // 0x00cd2e0
struct PlaceAt { Vector3f mPosition; nn::util::Quaternion mRotation; };
extern const PlaceAt cIdentity;                                     // 0x1cc6e10
struct ShapePlace { Vector3f mOffset; nn::util::Quaternion mRotation; Vector3f mScale; };
struct LayerEntry {                                                 // a shape written out here: at a bone, with a layer and a group
    LayerEntry(const Shape& shape, const char* bone, const PlaceAt& place, int layer, int group)
        : mShape(shape), mScale(Vector3f::ConstantOne), mLayer(layer), mGroup(group) { mBone = bone; mPlace.mPosition = place.mPosition; mPlace.mRotation = place.mRotation; }
    AnyShape mShape;
    void* m_50 = nullptr;
    const char* mBone;                                              // 0x58
    PlaceAt mPlace;                                                 // 0x60
    Vector3f mScale;                                                // 0x80
    int mLayer, mGroup;                                             // 0x90
};
static_assert(sizeof(LayerEntry) == 0xa0, "");
struct AttackParams {                                               // vtable 0x1b5adc8
    AttackParams(std::shared_ptr<Owner> owner, const void* settings, std::shared_ptr<Body> node) : mSettings(settings), mNode(node), mOwner(owner) {}
    virtual ~AttackParams() {}
    void addShape(const Shape& shape) noexcept;                     // 0x00cd4a0: not at a bone
    void addShape(const Shape& shape, const char* bone) noexcept;   // 0x00cdae0
    void addShape(const Shape& shape, const char* bone, const ShapePlace& place) noexcept;                 // 0x00cdd00
    const void* mSettings;                                          // 0x8
    std::weak_ptr<Owner> mNode, mOwner;                             // 0x10, 0x20
    std::vector<ShapeEntry> mShapes;                                // 0x30
};
struct DamageParams {                                               // vtable 0x1b5b828
    DamageParams(std::shared_ptr<Owner> owner, const void* settings, std::shared_ptr<Body> node) : mSettings(settings), mNode(node), mOwner(owner), mIsTrigger(false) {}
    virtual ~DamageParams() {}
    void addShape(const Shape& shape) noexcept;                     // 0x00df820
    void addShape(const Shape& shape, const ShapePlace& place) noexcept;                                   // 0x00e0640
    void addShape(const Shape& shape, const char* bone) noexcept;   // 0x00e0860
    void addShape(const Shape& shape, const char* bone, const ShapePlace& place) noexcept;                 // 0x00e0a70
    const void* mSettings;
    std::weak_ptr<Owner> mNode, mOwner;
    std::vector<ShapeEntry> mShapes;
    bool mIsTrigger;                                                // 0x48
};

inline void addLayer(AttackParams& params, const Shape& shape, const char* bone, int layer, int group) noexcept {
    const LayerEntry entry(shape, bone, cIdentity, layer, group);
    reinterpret_cast<std::vector<LayerEntry>&>(params.mShapes).push_back(entry);
}

// The rotation of a shape, from three angles. sinCos is that of actor/sin_cos.h once more, so that it can have its own counts.
inline void sinCos(float* sin, float* cos, float x) {
    const float half = x >= 0.0f ? 0.5f : -0.5f;
    const float turns = float(int(half + x * nn::util::detail::Float1Divided2Pi));
    x = x - nn::util::detail::Float2Pi * turns;
    float sign;
    if (x > nn::util::detail::FloatPiDivided2) {
        x = nn::util::detail::FloatPi - x;
        sign = -1.0f;
    } else if (x < -nn::util::detail::FloatPiDivided2) {
        x = -nn::util::detail::FloatPi - x;
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    const float square = x * x;
    const float* s = nn::util::detail::SinCoefficients;
    const float* c = nn::util::detail::CosCoefficients;
    *sin = x * (((((-s[0] * square + s[1]) * square - s[2]) * square + s[3]) * square - s[4]) * square + 1.0f);
    *cos = sign * (((((-c[0] * square + c[1]) * square - c[2]) * square + c[3]) * square - c[4]) * square + 1.0f);
}
__attribute__((always_inline)) inline nn::util::Quaternion rotationFrom(float x, float y, float z) {
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    sinCos(&sinZ, &cosZ, z * 0.5f);
    sinCos(&sinX, &cosX, x * 0.5f);
    sinCos(&sinY, &cosY, y * 0.5f);
    nn::util::Quaternion made;
    made.mValue = nn::util::Vector3f::Lanes{cosZ * (sinX * cosY) + sinZ * (cosX * sinY), cosZ * (cosX * sinY) - sinZ * (sinX * cosY), sinZ * (cosX * cosY) - cosZ * (sinX * sinY), cosZ * (cosX * cosY) + sinZ * (sinX * sinY)};
    return made;
}

// The capsule with which an enemy moves ("CharCtrlCom").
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
    CapsuleSettings(float radius, float half) : mCapsule(radius, half) { _40 = 0.5f; _44 = 0.5f; _48 = 0.01f; _58 = nullptr; }
    CapsuleData mCapsule;                                           // 0x60
};
struct Message {
    Message(unsigned kind, unsigned sender, void* data) : mKind(kind), mSender(sender), mData(data) {}
    unsigned mKind, mSender; void* mData;
};
struct PhysicsActor { FOUR(0) FOUR(1) virtual void setName(const char* name); };                          // 0x40
struct Controller { char _0[0x18]; PhysicsActor** mActor; };
struct Contact; struct ContactState; struct BlockState;             // what the callbacks of the capsule get, not known
typedef std::function<void(const Contact&, const ContactState&)> ContactCall;
typedef std::function<void(const Contact&, const BlockState&)> BlockCall;                                  // the counts say that it is another type
struct ControllerLink {
    char _0[0x38]; Controller* mController; char _40[0x40];
    Event<void(const Contact&, const ContactState&)>* mTouched;     // 0x80
    char _88[0x50];
    Event<void(const Contact&, const BlockState&)>* mBlocked;       // 0xd8
};
struct Walk {
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4();
    virtual void receive(const Message& m) noexcept;                // 0x90
    FOUR(5) FOUR(6) virtual void a7();
    virtual void setE0(float value) noexcept;                       // 0xe0
    char _8[0x150];
    ControllerLink* mLink;                                          // 0x158
    char _160[0x1c4 - 0x160];
    bool m_1c4;
    void setActorName(const char* name) noexcept { mLink->mController->mActor[0]->setName(name); }
};
struct Solid {                                                      // the body of an enemy that does not walk ("Collision")
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4(); virtual void b4();
    virtual void receive(const Message& m) noexcept;                // 0x90
    virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;                      // 0xa8
    char _8[0x80 - 8];
    Vector3f mOffset;                                               // 0x80
    void moved();                                                   // 0x0fb6b70
    void setOffset(const Vector3f& offset) { mOffset = offset; moved(); }
};
#undef FOUR
inline void send(std::shared_ptr<Walk> part, unsigned kind, unsigned sender) { if (part) part->receive(Message(kind, sender, nullptr)); }

inline void send(std::shared_ptr<Solid> part, unsigned kind, unsigned sender) { if (part) part->receive(Message(kind, sender, nullptr)); }
inline void listenTouched(const std::shared_ptr<Walk>& part, const ContactCall& call) { part->mLink->mTouched->listen(call); }
inline void listenBlocked(const std::shared_ptr<Walk>& part, const BlockCall& call) { part->mLink->mBlocked->listen(call); }

// Functions of the game.
void clearLayersOf(Walk* part, unsigned layers) noexcept;
MAKER void clearLayers(std::shared_ptr<Walk> part, unsigned layers) noexcept { beforeClip(); clearLayersOf(part.get(), layers); }                                     // material_bits.cpp, a copy for each enemy
void addLayerTo(DamagePart* part) noexcept;
MAKER void addLayer(std::shared_ptr<DamagePart> part) noexcept { beforeClip(); addLayerTo(part.get()); }                    // 0x01cc210, a copy for each enemy: layer 0x80 for all its shapes
#define INTO(T) NOESCAPE std::shared_ptr<T>* out
void insertWalkInto(INTO(Walk), Node* parent, NOESCAPE const Name& name, Before* before, const Scene& scene, const CapsuleSettings& settings);
MAKER std::shared_ptr<Walk> insertWalk(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const CapsuleSettings& settings) {    // a copy for each enemy
    std::shared_ptr<Walk> made; beforeClip(); insertWalkInto(&made, parent, name, before.get(), scene, settings); return made;
}
void insertSolidInto(INTO(Solid), Node* parent, NOESCAPE const Name& name, Before* before, const Scene& scene, const Shape& shape, NOESCAPE const bool& on);
MAKER std::shared_ptr<Solid> insertSolid(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on) {        // 0x01841c0
    std::shared_ptr<Solid> made; beforeClip(); insertSolidInto(&made, parent, name, before.get(), scene, shape, on); return made;
}
__attribute__((used)) inline void otherSolid(std::shared_ptr<Solid>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on) { *out = insertSolid(e, name, before, scene, shape, on); }
void insertModelInto(INTO(Model), Node* parent, NOESCAPE const Name& name, Before* before, NOESCAPE const ModelSource& source, const std::weak_ptr<Object>& world);
MAKER std::shared_ptr<Model> insertModel(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const ModelSource& source, const std::weak_ptr<Object>& world) {  // 0x0142660
    std::shared_ptr<Model> made; beforeClip(); insertModelInto(&made, parent, name, before.get(), source, world); return made;
}
// The same, but nothing is made while the parent is being closed.
inline std::shared_ptr<Model> prependModel(Node* parent, const Name& name, const ModelSource& source, const std::weak_ptr<Object>& world) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    return insertModel(parent, name, std::shared_ptr<Before>(*(const std::shared_ptr<Before>*)&parent->mFirstChild), source, world);
}
struct Joint {};                                                    // something at a bone of the model
struct BoneJoint : Joint {};
void makeJointInto(INTO(BoneJoint), Model* model, const char* bone, const Vector3f& offset, const nn::util::Quaternion& rotation, const Vector3f& scale);
MAKER std::shared_ptr<BoneJoint> makeJoint(Model* model, const char* bone, const Vector3f& offset, const nn::util::Quaternion& rotation, const Vector3f& scale) {     // 0x105c140
    std::shared_ptr<BoneJoint> made; makeJointInto(&made, model, bone, offset, rotation, scale); return made;
}
void insertAttackInto(INTO(AttackPart), Node* parent, NOESCAPE const Name& name, Before* before, const AttackParams& params);
MAKER std::shared_ptr<AttackPart> insertAttack(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const AttackParams& params) {        // 0x0043220
    std::shared_ptr<AttackPart> made; beforeClip(); insertAttackInto(&made, parent, name, before.get(), params); return made;
}
void insertDamageInto(INTO(DamagePart), Node* parent, NOESCAPE const Name& name, Before* before, const DamageParams& params);
MAKER std::shared_ptr<DamagePart> insertDamage(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const DamageParams& params) {        // 0x00869f0
    std::shared_ptr<DamagePart> made; beforeClip(); insertDamageInto(&made, parent, name, before.get(), params); return made;
}
void makeClipsInto(INTO(Clips), Node* parent, const Name& name, const std::shared_ptr<Model>& model);
MAKER std::shared_ptr<Clips> makeClips(Node* parent, const Name& name, const std::shared_ptr<Model>& model) {                                               // 0x0177a70
    std::shared_ptr<Clips> made; makeClipsInto(&made, parent, name, model); return made;
}
// One motion from the file, for the enemies that load them here.
struct Motion; struct MotionData;
struct MotionSource { std::shared_ptr<MotionData> mObject; void* mMore; };
void findMotionInto(NOESCAPE MotionSource* out, const Archive* archive, const char* name);
MAKER MotionSource findMotion(const Archive* archive, const char* name) { MotionSource made; findMotionInto(&made, archive, name); return made; }                       // 0x1046550
void makeMotionInto(INTO(Motion), MotionData* data, void* more, Bones* bones);
MAKER std::shared_ptr<Motion> makeMotion(MotionSource source, Bones* bones) { std::shared_ptr<Motion> made; beforeClip(); makeMotionInto(&made, source.mObject.get(), source.mMore, bones); return made; }    // 0x1033cd0
// What happens at one frame of a motion.
struct Cue { virtual ~Cue(); };
struct CueInfo;                                                     // perhaps nothing is passed; the type keeps the counts apart
typedef std::function<void(const CueInfo*)> CueCall;
struct CallCue : Cue {                                              // vtable 0x1b60e00
    CallCue() {}
    CallCue(float frame) : mFrame(frame) {}
    virtual ~CallCue();
    float mFrame;                                                   // 0x8
    CueCall mCall;                                                  // 0x10
    void setCall(CueCall call) { mCall = call; }
};
struct MotionFlags { int _0; unsigned mBits; bool loops() const { return mBits >> 2 & 1; } };
struct MotionHead { char _0[0x18]; MotionFlags* mFlags; };
// In the game a std::vector; 0x0168850 is its __push_back_slow_path. Written out, because the game asks for the free place the other way round
// (limit > end) than our library (end < limit).
struct CueList {
    void grow(std::unique_ptr<Cue>&& cue);                          // 0x0168850
    void push_back(std::unique_ptr<Cue>&& cue) {
        std::unique_ptr<Cue>* end = mEnd;
        if (mLimit > end) { ::new ((void*)end) std::unique_ptr<Cue>(std::move(cue)); ++mEnd; }
        else grow(std::move(cue));
    }
    std::unique_ptr<Cue> *mBegin, *mEnd, *mLimit;
};
struct MotionCues {
    CueList mCues;
    std::shared_ptr<Clips> mClips;                                  // 0x18
    std::shared_ptr<Motion> mMotion;                                // 0x28
    bool mLoops;                                                    // 0x38
    void setMotion(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) {
        mClips = clips; mMotion = motion;
        if (mMotion) mLoops = ((MotionHead*)mMotion.get())->mFlags->loops();
    }
};
// Motions with a start, a loop and an end, played by a small machine of its own.
struct LoopMotionClips {
    __attribute__((noinline, used)) void set(const std::shared_ptr<Motion>& start, const std::shared_ptr<Motion>& loop, const std::shared_ptr<Motion>& end) noexcept;         // 0x0184a20
    std::shared_ptr<Motion> mStart, mLoop, mEnd;
};
#ifndef PARTS_FILE                                                  // not once more in the second source file (actor/EnemyLoadParts.h)
void LoopMotionClips::set(const std::shared_ptr<Motion>& start, const std::shared_ptr<Motion>& loop, const std::shared_ptr<Motion>& end) noexcept { mStart = start; mLoop = loop; mEnd = end; }
#endif
struct LoopMotion { char _0[0x1a0]; };
void setClipsOf(LoopMotion* motion, Clips* clips);
MAKER void setClips(LoopMotion* motion, std::shared_ptr<Clips> clips) noexcept { beforeClip(); setClipsOf(motion, clips.get()); }                             // 0x07c2f30
__attribute__((used)) inline void otherClips(LoopMotion* motion, const std::shared_ptr<Clips>& clips) { setClips(motion, clips); }
struct StunMotion { char _0[0x1e0]; };
void setUpOf(StunMotion* motion, Clips* clips, Motion* a, Motion* b, Motion* c, Motion* d, Motion* e);
MAKER void setMotions(StunMotion* motion, std::shared_ptr<Clips> clips, std::shared_ptr<Motion> a, std::shared_ptr<Motion> b, std::shared_ptr<Motion> c, std::shared_ptr<Motion> d,
    std::shared_ptr<Motion> e) noexcept { beforeClip(); setUpOf(motion, clips.get(), a.get(), b.get(), c.get(), d.get(), e.get()); }                             // 0x07c3910
__attribute__((used)) inline void otherMotions(StunMotion* m, const std::shared_ptr<Clips>& c, const std::shared_ptr<Motion>& a, const std::shared_ptr<Motion>& b) { setMotions(m, c, a, b, a, b, a); }
void makeTailorInto(INTO(Tailor), void* owner, void* player, Animator* animator, void* setup, const Name& name);
MAKER std::shared_ptr<Tailor> makeTailor(void* owner, void* player, std::shared_ptr<Animator> animator, void* setup, const Name& name) {                       // 0x0e3ea00
    std::shared_ptr<Tailor> made; beforeClip(); makeTailorInto(&made, owner, player, animator.get(), setup, name); return made;
}
void addWaterSurfaceFrom(void* owner, Tailor* tailor, bool on, bool off, const Name& event, const Name& name, float a, float b);
MAKER void addWaterSurface(void* owner, std::shared_ptr<Tailor> tailor, bool on, bool off, const Name& event, const Name& name, float a, float b) {         // 0x0e3ecc0
    beforeClip(); addWaterSurfaceFrom(owner, tailor.get(), on, off, event, name, a, b);
}
void makeMaterialsInto(INTO(Materials), Node* parent, const Name& name, const std::shared_ptr<Model>& model);
MAKER std::shared_ptr<Materials> makeMaterials(Node* parent, const Name& name, const std::shared_ptr<Model>& model) {                                       // 0x01769b0
    std::shared_ptr<Materials> made; makeMaterialsInto(&made, parent, name, model); return made;
}
void makeHitColorInto(INTO(HitColor), Node* parent, const Name& name, const std::shared_ptr<Materials>& materials);
MAKER std::shared_ptr<HitColor> makeHitColor(Node* parent, const Name& name, const std::shared_ptr<Materials>& materials) {                                 // 0x01771b0
    std::shared_ptr<HitColor> made; makeHitColorInto(&made, parent, name, materials); return made;
}
#undef INTO
#define WATER_SURFACE addWaterSurface(this, mTailor, true, false, NAME("WaterEvent"), NAME("TailorWaterSurface"), 1.0f, 0.1f);
struct ColorCalls { char _0[0xd0]; std::shared_ptr<Tailor> mTailor; void setTailor(std::shared_ptr<Tailor> tailor) { mTailor = tailor; } };

// What the enemy does when something happens, bodies not written, and the settings of its parts.
extern const char cAttack[], cThrow[], cDamage[];
bool contact(const std::weak_ptr<Self>&, const HitInfo&) noexcept;
void hit(const std::weak_ptr<Self>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
void thrown(const std::weak_ptr<Self>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
Reaction react(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;
void damaged(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;
void guarded(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;
void touched(const std::weak_ptr<Self>&, const HitInfo&, const HitSource&) noexcept;
Reaction reactFor(Self*, const HitInfo&, const HitSource&) noexcept;                                      // some calls get the enemy itself
void damagedFor(Self*, const HitInfo&, const HitSource&) noexcept;
bool contact(Self*, const HitInfo&) noexcept;                                                              // and others too
void hit(Self*, unsigned short, const HitInfo&, const HitSource&) noexcept;
void guarded(Self*, const HitInfo&, const HitSource&) noexcept;
#define TEST_THIS(F) [this](const HitInfo& info) { return F(this, info); }
#define HIT_THIS(F) [this](unsigned short kind, const HitInfo& info, const HitSource& from) { F(this, kind, info, from); }
#define TEST(F) [self](const HitInfo& info) { return F(self, info); }
#define REACT(F) [self](const HitInfo& info, const HitSource& from) -> Reaction { return F(self, info, from); }
#define REACT_THIS(F) [this](const HitInfo& info, const HitSource& from) -> Reaction { return F(this, info, from); }
#define HURT_THIS(F) [this](const HitInfo& info, const HitSource& from) { F(this, info, from); }
void bounced(Self*, const Contact&, const ContactState&) noexcept;
void blocked(Self*, const Contact&, const BlockState&) noexcept;
void bounced(const std::weak_ptr<Self>&, const Contact&, const ContactState&) noexcept;
void blocked(const std::weak_ptr<Self>&, const Contact&, const BlockState&) noexcept;
#define CONTACT [self](const Contact& info, const ContactState& state) { bounced(self, info, state); }
#define CONTACT_THIS [this](const Contact& info, const ContactState& state) { bounced(this, info, state); }
#define BLOCK [self](const Contact& info, const BlockState& state) { blocked(self, info, state); }
#define BLOCK_THIS [this](const Contact& info, const BlockState& state) { blocked(this, info, state); }
#define HIT(F) [self](unsigned short kind, const HitInfo& info, const HitSource& from) { F(self, kind, info, from); }
#define HURT(F) [self](const HitInfo& info, const HitSource& from) { F(self, info, from); }

struct Place;                                                       // a matrix, 0x30 bytes
void placeBody(Before* body, const Place& place);                   // 0x0fb68e0
struct EnemyBase : Node {
    virtual void v80(); virtual void v88();
    virtual void ready();                                           // 0x90
    virtual void v98(); virtual void va0();
    virtual std::shared_ptr<Object> makeMore();                     // 0xa8
    void more() { makeMore(); }                                     // its result is thrown away
    const std::shared_ptr<Before>& firstChild() const { return *(const std::shared_ptr<Before>*)&mFirstChild; }
    char _88[0xa8 - 0x88];
    unsigned mId;                                                   // 0x00a8
    char _ac[0xbc - 0xac];
    int mItem;                                                      // 0x00bc
    unsigned char mItemKind;                                        // 0x00c0
    int m_c4;                                                       // 0x00c4
    unsigned char m_c8;
    char _c9[0xd4 - 0xc9];
    int m_d4;
    unsigned char m_d8;
    char _d9[0x130 - 0xd9];
    std::shared_ptr<File> mFile;                                    // 0x0130
    char _140[0x1b0 - 0x140];
    char mPlayer[0x260 - 0x1b0];                                    // 0x01b0
    char mPlace[0x2b0 - 0x260];                                     // 0x0260
    void placeFirst() { if (Before* body = firstChild().get()) placeBody(body, *(const Place*)mPlace); }
    char mStates[0xff0 - 0x2b0];                                    // 0x02b0: the states that are objects
};
// The motions that the reaction states hold (0x5357b0, 0x575870).
struct StateMotions {
    char _0[0x18];
    std::shared_ptr<Motion> mFirst, mSecond;                        // 0x18, 0x28
    __attribute__((noinline, used)) void setFirst(std::shared_ptr<Motion> motion) noexcept;
    __attribute__((noinline, used)) void setSecond(std::shared_ptr<Motion> motion) noexcept;
};
#ifndef PARTS_FILE                                                  // not once more in the second source file (actor/EnemyLoadParts.h)
void StateMotions::setFirst(std::shared_ptr<Motion> motion) noexcept { mFirst = motion; }
void StateMotions::setSecond(std::shared_ptr<Motion> motion) noexcept { mSecond = motion; }
#endif
// The state in which the enemy is stunned and can be thrown (0x0bc0).
struct StunState;
void setThrowAttackOf(StunState* state, AttackPart* part);
MAKER void setThrowAttack(StunState* state, std::shared_ptr<AttackPart> part) { beforeClip(); setThrowAttackOf(state, part.get()); }                          // 0x07d5670
__attribute__((used)) inline void otherThrow(StunState* state, const std::shared_ptr<AttackPart>& part) { setThrowAttack(state, part); }
#define THROWN_BY(PART) setThrowAttack((StunState*)((char*)this + 0xbd0), PART);
// The machine as makeTailor gets it: written so that its address is computed once more there.
#define MACHINE (&mMachine.mFrames - 2)
#define SELF_POINTER sharedFrom<Self>(weak_from())
// The states: the enemy's own ones and those that are objects. A bit for each tells which it is.
template <int N> struct States : TableMachine<Self, N> {
    void setOwner(Self* owner) { this->mOwner = owner; for (int i = 0; i < (N + 7) / 8; i++) this->mIsObject.mBytes[i] = 0; }
    void set(int i, const char* name, void (Self::*enter)(unsigned char), void (Self::*run)(), void (Self::*leave)(unsigned char) = nullptr) {
        this->mSlots[i].enter = enter; this->mSlots[i].run = run; this->mSlots[i].leave = leave;
        this->mIsObject.mBytes[i / 8] &= ~(1 << i % 8);
        this->mNames[i] = name;
    }
    void set(int i, const char* name, void* object) {
        this->mSlots[i].object = (StateObject<Self>*)object;
        this->mIsObject.mBytes[i / 8] |= 1 << i % 8;
        this->mNames[i] = name;
    }
};
template <int N> void change(States<N>* machine, unsigned char state) noexcept;                            // state_changes.cpp, a copy for each enemy
#define OBJECT_STATE(I, AT, TEXT) mMachine.set(I, TEXT, (char*)this + AT);
#define REACTION_STATES(I) \
    OBJECT_STATE(I, 0x2b0, "mBraceReactionState") \
    OBJECT_STATE(I + 1, 0x400, "mBurnReactionState") \
    OBJECT_STATE(I + 2, 0x5a0, "mDamageReactionState") \
    OBJECT_STATE(I + 3, 0x6f0, "mDeadReactionState") \
    OBJECT_STATE(I + 4, 0x8a0, "mDefenseReactionState") \
    OBJECT_STATE(I + 5, 0x9f0, "mDisapearReactionState") \
    OBJECT_STATE(I + 6, 0xa20, "mFallReactionState") \
    OBJECT_STATE(I + 7, 0xb20, "mHazyReactionState") \
    OBJECT_STATE(I + 8, 0xbc0, "mStunReactionState") \
    OBJECT_STATE(I + 9, 0xf40, "mSuspendReactionState") \
    OBJECT_STATE(I + 10, 0xf80, "mVacuumReactionState")
// The capsule that moves the enemy. What follows inside (THEN, LISTEN) still belongs to the block of the settings.
#define WALK(PART, NAMED, RADIUS, HALF, THEN) { \
        CapsuleSettings settings(RADIUS, HALF); \
        settings.mContactOffset = 0.01f; \
        settings.mStepOffset = 0.01f; \
        mWalk = insertWalk(this, NAME(PART), nullptr, scene, settings); \
        mWalk->setActorName(NAMED); \
        THEN \
    }
#define MODEL(PART, MODELNAME) \
    ModelSource source = findModel(file.get(), MODELNAME); \
    mModel = insertModel(this, NAME(PART), std::shared_ptr<Before>(firstChild()), source, Manager::instance().mWorld);
#define MODEL_BODY as<std::shared_ptr<Body>>(mModel)
#define SELF_OWNER std::shared_ptr<Owner>(reinterpret_cast<std::shared_ptr<Owner>&&>((std::shared_ptr<Self>&&)SELF_POINTER))
// The part that hurts, with one shape at a bone.
#define ATTACK(PART, NAMED, RADIUS, BONE, LISTEN) ATTACK_CALLS(PART, NAMED, RADIUS, BONE, mAttack->setEnabled(true); mAttack->setCanHit(TEST(contact)); LISTEN)
#define ATTACK_CALLS(PART, NAMED, RADIUS, BONE, CALLS) { \
        AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY); \
        SphereShape sphere(RADIUS); \
        shapes.addShape(sphere, BONE); \
        mAttack = insertAttack(this, NAME(PART), std::shared_ptr<Before>(mModel), shapes); \
        mAttack->setName(NAMED); \
        CALLS \
    }
// The part that hurts when the enemy is thrown, with a capsule.
#define THROW_ATTACK(PART, NAMED, RADIUS, HALF, BONE) { \
        AttackParams shapes(SELF_OWNER, cThrow, MODEL_BODY); \
        CapsuleShape capsule(RADIUS, HALF); \
        addLayer(shapes, capsule, BONE, 0x21, mId); \
        mThrowAttack = insertAttack(this, NAME(PART), std::shared_ptr<Before>(mModel), shapes); \
        mThrowAttack->setName(NAMED); \
        mThrowAttack->setEnabled(false); \
        listenHit(mThrowAttack, HIT(thrown)); \
    }
#define DAMAGE(PART, RADIUS, BONE, LISTEN) DAMAGE_CALLS(PART, RADIUS, BONE, mDamage->setOnHit(REACT(react)); listenHurt(mDamage, HURT(damaged)); listenGuarded(mDamage, HURT(guarded)); LISTEN)
#define DAMAGE_CALLS(PART, RADIUS, BONE, CALLS) { \
        SphereShape sphere(RADIUS); \
        DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY); \
        shapes.addShape(sphere, BONE); \
        mDamage = insertDamage(this, NAME(PART), std::shared_ptr<Before>(mModel), shapes); \
        CALLS \
    }
#define COLORS(MATERIALS, COLOR) \
    mMaterials = makeMaterials(this, NAME(MATERIALS), mModel); \
    mHitColor = makeHitColor(this, NAME(COLOR), mMaterials); \
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);


// The reactions, where they stand in the set-up; most enemies have them in a function of their own (families/mid/reactions.cpp).
enum Kind { Brace = 3, Burn = 8, Damage = 6, Dead = 11, Defense = 7, Disappear = 2, Fall = 9, Hazy = 4, Stun = 5, Suspend = 1, Vacuum = 10 };
typedef std::function<void(const HitInfo&)> ReactionCall;
struct Reactions {
    char _0[0x58];
    std::shared_ptr<HitColor> mColor;                               // 0x58
    char _68[0x80 - 0x68];
    ReactionCall mCall;                                             // 0x80
    char _b0[0xca - 0xb0];
    unsigned short mWithout;                                        // 0xca: a bit for each reaction that the enemy does not have
    char _cc[2];
    unsigned char mStates[0x10];                                    // 0xce
    bool m_de;
    char _df[0x171 - 0xdf];
    bool m_171;
    char _172[0x294 - 0x172];
    float m_294;
    void on(Kind kind, int state) { mStates[kind] = state; mWithout &= ~(1 << kind); }
    void off(Kind kind) { mWithout |= 1 << kind; }
    void allOff() { mWithout = 0xffff; }
    void allow(Kind kind) { mWithout &= ~(1 << kind); }
    void setCall(ReactionCall call) { mCall = call; }
    void setColor(const std::shared_ptr<HitColor>& color) { mColor = color; }
};
void makeReactionsInto(NOESCAPE std::shared_ptr<Reactions>* out, Node* parent, const Name& name, const void* settings);
MAKER std::shared_ptr<Reactions> makeReactions(Node* parent, const Name& name, const void* settings) { std::shared_ptr<Reactions> made; makeReactionsInto(&made, parent, name, settings); return made; }     // 0x0169080
void loadEnemy(Node* enemy, const Name& name, const std::shared_ptr<Clips>& clips);                       // enemy_load.cpp, a copy for each enemy
extern const char cReactions[];
#define CUE(F) [self](const CueInfo*) { F(self); }
void reacted(Self* self, const HitInfo& info);
void reacted(const std::weak_ptr<Self>& self, const HitInfo& info);
#define ON(KIND, STATE) mReactions->on(KIND, STATE);
#define OFF(KIND) mReactions->off(KIND);
#define ALL_ON(FIRST) ON(Brace, FIRST) ON(Burn, FIRST + 1) ON(Damage, FIRST + 2) ON(Dead, FIRST + 3) ON(Defense, FIRST + 4) ON(Disappear, FIRST + 5) \
    ON(Fall, FIRST + 6) ON(Hazy, FIRST + 7) ON(Stun, FIRST + 8) ON(Suspend, FIRST + 9) ON(Vacuum, FIRST + 10)
#define CALL_THIS mReactions->setCall([this](const HitInfo& info) { reacted(this, info); });
#define CALL_SELF mReactions->setCall([self](const HitInfo& info) { reacted(self, info); });

// What a reaction state is set up with (EnemyParams.h has the same with other names).
struct BodySetup {                                                  // vtable 0x1b51778
    BodySetup() {}
    BodySetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : mClips(clips), mFirst(motion), mSecond(motion) { mKind = 1; }
    __attribute__((noinline)) BodySetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> first, std::shared_ptr<Motion> second) : mClips(clips), mFirst(first), mSecond(second) { mKind = first == second; }     // 0x05ea9c0
    __attribute__((noinline)) virtual ~BodySetup() {}               // 0x00266e0
    std::shared_ptr<Clips> mClips;                                  // 0x8
    std::shared_ptr<Motion> mFirst, mSecond, m_38;                  // 0x18
    float m_48 = 0;
    std::shared_ptr<Motion> m_50, m_60;
    unsigned char mKind = 0, m_71 = 0;                              // 0x70
};
struct ClipSetup : BodySetup {                                      // vtable 0x1b517f8: no motion of its own
    ClipSetup() {}
    ClipSetup(std::shared_ptr<Clips> clips) : BodySetup(clips, nullptr) {}
};
struct DeadSetup : BodySetup {                                      // vtable 0x1b517d8
    DeadSetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : BodySetup(clips, motion) {}
    __attribute__((noinline)) DeadSetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> first, std::shared_ptr<Motion> second) : BodySetup(clips, first, second) {}     // 0x06aaae0, a copy for each enemy
};
struct DamageSetup : BodySetup {                                    // vtable 0x1b517b8
    __attribute__((noinline)) DamageSetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> first, std::shared_ptr<Motion> second) : BodySetup(clips, first, second) { mKind = 1; }     // 0x05ea570
};
struct BodyState { void setUp(NOESCAPE const BodySetup& setup); };  // 0x07cbe20
struct OwnedState;
void tellOwnerOf(OwnedState* state, const void* owner, const void* count);
__attribute__((weak, noinline)) void tellOwner(OwnedState* state, const std::weak_ptr<Self>& owner) noexcept { beforeClip(); tellOwnerOf(state, ((void* const*)&owner)[0], ((void* const*)&owner)[1]); }                                   // 0x06b3ed0
__attribute__((used)) inline void otherTell(OwnedState* state, const std::weak_ptr<Self>& owner) { tellOwner(state, owner); }
__attribute__((used)) inline void otherSetups(BodyState* state, const std::shared_ptr<Clips>& clips, const std::shared_ptr<Motion>& a, const std::shared_ptr<Motion>& b) { { DamageSetup setup(clips, a, b); state->setUp(setup); } DeadSetup setup(clips, a, b); state->setUp(setup); }
#define DAMAGE_STATE(...) { \
        DamageSetup setup(mClips, __VA_ARGS__); \
        setup.mKind = 2; \
        at<BodyState>(this, 0x5b0).setUp(setup); \
    }
// The body of the dead enemy stays: the end of the set-up for some enemies.
#define BODY_STATES(...) { \
        DeadSetup setup(mClips, __VA_ARGS__); \
        setup.mKind = 2; \
        at<BodyState>(this, 0x700).setUp(setup); \
        at<unsigned char>(this, 0x820) = 20; \
        { \
            std::weak_ptr<Self> owner = self; \
            tellOwner((OwnedState*)((char*)this + 0x560), owner); \
            tellOwner((OwnedState*)((char*)this + 0x840), owner); \
            tellOwner((OwnedState*)((char*)this + 0xfb0), owner); \
        } \
    }

// Used elsewhere with other names, so that these stay parameters.
__attribute__((used)) inline void otherModel(ModelSource* out, const Archive* archive, const char* name) { *out = findModel(archive, name); }
__attribute__((used)) inline void otherWalk(std::shared_ptr<Walk>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const CapsuleSettings& settings) { *out = insertWalk(e, name, before, scene, settings); }
__attribute__((used)) inline void otherLayers(const std::shared_ptr<Walk>& part, unsigned layers) { clearLayers(part, layers); }
__attribute__((used)) inline void otherLayer(const std::shared_ptr<DamagePart>& part) { addLayer(part); }
__attribute__((used)) inline void otherTailor(std::shared_ptr<Tailor>* out, void* owner, void* player, const std::shared_ptr<Clips>& animator, void* setup, const Name& name) { *out = makeTailor(owner, player, animator, setup, name); }
__attribute__((used)) inline void otherMotion(MotionSource* source, std::shared_ptr<Motion>* out, const Archive* archive, const char* name, Bones* bones) { *source = findMotion(archive, name); *out = makeMotion(*source, bones); }
__attribute__((used)) inline void otherJoint(std::shared_ptr<BoneJoint>* out, Model* model, const char* bone, const Vector3f& a, const nn::util::Quaternion& b, const Vector3f& c) { *out = makeJoint(model, bone, a, b, c); }
__attribute__((used)) inline void otherReactions(std::shared_ptr<Reactions>* out, Node* e, const Name& name, const void* settings) { *out = makeReactions(e, name, settings); }
__attribute__((used)) inline void otherSurface(void* e, const std::shared_ptr<Tailor>& tailor, const Name& a, const Name& b, bool on, bool off, float x, float y) { addWaterSurface(e, tailor, on, off, a, b, x, y); }

// Materials of the enemy's own (a copy of the model's), and a clip that moves them.
struct MaterialClip; struct MaterialClipData; struct MaterialPlace;
struct OwnMaterials {
    char _0[0xa0];
    MaterialPlace** mPlaces; char _a8[0x10]; int mCount;            // 0xa0, 0xb8
    MaterialPlace* place(int i) const { return i < mCount ? mPlaces[i] : nullptr; }
};
void makeOwnMaterialsInto(NOESCAPE std::shared_ptr<OwnMaterials>* out, Node* parent, NOESCAPE const Name& name, const std::shared_ptr<Model>& model, NOESCAPE const int& count);
MAKER std::shared_ptr<OwnMaterials> makeOwnMaterials(Node* parent, const Name& name, const std::shared_ptr<Model>& model, const int& count) {               // 0x01c1290
    std::shared_ptr<OwnMaterials> made; beforeClip(); makeOwnMaterialsInto(&made, parent, name, model, count); return made;
}
__attribute__((used)) inline void otherOwnMaterials(std::shared_ptr<OwnMaterials>* out, Node* e, const Name& name, const std::shared_ptr<Model>& model, const int& count) { *out = makeOwnMaterials(e, name, model, count); }
struct MaterialSource { std::shared_ptr<MaterialClipData> mObject; void* mMore; };
void findMaterialClipInto(NOESCAPE MaterialSource* out, const Archive* archive, const char* name);
MAKER MaterialSource findMaterialClip(const Archive* archive, const char* name) { MaterialSource made; findMaterialClipInto(&made, archive, name); return made; }        // 0x1046840
__attribute__((used)) inline void otherMaterialClip(MaterialSource* out, const Archive* archive, const char* name) { *out = findMaterialClip(archive, name); }
void makeMaterialClipFrom(NOESCAPE std::shared_ptr<MaterialClip>* out, NOESCAPE const MaterialSource& source, MaterialPlace* place);
MAKER std::shared_ptr<MaterialClip> makeMaterialClip(MaterialSource source, MaterialPlace* place) {                                                          // 0x0fe7170
    std::shared_ptr<MaterialClip> made; beforeClip(); makeMaterialClipFrom(&made, source, place); return made;
}
__attribute__((used)) inline void otherClipOf(std::shared_ptr<MaterialClip>* out, const MaterialSource& source, MaterialPlace* place) { *out = makeMaterialClip(source, place); }

// The shadow under a jumping enemy.
struct Shadow;
void makeShadowInto(NOESCAPE std::shared_ptr<Shadow>* out, Node* parent, NOESCAPE const Name& name);
MAKER std::shared_ptr<Shadow> makeShadow(Node* parent, const Name& name) { std::shared_ptr<Shadow> made; beforeClip(); makeShadowInto(&made, parent, name); return made; }    // 0x0303140
__attribute__((used)) inline void otherShadow(std::shared_ptr<Shadow>* out, Node* e, const Name& name) { *out = makeShadow(e, name); }
bool jumpContact(const std::weak_ptr<Self>&, const HitInfo&) noexcept;
void jumpHit(const std::weak_ptr<Self>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
void makeOwnColorInto(NOESCAPE std::shared_ptr<HitColor>* out, Node* parent, NOESCAPE const Name& name, const std::shared_ptr<OwnMaterials>& materials, NOESCAPE const int& place);
MAKER std::shared_ptr<HitColor> makeOwnColor(Node* parent, const Name& name, const std::shared_ptr<OwnMaterials>& materials, const int& place) {               // 0x01c1540
    std::shared_ptr<HitColor> made; beforeClip(); makeOwnColorInto(&made, parent, name, materials, place); return made;
}
__attribute__((used)) inline void otherOwnColor(std::shared_ptr<HitColor>* out, Node* e, const Name& name, const std::shared_ptr<OwnMaterials>& materials, const int& place) { *out = makeOwnColor(e, name, materials, place); }
}
}
