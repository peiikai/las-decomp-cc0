// How the enemy "StoneHinox" reacts to hits. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY stonehinox_reaction
#include "actor/StateSetUp.h"

namespace per { namespace ENEMY {
struct Self : EnemyBase {
    void makeReaction(const std::weak_ptr<Self>& self);
    char _ff0[0x12d0 - 0xff0];
    std::shared_ptr<Clips> mClips;                                  // 0x12d0
    char _12e0[0x1320 - 0x12e0];
    std::shared_ptr<Reactions> mReactions;                          // 0x1320
    char _1330[0x1350 - 0x1330];
    std::shared_ptr<HitColor> mHitColor;                            // 0x1350
};
static_assert(__builtin_offsetof(Self, mHitColor) == 0x1350, "");

// family 0x06d81e0 _ZN3per19stonehinox_reaction4Self12makeReactionERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeReaction(const std::weak_ptr<Self>& self) {
    mReactions = makeReactions(this, NAME("StoneHinox:EnemyReactionCom"), cReactions);
    mReactions->m_171 = false;
    ON(Suspend, 7)
    OFF(Defense) OFF(Damage) OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Burn) OFF(Fall) OFF(Vacuum) OFF(Dead)
    HitSetup setup(mClips, nullptr);
    at<BodyState>(this, 0x5b0).setUp(setup);
    CALL_SELF
    mReactions->setColor(mHitColor);
}
} }
