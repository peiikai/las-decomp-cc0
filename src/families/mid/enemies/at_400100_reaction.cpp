// How the enemy made around 0x400000 (its name is not known) reacts to hits. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY at_400100_reaction
#include "actor/StateSetUp.h"

namespace per { namespace ENEMY {
struct Parts {
    char _0[0x28];
    std::vector<std::shared_ptr<Motion>> mMotions;                  // 0x28
    char _40[0x80 - 0x40];
    std::shared_ptr<HitColor> mHitColor;                            // 0x80
};
void clipsInto(NOESCAPE std::shared_ptr<Clips>* out, Parts* parts);
MAKER std::shared_ptr<Clips> clipsOf(Parts* parts) { std::shared_ptr<Clips> made; beforeClip(); clipsInto(&made, parts); return made; }        // 0x0403fe0
struct Self : EnemyBase {
    void makeReaction(const std::weak_ptr<Self>& self);
    char _ff0[0x14c0 - 0xff0];
    std::shared_ptr<Reactions> mReactions;                          // 0x14c0
    char _14d0[0x1898 - 0x14d0];
    Parts* mParts;                                                  // 0x1898
};
static_assert(__builtin_offsetof(Self, mParts) == 0x1898, "");

// family 0x0400100 _ZN3per18at_400100_reaction4Self12makeReactionERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeReaction(const std::weak_ptr<Self>& self) {
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    ON(Damage, 17) ON(Dead, 19)
    CALL_SELF
    mReactions->setColor(mParts->mHitColor);
    if (std::shared_ptr<Clips> clips = clipsOf(mParts)) {
        HitSetup setup(clips, mParts->mMotions.at(5));
        setup.mKind = 2;
        at<BodyState>(this, 0x14f0).setUp(setup);
    }
}
} }
