// How the enemy that ends with "PotDemonEnd" reacts to hits. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY potdemon_reaction
#include "actor/StateSetUp.h"
#include <stdexcept>
#include <string.h>

namespace per { namespace ENEMY {
struct ShortText {                                                  // up to 31 characters, stored in place
    char mText[0x20] = {};
    size_t mLength = 0;                                             // 0x20
    ShortText(const Name& name) {
        if (name.size() >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = name.size();
        if (mLength) memcpy(mText, name.data(), mLength);
        mText[mLength] = '\0';
    }
};
struct HitArgs { const BodySetup& mSetup; const std::shared_ptr<Tailor>& mFirst; const std::shared_ptr<Animator>& mSecond; };
struct HitState {
    void take(NOESCAPE const HitArgs& args);                        // 0x05ea700
};
struct EndSetup { ShortText mText; bool mLoops; };
struct EndArgs { const EndSetup& mSetup; const std::shared_ptr<Tailor>& mFirst; };
struct EndState { void setUp(NOESCAPE const EndArgs& args, void* next); };        // 0x05ea800
struct Self : EnemyBase {
    void makeReaction(const std::weak_ptr<Self>& self) noexcept;
    char _ff0[0x1000 - 0xff0];
    std::shared_ptr<Tailor> mFirst;                                 // 0x1000
    char _1010[0x1020 - 0x1010];
    std::shared_ptr<Clips> mClips;                                  // 0x1020
    char _1030[0x10f0 - 0x1030];
    std::shared_ptr<Motion> mMotion;                                // 0x10f0
    char _1100[0x12e0 - 0x1100];
    std::shared_ptr<HitColor> mHitColor;                            // 0x12e0
    char _12f0[0x1320 - 0x12f0];
    std::shared_ptr<Animator> mSecond;                              // 0x1320
    char _1330[0x17b0 - 0x1330];
    std::shared_ptr<Reactions> mReactions;                          // 0x17b0
};
static_assert(__builtin_offsetof(Self, mReactions) == 0x17b0, "");

// family 0x05e5920 _ZN3per17potdemon_reaction4Self12makeReactionERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::makeReaction(const std::weak_ptr<Self>& self) noexcept {
    mReactions = makeReactions(this, NAME("EnemyReactionComp"), cReactions);
    mReactions->m_171 = false;
    ON(Suspend, 15) ON(Damage, 16)
    mReactions->allOff();
    mReactions->allow(Suspend); mReactions->allow(Damage);
    CALL_SELF
    mReactions->setColor(mHitColor);
    {
        DamageSetup setup(mClips, mMotion, mMotion);
        HitState& state = at<HitState>(this, 0x17c0);
        const std::shared_ptr<Tailor>& first = mFirst;
        const std::shared_ptr<Animator>& second = mSecond;
        state.take(HitArgs{setup, first, second});
        at<unsigned char>(this, 0x18f4) &= ~3;
    }
    const EndSetup end{ShortText(NAME("PotDemonEnd")), false};
    at<EndState>(this, 0x1bf8).setUp(EndArgs{end, mFirst}, (char*)this + 0x1be8);
}
} }
