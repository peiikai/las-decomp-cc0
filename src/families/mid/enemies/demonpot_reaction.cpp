// How the enemy "DemonPot" reacts to hits. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY demonpot_reaction
#include "actor/StateSetUp.h"

namespace per { namespace ENEMY {
struct BraceState : BodyState {
    char _0[0x70];
    std::shared_ptr<Reactions> mReactions;                          // 0x70
    __attribute__((noinline)) void keep(const std::shared_ptr<Reactions>& reactions) noexcept { mReactions = reactions; }       // 0x0604d30
    void setReactions(std::shared_ptr<Reactions> reactions) { keep(reactions); }
};
__attribute__((used)) inline void otherReactions(BraceState* state, const std::shared_ptr<Reactions>& reactions) { state->keep(reactions); }
struct Self : EnemyBase {
    void makeReaction(const std::weak_ptr<Self>& self) noexcept;
    char _ff0[0x1588 - 0xff0];
    std::shared_ptr<Reactions> mReactions;                          // 0x1588
};
static_assert(__builtin_offsetof(Self, mReactions) == 0x1588, "");

// family 0x0601660 _ZN3per17demonpot_reaction4Self12makeReactionERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeReaction(const std::weak_ptr<Self>& self) noexcept {
    mReactions = makeReactions(this, NAME("DemonPot:ReactionComp"), cReactions);
    mReactions->m_171 = false;
    ON(Suspend, 15) ON(Brace, 16)
    mReactions->allOff();
    mReactions->allow(Suspend);
    CALL_SELF
    BraceSetup setup;
    setup.mKind = 2;
    BraceState& brace = at<BraceState>(this, 0x2c0);
    brace.setUp(setup);
    brace.setReactions(mReactions);
}
} }
