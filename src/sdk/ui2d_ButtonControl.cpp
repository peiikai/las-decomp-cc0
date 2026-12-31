// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the state of a button that has one animation for on, one for off and one more. All names are guesses.
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
class ButtonControl {                                                      // the function is in the table at 0x1c84c28
public:
    enum State { State_Off, State_TurningOn, State_On, State_TurningOff };
    void UpdateState();
    void Finish(ControlAnimator* animator) {
        if (animator->speed != 0.0f) { return; }
        if (offAnimator == animator && animator->frame == static_cast<float>(animator->GetFrameMax())) { if (state == State_TurningOff) { state = State_Off; } }
        else if (onAnimator == animator && animator->frame == static_cast<float>(animator->GetFrameMax())) { if (state == State_TurningOn) { state = State_On; } }
    }
    UNKNOWN(0, 0x68); ControlAnimator *onAnimator, *offAnimator, *otherAnimator; int state;      // 0x70, 0x78, 0x80
};
// 0x115e9c0 _ZN2nn4ui2d13ButtonControl11UpdateStateEv
void ButtonControl::UpdateState() { Finish(onAnimator); Finish(offAnimator); Finish(otherAnimator); }
} }  // namespace nn::ui2d
