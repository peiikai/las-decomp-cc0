// How the enemy made around 0x280000 (its name is not known) reacts to hits. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY at_283190_reaction
#include "actor/StateSetUp.h"

namespace per { namespace ENEMY {
struct Self : EnemyBase {
    void makeReaction();
    char _ff0[0x1530 - 0xff0];
    std::shared_ptr<HitColor> mHitColor;                            // 0x1530
    char _1540[0x1690 - 0x1540];
    std::shared_ptr<Reactions> mReactions;                          // 0x1690
};
static_assert(__builtin_offsetof(Self, mReactions) == 0x1690, "");

} }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::ENEMY::Self>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // 0x0279890
}}
namespace per { namespace ENEMY {
void sharedThisInto(NOESCAPE std::shared_ptr<Self>* out, Object& object);
MAKER std::shared_ptr<Self> sharedThis(Object& object) { std::shared_ptr<Self> made; beforeClip(); sharedThisInto(&made, object); return made; }        // 0x027f1b0
__attribute__((used)) inline void otherThis(std::shared_ptr<Self>* out, Object& object) { *out = sharedThis(object); }
} }
namespace per { namespace ENEMY {
// family 0x0283190 _ZN3per18at_283190_reaction4Self12makeReactionEv
__attribute__((used)) void Self::makeReaction() {
    std::weak_ptr<Self> self = sharedThis(*this);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    ALL_ON(8)
    CALL_SELF
    mReactions->setColor(mHitColor);
    mReactions->allOff();
    mReactions->allow(Damage); mReactions->allow(Defense); mReactions->allow(Dead); mReactions->allow(Suspend);
    {
        HitSetup setup;
        setup.mKind = 2;
        at<BodyState>(this, 0x5b0).setUp(setup);
    }
    ClipSetup setup;
    setup.mKind = 2;
    at<BodyState>(this, 0x8b0).setUp(setup);
    at<unsigned char>(this, 0x9e4) = 0;
    at<unsigned char>(this, 0x9d4) &= ~2;
}
} }
