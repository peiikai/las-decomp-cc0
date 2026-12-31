// Sets up the two parts that change the materials of an enemy: "<Enemy>:MtlAnimComp" plays material animations and
// "<Enemy>:DmgClrComp" uses it to color the enemy when it is hurt. The names of the classes are those in the strings.
// build: lto
#include "actor/Factory.h"

struct EnemyModel; struct MaterialAnimation; struct DamageColor;
void* newPart(void*, const Name&, const void*);
// Stand-ins: the game's functions (0x1769b0 and 0x1771b0) make the parts as children of owner. The bodies here are not decompiled.
__attribute__((noinline)) std::shared_ptr<MaterialAnimation> newMaterialAnimation(void* owner, const Name& name, const std::shared_ptr<EnemyModel>& model) {
    return std::shared_ptr<MaterialAnimation>(static_cast<MaterialAnimation*>(newPart(owner, name, model.get())), [](MaterialAnimation*) {});
}
__attribute__((noinline)) std::shared_ptr<DamageColor> newDamageColor(void* owner, const Name& name, const std::shared_ptr<MaterialAnimation>& animation) {
    return std::shared_ptr<DamageColor>(static_cast<DamageColor*>(newPart(owner, name, animation.get())), [](DamageColor*) {});
}

namespace per {
template <int AnimationAt> struct Colored {
    char _0[0x1000];
    std::shared_ptr<EnemyModel> mModel;          // 0x1000
    char _1010[AnimationAt - 0x1010];
    std::shared_ptr<MaterialAnimation> mMaterialAnimation;
    std::shared_ptr<DamageColor> mDamageColor;
};

struct Albatoss : Colored<0x1140> { __attribute__((used)) void makeColors() noexcept; };
// family 0x0165180 _ZN3per8Albatoss10makeColorsEv
void Albatoss::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Albatoss:MtlAnimComp", 20), mModel);
    mDamageColor = newDamageColor(this, Name("Albatoss:DmgClrComp", 19), mMaterialAnimation);
}

struct Angler : Colored<0x10e0> { __attribute__((used)) void makeColors() noexcept; };
// family 0x0191690 _ZN3per6Angler10makeColorsEv
void Angler::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Angler:MtlAnimComp", 18), mModel);
    mDamageColor = newDamageColor(this, Name("Angler:DmgClrComp", 17), mMaterialAnimation);
}

struct Dodongo : Colored<0x1128> { __attribute__((used)) void makeColors() noexcept; };
// family 0x031cab0 _ZN3per7Dodongo10makeColorsEv
void Dodongo::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Dodongo:MtlAnimComp", 19), mModel);
    mDamageColor = newDamageColor(this, Name("Dodongo:DmgClrComp", 18), mMaterialAnimation);
}

struct Gesso : Colored<0x1040> { __attribute__((used)) void makeColors() noexcept; };
// family 0x035aa10 _ZN3per5Gesso10makeColorsEv
void Gesso::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Gesso:MtlAnimComp", 17), mModel);
    mDamageColor = newDamageColor(this, Name("Gesso:DmgClrComp", 16), mMaterialAnimation);
}

struct Hiploop : Colored<0x1060> { __attribute__((used)) void makeColors() noexcept; };
// family 0x03d5bf0 _ZN3per7Hiploop10makeColorsEv
void Hiploop::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Hiploop:MtlAnimComp", 19), mModel);
    mDamageColor = newDamageColor(this, Name("Hiploop:DmgClrComp", 18), mMaterialAnimation);
}

struct Kuribo : Colored<0x1070> { __attribute__((used)) void makeColors() noexcept; };
// family 0x0467b10 _ZN3per6Kuribo10makeColorsEv
void Kuribo::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Kuribo:MtlAnimComp", 18), mModel);
    mDamageColor = newDamageColor(this, Name("Kuribo:DmgClrComp", 17), mMaterialAnimation);
}

struct Minigler : Colored<0x1040> { __attribute__((used)) void makeColors() noexcept; };
// family 0x050a250 _ZN3per8Minigler10makeColorsEv
void Minigler::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Minigler:MtlAnimComp", 20), mModel);
    mDamageColor = newDamageColor(this, Name("Minigler:DmgClrComp", 19), mMaterialAnimation);
}

struct Zombie : Colored<0x1070> { __attribute__((used)) void makeColors() noexcept; };
// family 0x07a5650 _ZN3per6Zombie10makeColorsEv
void Zombie::makeColors() noexcept {
    mMaterialAnimation = newMaterialAnimation(this, Name("Zombie:MtlAnimComp", 18), mModel);
    mDamageColor = newDamageColor(this, Name("Zombie:DmgClrComp", 17), mMaterialAnimation);
}
}
