// Putting the depth of field aside while an event uses its own. Names are guesses.
#include "game/World.h"

// 0x07db450 _ZN13StashedValues4saveEj
void StashedValues::save(unsigned frames) {
    if (!mDepth) return;
    if (!mDepthGoal) {
        mDepthGoal.reset(new DepthOfFieldValues(*mDepth));
        if (!mDepthGoal) return;
    }
    mDepthGoal->hide();
    start(frames);
}

// NON_MATCHING 0x07db520 _ZN13StashedValues3popEj: the game tests the flag of mDepthGoal twice, two words more than here
void StashedValues::pop(unsigned frames) {
    if (!mDepth || !mDepth->mIsHidden) return;
    if (!mDepthGoal) {
        mDepthGoal.reset(new DepthOfFieldValues(*mDepth));
        if (!mDepthGoal) return;
    }
    if (!mDepthGoal->mIsHidden) return;
    mDepthGoal->show();
    start(frames);
}
