// What the player of an event does when the flow is over. Names are guesses.
#include "event/FlowPlayer.h"

namespace event {

// 0x081b950 _ZN5event10FlowPlayer11requestJumpERKN3ore10StringViewES4_RKN2nn4util8Vector3fE
void FlowPlayer::requestJump(const ore::StringView& level, const ore::StringView& locator, const nn::util::Vector3f& position) {
    if (!mLocator.empty()) {
        mLevel.clear();
        mLocator.clear();
    }
    mLevel.assign(level);
    mLocator.assign(locator);
    mPosition = position;
}

// 0x081aec0 _ZN5event10FlowPlayer4skipEv
void FlowPlayer::skip() {
    if (mIsOver) return;
    if (!mTask || mTask->isSkipped()) return;
    mTask->skip();
}

}  // namespace event
