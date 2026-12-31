// One arm of the enemy "Karakoro": the part of it that hurts, and the part that is hurt. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY karakoro_arms
#include "actor/EnemySetUp.h"

namespace per { namespace ENEMY {
struct CheckedName {                                                // Name, but nothing has no length
    CheckedName(const char* text, size_t length) : mText(text), mLength(text ? length : 0) {}
    const char* mText;
    size_t mLength;
};
struct ShortText {                                                  // up to 31 characters, stored in place
    char mText[0x20];
    size_t mLength;                                                 // 0x20
};
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    typedef const std::weak_ptr<Self>& Me;
    void makeAttack(Me self, unsigned char side, ShortText bone, const Vector3f& offset, ShortText part, ShortText name);
    void makeDamage(Me self, unsigned char side, ShortText bone, const Vector3f& offset, ShortText part);
    char _ff0[0x1640 - 0xff0];
    std::shared_ptr<Model> mModel;                                  // 0x1640
    char _1650[0x1670 - 0x1650];
    std::shared_ptr<AttackPart> mAttacks[2];                        // 0x1670: left and right
    std::shared_ptr<DamagePart> mDamages[2];                        // 0x1690
};
static_assert(__builtin_offsetof(Self, mAttacks) == 0x1670, "");
} }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::ENEMY::Self>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // 0x043eb30
}}
template <> __attribute__((noinline)) std::shared_ptr<per::ENEMY::Self> sharedFrom(const std::weak_ptr<Object>& p) { return dynamicPointerCast<per::ENEMY::Self>(std::shared_ptr<Object>(p)); }        // 0x04424e0

namespace per { namespace ENEMY {
// family 0x0447d40 _ZN3per13karakoro_arms4Self10makeAttackERKNSt3__18weak_ptrIS1_EEhNS0_9ShortTextERKN2nn4util8Vector3fES7_S7_
__attribute__((used)) void Self::makeAttack(Me self, unsigned char side, ShortText bone, const Vector3f& offset, ShortText part, ShortText name) {
    AttackParams shapes(SELF_OWNER, cAttack, MODEL_BODY);
    SphereShape sphere(0.76f);
    const ShapePlace place{offset, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    shapes.addShape(sphere, bone.mText, place);
    std::shared_ptr<AttackPart> made = insertAttack(this, as<Name>(CheckedName(part.mText, part.mLength)), std::shared_ptr<Before>(mModel), shapes);
    made->setName(name.mText);
    made->setEnabled(true);
    made->setCanHit(TEST(contact));
    listenHit(made, HIT(hit));
    mAttacks[side] = made;
}
// family 0x0446dc0 _ZN3per13karakoro_arms4Self10makeDamageERKNSt3__18weak_ptrIS1_EEhNS0_9ShortTextERKN2nn4util8Vector3fES7_
__attribute__((used)) void Self::makeDamage(Me self, unsigned char side, ShortText bone, const Vector3f& offset, ShortText part) {
    DamageParams shapes(SELF_OWNER, cDamage, MODEL_BODY);
    SphereShape sphere(0.75f);
    const ShapePlace place{offset, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    shapes.addShape(sphere, bone.mText, place);
    std::shared_ptr<DamagePart> made = insertDamage(this, as<Name>(CheckedName(part.mText, part.mLength)), std::shared_ptr<Before>(mModel), shapes);
    made->setOnHit(REACT(react));
    listenHurt(made, HURT(damaged));
    listenGuarded(made, HURT(guarded));
    mDamages[side] = made;
}
} }
