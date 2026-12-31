// The enemy "Karakoro" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY karakoro
#include "actor/EnemySetUp.h"
#include <stdexcept>
#include <string.h>

template <> __attribute__((noinline)) std::shared_ptr<per::ENEMY::Self> sharedFrom(const std::weak_ptr<Object>& p) { return dynamicPointerCast<per::ENEMY::Self>(std::shared_ptr<Object>(p)); }        // 0x04424e0
namespace per {
namespace ENEMY {
struct ShortText {                                                  // up to 31 characters, stored in place
    char mText[0x20] = {};
    size_t mLength = 0;                                             // 0x20
    ShortText(const Name& name) {
        if (name.size() >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = name.size();
        if (mLength) memcpy(mText, name.data(), mLength);
        mText[mLength] = '\0';
    }
    void append(const Name& more) {
        if (mLength + more.size() >= sizeof(mText)) throw std::length_error("Length error.");
        if (more.size()) memcpy(mText + mLength, more.data(), more.size());
        mLength += more.size();
        mText[mLength] = '\0';
    }
};
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void nameClips();                                               // 0x04444e0, named_clips.cpp
    void makeAttack(const std::weak_ptr<Self>& self);               // 0x0444a70
    void makeDamage(const std::weak_ptr<Self>& self);               // 0x0444cc0
    void makeMotions(const std::weak_ptr<Self>& self);              // 0x04451c0
    void makeReaction(const std::weak_ptr<Self>& self);             // 0x0445390
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Walk) X(SpinUp) X(SpinAttack) X(SpinAttackEnd) X(ShellCloseWait) X(ShellOpen) X(HoleInCentering) X(HoleIn) X(HoleWait) X(HoleTremble) X(HoleOut) X(CorrectAnswer)
#undef X
    void leaveHoleOut(unsigned char next);
    States<24> mMachine;                                            // 0x0ff0
    char _states[0x1590 - 0xff0 - sizeof(States<24>)];
    std::shared_ptr<Motion> mMotions[11];                           // 0x1590
    std::shared_ptr<Model> mModel;                                  // 0x1640
    std::shared_ptr<Clips> mClips;                                  // 0x1650
    std::shared_ptr<Walk> mWalk;                                    // 0x1660
    std::shared_ptr<AttackPart> mAttack;                            // 0x1670: guess
    char _1680[0x16c0 - 0x1680];
    std::shared_ptr<Tailor> mTailor;                                // 0x16c0
    std::shared_ptr<HitColor> mHitColor;                            // 0x16d0
    std::shared_ptr<OwnMaterials> mMaterials;                       // 0x16e0
    std::shared_ptr<MaterialClip> mMaterialClip;                    // 0x16f0
};
static_assert(__builtin_offsetof(Self, mModel) == 0x1640 && __builtin_offsetof(Self, mMaterialClip) == 0x16f0, "");

// family 0x0440de0 _ZN3per8karakoro4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const std::weak_ptr<Self> self = SELF_POINTER;
    ShortText color(NAME("Karakoro"));                              // in two pieces: the stores show it
    color.append(NAME("Green"));
    mMachine.setOwner(this);
#define X(I, S) mMachine.set(I, #S, &Self::enter##S, &Self::run##S);
    X(0, Wait) X(1, Walk) X(2, SpinUp) X(3, SpinAttack) X(4, SpinAttackEnd) X(5, ShellCloseWait) X(6, ShellOpen) X(7, HoleInCentering) X(8, HoleIn) X(9, HoleWait) X(10, HoleTremble)
    mMachine.set(11, "HoleOut", &Self::enterHoleOut, &Self::runHoleOut, &Self::leaveHoleOut);
    X(12, CorrectAnswer)
#undef X
    REACTION_STATES(13)
    const Scene& scene = currentScene();
    WALK("Karakoro:CharCtrlCom", "Karakoro", 0.69f, 0.1f, mWalk->setE0(0.49999997f); send(mWalk, 0x91f737c8, mId);)
    std::shared_ptr<File> file = mFile;
    MODEL("Karakoro:SklMdlCom", color.mText)
    nameClips();
    makeAttack(self);
    makeDamage(self);
    makeMotions(self);
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    mMaterials = makeOwnMaterials(this, NAME("Karakoro:MatAnim"), mModel, 2);
    mHitColor = makeOwnColor(this, NAME("Karakoro:DmgColor"), mMaterials, 0);
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mMaterialClip = makeMaterialClip(findMaterialClip(file.get(), color.mText), mMaterials->place(1));
    makeReaction(self);
    more();
    ready();
}
}
}
