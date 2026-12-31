// The parts of the enemy "Karakoro" that hurt and that are hurt: two arms, and the one while it is thrown. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY karakoro_parts
#include "actor/EnemySetUp.h"
#include <stdexcept>
#include <string.h>

namespace per { namespace ENEMY {
struct ShortText {                                                  // up to 31 characters, stored in place
    char mText[0x20] = {};
    size_t mLength = 0;                                             // 0x20
    ShortText(const Name& name) { set(name); }
    ShortText(const char* text) { set(Name(text, strlen(text))); }
    void set(const Name& name) {
        if (name.size() >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = name.size();
        if (mLength) memcpy(mText, name.data(), mLength);
        mText[mLength] = '\0';
    }
};
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    typedef const std::weak_ptr<Self>& Me;
    void makeAttacks(Me self);
    void makeThrowAttack(Me self);
    void makeDamages(Me self);
    void makeAttack(Me self, int side, ShortText bone, const Vector3f& offset, ShortText part, ShortText name);          // 0x0447d40
    void makeDamage(Me self, int side, ShortText bone, const Vector3f& offset, ShortText part);                                  // 0x0446dc0
    char _ff0[0x1640 - 0xff0];
    std::shared_ptr<Model> mModel;                                  // 0x1640
    char _1650[0x1700 - 0x1650];
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x1700
};
static_assert(__builtin_offsetof(Self, mThrowAttack) == 0x1700, "");
struct LateEntry {                                                  // LayerEntry, but the layer is stored before the place
    LateEntry(const Shape& shape, const char* bone, const PlaceAt& place, int layer, int group) : mShape(shape) { mScale = Vector3f::ConstantOne; mBone = bone; mLayer = layer; mGroup = group; mPlace.mPosition = place.mPosition; mPlace.mRotation = place.mRotation; }
    AnyShape mShape;
    void* m_50 = nullptr;
    const char* mBone;                                              // 0x58
    PlaceAt mPlace;                                                 // 0x60
    Vector3f mScale;                                                // 0x80
    int mLayer, mGroup;                                             // 0x90
};
inline void addLayerLate(AttackParams& params, const Shape& shape, const char* bone, int layer, int group) noexcept {
    const LateEntry entry(shape, bone, cIdentity, layer, group);
    reinterpret_cast<std::vector<LayerEntry>&>(params.mShapes).push_back(reinterpret_cast<const LayerEntry&>(entry));
}
struct ArmSettings { char mBone[0x30]; };                           // the rest not known
extern const ArmSettings cAttackArms[2], cDamageArms[2];            // 0x16f2800, 0x16f2860: "arm_L_a", "arm_R_a"
} }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::ENEMY::Self>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // 0x043eb30
}}
template <> __attribute__((noinline)) std::shared_ptr<per::ENEMY::Self> sharedFrom(const std::weak_ptr<Object>& p) { return dynamicPointerCast<per::ENEMY::Self>(std::shared_ptr<Object>(p)); }        // 0x04424e0

namespace per { namespace ENEMY {
// family 0x0444a70 _ZN3per14karakoro_parts4Self11makeAttacksERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeAttacks(Me self) {
    makeAttack(self, 0, cAttackArms[0].mBone, Vector3f(0, 0, 0), NAME("Karakoro:AttkColCompLeft"), NAME("Karakoro:body_attack_left"));
    makeAttack(self, 1, cAttackArms[1].mBone, Vector3f(0, 0, 0), NAME("Karakoro:AttkColCompRight"), NAME("Karakoro:body_attack_right"));
}
// family 0x0444cc0 _ZN3per14karakoro_parts4Self15makeThrowAttackERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeThrowAttack(Me self) {
    AttackParams shapes(SELF_OWNER, cThrow, MODEL_BODY);
    CapsuleShape capsule(0.98f, 0.005f);
    addLayerLate(shapes, capsule, "n_hara", 0x21, mId);
    mThrowAttack = insertAttack(this, NAME("Karakoro:ThrowAttkColCom"), std::shared_ptr<Before>(mModel), shapes);
    mThrowAttack->setName("Karakoro:throw_attack");
    mThrowAttack->setEnabled(false);
    listenHit(mThrowAttack, HIT(thrown));
}
// family 0x04451c0 _ZN3per14karakoro_parts4Self11makeDamagesERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeDamages(Me self) {
    makeDamage(self, 0, cDamageArms[0].mBone, Vector3f(0, 0, 0), NAME("Karakoro:DmgColCompLeft"));
    makeDamage(self, 1, cDamageArms[1].mBone, Vector3f(0, 0, 0), NAME("Karakoro:DmgColCompRight"));
}
} }
