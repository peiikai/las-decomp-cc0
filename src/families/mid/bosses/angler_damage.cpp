// The parts of the boss "Angler" that are hurt. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY angler_damage
#include "actor/BossParts.h"

namespace per { namespace ENEMY {
extern const char cWeakPoint[], cBody[];
Reaction reactWeak(Self::Me, const HitInfo&, const HitSource&) noexcept; Reaction reactBody(Self::Me, const HitInfo&, const HitSource&) noexcept;
// family 0x0191db0 _ZN3per13angler_damage4Self11setUpDamageERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::setUpDamage(Me self) noexcept {
    std::shared_ptr<DamagePart>& weak = PART(DamagePart, 0x1110);
    std::shared_ptr<DamagePart>& body = PART(DamagePart, 0x1120);
    {
        SphereShape sphere(0.55f);
        const ShapePlace place{Vector3f{0.45f, 0, 0}, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne};
        DamageParams shapes(SELF_OWNER, cWeakPoint, MODEL_BODY);
        shapes.addShape(sphere, "lantern", place);
        weak = insertDamage(this, NAME("Angler:WeakPointDmgColComp"), std::shared_ptr<Before>(mModel), shapes);
        at<bool>(weak.get(), 0x320) = true;
        weak->setOnHit(REACT(reactWeak));
        listenHurt(weak, HURT(damaged));
        listenGuarded(weak, HURT(guarded));
    }
    {
        SphereShape sphere(1.7f);
        const ShapePlace place{Vector3f{0, 0.25f, 0}, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne};
        DamageParams shapes(SELF_OWNER, cBody, MODEL_BODY);
        shapes.addShape(sphere, place);
        body = insertDamage(this, NAME("Angler:BodyDmgColComp"), std::shared_ptr<Before>(mModel), shapes);
        at<bool>(body.get(), 0x320) = true;
        body->setOnHit(REACT(reactBody));
    }
}
}}
