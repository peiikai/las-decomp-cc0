// The parts of the boss "Albatoss" that hurt: beak, body and claws. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY albatoss_attack
#include "actor/BossParts.h"

namespace per { namespace ENEMY {
extern const char cBeak[], cBody[], cClaw[];
void addBossShape(AttackParams& params, int which) noexcept;        // 0x0176330: the shapes stand in a table
#define PART_AT(MEMBER, SETTINGS, SHAPES, NAMED, TEXT) { \
        AttackParams shapes(SELF_OWNER, SETTINGS, MODEL_BODY); \
        SHAPES \
        MEMBER = insertAttack(this, NAME(NAMED), std::shared_ptr<Before>(mModel), shapes); \
        MEMBER->setName(TEXT); \
    }
// family 0x0165330 _ZN3per15albatoss_attack4Self11setUpAttackERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::setUpAttack(Me self) noexcept {
    std::shared_ptr<AttackPart>& beak = PART(AttackPart, 0x1160);
    std::shared_ptr<AttackPart>& body = PART(AttackPart, 0x1170);
    std::shared_ptr<AttackPart>& claw = PART(AttackPart, 0x1180);
    PART_AT(beak, cBeak, addBossShape(shapes, 0);, "AlbBeak:AtkColComp", "Albatoss:beak_attack")
    PART_AT(body, cBody, addBossShape(shapes, 1); addBossShape(shapes, 3);, "AlbBody:AtkColComp", "Albatoss:body_attack")
    PART_AT(claw, cClaw, addBossShape(shapes, 6); addBossShape(shapes, 7); addBossShape(shapes, 8); addBossShape(shapes, 9);, "AlbClaw:AtkColComp", "Albatoss:claw_attack")
    {
        auto test = TEST(contact);
        beak->setCanHit(test);
        body->setCanHit(test);
        claw->setCanHit(test);
    }
    {
        auto call = HIT(hit);
        listenHit(beak, call);
        listenHit(body, call);
        listenHit(claw, call);
    }
}
}}
