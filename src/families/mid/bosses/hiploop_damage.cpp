// The parts of the boss "Hiploop" that are hurt: the body and the mask. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY hiploop_damage
#include "actor/BossParts.h"

namespace per { namespace ENEMY {
extern const char cBody[], cMask[];
Reaction reactBody(Self::Me, const HitInfo&, const HitSource&) noexcept; Reaction reactMask(Self::Me, const HitInfo&, const HitSource&) noexcept;
void maskHurt(Self::Me, const HitInfo&, const HitSource&) noexcept;
// family 0x03d6320 _ZN3per14hiploop_damage4Self11setUpDamageERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::setUpDamage(Me self) noexcept {
    std::shared_ptr<DamagePart>& body = PART(DamagePart, 0x1090);
    std::shared_ptr<DamagePart>& mask = PART(DamagePart, 0x10a0);
    SphereShape belly(0.58f), head(0.58f);
    {
        DamageParams shapes(SELF_OWNER, cBody, MODEL_BODY);
        shapes.addShape(belly, "n_hara");
        shapes.addShape(head, "ss_head");
        body = insertDamage(this, NAME("Hiploop:DmgColComp"), std::shared_ptr<Before>(mModel), shapes);
        body->setOnHit(REACT(reactBody));
        listenGuarded(body, HURT(guarded));
    }
    {
        DamageParams shapes(SELF_OWNER, cMask, MODEL_BODY);
        shapes.addShape(head, "ss_head");
        mask = insertDamage(this, NAME("Hiploop:MaskDmgColComp"), std::shared_ptr<Before>(mModel), shapes);
        mask->setOnHit(REACT(reactMask));
        listenHurt(mask, HURT(damaged));
        listenGuarded(mask, HURT(maskHurt));
    }
}
}}
