// An actor makes its skeleton model and at once the component that moves it. The file with the model is kept alive meanwhile.
// Names are guesses; the texts are from the game.
// build: lto movers_inserted.cpp ../actor/angles.cpp
#include "actor/ModelParts.h"

namespace per {
template <int cFile, int cModel, int cAnimation> struct Moved : Node {
    typedef std::shared_ptr<BeforeOf<121>> First;
    First& first() { return *(First*)&mFirstChild; }                // 0x80
    ModelCalls* model() { return (ModelCalls*)mModel.get(); }
    char _88[cFile - 0x88];
    std::shared_ptr<Archive> mFile;                                 // 0x130, 0x140
    char _file[cModel - cFile - 0x10];
    std::shared_ptr<Mover<121>> mModel;
    char _model[cAnimation - cModel - 0x10];
    std::shared_ptr<Animation> mAnimation;
};
#define PARTS(CLASS, MODEL, ANIMATION, FILE, NAME1, NAME2) struct CLASS : Moved<0x130, MODEL, ANIMATION> { void makeParts(); }; \
    __attribute__((used)) void CLASS::makeParts() { \
        std::shared_ptr<Archive> file = mFile; \
        ModelSource source = findModel(file.get(), FILE); \
        mModel = insertPart<Mover<121>>(this, NAME(NAME1), First(first()), source, Manager::instance().mWorld); \
        mAnimation = makeAnimation(this, NAME(NAME2), mModel); \
    }
// family 0x069ccb0 _ZN3per9ShadowZol9makePartsEv
PARTS(ShadowZol, 0x1400, 0x1410, "ShadowZol", "ShadowZol:SklMdlCom", "ShadowZol:SklAnimCom")
// family 0x06466c0 _ZN3per13ShadowAgahnim9makePartsEv
PARTS(ShadowAgahnim, 0x1400, 0x1420, "ShadowAgahnim", "SkeletalModelCom", "SkeletalAnimation")
// family 0x0683580 _ZN3per11ShadowGanon9makePartsEv
PARTS(ShadowGanon, 0x1240, 0x1250, "ShadowGanon", "SkeletalModelCom", "SkeletalAnimation")

struct Shape { char _0[0x60]; struct Inner { char _0[0x10]; struct Data { char _0[0x38]; const Archive** mBones; }* mData; }* mInner; };
int findBone(const Archive* bones, const char* name) noexcept;      // 0x0178c90
struct BossBlob : Moved<0x130, 0x1680, 0x1690> {
    void makeParts();
    const Archive* bones() { return *model()->mShape->mInner->mData->mBones; }
    char _16a0[0x1944 - 0x16a0];
    int mFront, mBack, mRight, mLeft;                               // 0x1944
};
// family 0x02146c0 _ZN3per8BossBlob9makePartsEv
__attribute__((used)) void BossBlob::makeParts() {
    std::shared_ptr<Archive> file = mFile;
    ModelSource source = findModel(file.get(), "BossBlob01");
    mModel = insertPart<Mover<121>>(this, NAME("SkeletalModelCom"), First(first()), source, Manager::instance().mWorld);
    mAnimation = makeAnimation(this, NAME("SkeletalAnimation"), mModel);
    ModelCalls* made = model();
    mFront = findBone(*made->mShape->mInner->mData->mBones, "BossBlob02_leg_front_c");
    mBack = findBone(*made->mShape->mInner->mData->mBones, "BossBlob02_leg_back_c");
    mRight = findBone(*made->mShape->mInner->mData->mBones, "BossBlob02_leg_R_c");
    mLeft = findBone(*made->mShape->mInner->mData->mBones, "BossBlob02_leg_L_c");
}

struct ShadowMove : Moved<0x140, 0x1410, 0x1420> { void makeParts(); };
struct ShowCalls {                                                  // the model once more
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15)
    virtual void setVisible(bool isOn);                             // 0x080: guess
};
// family 0x0647030 _ZN3per10ShadowMove9makePartsEv
__attribute__((used)) void ShadowMove::makeParts() {
    std::shared_ptr<Archive> file = mFile;
    ModelSource source = findModel(file.get(), "ShadowZol");
    mModel = insertPart<Mover<121>>(this, NAME("AgahnimMoveModel"), First(first()), source, Manager::instance().mWorld);
    ((ShowCalls*)mModel.get())->setVisible(false);
}

// What an enemy holds in its hand.
struct WeaponCalls {
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
    virtual void placed();                                          // 0x090: guess
    V(19) V(20)
    virtual std::shared_ptr<Object> makeBody();                     // 0x0a8: guess
#undef V
};
struct Weapon : Moved<0x130, 0x2f8, 0x308> {
    void setUpBase();                                               // 0x0cc93b0
    void modelMade();                                               // 0x0ccc900
    void giveBody() { std::shared_ptr<Object> body = ((WeaponCalls*)this)->makeBody(); }
};
#define WEAPON(CLASS, FILE, TEXT) struct CLASS : Weapon { void setUp(); }; \
    __attribute__((used)) void CLASS::setUp() { \
        setUpBase(); \
        std::shared_ptr<Archive> file = mFile; \
        ModelSource source = findModel(file.get(), FILE); \
        mModel = insertPart<Mover<121>>(this, NAME(TEXT), First(first()), source, Manager::instance().mWorld); \
        modelMade(); \
        giveBody(); \
        ((WeaponCalls*)this)->placed(); \
    }
// family 0x0a9f490 _ZN3per13BossblinSpear5setUpEv
WEAPON(BossblinSpear, "BossblinWeapon", "BossblinSpear:SkeletalModel")
// family 0x0c8ab80 _ZN3per15StalKnightSpear5setUpEv
WEAPON(StalKnightSpear, "StalKnightSpearWeapon", "StalKnightSpear:SkeletalModel")
// The same, and then the weapon is turned in the hand. The angles are in radians; -1.570796f is how the game has it (three steps off a quarter turn).
struct Turned { void setRotation(const nn::util::Quaternion& rotation); };                              // 0x0fb73c0
#define TURNED_WEAPON(CLASS, FILE, TEXT, X, Y, Z) struct CLASS : Weapon { void setUp(); }; \
    __attribute__((used)) void CLASS::setUp() { \
        setUpBase(); \
        std::shared_ptr<Archive> file = mFile; \
        ModelSource source = findModel(file.get(), FILE); \
        mModel = insertPart<Mover<121>>(this, NAME(TEXT), First(first()), source, Manager::instance().mWorld); \
        modelMade(); \
        giveBody(); \
        ((WeaponCalls*)this)->placed(); \
        nn::util::Quaternion turn = fromAngles(nn::util::Vector3f(X, Y, Z)); \
        if (mFirstChild) ((Turned*)mFirstChild)->setRotation(turn); \
    }
// family 0x0c738b0 _ZN3per12SoldierSpear5setUpEv
TURNED_WEAPON(SoldierSpear, "SoldierSpearWeapon", "SoldierSpear:SkeletalModel", 0.0f, 0.0f, 0.0f)
// family 0x0c0fd30 _ZN3per11MoblinSpear5setUpEv
TURNED_WEAPON(MoblinSpear, "MoblinSpearWeapon", "MoblinSpear:SkeletalModel", 0.0f, 0.0f, -1.570796f)
// family 0x0c117f0 _ZN3per13MoriblinSpear5setUpEv
TURNED_WEAPON(MoriblinSpear, "MoriblinSpearWeapon", "MoriblinSpear:SkeletalModel", 0.0f, 0.0f, -1.570796f)

// Several models of one actor, each with what moves it.
template <int cCount, int cModels> struct Several : Node {
    typedef std::shared_ptr<BeforeOf<121>> First;
    First& first() { return *(First*)&mFirstChild; }                // 0x80
    void makePart(int i, const ModelSource& source, const Name& model, const Name& animation);
    char _88[cModels - 0x88];
    std::shared_ptr<Mover<121>> mModels[cCount];
    std::shared_ptr<Animation> mAnimations[cCount];
};
template <int cCount, int cModels> __attribute__((used)) void Several<cCount, cModels>::makePart(int i, const ModelSource& source, const Name& model, const Name& animation) {
    mModels[i] = insertPart<Mover<121>>(this, model, First(first()), source, Manager::instance().mWorld);
    mAnimations[i] = makeAnimation(this, animation, mModels[i]);
}
// family 0x02a7eb0 _ZN3per7SeveralILi5ELi5288EE8makePartEiRKNS_6SourceERK4NameS7_
template struct Several<5, 0x14a8>;
// family 0x06f8780 _ZN3per7SeveralILi3ELi4872EE8makePartEiRKNS_6SourceERK4NameS7_
template struct Several<3, 0x1308>;
}
