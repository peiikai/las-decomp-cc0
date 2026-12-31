// An actor makes its skeleton model from the model file and puts it in front of its first part (or of another one).
// Names are guesses; the texts are from the game.
// build: lto movers_inserted.cpp
#include "actor/ModelParts.h"

namespace per {
template <int N, int cAt> struct Body : Node {
    typedef std::shared_ptr<BeforeOf<N>> First;
    First& first() { return *(First*)&mFirstChild; }                // 0x80
    ModelCalls* model() { return (ModelCalls*)mModel.get(); }
    char _88[0x130 - 0x88];
    const Archive* mArchive;                                        // 0x130
    char _138[cAt - 0x138];
    std::shared_ptr<Mover<N>> mModel;
};
typedef Mover<122> Skeleton;
#define MODEL(CLASS, AT, FILE, TEXT, BEFORE) struct CLASS : Body<122, AT> { void makeModel() noexcept; }; \
    __attribute__((used)) void CLASS::makeModel() noexcept { \
        ModelSource source = findModel(mArchive, FILE); \
        mModel = insertPart<Skeleton>(this, NAME(TEXT), BEFORE, source, Manager::instance().mWorld); \
    }
// family 0x35a430 _ZN3per5Gesso9makeModelEv
MODEL(Gesso, 0x1000, "Gesso", "Gesso:SklMdlComp", First(first()))
// family 0x371e80 _ZN3per11GiantBubble9makeModelEv
MODEL(GiantBubble, 0x1000, "GiantBubble", "GiantBubble:SklMdlComp", First(first()))
// family 0x466f80 _ZN3per6Kuribo9makeModelEv
MODEL(Kuribo, 0x1000, "Kuribo", "Kuribo:SklMdlComp", First(first()))
// family 0x509c70 _ZN3per8Minigler9makeModelEv
MODEL(Minigler, 0x1000, "Minigler", "Minigler:SklMdlComp", First(first()))
// family 0x5ffc40 _ZN3per11PotDemonPot9makeModelEv
MODEL(PotDemonPot, 0x1000, "PotDemonPot", "DemonPot:SklMdlComp", First(first()))
// family 0x70b210 _ZN3per6Teresa9makeModelEv
MODEL(Teresa, 0x1000, "Teresa", "Teresa:SklMdlComp", First(first()))
// family 0x7a4d90 _ZN3per6Zombie9makeModelEv
MODEL(Zombie, 0x1000, "Zombie", "Zombie:SklModelComp", First(first()))
// family 0xab6370 _ZN3per13ChainFoothold9makeModelEv
MODEL(ChainFoothold, 0x2b8, "ChainFoothold", "ChainFoothold:SklMdlComp", First(first()))

// The same with more to do afterwards.
struct PukuPuku : Body<122, 0x1008> { void makeModel() noexcept; unsigned char lit() const { return *((const unsigned char*)this + 0xff0); } };
// family 0x60fd30 _ZN3per8PukuPuku9makeModelEv
__attribute__((used)) void PukuPuku::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "PukuPuku");
    mModel = insertPart<Skeleton>(this, NAME("PukuPuku:SklMdlComp"), First(first()), source, Manager::instance().mWorld);
    if (lit() == 1) model()->setLit(true);
}
struct Angler : Body<122, 0x1000> { void makeModel() noexcept; };
// family 0x190e30 _ZN3per6Angler9makeModelEv
__attribute__((used)) void Angler::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "Angler");
    mModel = insertPart<Skeleton>(this, NAME("Angler:SklMdlComp"), First(first()), source, Manager::instance().mWorld);
    model()->setOffset(nn::util::Vector3f(0.0f, 1.5f, 0.0f));
}
struct Unnamed : Body<122, 0x14c0> { void makeModel(); };
// family 0xcf2970 _ZN3per7Unnamed9makeModelEv
__attribute__((used)) void Unnamed::makeModel() {
    ModelSource source = modelAt(mArchive, 0);
    mModel = insertPart<Skeleton>(this, NAME("SkeletalModelCom"), First(first()), source, Manager::instance().mWorld);
    model()->setShadow(false);
    model()->setOffset(nn::util::Vector3f(0.0f, 0.0f, -0.7f));
}
inline nn::util::Vector3f scaled(const nn::util::Vector3f& v, float s) { nn::util::Vector3f r; r.mValue = v.mValue * s; return r; }
struct AnglerBlock : Body<122, 0x2a8> { void makeModel() noexcept; bool isLarge() const { return *((const bool*)this + 0xc4); } };
// family 0xa65000 _ZN3per11AnglerBlock9makeModelEv
__attribute__((used)) void AnglerBlock::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "AnglerBlock");
    mModel = insertPart<Skeleton>(this, NAME("AnglerBlock:SklModelComp"), First(first()), source, Manager::instance().mWorld);
    nn::util::Vector3f offset(0.0f, -0.5f, 0.0f);
    if (isLarge()) {
        model()->setScale(scaled(nn::util::Vector3f::ConstantOne, 1.5f));
        offset = nn::util::Vector3f(0.0f, -0.75f, 0.0f);
    }
    model()->setOffset(offset);
}
// family 0xbac1e0 _ZN3per11HiploopMask9makeModelEv
MODEL(HiploopMask, 0x2a8, "HiploopMask", "HiploopMask:SklModelComp", First())
// family 0xb47e90 _ZN3per13EyegoreSwitch9makeModelEv
MODEL(EyegoreSwitch, 0x2a8, "EyegoreSwitch", "EyegoreSwitch:SklMdlComp", First())
struct Pakkun : Body<122, 0x1010> { void makeModel() noexcept; First& stem() { return *(First*)((char*)this + 0xff0); } };
// family 0x55ed60 _ZN3per6Pakkun9makeModelEv
__attribute__((used)) void Pakkun::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "Pakkun");
    mModel = insertPart<Skeleton>(this, NAME("Pakkun:SklModelCom"), stem(), source, Manager::instance().mWorld);
}
struct Joint;
struct Shape { char _0[0x60]; struct Inner { char _0[0x10]; struct Data { char _0[0x38]; const Archive** mBones; }* mData; }* mInner; };
int findBone(const Archive* bones, const char* name) noexcept;             // 0x0178c90
struct Albatoss : Body<122, 0x1000> {
    void makeModel() noexcept;
    int mBody, mEye, mFeathers;                                     // 0x1010: the numbers of its materials
    int mWings[4];                                                  // 0x101c
};
// family 0x164ba0 _ZN3per8Albatoss9makeModelEv
__attribute__((used)) void Albatoss::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "Albatoss");
    mModel = insertPart<Skeleton>(this, NAME("Albatoss:SklMdlComp"), First(first()), source, Manager::instance().mWorld);
    ModelCalls* first = model();
    mBody = mEye = mFeathers = -1;
    mBody = first->findMaterial("body_low__MI_body");
    mEye = model()->findMaterial("body_low__MI_eye");
    mFeathers = model()->findMaterial("feathers_low__MI_body");
    const Archive* const* bones = model()->mShape->mInner->mData->mBones;
    mWings[0] = findBone(*bones, "wing_L_c");
    mWings[1] = findBone(*bones, "wing_R_c");
    mWings[2] = findBone(*bones, "wing_L_f2");
    mWings[3] = findBone(*bones, "wing_R_f2");
}
void makeJointInto(NOESCAPE std::shared_ptr<Joint>* out, ModelCalls* model, const char* bone, const nn::util::Vector3f& offset, const nn::util::Quaternion& rotation, const nn::util::Vector3f& scale);     // 0x105c140
MAKER std::shared_ptr<Joint> makeJoint(ModelCalls* model, const char* bone, const nn::util::Vector3f& offset, const nn::util::Quaternion& rotation, const nn::util::Vector3f& scale) {
    std::shared_ptr<Joint> made; makeJointInto(&made, model, bone, offset, rotation, scale); return made;
}
struct FishingBoat : Body<122, 0x2a8> { void makeModel() noexcept; char _2b8[0x448 - 0x2b8]; std::shared_ptr<Joint> mJoint; };
// family 0xb6a7d0 _ZN3per11FishingBoat9makeModelEv
__attribute__((used)) void FishingBoat::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "FishingBoat");
    mModel = insertPart<Skeleton>(this, NAME("FishingBoat:SklMdlComp"), First(first()), source, Manager::instance().mWorld);
    mJoint = makeJoint(model(), "FishingBoat", nn::util::Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne);
}

// Not in the game: keeps the two makers from knowing their arguments.
__attribute__((used)) void otherUses(ModelSource* out, std::shared_ptr<Joint>* joint, const Archive* archive, int index, ModelCalls* model, const char* bone, const nn::util::Vector3f& offset, const nn::util::Quaternion& rotation) {
    *out = modelAt(archive, index);
    *joint = makeJoint(model, bone, offset, rotation, offset);
}

// And with the other class of models.
struct CraneGameButton : Body<121, 0x2a8> { void makeModel(const First& before); };
// family 0xae6c10 _ZN3per15CraneGameButton9makeModelERKNSt3__110shared_ptrINS_8BeforeOfILi121EEEEE
__attribute__((used)) void CraneGameButton::makeModel(const First& before) {
    ModelSource source = findModel(mArchive, "CraneGameButton");
    if (source.mMore) mModel = insertPart<Mover<121>>(this, NAME("Model"), before, source, Manager::instance().mWorld);
}
struct Bomb : Body<121, 0x2a8> { std::shared_ptr<Mover<121>> makeModel() noexcept; };
// family 0xa8a650 _ZN3per4Bomb9makeModelEv
__attribute__((used)) std::shared_ptr<Mover<121>> Bomb::makeModel() noexcept {
    ModelSource source = findModel(mArchive, "Bomb");
    return insertPart<Mover<121>>(this, NAME("ObjBomb::SkeletalModelCom1"), First(first()), source, Manager::instance().mWorld);
}
struct Named : Body<121, 0x330> { void makeModel(); struct Info { const char* mModel; char _8[0x68]; float mScale; }; const Info* info() const { return *(const Info**)((char*)this + 0x2b8); } char _340[0x20]; const Archive* mOther; };
// family 0x141fd0 _ZN3per5Named9makeModelEv
__attribute__((used)) void Named::makeModel() {
    if (!mOther) return;
    const std::weak_ptr<Object>& world = Manager::instance().mWorld;
    ModelSource source = findModel(mOther, info()->mModel);
    mModel = insertPart<Mover<121>>(this, NAME("SkeletalModelComp"), First(first()), source, world);
    float scale = info()->mScale;
    model()->setScale(nn::util::Vector3f(scale, scale, scale));
}
}
