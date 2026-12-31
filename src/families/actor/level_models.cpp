// Things and enemies of a level make their models and what belongs to them. Like models.cpp and model_clips.cpp in ../mid.
// Names are guesses; the texts are from the game.
// build: lto ../mid/movers_inserted.cpp bone_dictionary.cpp
#include "actor/BoneDictionary.h"
#include "actor/ModelParts.h"
#define USED __attribute__((used))

namespace per {
struct Hold : Object {}; struct BoneJoint : Hold {};
struct Body;
void makeJointInto(NOESCAPE std::shared_ptr<BoneJoint>* out, ModelCalls* model, const char* bone, const nn::util::Vector3f& offset, const nn::util::Quaternion& rotation, const nn::util::Vector3f& scale);     // 0x105c140
MAKER std::shared_ptr<BoneJoint> makeJoint(ModelCalls* model, const char* bone, const nn::util::Vector3f& offset, const nn::util::Quaternion& rotation, const nn::util::Vector3f& scale) {
    std::shared_ptr<BoneJoint> made; makeJointInto(&made, model, bone, offset, rotation, scale); return made;
}
#define JOINT(MODEL, BONE) makeJoint(MODEL, BONE, nn::util::Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne)

// A thing with a model; the numbers are the class of the model and its place.
template <int N, int cAt> struct Thing : Node {
    typedef std::shared_ptr<BeforeOf<N>> First;
    First& first() { return *(First*)&mFirstChild; }                // 0x80
    ModelCalls* model() { return (ModelCalls*)mModel.get(); }
    char _88[0x130 - 0x88];
    std::shared_ptr<Archive> mFile;                                 // 0x130
    char _140[cAt - 0x140];
    std::shared_ptr<Mover<N>> mModel;
};
struct ThingBody;                                                   // what makeBody returns
struct ThingCalls {
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
    virtual void placed();                                          // 0x090: guess
    V(19) V(20)
    virtual std::shared_ptr<ThingBody> makeBody();                  // 0x0a8: guess
#undef V
};


// family 0x0a772c0 _ZN3per8Baseball5setUpEv
struct Baseball : Thing<121, 0x2a8> {
    void finish() {
        { std::shared_ptr<ThingBody> body = ((ThingCalls*)this)->makeBody(); }
        ((ThingCalls*)this)->placed();
    }
    void setUp();
};
USED void Baseball::setUp() {
    std::shared_ptr<Archive> file = mFile;
    if (file) {
        ModelSource source = findModel(file.get(), "Baseball");
        if (source.mMore) mModel = insertPart<Mover<121>>(this, NAME("Model"), First(), source, Manager::instance().mWorld);
    }
    finish();
}

// family 0x033b1f0 _ZN3per7DonPawn9makePartsEv
struct DonPawn : Thing<121, 0x13e0> {
    void makeParts();
    std::shared_ptr<Animation> mAnimation;                          // 0x13f0
    char _1400[0x15f0 - 0x1400];
    std::shared_ptr<Hold> mHead;                                    // 0x15f0
};
USED void DonPawn::makeParts() {
    std::shared_ptr<Archive> file = mFile;
    ModelSource source = findModel(file.get(), "DonPawn");
    mModel = insertPart<Mover<121>>(this, NAME("DonPawn:SkeletalModelCom"), First(first()), source, Manager::instance().mWorld);
    mAnimation = makeAnimation(this, NAME("DonPawn:SkeletalAnimation"), mModel);
    mHead = JOINT(*(ModelCalls* const*)&mModel, "head");
}

// family 0x05e2420 _ZN3per12PotDemonKing10makeModelsEv
struct PotDemonKing : Thing<122, 0x1000> {
    void makeModels() noexcept;
    std::shared_ptr<Mover<122>> mDummy;                             // 0x1010, the second of the two
    char _1020[0x1940 - 0x1020];
    std::shared_ptr<Hold> mLeftHand, mRightHand, mFires[3];         // 0x1940
};
USED void PotDemonKing::makeModels() noexcept {
    {
        ModelSource source = findModel(mFile.get(), "PotDemonKing");
        const std::weak_ptr<Object>& world = Manager::instance().mWorld;
        const char* const names[] = {"PotDemon:SklMdlCompMain", "PotDemon:SklMdlCompDummy"};
        for (int i = 0; i < 2; i++) (&mModel)[i] = insertPart<Mover<122>>(this, Name(names[i], __builtin_strlen(names[i])), First(first()), source, world);
    }
    mLeftHand = JOINT(model(), "hand_L");
    mRightHand = JOINT(model(), "hand_R");
    static const char* const cFires[] = {"fire_a", "fire_b", "fire_c"};
    for (int i = 0; i < 3; i++) mFires[i] = JOINT(model(), cFires[i]);
}

struct Bones { void* _0; const BoneDictionary* mNames; };
struct Shape { char _0[0x60]; struct Inner { char _0[0x10]; struct Data { char _0[0x38]; const Bones** mBones; }* mData; }* mInner; };
inline int findName(const BoneDictionary* names, const char* name) { return names ? names->find(name) : -1; }
struct Dodongo : Thing<122, 0x1000> { void makeModel() noexcept; int mHead; };       // 0x1010
// family 0x031b220 _ZN3per7Dodongo9makeModelEv
USED void Dodongo::makeModel() noexcept {
    ModelSource source = findModel(mFile.get(), "Dodongo");
    mModel = insertPart<Mover<122>>(this, NAME("Dodongo:SklMdlComp"), First(first()), source, Manager::instance().mWorld);
    mHead = findName((*model()->mShape->mInner->mData->mBones)->mNames, "head");
}

struct Blade; struct GrassShade : Object {};
struct Lawn : Object {};                                            // guess: what the blades are put into, a type of its own for its run counts
void shadeInto(NOESCAPE std::shared_ptr<GrassShade>* out, const std::shared_ptr<Mover<121>>& model);
MAKER std::shared_ptr<GrassShade> makeShade(const std::shared_ptr<Mover<121>>& model) { std::shared_ptr<GrassShade> made; shadeInto(&made, model); return made; }        // 0x0ba88b0
struct GrassPlace { nn::util::Vector3f mOffset; nn::util::Quaternion mRotation; nn::util::Vector3f mScale; };
struct Placer { void placeInto(GrassPlace* out) const; };           // 0x0fb68e0
struct Grass2x2 : Thing<121, 0x2a8> {
    void setUp();
    void bladeInto(NOESCAPE std::shared_ptr<Blade>* out, const GrassPlace& place, unsigned id, const std::shared_ptr<Lawn>& parent, nn::util::Vector3f offset, bool isFront, bool isRight) noexcept;
    MAKER std::shared_ptr<Blade> makeBlade(const GrassPlace& place, unsigned id, std::shared_ptr<Lawn> parent, const nn::util::Vector3f& offset, bool isFront, bool isRight) noexcept {     // 0x0ba89c0
        std::shared_ptr<Blade> made; bladeInto(&made, place, id, parent, offset, isFront, isRight); return made;
    }
    Placer* placer() const { return *(Placer* const*)&mFirstChild; }        // 0x080
    const std::weak_ptr<Lawn>& lawn() const { return reinterpret_cast<const std::weak_ptr<Lawn>&>(mParent); }
    unsigned id() const { return *(const unsigned*)((const char*)this + 0xb0); }
    GrassPlace& place() { return *(GrassPlace*)((char*)this + 0x260); }
    std::shared_ptr<GrassShade> mShade;                             // 0x2b8
};
// family 0x0ba7f00 _ZN3per8Grass2x25setUpEv
USED void Grass2x2::setUp() {
    ((ThingCalls*)this)->placed();
    std::shared_ptr<Archive> file = mFile;
    ModelSource source = findModel(file.get(), "Grass2x2");
    mModel = insertPart<Mover<121>>(this, NAME("SkeletalModelCom"), First(), source, Manager::instance().mWorld);
    mShade = makeShade(mModel);
    if (placer()) placer()->placeInto(&place());
    makeBlade(place(), id(), lawn().lock(), nn::util::Vector3f(-0.75f, 0, -0.75f), false, false);
    makeBlade(place(), id(), lawn().lock(), nn::util::Vector3f(0.75f, 0, -0.75f), false, true);
    makeBlade(place(), id(), lawn().lock(), nn::util::Vector3f(-0.75f, 0, 0.75f), true, false);
    makeBlade(place(), id(), lawn().lock(), nn::util::Vector3f(0.75f, 0, 0.75f), true, true);
}
// Not in the game: keeps the maker from knowing its arguments.
USED void otherUses(std::shared_ptr<BoneJoint>* joint, ModelCalls* model, const char* bone, const nn::util::Vector3f& offset, const nn::util::Quaternion& rotation) {
    *joint = makeJoint(model, bone, offset, rotation, offset);
}
USED void otherBlades(Grass2x2* grass, std::shared_ptr<GrassShade>* shade, std::shared_ptr<Blade>* blade, const nn::util::Vector3f& offset, std::shared_ptr<Lawn> parent, bool isFront, bool isRight) {
    *shade = makeShade(grass->mModel);
    *blade = grass->makeBlade(grass[1].place(), 1, parent, offset, isFront, isRight);
}
}
