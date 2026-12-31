// Runs the clips of a timeline.
#include "event/FlowRunner.h"

namespace event {

// 0x1088740 _ZNK5event9ActionArg4clipEv
ClipHandle ActionArg::clip() const {
    const ActionContext* context = this->context();
    if (context != nullptr && (context->mTrigger == ActionContext::cTrigger_Enter || context->mTrigger == ActionContext::cTrigger_Leave)) {
        std::shared_ptr<FlowRunner> runner = this->runner();
        return ClipHandle(runner->timeline(), runner->running().mState, context->mClip);
    }
    return ClipHandle();
}

// 0x10a1b70 _ZNSt3__110shared_ptrIN5event10FlowRunnerEEC2IS2_EERKNS_8weak_ptrIT_EENS_9enable_ifIXsr14is_convertibleIPS6_PS2_EE5valueENS3_5__natEE4typeE
// 0x10a70a0 _ZN5event11RunningClipC2ERKNS_10ClipHandleERKNSt3__18functionIFvfEEE
// 0x10a1ae0 _ZN5event11RunningClipD2Ev
// 0x108a0c0 _ZN5event10ClipHandleaSEOS0_
// 0x10a7180 _ZNSt3__18functionIFvfEEaSEOS2_
// 0x10a42c0 _ZN5event11RunningClip5clearEv
// 0x10a4020 _ZNSt3__113unordered_mapIN5event10ClipHandleENS1_11RunningClipENS1_8ClipHashENS_8equal_toIS2_EENS_9allocatorINS_4pairIKS2_S3_EEEEEixEOS2_

// 0x10a6e60 _ZN5event10FlowRunner7runClipERKNS_9ActionArgERKNSt3__18functionIFvvEEERKNS5_IFvfEEES9_
void FlowRunner::runClip(const ActionArg& arg, const std::function<void()>& onEnter, const std::function<void(float)>& onUpdate,
                         const std::function<void()>& onLeave) {
    switch (arg.trigger()) {
    case ActionContext::cTrigger_Enter:
        if (onEnter) onEnter();
        mClips[arg.clip()] = RunningClip(arg.clip(), onUpdate);
        break;
    case ActionContext::cTrigger_Leave:
        if (onLeave) onLeave();
        mClips[arg.clip()].clear();
        break;
    default:
        break;
    }
}

}  // namespace event
